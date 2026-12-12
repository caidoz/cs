package main

import (
	"context"
	"fmt"
	"net/http/httptest"
	"strings"
	"sync"
	"testing"
	"time"
)

func TestFunnelMaskAndReach(t *testing.T) {
	if _, err := parseFunnelMask("ffffffffffffffff"); err == nil {
		t.Fatal("unregistered event accepted")
	}
	for _, bad := range []string{"1", "000000000000000z", "00000000000000000", "+000000000000001"} {
		if _, err := parseFunnelMask(bad); err == nil {
			t.Fatal(bad)
		}
	}
	if n, err := parseFunnelMask("0000000000000003"); err != nil || n != 3 {
		t.Fatal(n, err)
	}
	// Seeing a late step alone never manufactures earlier completion.
	masks := []uint64{(1 << 23) | (1 << 24) | (1 << 25), 1 << 25, (1 << 23) | (1 << 24)}
	report := makeFunnelReport(masks, []bool{true, true, false}, 30, time.Now())
	for _, g := range report.Groups {
		if g.Name == "상점·결제" {
			want := []int{2, 2, 1, 1}
			for i, s := range g.Steps {
				if s.Users != want[i] {
					t.Fatal(g)
				}
			}
		}
	}
	if !serverOnlyTables["funnel_account"] || !serverOnlyTables["funnel_day"] {
		t.Fatal("analytics exposed as save-owned tables")
	}
}
func TestFunnelSQL(t *testing.T) {
	st := nicknameTestStore(t)
	if !st.funnelReady() {
		t.Fatal("apply migration 021")
	}
	user := tempAccount(t, st)
	other := tempAccount(t, st)
	ctx := context.Background()
	now := time.Now().UTC().Truncate(time.Second)
	if _, err := st.db.Exec(`INSERT INTO player(user_id,gold,coin,revision) VALUES(?,123,45,19)`, user); err != nil {
		t.Fatal(err)
	}
	if err := st.acceptFunnel(ctx, user, 3, 3, now); err != nil {
		t.Fatal(err)
	}
	// Twenty concurrent lost-ACK retries create no extra count and no extra wallet/revision.
	var wg sync.WaitGroup
	errs := make(chan error, 20)
	for i := 0; i < 20; i++ {
		wg.Add(1)
		go func() { defer wg.Done(); errs <- st.acceptFunnel(ctx, user, 3, 3, now) }()
	}
	wg.Wait()
	close(errs)
	for err := range errs {
		if err != nil {
			t.Fatal(err)
		}
	}
	if err := st.acceptFunnel(ctx, user, 7, 7, now); err != errFunnelRate {
		t.Fatal("write cooldown missing", err)
	}
	if err := st.acceptFunnel(ctx, user, 7, 7, now.Add(11*time.Second)); err != nil {
		t.Fatal(err)
	}
	var count int
	var bits uint64
	if err := st.db.QueryRow(`SELECT COUNT(*),BIT_OR(reached) FROM funnel_day WHERE user_id=?`, user).Scan(&count, &bits); err != nil || count != 1 || bits != 7 {
		t.Fatal(count, bits, err)
	}
	var gold, coin, revision int
	if err := st.db.QueryRow(`SELECT gold,coin,revision FROM player WHERE user_id=?`, user).Scan(&gold, &coin, &revision); err != nil || gold != 123 || coin != 45 || revision != 19 {
		t.Fatal("analytics changed gameplay", gold, coin, revision, err)
	}
	if err := st.acceptFunnel(ctx, other, 1<<25, 1<<25, now); err != nil {
		t.Fatal(err)
	}
	// A KST date boundary has a new row, while lifetime reach remains cumulative.
	tomorrow := now.Add(25 * time.Hour)
	if err := st.acceptFunnel(ctx, user, 15, 8, tomorrow); err != nil {
		t.Fatal(err)
	}
	if err := st.db.QueryRow(`SELECT COUNT(*) FROM funnel_day WHERE user_id=?`, user).Scan(&count); err != nil || count != 2 {
		t.Fatal(count, err)
	}
	if _, err := st.db.Exec(`INSERT INTO funnel_day(user_id,day,reached) VALUES(?,?,1)`, user, addDays(kstDay(tomorrow), -90)); err != nil {
		t.Fatal(err)
	}
	if n, err := st.pruneFunnel(ctx, tomorrow); err != nil || n < 1 {
		t.Fatal("retention cleanup", n, err)
	}
	if err := st.db.QueryRow(`SELECT COUNT(*) FROM funnel_day WHERE user_id=?`, user).Scan(&count); err != nil || count != 2 {
		t.Fatal("retention removed live days", count, err)
	}
	report, err := st.loadFunnelReport(ctx, 30, tomorrow)
	if err != nil || report.Observed < 2 {
		t.Fatal(report, err)
	}
	// Explicit ledger fixture, not receipt verification or an actual economic grant.
	buyer := tempAccount(t, st)
	commerce := uint64(1<<23 | 1<<24 | 1<<25)
	if err = st.acceptFunnel(ctx, buyer, commerce, commerce, now); err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { _, _ = st.db.Exec(`DELETE FROM purchase WHERE user_id=?`, buyer) })
	verified := func() int {
		r, e := st.loadFunnelReport(ctx, 30, tomorrow)
		if e != nil {
			t.Fatal(e)
		}
		for _, g := range r.Groups {
			if g.Name == "상점·결제" {
				return g.Steps[len(g.Steps)-1].Users
			}
		}
		t.Fatal("commerce group missing")
		return -1
	}
	baseline := verified()
	if _, err = st.db.Exec(`INSERT INTO purchase(user_id,platform,product_id,order_id,state,granted_at) VALUES(?,'debug','fixture',?,'granted',?)`, buyer, "funnel-debug-"+randomHex(t, 8), now.Add(time.Second)); err != nil {
		t.Fatal(err)
	}
	if verified() != baseline {
		t.Fatal("debug receipt counted as paid conversion")
	}
	if _, err = st.db.Exec(`INSERT INTO purchase(user_id,platform,product_id,order_id,state,granted_at) VALUES(?,'android','fixture',?,'granted',?)`, buyer, "funnel-paid-"+randomHex(t, 8), now.Add(time.Second)); err != nil {
		t.Fatal(err)
	}
	if verified() != baseline+1 {
		t.Fatal("server purchase ledger was not used")
	}
	// Account deletion owns the cleanup; there is no orphan analytics identity.
	if _, err = st.db.Exec(`DELETE FROM account WHERE user_id=?`, other); err != nil {
		t.Fatal(err)
	}
	if err = st.db.QueryRow(`SELECT COUNT(*) FROM funnel_account WHERE user_id=?`, other).Scan(&count); err != nil || count != 0 {
		t.Fatal(count, err)
	}
	if err = st.db.QueryRow(`SELECT COUNT(*) FROM funnel_day WHERE user_id=?`, other).Scan(&count); err != nil || count != 0 {
		t.Fatal(count, err)
	}
}
func TestFunnelEndpointSQL(t *testing.T) {
	st := nicknameTestStore(t)
	user := tempAccount(t, st)
	api := &server{store: st}
	token, _ := MakeToken(user, time.Now())
	call := func(body string, auth bool) int {
		r := httptest.NewRequest("POST", "/v1/funnel", strings.NewReader(body))
		if auth {
			r.Header.Set("Authorization", "Bearer "+token)
		}
		w := httptest.NewRecorder()
		api.handleFunnel(w, r)
		return w.Code
	}
	valid := `{"v":1,"first":"0000000000000001","daily":"0000000000000001"}`
	if code := call(valid, false); code != 401 {
		t.Fatal(code)
	}
	for _, body := range []string{`{"v":2}`, `{"v":1,"first":"0000000000000000","daily":"0000000000000001"}`, valid + `{}`, strings.Repeat(" ", 257) + valid, strings.Replace(valid, `"v":1`, `"nickname":"private","v":1`, 1), strings.ReplaceAll(valid, "0000000000000001", "ffffffffffffffff")} {
		if code := call(body, true); code != 400 {
			t.Fatal(code, fmt.Sprintf("len=%d", len(body)))
		}
	}
	if code := call(valid, true); code != 200 {
		t.Fatal(code)
	}
	if code := call(valid, true); code != 200 {
		t.Fatal("idempotent HTTP replay", code)
	}
	t.Setenv("KPI_ADMIN_PASSWORD", "funnel-test-admin-only")
	r := httptest.NewRequest("GET", "/admin/funnel.json?days=30", nil)
	w := httptest.NewRecorder()
	api.handleFunnelReport(w, r)
	if w.Code != 401 {
		t.Fatal("admin auth", w.Code)
	}
	r = httptest.NewRequest("GET", "/admin/funnel.json?days=30", nil)
	r.SetBasicAuth("admin", "funnel-test-admin-only")
	w = httptest.NewRecorder()
	api.handleFunnelReport(w, r)
	if w.Code != 200 || !strings.Contains(w.Body.String(), "observed_accounts") {
		t.Fatal("aggregate report", w.Code)
	}
	r = httptest.NewRequest("GET", "/admin/funnel.json?days=999", nil)
	r.SetBasicAuth("admin", "funnel-test-admin-only")
	w = httptest.NewRecorder()
	api.handleFunnelReport(w, r)
	if w.Code != 400 {
		t.Fatal("unbounded window", w.Code)
	}
	t.Setenv("FUNNEL_DISABLED", "1")
	if code := call(valid, true); code != 404 {
		t.Fatal(code)
	}
}
