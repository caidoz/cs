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

func TestSocialProfilePictureFromVerifiedToken(t *testing.T) {
	f := newFakeIssuer(t)
	useFake(t, f, "web-client")
	flow := socialFlow{Nonce: strings.Repeat("a", 64), Verifier: strings.Repeat("b", 64)}
	claims := goodClaims(time.Now(), "web-client")
	claims["nonce"] = flow.Nonce
	claims["name"] = "Photo owner"
	claims["picture"] = "https://lh3.googleusercontent.com/a/example=s96-c"
	tokenServer := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		json.NewEncoder(w).Encode(map[string]string{"id_token": f.sign(t, map[string]any{"alg": "RS256", "kid": f.kid}, claims)})
	}))
	defer tokenServer.Close()
	c := browserProvider{ID: "web-client", Secret: "s", Token: tokenServer.URL, Redirect: "https://game.test/oauth/callback/google"}
	uid, name, picture, err := exchangeBrowserIdentity(context.Background(), ProviderGoogle, c, flow, "code")
	if err != nil || uid != "1234567890" || name != "Photo owner" || picture != claims["picture"] {
		t.Fatal(uid, name, picture, err)
	}
	claims["picture"] = 123
	_, _, picture, err = exchangeBrowserIdentity(context.Background(), ProviderGoogle, c, flow, "code")
	if err != nil || picture != "" {
		t.Fatal("invalid optional picture should use default", picture, err)
	}
	delete(claims, "picture")
	_, _, picture, err = exchangeBrowserIdentity(context.Background(), ProviderGoogle, c, flow, "code")
	if err != nil || picture != "" {
		t.Fatal("missing optional picture", picture, err)
	}
	claims["picture"] = "https://lh3.googleusercontent.com/private"
	claims["iss"] = "https://invalid.test"
	_, _, picture, err = exchangeBrowserIdentity(context.Background(), ProviderGoogle, c, flow, "code")
	if err == nil || picture != "" {
		t.Fatal("unverified photo accepted")
	}
}
func TestSocialProfilePictureURLPolicy(t *testing.T) {
	for _, u := range []string{"https://lh3.googleusercontent.com/a/photo=s96-c", "https://LH4.googleusercontent.com:443/photo"} {
		if cleanProfilePicture(u) == "" {
			t.Fatal("valid CDN photo rejected", u)
		}
	}
	for _, u := range []string{"", "http://lh3.googleusercontent.com/a", "https://googleusercontent.com.invalid.test/a", "https://evilgoogleusercontent.com/a", "https://127.0.0.1/a", "https://lh3.googleusercontent.com:8443/a", "https://user:pass@lh3.googleusercontent.com/a", "file:///tmp/photo", "data:image/png;base64,a", "https://lh3.googleusercontent.com/a#fragment", strings.Repeat("a", 2049)} {
		if cleanProfilePicture(u) != "" {
			t.Fatal("invalid photo accepted", u)
		}
	}
}
func TestSocialProfilePicturePersistenceAndPublicView(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	var database string
	if err := s.db.QueryRow(`SELECT DATABASE()`).Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	now := time.Now().Unix()
	saveProfile := func(p Provider, name, picture string) {
		tx, err := s.db.BeginTx(ctx, nil)
		if err != nil {
			t.Fatal(err)
		}
		defer tx.Rollback()
		if err = storeVerifiedProfile(ctx, tx, b, p, name, picture); err != nil {
			t.Fatal(err)
		}
		if err = tx.Commit(); err != nil {
			t.Fatal(err)
		}
	}
	photo := "https://lh3.googleusercontent.com/a/public=s96-c"
	saveProfile(ProviderGoogle, "Owner", photo)
	if got, err := s.ProfilePicture(ctx, b); err != nil || got != photo {
		t.Fatal(got, err)
	}
	socialFriends(t, s, a, b, now)
	view, err := s.socialView(ctx, a, socialOperation{Action: "friends"}, now)
	if err != nil {
		t.Fatal(err)
	}
	people := view.(map[string]interface{})["people"].([]socialPerson)
	if len(people) != 1 || people[0].Picture != photo {
		t.Fatal("public friend photo", view, err)
	}
	dump, err := s.LoadDump(ctx, b)
	if err != nil {
		t.Fatal(err)
	}
	if strings.Contains(dump.Build(), photo) || strings.Contains(dump.Build(), "#table\taccount_profile") {
		t.Fatal("profile exposed as writable save")
	}
	saveProfile(ProviderGoogle, "", "")
	if got, err := s.ProfilePicture(ctx, b); err != nil || got != "" {
		t.Fatal("removed photo retained", got, err)
	}
	if name, _, err := s.ProfileName(ctx, b); err != nil || name != "Owner" {
		t.Fatal("optional missing name erased", name, err)
	}
	saveProfile(ProviderApple, "Apple", photo)
	if got, err := s.ProfilePicture(ctx, b); err != nil || got != "" {
		t.Fatal("unsupported provider photo accepted", got, err)
	}
}
