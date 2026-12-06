package main

import (
	"context"
	"errors"
	"net/http/httptest"
	"os"
	"strings"
	"sync"
	"testing"
)

func sampleMail() MailIssue {
	return MailIssue{Key: "test-maintenance", Title: "Maintenance compensation", Body: "Thank you", Sender: "Castle Survivor", Rewards: []MailReward{{"gold", 1200}, {"coin", 30}}, Expires: 200000, Users: []int64{1}}
}
func TestMailValidation(t *testing.T) {
	m := sampleMail()
	if err := validateIssue(m, 100000); err != nil {
		t.Fatal(err)
	}
	cases := []func(*MailIssue){
		func(m *MailIssue) { m.Key = "../bad" }, func(m *MailIssue) { m.Expires = 100000 }, func(m *MailIssue) { m.Expires = 100000 + 367*86400 },
		func(m *MailIssue) { m.Rewards = []MailReward{{"coin", -1}} }, func(m *MailIssue) { m.Rewards = []MailReward{{"gold", 99990001}} },
		func(m *MailIssue) { m.Rewards = []MailReward{{"medal", 1}} }, func(m *MailIssue) { m.Rewards = []MailReward{{"star", 1}} },
		func(m *MailIssue) { m.Rewards = []MailReward{{"gold", 1}, {"gold", 2}} }, func(m *MailIssue) { m.Rewards = nil },
		func(m *MailIssue) { m.Users = nil }, func(m *MailIssue) { m.All = true }, func(m *MailIssue) { m.Users = []int64{-1} },
	}
	for i, f := range cases {
		m := sampleMail()
		f(&m)
		if validateIssue(m, 100000) == nil {
			t.Errorf("accepted invalid mail %d", i)
		}
	}
}
func TestMaintenanceWindow(t *testing.T) {
	m := Maintenance{Enabled: true, Starts: 100, Ends: 200}
	for now, want := range map[int64]bool{99: false, 100: true, 199: true, 200: false} {
		if m.active(now) != want {
			t.Fatal(now)
		}
	}
	m.Ends = 0
	if !m.active(999) {
		t.Fatal("open ended maintenance")
	}
	m.Enabled = false
	if m.active(999) {
		t.Fatal("disabled")
	}
}
func TestOperationsRequirePrivateKey(t *testing.T) {
	t.Setenv("INSAM_OPERATIONS_KEY", strings.Repeat("a", 32))
	s := &server{}
	for _, key := range []string{"", "a", strings.Repeat("b", 32)} {
		r := httptest.NewRequest("POST", "/ops/mail", strings.NewReader("{}"))
		r.Header.Set("Authorization", "Bearer "+key)
		w := httptest.NewRecorder()
		s.handleOperations(w, r)
		if w.Code != 403 {
			t.Fatal(w.Code)
		}
	}
}
func TestMailboxTablesCannotEnterSaveDump(t *testing.T) {
	for _, name := range []string{"mail_campaign", "mailbox", "service_maintenance"} {
		if !serverOnlyTables[name] {
			t.Fatal(name)
		}
	}
}

func mailboxTestStore(t *testing.T) *Store {
	t.Helper()
	s := linkTestStore(t)
	raw, err := os.ReadFile("../migrations/009_mailbox.sql")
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
func TestMailConcurrentClaimAndRetry(t *testing.T) {
	s := mailboxTestStore(t)
	user := tempPlayer(t, s)
	ctx := context.Background()
	m := sampleMail()
	m.Key = "test-" + randomHex(t, 8)
	m.Users = []int64{user}
	m.Expires = 200000
	t.Cleanup(func() {
		s.db.Exec(`DELETE FROM mailbox WHERE campaign_key=?`, m.Key)
		s.db.Exec(`DELETE FROM mail_campaign WHERE campaign_key=?`, m.Key)
	})
	if n, err := s.IssueMail(ctx, m, 100000); err != nil || n != 1 {
		t.Fatalf("issue %d %v", n, err)
	}
	if n, err := s.IssueMail(ctx, m, 100001); err != nil || n != 1 {
		t.Fatalf("retry %d %v", n, err)
	}
	m.Body = "changed"
	if _, err := s.IssueMail(ctx, m, 100001); err == nil {
		t.Fatal("changed campaign allowed")
	}
	var wg sync.WaitGroup
	errs := make(chan error, 12)
	for i := 0; i < 12; i++ {
		wg.Add(1)
		go func() { defer wg.Done(); errs <- s.ClaimMail(ctx, user, m.Key, 1, 100002) }()
	}
	wg.Wait()
	close(errs)
	for err := range errs {
		if err != nil {
			t.Fatal(err)
		}
	}
	var gold, coin, revision int64
	if err := s.db.QueryRow(`SELECT gold,coin,revision FROM player WHERE user_id=?`, user).Scan(&gold, &coin, &revision); err != nil {
		t.Fatal(err)
	}
	if gold != 1200 || coin != 30 || revision != 2 {
		t.Fatalf("duplicate or missing grant: %d %d %d", gold, coin, revision)
	}
	list, err := s.MailList(ctx, user, 100003)
	if err != nil || len(list) != 1 || list[0].Claimed == 0 {
		t.Fatalf("missing receipt %v %v", list, err)
	}
	other := tempPlayer(t, s)
	if err = s.ClaimMail(ctx, other, m.Key, 1, 100003); err == nil {
		t.Fatal("other recipient claimed")
	}
}
func TestMailCapacityExpiryAndRevisionRollback(t *testing.T) {
	s := mailboxTestStore(t)
	user := tempPlayer(t, s)
	ctx := context.Background()
	m := sampleMail()
	m.Key = "test-" + randomHex(t, 8)
	m.Users = []int64{user}
	t.Cleanup(func() {
		s.db.Exec(`DELETE FROM mailbox WHERE campaign_key=?`, m.Key)
		s.db.Exec(`DELETE FROM mail_campaign WHERE campaign_key=?`, m.Key)
	})
	if _, err := s.IssueMail(ctx, m, 100000); err != nil {
		t.Fatal(err)
	}
	if err := s.ClaimMail(ctx, user, m.Key, 99, 100001); !errors.Is(err, errMailRevision) {
		t.Fatal(err)
	}
	if err := s.ClaimMail(ctx, user, m.Key, 1, m.Expires); !errors.Is(err, errMailExpired) {
		t.Fatal(err)
	}
	// Gold updates first; a later diamond-cap failure must roll back both.
	s.db.Exec(`UPDATE player SET coin=9223372036854775807 WHERE user_id=?`, user)
	if err := s.ClaimMail(ctx, user, m.Key, 1, 100001); !errors.Is(err, errMailCapacity) {
		t.Fatal(err)
	}
	var gold, revision, claimed int64
	s.db.QueryRow(`SELECT gold,revision FROM player WHERE user_id=?`, user).Scan(&gold, &revision)
	s.db.QueryRow(`SELECT claimed_at FROM mailbox WHERE user_id=? AND campaign_key=?`, user, m.Key).Scan(&claimed)
	if gold != 0 || revision != 1 || claimed != 0 {
		t.Fatal("partial grant or consumed mail")
	}
}
