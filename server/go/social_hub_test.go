package main

import (
	"context"
	"encoding/json"
	"errors"
	"fmt"
	"net/http/httptest"
	"os"
	"strings"
	"sync"
	"testing"
	"time"
)

func TestSocialPolicies(t *testing.T) {
	for _, id := range []int64{1, 50, 123456789, 9223372036854775807} {
		if socialCodeID(socialCode(id)) != id {
			t.Fatal("friend code roundtrip", id)
		}
	}
	if socialCodeID("CS-1") != 0 || socialCodeID("secret") != 0 {
		t.Fatal("invalid friend code")
	}
	if socialDay(15*3600-1)+1 != socialDay(15*3600) {
		t.Fatal("Korean midnight boundary")
	}
	for _, table := range []string{"social_friend", "social_guild", "social_guild_member", "social_help_request", "social_gift", "social_daily", "social_help_clock"} {
		if !serverOnlyTables[table] {
			t.Fatal("client-writable social table", table)
		}
	}
}
func socialTestUser(t *testing.T, s *Store) int64 {
	t.Helper()
	id := tempPlayer(t, s)
	if _, err := s.db.Exec(`UPDATE player SET nickname=?,heart=100 WHERE user_id=?`, "S"+randomHex(t, 5), id); err != nil {
		t.Fatal(err)
	}
	return id
}
func socialDo(t *testing.T, s *Store, user int64, action string, target, id, now int64) {
	t.Helper()
	if err := s.socialMutate(context.Background(), user, socialOperation{Action: action, Target: target, ID: id}, now); err != nil {
		t.Fatalf("%s: %v", action, err)
	}
}
func socialFriends(t *testing.T, s *Store, a, b, now int64) {
	t.Helper()
	socialDo(t, s, a, "friend_request", b, 0, now)
	socialDo(t, s, b, "friend_accept", a, 0, now)
}
func socialGuildCreate(t *testing.T, s *Store, user, now int64) int64 {
	t.Helper()
	name := "G" + randomHex(t, 5)
	if err := s.socialMutate(context.Background(), user, socialOperation{Action: "guild_create", Text: name}, now); err != nil {
		t.Fatal(err)
	}
	var id int64
	if err := s.db.QueryRow(`SELECT guild_id FROM social_guild_member WHERE user_id=?`, user).Scan(&id); err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { s.db.Exec(`DELETE FROM social_guild WHERE id=?`, id) })
	return id
}
func TestSocialFriendsBeyondFiftyAndPages(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	user := socialTestUser(t, s)
	now := time.Now().Unix()
	for i := 0; i < 51; i++ {
		other := socialTestUser(t, s)
		socialFriends(t, s, user, other, now+int64(i/20)*86400)
	}
	ids := map[int64]bool{}
	cursor := int64(0)
	for {
		view, err := s.socialView(ctx, user, socialOperation{Action: "friends", Cursor: cursor}, now+3*86400)
		if err != nil {
			t.Fatal(err)
		}
		v := view.(map[string]interface{})
		if v["friend_count"].(int) != 51 {
			t.Fatal("friend cap unexpectedly enforced")
		}
		for _, p := range v["people"].([]socialPerson) {
			if ids[p.ID] {
				t.Fatal("duplicate cursor row")
			}
			ids[p.ID] = true
		}
		cursor = v["next"].(int64)
		if cursor == 0 {
			break
		}
	}
	if len(ids) != 51 {
		t.Fatal("lost friends", len(ids))
	}
}
func TestSocialGiftsAtomicDailyAndReplay(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	now := time.Now().Unix()
	socialFriends(t, s, a, b, now)
	var wg sync.WaitGroup
	errs := make(chan error, 8)
	for i := 0; i < 8; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			errs <- s.socialMutate(ctx, a, socialOperation{Action: "gift_send", Target: b}, now)
		}()
	}
	wg.Wait()
	close(errs)
	for err := range errs {
		if err != nil {
			t.Fatal(err)
		}
	}
	var id, count int64
	if err := s.db.QueryRow(`SELECT MIN(id),COUNT(*) FROM social_gift WHERE sender=? AND receiver=?`, a, b).Scan(&id, &count); err != nil || count != 1 {
		t.Fatal("replayed send duplicated gift", err, count)
	}
	wrong := s.socialMutate(ctx, b, socialOperation{Action: "claim", ID: id, Revision: 0}, now)
	if !errors.Is(wrong, socialError("revision")) {
		t.Fatal("stale revision accepted", wrong)
	}
	if err := s.socialMutate(ctx, b, socialOperation{Action: "claim", ID: id, Revision: 1}, now); err != nil {
		t.Fatal(err)
	}
	if err := s.socialMutate(ctx, b, socialOperation{Action: "claim", ID: id, Revision: 1}, now); err != nil {
		t.Fatal("lost-ack replay failed", err)
	}
	var gold, energy, revision int64
	if err := s.db.QueryRow(`SELECT gold,heart,revision FROM player WHERE user_id=?`, b).Scan(&gold, &energy, &revision); err != nil || gold != 50 || energy != 101 || revision != 2 {
		t.Fatal("grant duplicated or overflow capped", gold, energy, revision, err)
	}
	var senderGold, senderEnergy int64
	if err := s.db.QueryRow(`SELECT gold,heart FROM player WHERE user_id=?`, a).Scan(&senderGold, &senderEnergy); err != nil || senderGold != 0 || senderEnergy != 100 {
		t.Fatal("free sender wallet changed", senderGold, senderEnergy, err)
	}
	for i := 0; i < 10; i++ {
		other := socialTestUser(t, s)
		socialFriends(t, s, other, b, now)
		socialDo(t, s, other, "gift_send", b, 0, now)
		var gift int64
		s.db.QueryRow(`SELECT id FROM social_gift WHERE sender=? AND receiver=?`, other, b).Scan(&gift)
		e := s.socialMutate(ctx, b, socialOperation{Action: "claim", ID: gift, Revision: int64(2 + i)}, now)
		if i < 9 && e != nil {
			t.Fatal(e)
		}
		if i == 9 && !errors.Is(e, socialError("receive_limit")) {
			t.Fatal("receive limit not enforced", e)
		}
	}
}
func TestSocialGuildPermissionsAndHelp(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	leader, member, outsider := socialTestUser(t, s), socialTestUser(t, s), socialTestUser(t, s)
	now := time.Now().Unix()
	guild := socialGuildCreate(t, s, leader, now)
	socialDo(t, s, member, "guild_join", 0, guild, now)
	if err := s.socialMutate(ctx, outsider, socialOperation{Action: "guild_kick", Target: member}, now); err == nil {
		t.Fatal("outsider kicked member")
	}
	if err := s.socialMutate(ctx, member, socialOperation{Action: "guild_leader", Target: leader}, now); !errors.Is(err, socialError("leader_only")) {
		t.Fatal("member seized leadership", err)
	}
	socialDo(t, s, member, "help_request", 0, 0, now)
	var request int64
	s.db.QueryRow(`SELECT id FROM social_help_request WHERE user_id=?`, member).Scan(&request)
	if err := s.socialMutate(ctx, member, socialOperation{Action: "help_request"}, now+1); !errors.Is(err, socialError("help_cooldown")) {
		t.Fatal("cooldown bypass", err)
	}
	socialDo(t, s, leader, "help_give", 0, request, now)
	socialDo(t, s, leader, "help_give", 0, request, now)
	var gifts int
	s.db.QueryRow(`SELECT COUNT(*) FROM social_gift WHERE request_id=?`, request).Scan(&gifts)
	if gifts != 1 {
		t.Fatal("duplicate guild donation")
	}
	if err := s.socialMutate(ctx, outsider, socialOperation{Action: "help_give", ID: request}, now); err == nil {
		t.Fatal("outsider donated")
	}
	socialDo(t, s, leader, "guild_leader", member, 0, now)
	socialDo(t, s, member, "guild_leave", 0, 0, now)
	var after int64
	s.db.QueryRow(`SELECT leader_id FROM social_guild WHERE id=?`, guild).Scan(&after)
	if after != leader {
		t.Fatal("leader succession lost", after)
	}
	socialDo(t, s, leader, "guild_leave", 0, 0, now)
	var n int
	s.db.QueryRow(`SELECT COUNT(*) FROM social_guild WHERE id=?`, guild).Scan(&n)
	if n != 0 {
		t.Fatal("empty guild remained")
	}
}
func TestSocialGuildCapacitySerializesJoin(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	leader := socialTestUser(t, s)
	now := time.Now().Unix()
	guild := socialGuildCreate(t, s, leader, now)
	for i := 0; i < 48; i++ {
		socialDo(t, s, socialTestUser(t, s), "guild_join", 0, guild, now)
	}
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	ch := make(chan error, 2)
	for _, u := range []int64{a, b} {
		go func(id int64) { ch <- s.socialMutate(ctx, id, socialOperation{Action: "guild_join", ID: guild}, now) }(u)
	}
	success := 0
	for i := 0; i < 2; i++ {
		err := <-ch
		if err == nil {
			success++
		} else if !errors.Is(err, socialError("guild_full")) {
			t.Fatal(err)
		}
	}
	if success != 1 {
		t.Fatal("guild capacity race", success)
	}
}
func TestSocialBlockAndLeaderDeletion(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	now := time.Now().Unix()
	socialFriends(t, s, a, b, now)
	socialDo(t, s, a, "block", b, 0, now)
	if err := s.socialMutate(ctx, b, socialOperation{Action: "friend_request", Target: a}, now); !errors.Is(err, socialError("blocked")) {
		t.Fatal(err)
	}
	socialDo(t, s, a, "unblock", b, 0, now)
	socialFriends(t, s, a, b, now)
	guild := socialGuildCreate(t, s, a, now)
	socialDo(t, s, b, "guild_join", 0, guild, now)
	if _, err := s.db.Exec(`DELETE FROM account WHERE user_id=?`, a); err != nil {
		t.Fatal(err)
	}
	group, _, _, _, err := s.socialGuildState(ctx, b, now)
	if err != nil || group.Leader != b {
		t.Fatal("deleted leader not recovered", err)
	}
}
func TestSocialConcurrentSendBudgetAndHelpSlots(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	now := time.Now().Unix()
	sender := socialTestUser(t, s)
	targets := make([]int64, 11)
	for i := range targets {
		targets[i] = socialTestUser(t, s)
		socialFriends(t, s, sender, targets[i], now)
	}
	results := make(chan error, len(targets))
	for _, target := range targets {
		go func(id int64) {
			results <- s.socialMutate(ctx, sender, socialOperation{Action: "gift_send", Target: id}, now)
		}(target)
	}
	accepted := 0
	for range targets {
		if err := <-results; err == nil {
			accepted++
		} else if !errors.Is(err, socialError("send_limit")) {
			t.Fatal(err)
		}
	}
	if accepted != 10 {
		t.Fatal("concurrent requests bypassed daily send limit", accepted)
	}
	leader := socialTestUser(t, s)
	guild := socialGuildCreate(t, s, leader, now)
	socialDo(t, s, leader, "help_request", 0, 0, now)
	var request int64
	if err := s.db.QueryRow(`SELECT id FROM social_help_request WHERE user_id=?`, leader).Scan(&request); err != nil {
		t.Fatal(err)
	}
	for _, target := range targets[:6] {
		socialDo(t, s, target, "guild_join", 0, guild, now)
	}
	for _, target := range targets[:6] {
		go func(id int64) {
			results <- s.socialMutate(ctx, id, socialOperation{Action: "help_give", ID: request}, now)
		}(target)
	}
	accepted = 0
	for i := 0; i < 6; i++ {
		if err := <-results; err == nil {
			accepted++
		} else if !errors.Is(err, socialError("help_full")) {
			t.Fatal(err)
		}
	}
	if accepted != 5 {
		t.Fatal("concurrent helpers exceeded request capacity", accepted)
	}
	// Explicit quota fixture: leave one send available and race a friend gift
	// against a guild donation. Both routes must consume the same last slot.
	if _, err := s.db.Exec(`UPDATE social_daily SET sent=9 WHERE user_id=? AND day=?`, sender, socialDay(now)); err != nil {
		t.Fatal(err)
	}
	var unsent int64
	if err := s.db.QueryRow(`SELECT p.user_id FROM player p JOIN social_friend f ON f.a=? AND f.b=p.user_id WHERE NOT EXISTS(SELECT 1 FROM social_gift g WHERE g.sender=? AND g.receiver=p.user_id) LIMIT 1`, sender, sender).Scan(&unsent); err != nil {
		t.Fatal(err)
	}
	socialDo(t, s, sender, "guild_join", 0, guild, now)
	socialDo(t, s, targets[0], "help_request", 0, 0, now)
	if err := s.db.QueryRow(`SELECT id FROM social_help_request WHERE user_id=?`, targets[0]).Scan(&request); err != nil {
		t.Fatal(err)
	}
	go func() {
		results <- s.socialMutate(ctx, sender, socialOperation{Action: "gift_send", Target: unsent}, now)
	}()
	go func() { results <- s.socialMutate(ctx, sender, socialOperation{Action: "help_give", ID: request}, now) }()
	accepted = 0
	for i := 0; i < 2; i++ {
		if err := <-results; err == nil {
			accepted++
		} else if !errors.Is(err, socialError("send_limit")) {
			t.Fatal(err)
		}
	}
	if accepted != 1 {
		t.Fatal("friend and guild sends bypassed their shared daily budget", accepted)
	}
}

