package main

import (
	"context"
	"crypto/rand"
	"database/sql"
	"errors"
	"fmt"
	"math/big"
	"net/http"
	"strings"
	"unicode/utf8"

	"github.com/go-sql-driver/mysql"
	"golang.org/x/text/cases"
	"golang.org/x/text/unicode/norm"
)

var errNicknameTaken = errors.New("nickname taken")

func nicknameLetter(c rune) bool {
	return c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z' ||
		c >= 0xC0 && c <= 0x2AF && c != 0xD7 && c != 0xF7 ||
		c >= 0x391 && c <= 0x3A1 || c >= 0x3A3 && c <= 0x3CE ||
		c >= 0x400 && c <= 0x481 || c >= 0x48A && c <= 0x52F ||
		c >= 0x1E00 && c <= 0x1EFF || c >= 0x3041 && c <= 0x3096 ||
		c >= 0x30A1 && c <= 0x30FA || c == 0x30FC || c >= 0x3400 && c <= 0x4DBF ||
		c >= 0x4E00 && c <= 0x9FFF || c >= 0xAC00 && c <= 0xD7A3 ||
		c >= 0xE01 && c <= 0xE30 || c == 0xE32 || c == 0xE33 ||
		c >= 0xE40 && c <= 0xE46 || c >= 0xE50 && c <= 0xE59
}
func validNickname(s string) bool {
	return validDisplayName(s, 15, true)
}

// Guild naming keeps its existing 2-12 character contract independently.
func validGuildName(s string) bool {
	return validDisplayName(s, 12, false)
}
func validDisplayName(s string, maximum int, punctuation bool) bool {
	// A baseline filter supplements reports and human moderation; no save grants.
	key := nicknameKey(s)
	filterKey := strings.NewReplacer("_", "", ".", "", "-", "").Replace(key)
	for _, word := range []string{"시발", "씨발", "개새끼", "병신", "fuck", "nigger", "nazi"} {
		if strings.Contains(filterKey, word) {
			return false
		}
	}
	if !utf8.ValidString(s) || utf8.RuneCountInString(s) > 24 || utf8.RuneCountInString(norm.NFC.String(s)) > 24 {
		return false
	}
	count, marks := 0, 0
	var base rune
	for _, c := range s {
		accent, kana := c >= 0x300 && c <= 0x36F && c != 0x34F, c == 0x3099 || c == 0x309A
		thai := c == 0xE31 || c >= 0xE34 && c <= 0xE3A || c >= 0xE47 && c <= 0xE4E
		if accent || kana || thai {
			marks++
			limit := 2
			if thai {
				limit = 4
			}
			if base == 0 || marks > limit {
				return false
			}
			if accent && !(base <= 0x2AF || base >= 0x391 && base <= 0x52F || base >= 0x1E00 && base <= 0x1EFF) {
				return false
			}
			if kana && !(base >= 0x3041 && base <= 0x30FA) {
				return false
			}
			if thai && !(base >= 0xE01 && base <= 0xE46) {
				return false
			}
		} else {
			if !nicknameLetter(c) && !(c >= '0' && c <= '9') && c != '_' && !(punctuation && (c == '.' || c == '-')) {
				return false
			}
			base = 0
			if nicknameLetter(c) {
				base = c
			}
			marks = 0
			count++
		}
	}
	return count >= 2 && count <= maximum
}
func nicknameKey(s string) string { return norm.NFC.String(cases.Fold().String(norm.NFC.String(s))) }

