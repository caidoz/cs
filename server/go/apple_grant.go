package main

// Sign in with Apple 의 refresh token 보관과 회수.
//
// Apple 은 계정 삭제를 받은 앱이 그 사용자의 로그인 토큰을 회수(revoke)하도록
// 요구한다. 토큰은 서버만 가진다. 게임 덤프·클라이언트 응답에는 절대 싣지 않는다.
// 키는 Apple 의 계정 번호(sub)다. 계정 번호가 같으면 같은 사람이므로 게임 계정이
// 바뀌어도 회수 대상은 같다.

import (
	"context"
	"encoding/json"
	"errors"
	"io"
	"log"
	"net/http"
	"net/url"
	"strings"
	"time"
)

const appleRevokeURL = "https://appleid.apple.com/auth/revoke"

var appleRevokeEndpoint = appleRevokeURL

// SaveAppleGrant 는 로그인 때 받은 refresh token 을 보관한다. 다시 로그인하면
// 새 토큰으로 바꾼다.
func (s *Store) SaveAppleGrant(ctx context.Context, uid, refresh string) error {
	if uid == "" || refresh == "" {
		return nil
	}
	_, err := s.db.ExecContext(ctx,
		`INSERT INTO apple_grant(provider_uid, refresh_token) VALUES(?, ?)
		 ON DUPLICATE KEY UPDATE refresh_token=VALUES(refresh_token), updated_at=NOW()`, uid, refresh)
	return err
}

// revokeAppleToken 은 Apple 에 토큰 회수를 요청한다. 200 이면 성공이다.
func revokeAppleToken(ctx context.Context, refresh string) error {
	c, ok := browserProviders[ProviderApple]
	if !ok {
		return errors.New("apple sign-in is not configured")
	}
	secret, err := c.clientSecret(time.Now())
	if err != nil {
		return err
	}
	q := url.Values{"client_id": {c.ID}, "client_secret": {secret}, "token": {refresh}, "token_type_hint": {"refresh_token"}}
	req, err := http.NewRequestWithContext(ctx, http.MethodPost, appleRevokeEndpoint, strings.NewReader(q.Encode()))
	if err != nil {
		return err
	}
	req.Header.Set("Content-Type", "application/x-www-form-urlencoded")
	res, err := socialHTTP.Do(req)
	if err != nil {
		return errors.New("apple revoke unavailable")
	}
	defer res.Body.Close()
	io.Copy(io.Discard, io.LimitReader(res.Body, 4096))
	if res.StatusCode != http.StatusOK {
		return errors.New("apple revoke rejected")
	}
	return nil
}

// revokeAppleBeforePurge 는 지울 때가 된 계정의 Apple 토큰을 먼저 회수한다.
// 회수에 실패한 계정은 이번에 지우지 않고 다음 주기에 다시 시도한다(blocked).
// Apple 로그인이 설정돼 있지 않으면 회수할 방법이 없으므로 막지 않고 기록만 한다.
func (s *Store) revokeAppleBeforePurge(ctx context.Context) ([]int64, error) {
	rows, err := s.db.QueryContext(ctx,
		`SELECT l.user_id, l.provider_uid, g.refresh_token
		   FROM account a
		   JOIN account_link l ON l.user_id=a.user_id AND l.provider=?
		   JOIN apple_grant g ON g.provider_uid=l.provider_uid
		  WHERE a.delete_at IS NOT NULL AND a.delete_at<=NOW()`, int(ProviderApple))
	if err != nil {
		return nil, err
	}
	type due struct {
		user         int64
		uid, refresh string
	}
	var list []due
	for rows.Next() {
		var d due
		if err = rows.Scan(&d.user, &d.uid, &d.refresh); err != nil {
			rows.Close()
			return nil, err
		}
		list = append(list, d)
	}
	rows.Close()
	if err = rows.Err(); err != nil {
		return nil, err
	}
	var blocked []int64
	for _, d := range list {
		if _, ok := browserProviders[ProviderApple]; !ok {
			log.Printf("apple revoke skipped: user=%d (not configured)", d.user)
			continue
		}
		if err := revokeAppleToken(ctx, d.refresh); err != nil {
			log.Printf("apple revoke failed: user=%d %v", d.user, err)
			blocked = append(blocked, d.user)
			continue
		}
		if _, err := s.db.ExecContext(ctx, `DELETE FROM apple_grant WHERE provider_uid=?`, d.uid); err != nil {
			log.Printf("apple grant cleanup failed: user=%d %v", d.user, err)
		}
	}
	return blocked, nil
}

