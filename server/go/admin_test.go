package main

import (
	"context"
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
	"time"
)

func TestAdminReadOnlyRoutes(t *testing.T) {
	api := &server{}
	call := func(method, path string, auth bool) *httptest.ResponseRecorder {
		r := httptest.NewRequest(method, path, nil)
		if auth {
			r.SetBasicAuth("admin", "admin-page-test-only")
		}
		w := httptest.NewRecorder()
		api.handleAdmin(w, r)
		return w
	}
	t.Setenv("KPI_ADMIN_PASSWORD", "")
	if call("GET", "/admin", false).Code != 404 {
		t.Fatal("unconfigured admin exposed")
	}
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-page-test-only")
	if call("GET", "/admin", false).Code != 401 {
		t.Fatal("missing auth")
	}
	for _, path := range []string{"/admin", "/admin/"} {
		w := call("GET", path, true)
		if w.Code != 200 || !strings.Contains(w.Body.String(), "활동·리텐션") || !strings.Contains(w.Body.String(), "ARPPU") {
			t.Fatal(path, w.Code)
		}
		if !strings.Contains(w.Header().Get("Content-Security-Policy"), "script-src 'sha256-") || w.Header().Get("Cache-Control") != "no-store" {
			t.Fatal("page headers")
		}
	}
	if call("GET", "/admin/unregistered", true).Code != 404 || call("POST", "/admin", true).Code != 405 {
		t.Fatal("unexpected admin action")
	}
	// No schema is a setup state, never a fabricated zero-traffic measurement.
	r := httptest.NewRequest("GET", "/admin/status.json", nil)
	r.SetBasicAuth("admin", "admin-page-test-only")
	w := httptest.NewRecorder()
	api.handleAdminStatus(w, r)
	var d struct {
		Ready   bool   `json:"schema_ready"`
		Enabled bool   `json:"collection_enabled"`
		Last    string `json:"last_record_day"`
	}
	if json.Unmarshal(w.Body.Bytes(), &d) != nil || w.Code != 200 || d.Ready || d.Enabled || d.Last != "" {
		t.Fatal(w.Code, w.Body.String())
	}
}
func TestAdminSQL(t *testing.T) {
	st := nicknameTestStore(t)
	user := tempAccount(t, st)
	api := &server{store: st}
	now := time.Now()
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-sql-test-only")
	if err := st.acceptFunnel(context.Background(), user, 1, 1, now); err != nil {
		t.Fatal(err)
	}
	call := func(path string, handler http.HandlerFunc) *httptest.ResponseRecorder {
		r := httptest.NewRequest("GET", path, nil)
		r.SetBasicAuth("admin", "admin-sql-test-only")
		w := httptest.NewRecorder()
		handler(w, r)
		return w
	}
	w := call("/admin/status.json", api.handleAdminStatus)
	var d struct {
		Ready   bool   `json:"schema_ready"`
		Enabled bool   `json:"collection_enabled"`
		Last    string `json:"last_record_day"`
	}
	if json.Unmarshal(w.Body.Bytes(), &d) != nil || w.Code != 200 || !d.Ready || !d.Enabled || d.Last != kstDay(now) {
		t.Fatal(w.Code, w.Body.String())
	}
	t.Setenv("FUNNEL_DISABLED", "1")
	w = call("/admin/status.json", api.handleAdminStatus)
	if json.Unmarshal(w.Body.Bytes(), &d) != nil || d.Enabled || !d.Ready || d.Last != kstDay(now) {
		t.Fatal("disabled collection lost historical state")
	}
	first := call("/admin/kpi.json", api.handleKPIJSON)
	if first.Code != 200 {
		t.Fatal(first.Code, first.Body.String())
	}
	tempAccount(t, st)
	cached := call("/admin/kpi.json", api.handleKPIJSON)
	if first.Body.String() != cached.Body.String() {
		t.Fatal("KPI did not use its 60-second cache")
	}
	kpiReportCache.Lock()
	kpiReportCache.at = time.Time{}
	kpiReportCache.Unlock()
	fresh := call("/admin/kpi.json", api.handleKPIJSON)
	var a, b KPIReport
	if json.Unmarshal(first.Body.Bytes(), &a) != nil || json.Unmarshal(fresh.Body.Bytes(), &b) != nil || b.TotalAccounts != a.TotalAccounts+1 {
		t.Fatal("cache expiry did not reload", fresh.Code)
	}
}