func TestSocialSearchAndRequestLifecycle(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	now := time.Now().Unix()
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	var name string
	if err := s.db.QueryRow(`SELECT nickname FROM player WHERE user_id=?`, b).Scan(&name); err != nil {
		t.Fatal(err)
	}
	for _, text := range []string{name, socialCode(b)} {
		view, err := s.socialView(ctx, a, socialOperation{Action: "search", Text: text}, now)
		if err != nil {
			t.Fatal(err)
		}
		people := view.(map[string]interface{})["people"].([]socialPerson)
		if len(people) != 1 || people[0].ID != b {
			t.Fatal("exact name/code search", people)
		}
	}
	socialDo(t, s, a, "friend_request", b, 0, now)
	if err := s.socialMutate(ctx, a, socialOperation{Action: "friend_accept", Target: b}, now); err == nil {
		t.Fatal("requester accepted own request")
	}
	socialDo(t, s, b, "friend_decline", a, 0, now)
	socialDo(t, s, a, "friend_request", b, 0, now)
	socialDo(t, s, a, "friend_cancel", b, 0, now)
	socialFriends(t, s, a, b, now)
	socialDo(t, s, a, "friend_remove", b, 0, now)
	if err := s.socialMutate(ctx, a, socialOperation{Action: "gift_send", Target: b}, now); !errors.Is(err, socialError("not_friends")) {
		t.Fatal("removed friend still receives gifts", err)
	}
}

