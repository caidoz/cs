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

func useFakeApple(t *testing.T, f *fakeIssuer, aud string) {
	t.Helper()
	is := issuers[ProviderApple]
	oldURL, oldIss, oldAud := is.jwksURL, is.iss, is.aud
	oldKeys, oldFetched := is.keys, is.fetched
	is.jwksURL, is.iss, is.aud = f.srv.URL, []string{"https://appleid.apple.com"}, []string{aud}
	is.keys, is.fetched = nil, time.Time{}
	t.Cleanup(func() {
		is.jwksURL, is.iss, is.aud = oldURL, oldIss, oldAud
		is.keys, is.fetched = oldKeys, oldFetched
	})
}

func TestAppleExchangeKeepsRefreshTokenOnlyForApple(t *testing.T) {
	f := newFakeIssuer(t)
	useFakeApple(t, f, "web-client")
	flow := socialFlow{Nonce: strings.Repeat("a", 64)}
	claims := goodClaims(time.Now(), "web-client")
	claims["iss"] = "https://appleid.apple.com"
	claims["nonce"] = flow.Nonce
	token := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		json.NewEncoder(w).Encode(map[string]string{
			"id_token":      f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, claims),
			"refresh_token": "r-apple-token",
		})
	}))
	defer token.Close()
	c := browserProvider{ID: "web-client", Secret: "s", Token: token.URL, Redirect: "https://game.test/oauth/callback/apple"}
	uid, _, _, refresh, err := exchangeBrowserGrant(context.Background(), ProviderApple, c, flow, "code")
	if err != nil || uid != "1234567890" || refresh != "r-apple-token" {
		t.Fatalf("apple %q %q %v", uid, refresh, err)
	}
	// The four-value wrapper used by older callers must keep working.
	if uid, _, _, err = exchangeBrowserIdentity(context.Background(), ProviderApple, c, flow, "code"); err != nil || uid != "1234567890" {
		t.Fatalf("wrapper %q %v", uid, err)
	}
}

func TestRevokeAppleTokenSendsClientCredentials(t *testing.T) {
	var got map[string]string
	status := 200
	srv := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		r.ParseForm()
		got = map[string]string{}
		for _, k := range []string{"client_id", "client_secret", "token", "token_type_hint"} {
			got[k] = r.Form.Get(k)
		}
		if r.Method != "POST" {
			status = 405
		}
		w.WriteHeader(status)
	}))
	defer srv.Close()
	oldEndpoint, oldProviders := appleRevokeEndpoint, browserProviders
	appleRevokeEndpoint = srv.URL
	browserProviders = map[Provider]browserProvider{ProviderApple: {ID: "svc.id", Secret: "client-secret"}}
	t.Cleanup(func() { appleRevokeEndpoint, browserProviders = oldEndpoint, oldProviders })

	if err := revokeAppleToken(context.Background(), "refresh-1"); err != nil {
		t.Fatal(err)
	}
	if got["client_id"] != "svc.id" || got["client_secret"] != "client-secret" || got["token"] != "refresh-1" || got["token_type_hint"] != "refresh_token" {
		t.Fatalf("%v", got)
	}
	status = 400
	if err := revokeAppleToken(context.Background(), "refresh-1"); err == nil {
		t.Fatal("a rejected revoke must not look successful")
	}
	browserProviders = map[Provider]browserProvider{}
	if err := revokeAppleToken(context.Background(), "refresh-1"); err == nil {
		t.Fatal("revoke without Apple configuration must fail")
	}
}

func TestAppleNotificationTokenHasNoExpiry(t *testing.T) {
	f := newFakeIssuer(t)
	useFakeApple(t, f, "web-client")
	claims := map[string]any{
		"iss": "https://appleid.apple.com", "aud": "web-client",
		"iat": time.Now().Unix(), "events": `{"type":"consent-revoked","sub":"000.apple.sub"}`,
	}
	token := f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, claims)
	if _, err := VerifyIDToken(ProviderApple, token, time.Now()); err == nil {
		t.Fatal("a login token must still require exp")
	}
	body, _, err := verifyTokenBody(ProviderApple, token, time.Now(), false)
	if err != nil || !strings.Contains(string(body), "consent-revoked") {
		t.Fatal(err)
	}
	// Other audiences, issuers and signatures stay rejected for notifications.
	claims["aud"] = "someone-else"
	if _, _, err = verifyTokenBody(ProviderApple, f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, claims), time.Now(), false); err == nil {
		t.Fatal("foreign audience accepted")
	}
}

func TestAppleNotifyRejectsBadRequestsBeforeTouchingStore(t *testing.T) {
	f := newFakeIssuer(t)
	useFakeApple(t, f, "web-client")
	oldProviders := browserProviders
	browserProviders = map[Provider]browserProvider{ProviderApple: {ID: "web-client", Secret: "x"}}
	t.Cleanup(func() { browserProviders = oldProviders })
	s := &server{}
	post := func(body string) int {
		w := httptest.NewRecorder()
		s.handleAppleNotify(w, httptest.NewRequest("POST", "/oauth/apple/notify", strings.NewReader(body)))
		return w.Code
	}
	sign := func(c map[string]any) string {
		raw, _ := json.Marshal(map[string]string{"payload": f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, c)})
		return string(raw)
	}
	base := func() map[string]any {
		return map[string]any{"iss": "https://appleid.apple.com", "aud": "web-client", "iat": time.Now().Unix(), "events": `{"type":"email-enabled","sub":"000.sub"}`}
	}
	if post("not json") != 400 || post(`{"payload":"a.b.c"}`) != 400 {
		t.Fatal("malformed")
	}
	old := base()
	old["iat"] = time.Now().Add(-48 * time.Hour).Unix()
	if post(sign(old)) != 400 {
		t.Fatal("replayed notification accepted")
	}
	noEvents := base()
	delete(noEvents, "events")
	if post(sign(noEvents)) != 400 {
		t.Fatal("missing events accepted")
	}
	// Events we do not act on are acknowledged without touching the database.
	if code := post(sign(base())); code != 200 {
		t.Fatal(code)
	}
	w := httptest.NewRecorder()
	s.handleAppleNotify(w, httptest.NewRequest("GET", "/oauth/apple/notify", nil))
	if w.Code != 405 {
		t.Fatal(w.Code)
	}
}

func TestNotExcluded(t *testing.T) {
	if sql, args := notExcluded("user_id", nil); sql != "" || args != nil {
		t.Fatal(sql)
	}
	sql, args := notExcluded("l.user_id", []int64{3, 9})
	if sql != " AND l.user_id NOT IN (?,?)" || len(args) != 2 || args[0] != int64(3) || args[1] != int64(9) {
		t.Fatal(sql, args)
	}
}