func TestAdminUserLookup(t *testing.T) {
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-user-test-only")
	api := &server{}
	call := func(h http.HandlerFunc, path string, auth bool) *httptest.ResponseRecorder {
		r := httptest.NewRequest("GET", path, nil)
		if auth {
			r.SetBasicAuth("admin", "admin-user-test-only")
		}
		w := httptest.NewRecorder()
		h(w, r)
		return w
	}
	if call(api.handleAdminUserJSON, "/admin/user.json?code="+supportCodeEncode(5), false).Code != 401 ||
		call(api.handleAdminUser, "/admin/user", false).Code != 401 {
		t.Fatal("lookup reachable without authentication")
	}
	if w := call(api.handleAdminUserJSON, "/admin/user.json?code=CS-0000-0018", true); w.Code != 400 {
		t.Fatal("bad checksum not rejected", w.Code)
	}
	if w := call(api.handleAdminUser, "/admin/user", true); w.Code != 200 || w.Header().Get("Content-Security-Policy") == "" {
		t.Fatal("lookup page", w.Code)
	}
	// DB 없는 서버는 정상 코드에도 조회 결과를 내지 않는다.
	if w := call(api.handleAdminUserJSON, "/admin/user.json?code="+supportCodeEncode(5), true); w.Code != 503 {
		t.Fatal("no store should be 503", w.Code)
	}
}

func TestAdminUserLookupSQL(t *testing.T) {
	st := nicknameTestStore(t)
	user := tempAccount(t, st)
	api := &server{store: st}
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-user-test-only")
	get := func(code string) *httptest.ResponseRecorder {
		r := httptest.NewRequest("GET", "/admin/user.json?code="+code, nil)
		r.SetBasicAuth("admin", "admin-user-test-only")
		w := httptest.NewRecorder()
		api.handleAdminUserJSON(w, r)
		return w
	}
	w := get(supportCodeEncode(user))
	body := w.Body.String()
	if w.Code != 200 || strings.Contains(body, "guest_key") || strings.Contains(body, "receipt") || strings.Contains(body, "order_id") {
		t.Fatal(w.Code, body)
	}
	if get(supportCodeEncode(user+1000000)).Code != 404 {
		t.Fatal("missing account")
	}
	var n int
	if st.db.QueryRow(`SELECT COUNT(*) FROM support_lookup_log WHERE user_id=?`, user).Scan(&n) != nil || n != 1 {
		t.Fatal("lookup not logged", n)
	}
}

func TestAdminRewardRequest(t *testing.T) {
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-reward-test-only")
	api := &server{}
	send := func(body string, auth, header bool, origin string) *httptest.ResponseRecorder {
		r := httptest.NewRequest("POST", "/admin/reward.json", strings.NewReader(body))
		r.Host = "api.example"
		if auth {
			r.SetBasicAuth("admin", "admin-reward-test-only")
		}
		if header {
			r.Header.Set("X-Admin-Request", "1")
		}
		if origin != "" {
			r.Header.Set("Origin", origin)
		}
		w := httptest.NewRecorder()
		api.handleAdminRewardJSON(w, r)
		return w
	}
	code := supportCodeEncode(5)
	good := `{"code":"` + code + `","request_id":"0123456789abcdef0123","gold":1000,"title":"t","body":"b","days":30}`
	if send(good, false, true, "").Code != 401 {
		t.Fatal("reward reachable without authentication")
	}
	if send(good, true, false, "").Code != 403 || send(good, true, true, "https://evil.example").Code != 403 {
		t.Fatal("cross-site or headerless request accepted")
	}
	if w := send(good, true, true, "https://api.example"); w.Code != 503 {
		t.Fatal("valid request without store should be 503", w.Code)
	}
	for _, body := range []string{
		`{"code":"CS-0000-0018","request_id":"0123456789abcdef0123","gold":1,"title":"t","days":30}`,
		`{"code":"` + code + `","request_id":"bad","gold":1,"title":"t","days":30}`,
		`{"code":"` + code + `","request_id":"0123456789abcdef0123","title":"t","days":30}`,
		`{"code":"` + code + `","request_id":"0123456789abcdef0123","gold":10000001,"title":"t","days":30}`,
		`{"code":"` + code + `","request_id":"0123456789abcdef0123","coin":-1,"title":"t","days":30}`,
		`{"code":"` + code + `","request_id":"0123456789abcdef0123","gold":1,"title":" ","days":30}`,
		`{"code":"` + code + `","request_id":"0123456789abcdef0123","gold":1,"title":"t","days":91}`,
		`{"code":"` + code + `","request_id":"0123456789abcdef0123","gold":1,"title":"t","days":30,"star":5}`,
	} {
		if w := send(body, true, true, ""); w.Code != 400 {
			t.Errorf("accepted %s -> %d", body, w.Code)
		}
	}
}