func TestSocialHelpCooldownSurvivesDisbandAndMidnight(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	user := socialTestUser(t, s)
	// Explicit KST clock boundary fixture: 23:59, then two minutes later.
	now := (time.Now().Unix()/86400)*86400 + 14*3600 + 59*60
	socialGuildCreate(t, s, user, now)
	socialDo(t, s, user, "help_request", 0, 0, now)
	socialDo(t, s, user, "guild_leave", 0, 0, now+1)
	socialGuildCreate(t, s, user, now+120)
	if socialDay(now) == socialDay(now+120) {
		t.Fatal("midnight fixture did not change server day")
	}
	if err := s.socialMutate(ctx, user, socialOperation{Action: "help_request"}, now+120); !errors.Is(err, socialError("help_cooldown")) {
		t.Fatal("disband/rejoin or midnight bypassed eight-hour request cooldown", err)
	}
	_, _, _, next, err := s.socialGuildState(ctx, user, now+120)
	if err != nil || next != now+socialHelpCooldown {
		t.Fatal("new guild view lost account request clock", next, err)
	}
	socialDo(t, s, user, "help_request", 0, 0, now+socialHelpCooldown)
}

func TestSocialHelpClockMigrationPreservesExistingDeadline(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	user := socialTestUser(t, s)
	now := time.Now().Unix()
	guild := socialGuildCreate(t, s, user, now)
	if _, err := s.db.Exec(`INSERT INTO social_help_request(user_id,guild_id,created_at,expires_at) VALUES(?,?,?,?)`, user, guild, now-3600, now-3600+socialHelpCooldown); err != nil {
		t.Fatal(err)
	}
	migration, err := os.ReadFile("../migrations/019_social_help_clock.sql")
	if err != nil {
		t.Fatal(err)
	}
	apply := func() {
		for _, stmt := range strings.Split(string(migration), ";") {
			if strings.TrimSpace(stmt) != "" {
				if _, err := s.db.Exec(stmt); err != nil {
					t.Fatal(err)
				}
			}
		}
	}
	apply()
	if err := s.socialMutate(ctx, user, socialOperation{Action: "help_request"}, now); !errors.Is(err, socialError("help_cooldown")) {
		t.Fatal("migration reset an existing request deadline", err)
	}
	if _, err := s.db.Exec(`UPDATE social_help_clock SET last_at=? WHERE user_id=?`, now-1200, user); err != nil {
		t.Fatal(err)
	}
	apply()
	var last, gold, heart int64
	if err := s.db.QueryRow(`SELECT last_at FROM social_help_clock WHERE user_id=?`, user).Scan(&last); err != nil || last != now-1200 {
		t.Fatal("migration overwrote newer clock", last, err)
	}
	if err := s.db.QueryRow(`SELECT gold,heart FROM player WHERE user_id=?`, user).Scan(&gold, &heart); err != nil || gold != 0 || heart != 100 {
		t.Fatal("clock migration changed wallet", gold, heart, err)
	}
	if _, err := s.db.Exec(`DELETE FROM account WHERE user_id=?`, user); err != nil {
		t.Fatal(err)
	}
	var count int
	if err := s.db.QueryRow(`SELECT COUNT(*) FROM social_help_clock WHERE user_id=?`, user).Scan(&count); err != nil || count != 0 {
		t.Fatal("account deletion retained help clock", count, err)
	}
}

