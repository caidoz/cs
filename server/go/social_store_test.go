package main

import (
	"context"
	"encoding/json"
	"net/http/httptest"
	"os"
	"strings"
	"sync"
	"testing"
	"time"
)

func socialTestStore(t *testing.T) *Store {
	t.Helper()
	s := linkTestStore(t)
	raw, err := os.ReadFile("../migrations/010_social_browser.sql")
	if err != nil {
		t.Fatal(err)
	}
	for _, statement := range strings.Split(string(raw), ";") {
		if strings.TrimSpace(statement) != "" {
			if _, err = s.db.Exec(statement); err != nil {
				t.Fatal(err)
			}
		}
	}
	return s
}
func TestSocialConcurrentSignupIsOneAccount(t *testing.T) {
	s := socialTestStore(t)
	uid := "test-social-" + randomHex(t, 12)
	ctx := context.Background()
	t.Cleanup(func() {
		var user int64
		if s.db.QueryRow(`SELECT user_id FROM account_link WHERE provider=? AND provider_uid=?`, ProviderGoogle, uid).Scan(&user) == nil {
			s.db.Exec(`DELETE FROM account WHERE user_id=?`, user)
		}
	})
	var wg sync.WaitGroup
	ids := make(chan int64, 8)
	errs := make(chan error, 8)
	for i := 0; i < 8; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			id, err := s.resolveSocial(ctx, ProviderGoogle, uid, 0)
			ids <- id
			errs <- err
		}()
	}
	wg.Wait()
	close(ids)
	close(errs)
	for err := range errs {
		if err != nil {
			t.Fatal(err)
		}
	}
	var first int64
	for id := range ids {
		if first == 0 {
			first = id
		}
		if id != first {
			t.Fatal("duplicate social accounts")
		}
	}
	other := tempPlayer(t, s)
	if _, err := s.resolveSocial(ctx, ProviderGoogle, uid, other); err != ErrLinkTaken {
		t.Fatal("linked identity was reassigned", err)
	}
	var gold int64
	if err := s.db.QueryRow(`SELECT gold FROM player WHERE user_id=?`, other).Scan(&gold); err != nil || gold != 0 {
		t.Fatal("other account mutated", gold, err)
	}
}
func TestSocialPollRequiresBrowserTicketAndKeepsOwner(t *testing.T) {
	s := socialTestStore(t)
	ctx := context.Background()
	owner := tempPlayer(t, s)
	var database string
	if err := s.db.QueryRow(`SELECT DATABASE()`).Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	id, _ := randomProof()
	secret, _ := randomProof()
	ticket, _ := randomProof()
	uid := "test-social-" + randomHex(t, 10)
	_, err := s.db.Exec(`INSERT INTO social_auth_flow(flow_id,poll_hash,ticket_hash,provider,intent,owner_id,provider_uid,nonce,verifier,return_uri,status,expires_at) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)`, id, proofHash(secret), proofHash(ticket), ProviderGoogle, "link", owner, uid, strings.Repeat("a", 64), strings.Repeat("b", 64), "castlesurvivor://auth/complete", "verified", time.Now().Unix()+300)
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { s.db.Exec(`DELETE FROM social_auth_flow WHERE flow_id=?`, id) })
	srv := &server{store: s}
	poll := func(proof string) *httptest.ResponseRecorder {
		body, _ := json.Marshal(map[string]string{"flow": id, "poll_secret": secret, "ticket": proof})
		r := httptest.NewRequest("POST", "/v1/auth/poll", strings.NewReader(string(body)))
		w := httptest.NewRecorder()
		srv.handleSocialPoll(w, r)
		return w
	}
	w := poll("")
	if w.Code != 200 || !strings.Contains(w.Body.String(), "waiting_return") || strings.Contains(w.Body.String(), "#token") {
		t.Fatal(w.Code, w.Body.String())
	}
	var count int
	s.db.QueryRow(`SELECT COUNT(*) FROM account_link WHERE provider=? AND provider_uid=?`, ProviderGoogle, uid).Scan(&count)
	if count != 0 {
		t.Fatal("poll-only attacker obtained identity")
	}
	w = poll(strings.Repeat("c", 64))
	if w.Code != 403 {
		t.Fatal("wrong handoff accepted")
	}
	for i := 0; i < 2; i++ {
		w = poll(ticket)
		if w.Code != 200 {
			t.Fatal(w.Code, w.Body.String())
		}
		var result map[string]string
		json.Unmarshal(w.Body.Bytes(), &result)
		if result["status"] != "ready" || !strings.Contains(result["meta"], "#token\t") {
			t.Fatal("missing login result")
		}
	}
	var user int64
	s.db.QueryRow(`SELECT user_id FROM account_link WHERE provider=? AND provider_uid=?`, ProviderGoogle, uid).Scan(&user)
	if user != owner {
		t.Fatal("linked wrong owner")
	}
}
func TestTermsMetadataAndProviderListDoNotExposeSecrets(t *testing.T) {
	s := &server{}
	t.Setenv("INSAM_TERMS_VERSION", "4")
	t.Setenv("INSAM_TERMS_SERVICE_URL", "https://game.test/terms")
	w := httptest.NewRecorder()
	s.handleTermsInfo(w, httptest.NewRequest("GET", "/v1/terms", nil))
	if w.Code != 200 || !strings.Contains(w.Body.String(), "#terms\t4\n") {
		t.Fatal(w.Code)
	}
	t.Setenv("INSAM_TERMS_SERVICE_URL", "https://game.test/terms\n#terms\t999")
	w = httptest.NewRecorder()
	s.handleTermsInfo(w, httptest.NewRequest("GET", "/v1/terms", nil))
	if w.Code != 503 {
		t.Fatal("metadata injection")
	}
	old := browserProviders
	browserProviders = map[Provider]browserProvider{ProviderGoogle: {ID: "private-client-id", Secret: "private-client-secret"}}
	t.Cleanup(func() { browserProviders = old })
	w = httptest.NewRecorder()
	s.handleSocialProviders(w, httptest.NewRequest("GET", "/v1/auth/providers", nil))
	if w.Code != 200 || !strings.Contains(w.Body.String(), "google") || strings.Contains(w.Body.String(), "private-client") {
		t.Fatal("provider credentials leaked")
	}
}
