package main

import (
	"encoding/json"
	"net/http/httptest"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func enableTestFeatures(t *testing.T) string {
	t.Helper()
	path := filepath.Join(t.TempDir(), "features.json")
	config := closedFeatures()
	config.PVP = true
	config.CastleShooter = true
	config.SocialFriends = true
	data, _ := json.Marshal(config)
	if err := os.WriteFile(path, data, 0600); err != nil {
		t.Fatal(err)
	}
	t.Setenv("INSAM_FEATURES_FILE", path)
	return path
}

func TestFeatureFileDefaultsHotReloadAndValidation(t *testing.T) {
	path := filepath.Join(t.TempDir(), "features.json")
	t.Setenv("INSAM_FEATURES_FILE", path)
	if f := releaseFeatures(); f.PVP || f.CastleShooter || f.SocialFriends {
		t.Fatal("missing file opens release features")
	}
	on := `{"schema":1,"pvp":true,"castle_shooter":false,"social_friends":true,"product_features":{"test_pvp_pass":["pvp"],"test_shooter_pass":["castle_shooter"]}}`
	if err := os.WriteFile(path, []byte(on), 0600); err != nil {
		t.Fatal(err)
	}
	f := releaseFeatures()
	if !f.PVP || f.CastleShooter || !f.SocialFriends || !f.productVisible("test_pvp_pass") || f.productVisible("test_shooter_pass") || !f.productVisible("coin_01") {
		t.Fatal("independent features and merchandise")
	}
	off := strings.ReplaceAll(on, `"pvp":true`, `"pvp":false`)
	if err := os.WriteFile(path, []byte(off), 0600); err != nil {
		t.Fatal(err)
	}
	f = releaseFeatures()
	if f.PVP || f.productVisible("test_pvp_pass") {
		t.Fatal("file change needs restart")
	}
	for _, bad := range []string{`{}`, `{"schema":2}`, `{"schema":1,"pvp":"true"}`, on + `{}`, strings.ReplaceAll(on, `["pvp"]`, `["invalid"]`), strings.Repeat("x", 65537)} {
		if _, ok := parseFeatures([]byte(bad)); ok {
			t.Fatalf("malformed features accepted: %.80s", bad)
		}
		if err := os.WriteFile(path, []byte(bad), 0600); err != nil {
			t.Fatal(err)
		}
		f = releaseFeatures()
		if f.PVP || f.CastleShooter || f.SocialFriends {
			t.Fatal("bad file does not close")
		}
	}
	if err := os.WriteFile(path, []byte(on), 0600); err != nil {
		t.Fatal(err)
	}
	if !releaseFeatures().PVP {
		t.Fatal("reopen after malformed configuration")
	}
}

func TestClosedFeaturesPreserveSettlementAndSafety(t *testing.T) {
	f := closedFeatures()
	for _, action := range []string{"start", "spin", "encounter", "publish", "list", "unknown"} {
		if f.allowSiegeAction(action) {
			t.Fatal("new entry allowed", action)
		}
	}
	for _, action := range []string{"finish", "damage", "withdraw", "block", "unblock", "report", "blocked"} {
		if !f.allowSiegeAction(action) {
			t.Fatal("existing settlement/safety blocked", action)
		}
	}
	f.PVP = true
	if !f.allowSiegeAction("start") {
		t.Fatal("reopen does not restore entry")
	}
}

func TestClosedFriendsEndpointStopsBeforeAnyDatabaseMutation(t *testing.T) {
	t.Setenv("INSAM_FEATURES_FILE", filepath.Join(t.TempDir(), "absent.json"))
	service := &server{}
	for _, action := range []string{"friends", "friend_request", "guild_create", "gift_send", "claim"} {
		r := httptest.NewRequest("POST", "/v1/social", strings.NewReader(`{"action":"`+action+`"}`))
		w := httptest.NewRecorder()
		service.handleSocial(w, r)
		if w.Code != 403 || !strings.Contains(w.Body.String(), "feature_closed") {
			t.Fatal(action, w.Code, w.Body.String())
		}
	}
}