func TestSocialPublicLevelsMatchHUDAndGuildScoreViews(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	now := time.Now().Unix()
	if _, err := s.db.Exec(`UPDATE player SET lv=0 WHERE user_id=?`, a); err != nil {
		t.Fatal(err)
	}
	if _, err := s.db.Exec(`UPDATE player SET lv=21 WHERE user_id=?`, b); err != nil {
		t.Fatal(err)
	}
	socialFriends(t, s, a, b, now)
	guild := socialGuildCreate(t, s, a, now)
	socialDo(t, s, b, "guild_join", 0, guild, now)
	view, err := s.socialView(ctx, a, socialOperation{Action: "leaderboard", Scope: "friends"}, now)
	if err != nil {
		t.Fatal(err)
	}
	people := view.(map[string]interface{})["people"].([]socialPerson)
	if len(people) != 2 || people[0].ID != b || people[0].Level != 22 || people[1].Level != 1 {
		t.Fatal("social levels differ from one-based HUD", people)
	}
	g, _, _, _, err := s.socialGuildState(ctx, a, now)
	if err != nil || g.Score != 20023 {
		t.Fatal("guild detail score", g, err)
	}
	for _, action := range []string{"guild_search", "leaderboard"} {
		v, err := s.socialView(ctx, a, socialOperation{Action: action, Scope: "guilds", ID: guild}, now)
		if err != nil {
			t.Fatal(err)
		}
		found := false
		for _, group := range v.(map[string]interface{})["guilds"].([]socialGuild) {
			if group.ID == guild {
				found = true
				if group.Score != g.Score {
					t.Fatal("guild score changes between views", group, g)
				}
			}
		}
		if !found {
			t.Fatal("missing guild", action)
		}
	}
	var level int
	if err := s.db.QueryRow(`SELECT lv FROM player WHERE user_id=?`, b).Scan(&level); err != nil || level != 21 {
		t.Fatal("public level projection mutated saved level", level, err)
	}
}

