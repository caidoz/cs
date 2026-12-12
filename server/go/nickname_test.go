package main

import (
	"context"
	"encoding/json"
	"errors"
	"net/http/httptest"
	"strings"
	"sync"
	"testing"
	"time"
)

func TestNicknamePolicy(t *testing.T) {
	for _, s := range []string{"Rail-Lord.7", "Hero_15", "abcdefghijklmno", "가나다라마바사아자차카타파하가"} {
		if !validNickname(s) {
			t.Errorf("rejected new nickname %q", s)
		}
	}
	if validGuildName("abcdefghijklmno") || validGuildName("Rail-Lord") {
		t.Fatal("nickname expansion changed guild policy")
	}
	if validNickname("f.u-c_k") {
		t.Fatal("punctuation bypassed existing word filter")
	}
	for _, s := range []string{"달빛Knight", "ねこ기사7", "星Fox99", "Étoile", "e\u0301toile", "Straße", "Nguyễn", "ผู้กล้า7", "Hero_7", "1234", "가나다라마바사아자차카타"} {
		if !validNickname(s) {
			t.Errorf("rejected %q", s)
		}
	}
	for _, s := range []string{"", "a", "abcdefghijklmnop", "a b", "a\tb", "a\nb", "ab@cd", "<color>", "ab\u202Ecd", "ab\u200Bcd", "ab\u034Fcd", "\u0301ab", "😀기사", string([]byte{0xC0, 0xAF}), "ab\uFE0F", "a\u0301\u0302\u0303b"} {
		if validNickname(s) {
			t.Errorf("accepted %q", s)
		}
	}
	for _, pair := range [][2]string{{"Étoile", "e\u0301TOILE"}, {"달빛Knight", "달빛knight"}, {"Straße", "STRASSE"}, {"ねこカ\u3099", "ねこガ"}} {
		if nicknameKey(pair[0]) != nicknameKey(pair[1]) {
			t.Errorf("keys differ %q", pair)
		}
	}
	if nicknameKey("a기사") == nicknameKey("а기사") {
		t.Fatal("cross-script lookalikes must not silently transliterate")
	}
}

func TestNicknameEndpoint(t *testing.T) {
	s := nicknameTestStore(t)
	user := tempAccount(t, s)
	api := &server{store: s}
	token, _ := MakeToken(user, time.Now())
	call := func(body string, auth bool) (int, map[string]interface{}) {
		req := httptest.NewRequest("POST", "/v1/nickname", strings.NewReader(body))
		if auth {
			req.Header.Set("Authorization", "Bearer "+token)
		}
		res := httptest.NewRecorder()
		api.handleNickname(res, req)
		var value map[string]interface{}
		json.Unmarshal(res.Body.Bytes(), &value)
		return res.Code, value
	}
	if code, _ := call(`{"action":"suggest"}`, false); code != 401 {
		t.Fatalf("anonymous: %d", code)
	}
	if code, res := call(`{"action":"status"}`, true); code != 200 || res["claimed"] != false {
		t.Fatal(code, res)
	}
	for _, locale := range []string{"ko", "ja", "zh-Hans", "zh-Hant", "en", "es", "pt", "fr", "de", "th", "id", "vi"} {
		code, res := call(`{"action":"suggest","locale":"`+locale+`"}`, true)
		name, ok := res["name"].(string)
		if code != 200 || !ok || !validNickname(name) || res["available"] != true {
			t.Fatal(code, res)
		}
	}
	name := "Fox" + randomHex(t, 4)
	if code, res := call(`{"action":"check","name":"`+name+`"}`, true); code != 200 || res["available"] != true {
		t.Fatal(code, res)
	}
	if code, res := call(`{"action":"claim","name":"`+name+`"}`, true); code != 200 || res["claimed"] != true {
		t.Fatal(code, res)
	}
	if code, res := call(`{"action":"status"}`, true); code != 200 || res["name"] != name {
		t.Fatal(code, res)
	}
	if code, _ := call(`{"action":"claim","name":"<bad>"}`, true); code != 400 {
		t.Fatal(code)
	}
	if code, _ := call(`{"action":"unknown","name":"ValidName"}`, true); code != 400 {
		t.Fatal(code)
	}
}
func nicknameTestStore(t *testing.T) *Store {
	s := linkTestStore(t)
	ctx := context.Background()
	var database string
	if err := s.db.QueryRow(`SELECT DATABASE()`).Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	return s
}
func TestNicknameConcurrentClaimAndRecovery(t *testing.T) {
	s := nicknameTestStore(t)
	ctx := context.Background()
	const workers = 8
	ids := make([]int64, workers)
	for i := range ids {
		ids[i] = tempAccount(t, s)
		if _, err := s.db.Exec(`INSERT INTO player(user_id,gold) VALUES(?,123)`, ids[i]); err != nil {
			t.Fatal(err)
		}
	}
	name := "Fox" + randomHex(t, 4)
	var wg sync.WaitGroup
	results := make(chan int64, workers)
	failures := make(chan error, workers)
	for _, id := range ids {
		wg.Add(1)
		go func(id int64) {
			defer wg.Done()
			_, err := s.claimNickname(ctx, id, name)
			if err == nil {
				results <- id
			} else if !errors.Is(err, errNicknameTaken) {
				failures <- err
			}
		}(id)
	}
	wg.Wait()
	close(results)
	close(failures)
	for err := range failures {
		t.Error(err)
	}
	var winner int64
	count := 0
	for id := range results {
		winner = id
		count++
	}
	if count != 1 {
		t.Fatalf("winners=%d", count)
	}
	if got, err := s.claimNickname(ctx, winner, "OtherName"); err != nil || got != name {
		t.Fatalf("retry %q %v", got, err)
	}
	d, err := s.LoadDump(ctx, winner)
	if err != nil {
		t.Fatal(err)
	}
	p := findTable(d.Tables, "player")
	at := indexOf(p.Cols, "nickname")
	if *p.Rows[0][at] != name {
		t.Fatal("lost-response reload did not restore name")
	}
	wrong := "Tampered"
	p.Rows[0][at] = &wrong
	if _, _, err = s.SaveDump(ctx, winner, d); err != nil {
		t.Fatal(err)
	}
	var stored string
	var gold int
	var rev int
	if err = s.db.QueryRow(`SELECT nickname,gold,revision FROM player WHERE user_id=?`, winner).Scan(&stored, &gold, &rev); err != nil {
		t.Fatal(err)
	}
	if stored != name || gold != 123 || rev != 2 {
		t.Fatalf("save changed unrelated state: %s %d %d", stored, gold, rev)
	}
}
func TestNicknameLegacyNamePreserved(t *testing.T) {
	s := nicknameTestStore(t)
	ctx := context.Background()
	a, b := tempAccount(t, s), tempAccount(t, s)
	name := "É" + randomHex(t, 4)
	if _, err := s.db.Exec(`INSERT INTO player(user_id,nickname) VALUES(?,?)`, a, name); err != nil {
		t.Fatal(err)
	}
	if _, err := s.claimNickname(ctx, b, name); !errors.Is(err, errNicknameTaken) {
		t.Fatalf("legacy name taken: %v", err)
	}
	if got, err := s.claimNickname(ctx, a, "Different"); err != nil || got != name {
		t.Fatalf("legacy renamed: %q %v", got, err)
	}
}