// notExcluded 는 회수에 실패해 이번에 지우지 않을 계정을 SQL 조건으로 만든다.
func notExcluded(column string, blocked []int64) (string, []interface{}) {
	if len(blocked) == 0 {
		return "", nil
	}
	args := make([]interface{}, len(blocked))
	marks := make([]string, len(blocked))
	for i, id := range blocked {
		args[i] = id
		marks[i] = "?"
	}
	return " AND " + column + " NOT IN (" + strings.Join(marks, ",") + ")", args
}

// handleAppleNotify 는 Apple 의 서버 알림(Server-to-Server Notification)을 받는다.
// Apple 개발자 페이지의 Sign in with Apple 설정에 이 주소를 등록한다.
//
//	POST /oauth/apple/notify   {"payload":"<서명된 JWT>"}
//
// consent-revoked: 사용자가 설정에서 이 앱의 Apple 로그인을 끊었다. 보관한 토큰을 버린다.
// account-delete:  사용자가 Apple 계정을 지웠다. 토큰을 버리고, 연결된 로그인이
//
//	Apple 하나뿐인 게임 계정은 평소 탈퇴와 같은 유예 뒤에 지운다.
//
// email-*:         이메일을 쓰지 않으므로 무시한다.
func (s *server) handleAppleNotify(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	if _, ok := browserProviders[ProviderApple]; !ok {
		w.WriteHeader(404)
		return
	}
	var req struct {
		Payload string `json:"payload"`
	}
	if err := json.NewDecoder(http.MaxBytesReader(w, r.Body, 16*1024)).Decode(&req); err != nil || req.Payload == "" {
		w.WriteHeader(400)
		return
	}
	body, _, err := verifyTokenBody(ProviderApple, req.Payload, time.Now(), false)
	if err != nil {
		w.WriteHeader(400)
		return
	}
	var claims struct {
		Iat    int64  `json:"iat"`
		Events string `json:"events"`
	}
	if json.Unmarshal(body, &claims) != nil || claims.Events == "" {
		w.WriteHeader(400)
		return
	}
	// 서명된 알림이라도 너무 오래된 것은 재전송으로 본다.
	if claims.Iat <= 0 || time.Since(time.Unix(claims.Iat, 0)) > 24*time.Hour {
		w.WriteHeader(400)
		return
	}
	var ev struct {
		Type string `json:"type"`
		Sub  string `json:"sub"`
	}
	if json.Unmarshal([]byte(claims.Events), &ev) != nil || ev.Sub == "" {
		w.WriteHeader(400)
		return
	}
	switch ev.Type {
	case "consent-revoked", "account-delete":
		if err := s.applyAppleRevocation(r.Context(), ev.Sub, ev.Type == "account-delete"); err != nil {
			log.Printf("apple notify %s failed: %v", ev.Type, err)
			w.WriteHeader(503)
			return
		}
	}
	w.WriteHeader(200)
}

func (s *server) applyAppleRevocation(ctx context.Context, uid string, deleteAccount bool) error {
	// 이미 취소된 토큰이므로 Apple 에 다시 회수하지 않고 버리기만 한다.
	if _, err := s.store.db.ExecContext(ctx, `DELETE FROM apple_grant WHERE provider_uid=?`, uid); err != nil {
		return err
	}
	if !deleteAccount {
		return nil
	}
	user, err := s.store.FindLinked(ctx, ProviderApple, uid)
	if errors.Is(err, ErrNoLink) {
		return nil
	}
	if err != nil {
		return err
	}
	links, err := s.store.Links(ctx, user)
	if err != nil {
		return err
	}
	if len(links) != 1 {
		return nil // 다른 로그인이 남아 있으면 계정을 지우지 않는다.
	}
	_, err = s.store.RequestDelete(ctx, user)
	return err
}