func TestSocialHTTPAuthority(t *testing.T) {
	enableTestFeatures(t)
	s := linkTestStore(t)
	ctx := context.Background()
	var db string
	s.db.QueryRow(`SELECT DATABASE()`).Scan(&db)
	if err := s.LoadSchema(ctx, db); err != nil {
		t.Fatal(err)
	}
	user := socialTestUser(t, s)
	old := tokenKey
	tokenKey = []byte("isolated-social-hub-token-secret-123456789")
	defer func() { tokenKey = old }()
	token, _ := MakeToken(user, time.Now())
	service := &server{store: s}
	call := func(body string, auth bool) *httptest.ResponseRecorder {
		r := httptest.NewRequest("POST", "/v1/social", strings.NewReader(body))
		if auth {
			r.Header.Set("Authorization", "Bearer "+token)
		}
		w := httptest.NewRecorder()
		service.handleSocial(w, r)
		return w
	}
	if w := call(`{"action":"status"}`, false); w.Code != 401 {
		t.Fatal(w.Code)
	}
	if w := call(`{"action":"gift_send","gold":99999}`, true); w.Code != 400 {
		t.Fatal("client chose grant", w.Code)
	}
	for _, action := range []string{"status", "friends", "leaderboard", "guild_search", "summary", "blocked"} {
		body, _ := json.Marshal(map[string]interface{}{"action": action})
		if w := call(string(body), true); w.Code != 200 {
			t.Fatal(action, w.Code, w.Body.String())
		}
	}
	dump, err := s.LoadDump(ctx, user)
	if err != nil {
		t.Fatal(err)
	}
	if strings.Contains(dump.Build(), "#table\tsocial_") {
		t.Fatal("relationships leaked into writable dump")
	}
	t.Log(fmt.Sprintf("authenticated social account %d", user))
}