func TestAdminRewardMailSQL(t *testing.T) {
	st := mailboxTestStore(t)
	user := tempPlayer(t, st)
	api := &server{store: st}
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-reward-test-only")
	rid := randomHex(t, 8)
	key := "admin-" + rid
	t.Cleanup(func() {
		st.db.Exec(`DELETE FROM mailbox WHERE campaign_key=?`, key)
		st.db.Exec(`DELETE FROM mail_campaign WHERE campaign_key=?`, key)
	})
	send := func(code string) *httptest.ResponseRecorder {
		body := `{"code":"` + code + `","request_id":"` + rid + `","gold":500,"heart":2,"title":"t","body":"b","days":7}`
		r := httptest.NewRequest("POST", "/admin/reward.json", strings.NewReader(body))
		r.SetBasicAuth("admin", "admin-reward-test-only")
		r.Header.Set("X-Admin-Request", "1")
		w := httptest.NewRecorder()
		api.handleAdminRewardJSON(w, r)
		return w
	}
	if w := send(supportCodeEncode(user)); w.Code != 200 {
		t.Fatal(w.Code, w.Body.String())
	}
	if w := send(supportCodeEncode(user)); w.Code != 200 { // 재전송은 같은 우편
		t.Fatal("retry", w.Code)
	}
	var n int
	if st.db.QueryRow(`SELECT COUNT(*) FROM mailbox WHERE campaign_key=? AND user_id=?`, key, user).Scan(&n) != nil || n != 1 {
		t.Fatal("mail count", n)
	}
	if send(supportCodeEncode(user+1000000)).Code != 404 {
		t.Fatal("missing player")
	}
}

func TestAdminUsersList(t *testing.T) {
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-list-test-only")
	api := &server{}
	call := func(h http.HandlerFunc, path string, auth bool) *httptest.ResponseRecorder {
		r := httptest.NewRequest("GET", path, nil)
		if auth {
			r.SetBasicAuth("admin", "admin-list-test-only")
		}
		w := httptest.NewRecorder()
		h(w, r)
		return w
	}
	if call(api.handleAdminUsersJSON, "/admin/users.json", false).Code != 401 || call(api.handleAdminUsersPage, "/admin/users", false).Code != 401 {
		t.Fatal("list reachable without authentication")
	}
	if w := call(api.handleAdminUsersPage, "/admin/users", true); w.Code != 200 || w.Header().Get("Content-Security-Policy") == "" {
		t.Fatal("list page", w.Code)
	}
	if call(api.handleAdminUsersJSON, "/admin/users.json?q=CS-0000-0018", true).Code != 503 {
		// store 가 없으면 형식 검사보다 먼저 503 이다.
		t.Fatal("no store should be 503")
	}
	if _, _, ok := adminUserFilter("CS-0000-0018"); ok {
		t.Fatal("bad checksum accepted")
	}
	if w, a, ok := adminUserFilter(supportCodeEncode(7)); !ok || !strings.Contains(w, "user_id") || len(a) != 1 || a[0].(int64) != 7 {
		t.Fatal("code filter", w, a)
	}
	if w, a, _ := adminUserFilter("100%_x"); !strings.Contains(w, "LIKE") || a[0].(string) != `%100\%\_x%` {
		t.Fatal("like escape", w, a)
	}
}

func TestAdminUsersListSQL(t *testing.T) {
	st := nicknameTestStore(t)
	user := tempAccount(t, st)
	api := &server{store: st}
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-list-test-only")
	get := func(q string) (int, string) {
		r := httptest.NewRequest("GET", "/admin/users.json?q="+q, nil)
		r.SetBasicAuth("admin", "admin-list-test-only")
		w := httptest.NewRecorder()
		api.handleAdminUsersJSON(w, r)
		return w.Code, w.Body.String()
	}
	code, body := get(supportCodeEncode(user))
	if code != 200 || !strings.Contains(body, supportCodeEncode(user)) || strings.Contains(body, "guest_key") {
		t.Fatal(code, body)
	}
	if code, body = get(supportCodeEncode(user + 1000000)); code != 200 || !strings.Contains(body, `"total":0`) {
		t.Fatal(code, body)
	}
	if code, _ = get(""); code != 200 {
		t.Fatal("plain list", code)
	}
}
