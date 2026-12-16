package main

import (
	"context"
	"database/sql"
	"log"
	"net"
	"net/http"
	"net/url"
	"regexp"
	"strings"
	"time"
)

// 운영 보상 지급. CS 문의 코드로 찾은 계정 하나에 우편 보상을 보낸다.
//
// 새 지급 경로를 만들지 않는다. 기존 우편(IssueMail)으로 넣으므로 유저가 우편함에서
// 직접 받아야 재화가 오르고, 저장 리비전·한도 검사는 ClaimMail 이 그대로 한다.
// 같은 request_id 를 다시 보내면 같은 우편이므로 두 번 나가지 않는다.
// 읽기 전용이던 /admin/user 와 달리 쓰기이므로 KPI 인증에 더해
//   - 사용자 지정 헤더(X-Admin-Request: 1): 다른 사이트의 폼이 브라우저에 저장된 인증으로 보내지 못한다.
//   - Origin 이 있으면 이 서버와 같아야 한다.
//
// 한 번에 줄 수 있는 양은 운영 실수를 막으려고 우편 상한보다 훨씬 낮다.

var adminRewardCaps = map[string]int64{"gold": 10000000, "coin": 10000, "heart": 1000, "hammer": 10000}

// 화면 순서와 같다.
var adminRewardKinds = []string{"gold", "coin", "heart", "hammer"}

var adminRequestID = regexp.MustCompile(`^[a-f0-9]{16,32}$`)

type adminRewardRequest struct {
	Code      string `json:"code"`
	RequestID string `json:"request_id"`
	Gold      int64  `json:"gold"`
	Coin      int64  `json:"coin"`
	Heart     int64  `json:"heart"`
	Hammer    int64  `json:"hammer"`
	Title     string `json:"title"`
	Body      string `json:"body"`
	Days      int64  `json:"days"`
}

// 보낼 수 있는 요청인지 본다. 통과하면 만들어진 우편을 돌려 준다.
func adminRewardMail(q adminRewardRequest, user, now int64) (MailIssue, string) {
	if !adminRequestID.MatchString(q.RequestID) {
		return MailIssue{}, "invalid_request_id"
	}
	title, body := strings.TrimSpace(q.Title), strings.TrimSpace(q.Body)
	if title == "" || len(title) > 160 || len(body) > 8192 {
		return MailIssue{}, "invalid_text"
	}
	if q.Days < 1 || q.Days > 90 {
		return MailIssue{}, "invalid_days"
	}
	amount := map[string]int64{"gold": q.Gold, "coin": q.Coin, "heart": q.Heart, "hammer": q.Hammer}
	var rewards []MailReward
	for _, kind := range adminRewardKinds {
		v := amount[kind]
		if v < 0 || v > adminRewardCaps[kind] {
			return MailIssue{}, "invalid_amount"
		}
		if v > 0 {
			rewards = append(rewards, MailReward{Kind: kind, Amount: v})
		}
	}
	if len(rewards) == 0 {
		return MailIssue{}, "no_reward"
	}
	m := MailIssue{
		Key: "admin-" + q.RequestID, Title: title, Body: body, Sender: "Castle Survivor",
		Rewards: rewards, Expires: now + q.Days*86400, Users: []int64{user},
	}
	if err := validateIssue(m, now); err != nil {
		return MailIssue{}, "invalid_mail"
	}
	return m, ""
}

func sameOrigin(r *http.Request) bool {
	origin := r.Header.Get("Origin")
	if origin == "" {
		return true
	}
	u, err := url.Parse(origin)
	return err == nil && u.Host == r.Host
}

func (s *server) handleAdminRewardJSON(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	adminHeaders(w)
	if r.Header.Get("X-Admin-Request") != "1" || !sameOrigin(r) {
		jsonReply(w, 403, map[string]interface{}{"error": "forbidden"})
		return
	}
	var q adminRewardRequest
	if !decodeOperation(w, r, &q) {
		return
	}
	user, ok := supportCodeDecode(q.Code)
	if !ok {
		jsonReply(w, 400, map[string]interface{}{"error": "invalid_code"})
		return
	}
	now := time.Now().Unix()
	mail, reason := adminRewardMail(q, user, now)
	if reason != "" {
		jsonReply(w, 400, map[string]interface{}{"error": reason})
		return
	}
	if s.store == nil {
		w.WriteHeader(503)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 5*time.Second)
	defer cancel()
	var one int
	err := s.store.db.QueryRowContext(ctx, `SELECT 1 FROM player WHERE user_id=?`, user).Scan(&one)
	if err == sql.ErrNoRows {
		jsonReply(w, 404, map[string]interface{}{"error": "no_player"})
		return
	}
	if err != nil {
		w.WriteHeader(503)
		return
	}
	count, err := s.store.IssueMail(ctx, mail, now)
	if err != nil {
		jsonReply(w, 409, map[string]interface{}{"error": "issue_failed"})
		return
	}
	remote, _, splitErr := net.SplitHostPort(r.RemoteAddr)
	if splitErr != nil {
		remote = r.RemoteAddr
	}
	log.Printf("admin reward: key=%s user=%d rewards=%v remote=%s", mail.Key, user, mail.Rewards, remote)
	jsonReply(w, 200, map[string]interface{}{"key": mail.Key, "recipients": count, "expires_at": mail.Expires})
}
