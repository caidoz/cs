package main

import (
	"bytes"
	"context"
	"crypto/sha256"
	"database/sql"
	_ "embed"
	"encoding/base64"
	"net"
	"net/http"
	"strings"
	"time"
)

// CS 문의 조회. 유저가 보낸 문의 코드(CS-XXXX-XXXX)로 계정 상태를 읽는다.
//
// 읽기 전용이고 KPI 와 같은 인증을 쓴다. 보여 주는 것은 닉네임·진행·재화·결제
// 상태까지다. 소셜 계정 식별값, 영수증 원문, 주문번호, 기기 키(guest_key)는
// 나가지 않는다. 조회마다 support_lookup_log 에 남기고, 못 남기면 답하지 않는다.

//go:embed admin_user.html
var adminUserPage []byte

type supportPurchase struct {
	At      string `json:"at"`
	Store   string `json:"platform"`
	Product string `json:"product"`
	State   string `json:"state"`
	Reason  string `json:"reason,omitempty"`
	Grant   string `json:"grant"`
}

type supportView struct {
	Code        string            `json:"code"`
	UserID      int64             `json:"user_id"`
	CreatedAt   string            `json:"created_at"`
	LastLoginAt string            `json:"last_login_at"`
	BannedUntil string            `json:"banned_until"`
	DeleteAt    string            `json:"delete_at"`
	Providers   []string          `json:"linked_providers"`
	HasPlayer   bool              `json:"has_save"`
	Nickname    string            `json:"nickname"`
	Revision    int64             `json:"revision"`
	SavedAt     string            `json:"saved_at"`
	Level       int64             `json:"level"`
	Castle      int64             `json:"castle"`
	Stage       int64             `json:"stage"`
	StageClear  int64             `json:"merge_stage_cleared"`
	PlaySeconds int64             `json:"playtime_seconds"`
	Gold        int64             `json:"gold"`
	Coin        int64             `json:"coin"`
	Heart       int64             `json:"heart"`
	Star        int64             `json:"star"`
	MailUnread  int64             `json:"mail_unclaimed"`
	Purchases   []supportPurchase `json:"purchases"`
}

var supportProviderNames = map[int]string{2: "google", 3: "apple", 4: "facebook", 5: "kakao", 6: "line", 7: "naver"}

func nullTime(t sql.NullTime) string {
	if !t.Valid {
		return ""
	}
	return t.Time.In(kstZone).Format("2006-01-02 15:04:05")
}

func (s *server) supportLookup(ctx context.Context, id int64) (*supportView, error) {
	v := &supportView{UserID: id, Code: supportCodeEncode(id), Providers: []string{}, Purchases: []supportPurchase{}}
	var created, login, banned, del sql.NullTime
	err := s.store.db.QueryRowContext(ctx,
		`SELECT created_at,last_login_at,banned_until,delete_at FROM account WHERE user_id=?`, id).Scan(&created, &login, &banned, &del)
	if err != nil {
		return nil, err // sql.ErrNoRows 이면 없는 계정
	}
	v.CreatedAt, v.LastLoginAt, v.BannedUntil, v.DeleteAt = nullTime(created), nullTime(login), nullTime(banned), nullTime(del)

	rows, err := s.store.db.QueryContext(ctx, `SELECT provider FROM account_link WHERE user_id=? ORDER BY provider`, id)
	if err != nil {
		return nil, err
	}
	for rows.Next() {
		var p int
		if err := rows.Scan(&p); err != nil {
			rows.Close()
			return nil, err
		}
		name := supportProviderNames[p]
		if name == "" {
			name = "other"
		}
		v.Providers = append(v.Providers, name)
	}
	rows.Close()

	var saved sql.NullTime
	err = s.store.db.QueryRowContext(ctx,
		`SELECT nickname,revision,updated_at,lv,castle,stage,playtime,gold,coin,heart,star FROM player WHERE user_id=?`, id).
		Scan(&v.Nickname, &v.Revision, &saved, &v.Level, &v.Castle, &v.Stage, &v.PlaySeconds, &v.Gold, &v.Coin, &v.Heart, &v.Star)
	if err == nil {
		v.HasPlayer = true
		v.SavedAt = nullTime(saved)
		_ = s.store.db.QueryRowContext(ctx, `SELECT value FROM player_flag WHERE user_id=? AND flag_kind=10 AND flag_idx=0`, id).Scan(&v.StageClear)
		_ = s.store.db.QueryRowContext(ctx, `SELECT COUNT(*) FROM mailbox WHERE user_id=? AND claimed_at=0`, id).Scan(&v.MailUnread)
	} else if err != sql.ErrNoRows {
		return nil, err
	}

	prows, err := s.store.db.QueryContext(ctx,
		`SELECT created_at,platform,product_id,state,COALESCE(reason,''),grant_kind,grant_amount FROM purchase WHERE user_id=? ORDER BY seq DESC LIMIT 20`, id)
	if err != nil {
		return nil, err
	}
	defer prows.Close()
	for prows.Next() {
		var at time.Time
		var p supportPurchase
		var kind string
		var amount int64
		if err := prows.Scan(&at, &p.Store, &p.Product, &p.State, &p.Reason, &kind, &amount); err != nil {
			return nil, err
		}
		p.At = at.In(kstZone).Format("2006-01-02 15:04:05")
		p.Grant = kind + " " + itoa(amount)
		v.Purchases = append(v.Purchases, p)
	}
	return v, prows.Err()
}

