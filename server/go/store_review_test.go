package main

import (
	"context"
	"encoding/json"
	"net/http/httptest"
	"os"
	"strings"
	"testing"
	"time"
)

func TestStoreReviewPlayerSafety(t *testing.T) {
	enableTestFeatures(t)
	if os.Getenv("CS_TEST_STORE_REVIEW") != "1" {
		t.Skip("isolated review database required")
	}
	s := linkTestStore(t)
	ctx := context.Background()
	var database string
	if err := s.db.QueryRow("SELECT DATABASE()").Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	user, target := tempPlayer(t, s), tempPlayer(t, s)
	if _, err := s.db.Exec("UPDATE player SET nickname='PlayerSafe' WHERE user_id=?", target); err != nil {
		t.Fatal(err)
	}
	if _, err := s.db.Exec(`INSERT INTO async_siege_defense(user_id,version,castle,grid_cells,snapshot,updated_at) VALUES(?,1,0,16,'{}',1)`, target); err != nil {
		t.Fatal(err)
	}
	old := tokenKey
	tokenKey = []byte("isolated-store-review-token-secret-1234")
	defer func() { tokenKey = old }()
	token, _ := MakeToken(user, time.Now())
	service := &server{store: s}
	call := func(action string, id int64) *httptest.ResponseRecorder {
		raw, _ := json.Marshal(map[string]interface{}{"action": action, "opponent": id})
		req := httptest.NewRequest("POST", "/v1/async-siege", strings.NewReader(string(raw)))
		req.Header.Set("Authorization", "Bearer "+token)
		reply := httptest.NewRecorder()
		service.handleAsyncSiege(reply, req)
		return reply
	}
	for _, action := range []string{"report", "report", "block", "block"} {
		if reply := call(action, target); reply.Code != 200 {
			t.Fatalf("%s failed: %d %s", action, reply.Code, reply.Body.String())
		}
	}
	var count int
	if err := s.db.QueryRow("SELECT COUNT(*) FROM player_report WHERE user_id=? AND target_id=?", user, target).Scan(&count); err != nil || count != 1 {
		t.Fatal("report replay created duplicates")
	}
	if reply := call("list", 0); reply.Code != 200 || strings.Contains(reply.Body.String(), "PlayerSafe") {
		t.Fatal("blocked player still visible")
	}
	if reply := call("blocked", 0); reply.Code != 200 || !strings.Contains(reply.Body.String(), "PlayerSafe") {
		t.Fatal("blocked account management missing")
	}
	if reply := call("unblock", target); reply.Code != 200 {
		t.Fatal("unblock failed")
	}
	if reply := call("list", 0); reply.Code != 200 || !strings.Contains(reply.Body.String(), "PlayerSafe") {
		t.Fatal("unblock did not restore visibility")
	}
	if reply := call("report", user); reply.Code != 400 {
		t.Fatal("self report accepted")
	}
	for _, name := range []string{"FUCK123", "시발123", "개새끼_7"} {
		if validNickname(name) {
			t.Fatal("known objectionable nickname accepted")
		}
	}
	for _, table := range []string{"player_report", "player_block"} {
		if !serverOnlyTables[table] {
			t.Fatal("moderation table writable from client dump")
		}
	}
}

func TestStoreReviewAccountDeletion(t *testing.T) {
	if os.Getenv("CS_TEST_STORE_REVIEW") != "1" {
		t.Skip("isolated review database required")
	}
	s := linkTestStore(t)
	ctx := context.Background()
	user := tempPlayer(t, s)
	flow := "delete-proof-" + randomHex(t, 10)
	if _, err := s.db.Exec(`INSERT INTO social_auth_flow(flow_id,poll_hash,provider,intent,owner_id,nonce,verifier,return_uri,expires_at,profile_name) VALUES(?,'proof',1,'link',?,'nonce','verifier','castlesurvivor://auth/complete',?,'PrivateName')`, flow, user, time.Now().Add(time.Hour).Unix()); err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { s.db.Exec("DELETE FROM social_auth_flow WHERE flow_id=?", flow) })
	if _, err := s.db.Exec("UPDATE player SET coin=321 WHERE user_id=?", user); err != nil {
		t.Fatal(err)
	}
	when, err := s.RequestDelete(ctx, user)
	if err != nil || when.Before(time.Now().Add(6*24*time.Hour)) {
		t.Fatalf("schedule %v %v", when, err)
	}
	again, err := s.RequestDelete(ctx, user)
	if err != nil || !when.Equal(again) {
		t.Fatal("retry extended grace period")
	}
	n, err := s.PurgeDeleted(ctx)
	if err != nil || n != 0 || coinOf(t, s, user) != 321 {
		t.Fatal("purged before deadline or changed wallet")
	}
	if err = s.CancelDelete(ctx, user); err != nil {
		t.Fatal(err)
	}
	pending, err := s.PendingDelete(ctx, user)
	if err != nil || !pending.IsZero() {
		t.Fatal("cancel failed")
	}
	if _, err = s.db.Exec("UPDATE account SET delete_at=DATE_SUB(NOW(),INTERVAL 1 SECOND) WHERE user_id=?", user); err != nil {
		t.Fatal(err)
	}
	n, err = s.PurgeDeleted(ctx)
	if err != nil || n != 1 {
		t.Fatalf("purge %d %v", n, err)
	}
	var remaining int
	if err = s.db.QueryRow("SELECT COUNT(*) FROM player WHERE user_id=?", user).Scan(&remaining); err != nil || remaining != 0 {
		t.Fatal("game data survived deletion")
	}
	if err = s.db.QueryRow("SELECT COUNT(*) FROM social_auth_flow WHERE flow_id=?", flow).Scan(&remaining); err != nil || remaining != 0 {
		t.Fatal("social proof/profile survived account deletion")
	}
}

func TestStoreReviewDeletedAccountToken(t *testing.T) {
	if os.Getenv("CS_TEST_STORE_REVIEW") != "1" {
		t.Skip("isolated review database required")
	}
	s := linkTestStore(t)
	user := tempPlayer(t, s)
	old := tokenKey
	tokenKey = []byte("isolated-store-review-token-secret-1234")
	defer func() { tokenKey = old }()
	token, _ := MakeToken(user, time.Now())
	if _, err := s.db.Exec("DELETE FROM account WHERE user_id=?", user); err != nil {
		t.Fatal(err)
	}
	req := httptest.NewRequest("GET", "/v1/account", nil)
	req.Header.Set("Authorization", "Bearer "+token)
	reply := httptest.NewRecorder()
	service := &server{store: s}
	service.handleAccount(reply, req)
	if reply.Code != 401 {
		t.Fatalf("deleted account token accepted: %d", reply.Code)
	}
}