func TestSocialReportsPersistOnceWithoutChangingWallet(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	a, b := socialTestUser(t, s), socialTestUser(t, s)
	now := time.Now().Unix()
	socialFriends(t, s, a, b, now)
	wallet := func() [3]int64 {
		var v [3]int64
		if err := s.db.QueryRow(`SELECT gold,heart,revision FROM player WHERE user_id=?`, a).Scan(&v[0], &v[1], &v[2]); err != nil {
			t.Fatal(err)
		}
		return v
	}
	before := wallet()
	var name string
	if err := s.db.QueryRow(`SELECT nickname FROM player WHERE user_id=?`, b).Scan(&name); err != nil {
		t.Fatal(err)
	}
	for i := 0; i < 3; i++ {
		socialDo(t, s, a, "report", b, 0, now)
	}
	var count int
	var reason, reported, status string
	if err := s.db.QueryRow(`SELECT COUNT(*),MIN(reason),MIN(reported_name),MIN(status) FROM player_report WHERE user_id=? AND target_id=?`, a, b).Scan(&count, &reason, &reported, &status); err != nil {
		t.Fatal(err)
	}
	if count != 1 || reason != "nickname" || reported != name || status != "open" {
		t.Fatal("report receipt", count, reason, reported, status)
	}
	var accepted int
	if err := s.db.QueryRow(`SELECT accepted FROM social_friend WHERE a=? AND b=?`, a, b).Scan(&accepted); err != nil || accepted != 1 {
		t.Fatal("report changed friendship", err, accepted)
	}
	for _, target := range []int64{a, 0, 9223372036854775807} {
		if err := s.socialMutate(ctx, a, socialOperation{Action: "report", Target: target}, now); err == nil {
			t.Fatal("invalid report target accepted", target)
		}
	}
	socialDo(t, s, a, "block", b, 0, now)
	socialDo(t, s, a, "report", b, 0, now)
	if wallet() != before {
		t.Fatal("report or block changed wallet/revision")
	}
	if err := s.db.QueryRow(`SELECT COUNT(*) FROM player_report WHERE user_id=? AND target_id=?`, a, b).Scan(&count); err != nil || count != 1 {
		t.Fatal("blocked report duplicated", err, count)
	}
}