func adminHeaders(w http.ResponseWriter) {
	w.Header().Set("Cache-Control", "no-store")
	w.Header().Set("X-Robots-Tag", "noindex, nofollow")
	w.Header().Set("X-Content-Type-Options", "nosniff")
	w.Header().Set("Referrer-Policy", "no-referrer")
}

// 관리 화면 한 장을 내보낸다. 스크립트는 해시로만 허용해 외부 스크립트가 못 돈다.
func adminPageReply(w http.ResponseWriter, raw []byte) {
	adminHeaders(w)
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	page := bytes.ReplaceAll(raw, []byte("\r\n"), []byte("\n"))
	policy := "'none'"
	if a := bytes.Index(page, []byte("<script>")); a >= 0 {
		if b := bytes.Index(page, []byte("</script>")); b > a {
			sum := sha256.Sum256(page[a+len("<script>") : b])
			policy = "'sha256-" + base64.StdEncoding.EncodeToString(sum[:]) + "'"
		}
	}
	w.Header().Set("Content-Security-Policy", "default-src 'none'; script-src "+policy+"; connect-src 'self'; style-src 'unsafe-inline'; base-uri 'none'; frame-ancestors 'none'; form-action 'none'")
	_, _ = w.Write(raw)
}

func (s *server) handleAdminUser(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	adminPageReply(w, adminUserPage)
}

func (s *server) handleAdminUserJSON(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	adminHeaders(w)
	id, ok := supportCodeDecode(strings.TrimSpace(r.URL.Query().Get("code")))
	if !ok {
		jsonReply(w, 400, map[string]interface{}{"error": "invalid_code"})
		return
	}
	if s.store == nil {
		w.WriteHeader(503)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 5*time.Second)
	defer cancel()
	view, err := s.supportLookup(ctx, id)
	if err != nil && err != sql.ErrNoRows {
		w.WriteHeader(503)
		return
	}
	remote, _, splitErr := net.SplitHostPort(r.RemoteAddr)
	if splitErr != nil {
		remote = r.RemoteAddr
	}
	found := 0
	if view != nil {
		found = 1
	}
	if _, logErr := s.store.db.ExecContext(ctx,
		`INSERT INTO support_lookup_log(user_id,found,remote) VALUES(?,?,?)`, id, found, remote); logErr != nil {
		w.WriteHeader(503) // 기록이 안 남으면 보여 주지 않는다
		return
	}
	if view == nil {
		jsonReply(w, 404, map[string]interface{}{"error": "not_found"})
		return
	}
	jsonReply(w, 200, view)
}