// Legacy display names remain untouched. Reserve their normalized keys too,
// including legacy duplicates, so a new account cannot take an existing name.
func (s *Store) nicknameAvailable(ctx context.Context, user int64, name string) (bool, error) {
	key := nicknameKey(name)
	var owner int64
	err := s.db.QueryRowContext(ctx, `SELECT user_id FROM account_nickname WHERE name_key=?`, []byte(key)).Scan(&owner)
	if err == nil {
		return owner == user, nil
	}
	if !errors.Is(err, sql.ErrNoRows) {
		return false, err
	}
	rows, err := s.db.QueryContext(ctx, `SELECT user_id,nickname FROM player WHERE nickname<>'' AND user_id<>?`, user)
	if err != nil {
		return false, err
	}
	defer rows.Close()
	for rows.Next() {
		var id int64
		var legacy string
		if err = rows.Scan(&id, &legacy); err != nil {
			return false, err
		}
		if nicknameKey(legacy) == key {
			return false, nil
		}
	}
	return true, rows.Err()
}
func (s *Store) claimNickname(ctx context.Context, user int64, name string) (string, error) {
	if !validNickname(name) {
		return "", errors.New("invalid nickname")
	}
	name = norm.NFC.String(name)
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return "", err
	}
	defer tx.Rollback()
	var locked int64
	if err = tx.QueryRowContext(ctx, `SELECT user_id FROM account WHERE user_id=? FOR UPDATE`, user).Scan(&locked); err != nil {
		return "", err
	}
	var existing string
	err = tx.QueryRowContext(ctx, `SELECT name FROM account_nickname WHERE user_id=?`, user).Scan(&existing)
	if err == nil {
		return existing, nil
	}
	if !errors.Is(err, sql.ErrNoRows) {
		return "", err
	}
	// Previously named accounts retain their original name; this endpoint only
	// assigns an initial name, and never becomes an unrestricted rename route.
	err = tx.QueryRowContext(ctx, `SELECT nickname FROM player WHERE user_id=?`, user).Scan(&existing)
	if err != nil && !errors.Is(err, sql.ErrNoRows) {
		return "", err
	}
	if existing != "" {
		return existing, nil
	}
	available, err := s.nicknameAvailable(ctx, user, name)
	if err != nil {
		return "", err
	}
	if !available {
		return "", errNicknameTaken
	}
	_, err = tx.ExecContext(ctx, `INSERT INTO account_nickname(user_id,name,name_key) VALUES(?,?,?)`, user, name, []byte(nicknameKey(name)))
	if err != nil {
		var duplicate *mysql.MySQLError
		if errors.As(err, &duplicate) && duplicate.Number == 1062 {
			return "", errNicknameTaken
		}
		return "", err
	}
	return name, tx.Commit()
}
func (s *server) handleNickname(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	user, ok := s.auth(w, r)
	if !ok {
		return
	}
	var req struct {
		Action string `json:"action"`
		Name   string `json:"name"`
		Locale string `json:"locale"`
	}
	if !decodeOperation(w, r, &req) {
		return
	}
	if req.Action == "status" {
		var name string
		err := s.store.db.QueryRowContext(r.Context(), `SELECT name FROM account_nickname WHERE user_id=?`, user).Scan(&name)
		if errors.Is(err, sql.ErrNoRows) {
			err = s.store.db.QueryRowContext(r.Context(), `SELECT nickname FROM player WHERE user_id=?`, user).Scan(&name)
		}
		if err != nil && !errors.Is(err, sql.ErrNoRows) {
			w.WriteHeader(503)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"name": name, "claimed": name != ""})
		return
	}
	if req.Action == "suggest" {
		prefixes := []string{"Moon", "Rail", "Dawn", "Glow"}
		suffixes := []string{"Fox", "Owl", "Wolf", "Star"}
		switch req.Locale {
		case "ko":
			prefixes = []string{"달빛", "은빛", "새벽", "별빛"}
			suffixes = []string{"여우", "기사", "늑대", "성주"}
		case "ja":
			prefixes = []string{"月の", "銀の", "星の", "夜の"}
			suffixes = []string{"ネコ", "騎士", "キツネ", "城主"}
		case "es":
			prefixes = []string{"Luna", "Sol", "Luz", "Nube"}
			suffixes = []string{"Lobo", "Gato", "Oso", "Ave"}
		case "pt":
			prefixes = []string{"Lua", "Sol", "Luz", "Céu"}
			suffixes = []string{"Lobo", "Urso", "Gato", "Ave"}
		case "fr":
			prefixes = []string{"Lune", "Aube", "Ciel", "Or"}
			suffixes = []string{"Loup", "Chat", "Lynx", "Ours"}
		case "de":
			prefixes = []string{"Mond", "Glut", "Tau", "Eis"}
			suffixes = []string{"Wolf", "Löwe", "Bär", "Rabe"}
		case "id":
			prefixes = []string{"Api", "Awan", "Biru", "Emas"}
			suffixes = []string{"Rusa", "Ikan", "Naga", "Madu"}
		case "vi":
			prefixes = []string{"Nắng", "Sao", "Mây", "Gió"}
			suffixes = []string{"Cáo", "Sói", "Mèo", "Rồng"}
		case "th":
			prefixes = []string{"ดาว", "แสง", "ลม", "ไฟ"}
			suffixes = []string{"แมว", "หมี", "เสือ", "นก"}
		case "zh", "zh-CN", "zh-Hans":
			prefixes = []string{"月光", "银色", "星空", "黎明"}
			suffixes = []string{"骑士", "小狐", "城主", "飞狼"}
		case "zh-TW", "zh-Hant":
			prefixes = []string{"月光", "銀色", "星空", "黎明"}
			suffixes = []string{"騎士", "小狐", "城主", "飛狼"}
		}
		for i := 0; i < 16; i++ {
			n, err := rand.Int(rand.Reader, big.NewInt(160000))
			if err != nil {
				w.WriteHeader(503)
				return
			}
			v := n.Int64()
			name := fmt.Sprintf("%s%s%04d", prefixes[v/40000], suffixes[v/10000%4], v%10000)
			if !validNickname(name) {
				continue
			}
			available, err := s.store.nicknameAvailable(r.Context(), user, name)
			if err != nil {
				w.WriteHeader(503)
				return
			}
			if available {
				jsonReply(w, 200, map[string]interface{}{"name": name, "available": true})
				return
			}
		}
		w.WriteHeader(503)
		return
	}
	if !validNickname(req.Name) {
		w.WriteHeader(400)
		return
	}
	if req.Action == "check" {
		available, err := s.store.nicknameAvailable(r.Context(), user, req.Name)
		if err != nil {
			w.WriteHeader(503)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"name": req.Name, "available": available})
		return
	}
	if req.Action == "claim" {
		name, err := s.store.claimNickname(r.Context(), user, req.Name)
		if errors.Is(err, errNicknameTaken) {
			w.WriteHeader(409)
			return
		}
		if err != nil {
			w.WriteHeader(503)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"name": name, "claimed": true})
		return
	}
	w.WriteHeader(400)
}

// The reservation survives a lost response or a stale/offline save. It never
// changes wallet revisions, and the regular save cannot assign an unclaimed name.
func (s *Store) nicknameForSave(ctx context.Context, tx *sql.Tx, user int64) (string, error) {
	var name string
	err := tx.QueryRowContext(ctx, `SELECT name FROM account_nickname WHERE user_id=?`, user).Scan(&name)
	if err == nil {
		return name, nil
	}
	if !errors.Is(err, sql.ErrNoRows) {
		return "", err
	}
	err = tx.QueryRowContext(ctx, `SELECT nickname FROM player WHERE user_id=? FOR UPDATE`, user).Scan(&name)
	if errors.Is(err, sql.ErrNoRows) {
		return "", nil
	}
	return name, err
}
