package main

import (
	"context"
	"crypto/ecdsa"
	"crypto/elliptic"
	"crypto/rand"
	"crypto/sha256"
	"encoding/base64"
	"encoding/json"
	"io"
	"math/big"
	"net/http"
	"net/http/httptest"
	"net/url"
	"strings"
	"testing"
	"time"
)

func TestSocialReturnAndProofBinding(t *testing.T) {
	for _, raw := range []string{"castlesurvivor://auth/complete", "http://127.0.0.1:51234/auth/complete"} {
		if !validReturn(raw) {
			t.Fatal(raw)
		}
	}
	for _, raw := range []string{"https://evil.test/auth/complete", "http://localhost:1234/auth/complete", "http://127.0.0.1:80/auth/complete", "http://127.0.0.1:1234/else", "http://127.0.0.1:1234/auth/complete?next=evil", "http://user@127.0.0.1:1234/auth/complete", "castlesurvivor://evil/complete", "castlesurvivor://auth/complete#extra"} {
		if validReturn(raw) {
			t.Fatal("accepted " + raw)
		}
	}
	a, err := randomProof()
	if err != nil {
		t.Fatal(err)
	}
	b, _ := randomProof()
	if a == b || !validProof(a) || !equalProof(proofHash(a), a) || equalProof(proofHash(a), b) || equalProof(proofHash(a), "") {
		t.Fatal("secret binding")
	}
}
func TestSocialAuthorizationCodeRequest(t *testing.T) {
	f := socialFlow{ID: strings.Repeat("a", 64), Nonce: strings.Repeat("b", 64), Verifier: strings.Repeat("c", 64)}
	c := browserProvider{ID: "client", Authorize: "https://provider.test/authorize", Redirect: "https://game.test/oauth/callback/google"}
	raw, _ := url.Parse(authorizeURL(ProviderGoogle, c, f))
	q := raw.Query()
	h := sha256.Sum256([]byte(f.Verifier))
	if q.Get("state") != f.ID || q.Get("nonce") != f.Nonce || q.Get("response_type") != "code" || q.Get("code_challenge_method") != "S256" || q.Get("code_challenge") != base64.RawURLEncoding.EncodeToString(h[:]) {
		t.Fatal(q)
	}
	raw, _ = url.Parse(authorizeURL(ProviderApple, c, f))
	q = raw.Query()
	if q.Get("response_mode") != "form_post" || q.Get("nonce") != f.Nonce || q.Get("code_challenge") != "" {
		t.Fatal(q)
	}
}
func TestSocialCodeExchangeVerifiesNonceAudienceAndExpiry(t *testing.T) {
	f := newFakeIssuer(t)
	useFake(t, f, "web-client,other-client")
	// useFake accepts one audience; explicitly configure two to prove the browser
	// exchange also checks its exact client ID, rather than any installed app ID.
	SetAudiences(ProviderGoogle, "web-client,other-client")
	flow := socialFlow{Nonce: strings.Repeat("a", 64), Verifier: strings.Repeat("b", 64)}
	claims := goodClaims(time.Now(), "web-client")
	claims["nonce"] = flow.Nonce
	var wrongRequest bool
	tokenServer := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != "POST" {
			wrongRequest = true
		}
		r.ParseForm()
		if r.Form.Get("code") != "one-use-code" || r.Form.Get("code_verifier") != flow.Verifier || r.Form.Get("client_secret") != "server-secret" || r.Form.Get("redirect_uri") != "https://game.test/oauth/callback/google" {
			wrongRequest = true
		}
		json.NewEncoder(w).Encode(map[string]string{"id_token": f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, claims)})
	}))
	defer tokenServer.Close()
	c := browserProvider{ID: "web-client", Secret: "server-secret", Token: tokenServer.URL, Redirect: "https://game.test/oauth/callback/google"}
	uid, err := exchangeBrowserCode(context.Background(), ProviderGoogle, c, flow, "one-use-code")
	if err != nil || uid != "1234567890" || wrongRequest {
		t.Fatalf("exchange %s %v request=%v", uid, err, wrongRequest)
	}
	for _, kind := range []string{"nonce", "aud", "expired", "issuer"} {
		claims = goodClaims(time.Now(), "web-client")
		claims["nonce"] = flow.Nonce
		switch kind {
		case "nonce":
			claims["nonce"] = "other-flow"
		case "aud":
			claims["aud"] = "other-client"
		case "expired":
			claims["exp"] = time.Now().Unix() - 1
		case "issuer":
			claims["iss"] = "https://evil.test"
		}
		if _, err = exchangeBrowserCode(context.Background(), ProviderGoogle, c, flow, "one-use-code"); err == nil {
			t.Fatal("accepted " + kind)
		}
	}
}
func TestSocialProfileNameFromVerifiedToken(t *testing.T) {
	f := newFakeIssuer(t)
	useFake(t, f, "web-client")
	flow := socialFlow{Nonce: strings.Repeat("a", 64), Verifier: strings.Repeat("b", 64)}
	claims := goodClaims(time.Now(), "web-client")
	claims["nonce"] = flow.Nonce
	claims["name"] = "  홍길동\n Hong\tGildong ‮ "
	tokenServer := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		json.NewEncoder(w).Encode(map[string]string{"id_token": f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, claims)})
	}))
	defer tokenServer.Close()
	c := browserProvider{ID: "web-client", Secret: "s", Token: tokenServer.URL, Redirect: "https://game.test/oauth/callback/google"}
	uid, name, err := exchangeBrowserProfile(context.Background(), ProviderGoogle, c, flow, "code")
	if err != nil || uid != "1234567890" || name != "홍길동 Hong Gildong" {
		t.Fatalf("profile %q %q %v", uid, name, err)
	}
	delete(claims, "name")
	if _, name, err = exchangeBrowserProfile(context.Background(), ProviderGoogle, c, flow, "code"); err != nil || name != "" {
		t.Fatalf("missing name must be empty: %q %v", name, err)
	}
	// 서명을 통과하지 못한 토큰의 이름은 쓰지 않는다.
	claims["name"] = "Mallory"
	claims["iss"] = "https://evil.test"
	if _, name, err = exchangeBrowserProfile(context.Background(), ProviderGoogle, c, flow, "code"); err == nil || name != "" {
		t.Fatalf("unverified token leaked name %q", name)
	}
}
func TestCleanProfileName(t *testing.T) {
	if got := cleanProfileName(strings.Repeat("가", 100)); len([]rune(got)) != 60 {
		t.Fatalf("limit %d", len([]rune(got)))
	}
	if cleanProfileName("\xff\xfe") != "" || cleanProfileName(" \n\t ") != "" {
		t.Fatal("invalid input must be empty")
	}
}
func TestSocialGoogleRequestsProfileScopeOnly(t *testing.T) {
	f := socialFlow{ID: strings.Repeat("a", 64), Nonce: strings.Repeat("b", 64), Verifier: strings.Repeat("c", 64)}
	c := browserProvider{ID: "client", Authorize: "https://provider.test/authorize", Redirect: "https://game.test/oauth/callback/google"}
	raw, _ := url.Parse(authorizeURL(ProviderGoogle, c, f))
	if got := raw.Query().Get("scope"); got != "openid profile" {
		t.Fatalf("scope %q", got)
	}
}
func TestSocialAppleClientSecretIsSignedAndShortLived(t *testing.T) {
	key, err := ecdsa.GenerateKey(elliptic.P256(), rand.Reader)
	if err != nil {
		t.Fatal(err)
	}
	now := time.Now()
	c := browserProvider{ID: "game.web", Team: "TEAM", KeyID: "KEY", PrivateKey: key}
	jwt, err := c.clientSecret(now)
	if err != nil {
		t.Fatal(err)
	}
	parts := strings.Split(jwt, ".")
	if len(parts) != 3 {
		t.Fatal(jwt)
	}
	body, _ := base64.RawURLEncoding.DecodeString(parts[1])
	var claims map[string]interface{}
	json.Unmarshal(body, &claims)
	if claims["aud"] != "https://appleid.apple.com" || claims["sub"] != "game.web" || int64(claims["exp"].(float64))-int64(claims["iat"].(float64)) != 600 {
		t.Fatal(claims)
	}
	sig, _ := base64.RawURLEncoding.DecodeString(parts[2])
	sum := sha256.Sum256([]byte(parts[0] + "." + parts[1]))
	if len(sig) != 64 || !ecdsa.Verify(&key.PublicKey, sum[:], new(big.Int).SetBytes(sig[:32]), new(big.Int).SetBytes(sig[32:])) {
		t.Fatal("invalid Apple signature")
	}
}
func TestSocialUnconfiguredProviderAndMalformedCallbacksFailClosed(t *testing.T) {
	old := browserProviders
	browserProviders = map[Provider]browserProvider{}
	t.Cleanup(func() { browserProviders = old })
	s := &server{}
	r := httptest.NewRequest("POST", "/v1/auth/start", strings.NewReader(`{"provider":"google","intent":"login","return_uri":"castlesurvivor://auth/complete"}`))
	w := httptest.NewRecorder()
	s.handleSocialStart(w, r)
	if w.Code != 501 {
		t.Fatal(w.Code)
	}
	r = httptest.NewRequest("GET", "/oauth/callback/google?state=invalid&code=secret", nil)
	w = httptest.NewRecorder()
	s.handleSocialCallback(w, r)
	if w.Code != 400 || strings.Contains(w.Body.String(), "secret") {
		t.Fatal("bad callback")
	}
	w = httptest.NewRecorder()
	callbackPage(w, 200, "castlesurvivor://auth/complete?flow=ok&ticket=ok", `<script>alert(1)</script>`)
	if strings.Contains(w.Body.String(), "<script>") || w.Header().Get("Referrer-Policy") != "no-referrer" {
		t.Fatal("unsafe callback page")
	}
}
func TestSocialTokenExchangeNeverAcceptsMissingIdentity(t *testing.T) {
	mock := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) { io.WriteString(w, `{"access_token":"not-an-id-token"}`) }))
	defer mock.Close()
	if _, err := exchangeBrowserCode(context.Background(), ProviderGoogle, browserProvider{Token: mock.URL}, socialFlow{}, "code"); err == nil {
		t.Fatal("accepted unsigned identity")
	}
}
