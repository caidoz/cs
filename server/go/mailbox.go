package main

import (
	"context"
	"crypto/sha256"
	"crypto/subtle"
	"database/sql"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"os"
	"regexp"
	"strings"
	"time"
)

// Wall-clock Unix seconds are used by operations. Game save timestamps retain
// their existing epoch; the client converts only displayed mail expiry dates.
type MailReward struct {
	Kind   string `json:"kind"`
	Amount int64  `json:"amount"`
}
type MailIssue struct {
	Key     string       `json:"key"`
	Title   string       `json:"title"`
	Body    string       `json:"body"`
	Sender  string       `json:"sender"`
	Rewards []MailReward `json:"rewards"`
	Expires int64        `json:"expires_at"`
	Users   []int64      `json:"users"`
	All     bool         `json:"all_existing_players"`
}
type Mail struct {
	Key     string       `json:"key"`
	Title   string       `json:"title"`
	Body    string       `json:"body"`
	Sender  string       `json:"sender"`
	Rewards []MailReward `json:"rewards"`
	Issued  int64        `json:"issued_at"`
	Expires int64        `json:"expires_at"`
	Read    int64        `json:"read_at"`
	Claimed int64        `json:"claimed_at"`
}
type Maintenance struct {
	Title   string `json:"title"`
	Message string `json:"message"`
	Starts  int64  `json:"starts_at"`
	Ends    int64  `json:"ends_at"`
	Enabled bool   `json:"enabled"`
}

func (m Maintenance) active(now int64) bool {
	return m.Enabled && now >= m.Starts && (m.Ends == 0 || now < m.Ends)
}

var mailKey = regexp.MustCompile(`^[A-Za-z0-9_.-]{1,96}$`)
var mailCaps = map[string]int64{"gold": 99990000, "coin": 9223372036854775807, "heart": 9223372036854775807, "hammer": 9223372036854775807}
var errMailExpired = errors.New("mail expired")
var errMailCapacity = errors.New("reward capacity exceeded")
var errMailRevision = errors.New("save revision changed")

func validateIssue(m MailIssue, now int64) error {
	if !mailKey.MatchString(m.Key) || len(strings.TrimSpace(m.Title)) == 0 || len(m.Title) > 160 || len(m.Body) > 8192 || len(m.Sender) == 0 || len(m.Sender) > 80 {
		return errors.New("invalid mail text or key")
	}
	if m.Expires <= now || m.Expires > now+366*86400 || len(m.Rewards) > 4 || len(m.Rewards) == 0 {
		return errors.New("invalid expiry or rewards")
	}
	if m.All == (len(m.Users) > 0) || len(m.Users) > 10000 {
		return errors.New("choose users or all_existing_players")
	}
	seen := map[string]bool{}
	for _, g := range m.Rewards {
		cap, ok := mailCaps[g.Kind]
		if !ok || seen[g.Kind] || g.Amount <= 0 || g.Amount > cap {
			return errors.New("invalid reward")
		}
		seen[g.Kind] = true
	}
	for _, u := range m.Users {
		if u <= 0 {
			return errors.New("invalid recipient")
		}
	}
	return nil
}
func (s *Store) IssueMail(ctx context.Context, m MailIssue, now int64) (int64, error) {
	if err := validateIssue(m, now); err != nil {
		return 0, err
	}
	raw, _ := json.Marshal(m)
	h := sha256.Sum256(raw)
	hash := hex.EncodeToString(h[:])
	rewards, _ := json.Marshal(m.Rewards)
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return 0, err
	}
	defer tx.Rollback()
	// INSERT ... ON DUPLICATE locks an existing campaign too. Retrying a broadcast
	// must never expand its audience to accounts created after the original issue.
	res, err := tx.ExecContext(ctx, `INSERT IGNORE INTO mail_campaign(campaign_key,title,body,sender,rewards,issued_at,expires_at,request_hash) VALUES(?,?,?,?,?,?,?,?)`, m.Key, m.Title, m.Body, m.Sender, string(rewards), now, m.Expires, hash)
	if err != nil {
		return 0, err
	}
	inserted, _ := res.RowsAffected()
	var previous string
	if err = tx.QueryRowContext(ctx, `SELECT request_hash FROM mail_campaign WHERE campaign_key=? FOR UPDATE`, m.Key).Scan(&previous); err != nil {
		return 0, err
	}
	if previous != hash {
		return 0, errors.New("campaign key reused with different content")
	}
	var count int64
	if inserted > 0 {
		if m.All {
			res, err = tx.ExecContext(ctx, `INSERT INTO mailbox(user_id,campaign_key) SELECT user_id,? FROM player`, m.Key)
			if err == nil {
				count, _ = res.RowsAffected()
			}
		} else {
			seen := map[int64]bool{}
			for _, u := range m.Users {
				if seen[u] {
					continue
				}
				seen[u] = true
				_, err = tx.ExecContext(ctx, `INSERT INTO mailbox(user_id,campaign_key) VALUES(?,?)`, u, m.Key)
				if err != nil {
					break
				}
				count++
			}
		}
	} else {
		err = tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM mailbox WHERE campaign_key=?`, m.Key).Scan(&count)
	}
	if err != nil {
		return 0, err
	}
	return count, tx.Commit()
}
func (s *Store) MailList(ctx context.Context, user int64, now int64) ([]Mail, error) {
	rows, err := s.db.QueryContext(ctx, `SELECT c.campaign_key,c.title,c.body,c.sender,c.rewards,c.issued_at,c.expires_at,m.read_at,m.claimed_at FROM mailbox m JOIN mail_campaign c ON c.campaign_key=m.campaign_key WHERE m.user_id=? AND (c.expires_at>? OR m.claimed_at>0) ORDER BY c.issued_at DESC,c.campaign_key DESC LIMIT 200`, user, now)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	out := []Mail{}
	for rows.Next() {
		var m Mail
		var rewards string
		if err = rows.Scan(&m.Key, &m.Title, &m.Body, &m.Sender, &rewards, &m.Issued, &m.Expires, &m.Read, &m.Claimed); err != nil {
			return nil, err
		}
		if err = json.Unmarshal([]byte(rewards), &m.Rewards); err != nil {
			return nil, err
		}
		out = append(out, m)
	}
	return out, rows.Err()
}
func (s *Store) ClaimMail(ctx context.Context, user int64, key string, revision, now int64) error {
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return err
	}
	defer tx.Rollback()
	var rev int64
	if err = tx.QueryRowContext(ctx, `SELECT revision FROM player WHERE user_id=? FOR UPDATE`, user).Scan(&rev); err != nil {
		return err
	}
	var claimed, expires int64
	var raw string
	if err = tx.QueryRowContext(ctx, `SELECT m.claimed_at,c.expires_at,c.rewards FROM mailbox m JOIN mail_campaign c ON c.campaign_key=m.campaign_key WHERE m.user_id=? AND m.campaign_key=? FOR UPDATE`, user, key).Scan(&claimed, &expires, &raw); err != nil {
		return err
	}
	if claimed > 0 {
		return tx.Commit()
	} // Lost responses/retries do not grant again.
	if rev != revision {
		return errMailRevision
	}
	if expires <= now {
		return errMailExpired
	}
	var rewards []MailReward
	if err = json.Unmarshal([]byte(raw), &rewards); err != nil {
		return err
	}
	if len(rewards) == 0 || len(rewards) > 4 {
		return errors.New("invalid stored rewards")
	}
	for _, g := range rewards {
		cap, ok := mailCaps[g.Kind]
		if !ok || g.Amount <= 0 || g.Amount > cap {
			return errors.New("invalid stored reward")
		}
		var current int64
		if err = tx.QueryRowContext(ctx, fmt.Sprintf("SELECT `%s` FROM player WHERE user_id=?", g.Kind), user).Scan(&current); err != nil {
			return err
		}
		if current < 0 || current > cap-g.Amount {
			return errMailCapacity
		}
		if _, err = tx.ExecContext(ctx, fmt.Sprintf("UPDATE player SET `%s`=`%s`+? WHERE user_id=?", g.Kind, g.Kind), g.Amount, user); err != nil {
			return err
		}
	}
	if _, err = tx.ExecContext(ctx, `UPDATE player SET revision=revision+1 WHERE user_id=?`, user); err != nil {
		return err
	}
	if _, err = tx.ExecContext(ctx, `UPDATE mailbox SET claimed_at=?,read_at=IF(read_at=0,?,read_at) WHERE user_id=? AND campaign_key=?`, now, now, user, key); err != nil {
		return err
	}
	return tx.Commit()
}
func jsonReply(w http.ResponseWriter, status int, v interface{}) {
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	w.Header().Set("Cache-Control", "no-store")
	w.WriteHeader(status)
	json.NewEncoder(w).Encode(v)
}
func decodeOperation(w http.ResponseWriter, r *http.Request, v interface{}) bool {
	d := json.NewDecoder(http.MaxBytesReader(w, r.Body, 64*1024))
	d.DisallowUnknownFields()
	if err := d.Decode(v); err != nil {
		jsonReply(w, 400, map[string]string{"error": "invalid request"})
		return false
	}
	var extra interface{}
	if d.Decode(&extra) != io.EOF {
		jsonReply(w, 400, map[string]string{"error": "trailing request data"})
		return false
	}
	return true
}
func (s *server) handleMail(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet && r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	user, ok := s.auth(w, r)
	if !ok {
		return
	}
	now := time.Now().Unix()
	if r.Method == http.MethodGet {
		ms, err := s.store.MailList(r.Context(), user, now)
		if err != nil {
			jsonReply(w, 503, map[string]string{"error": "mail unavailable"})
			return
		}
		jsonReply(w, 200, map[string]interface{}{"now": now, "mail": ms})
		return
	}
	var req struct {
		Key      string `json:"key"`
		Action   string `json:"action"`
		Revision int64  `json:"revision"`
	}
	if !decodeOperation(w, r, &req) {
		return
	}
	if !mailKey.MatchString(req.Key) {
		w.WriteHeader(400)
		return
	}
	if req.Action == "read" {
		res, err := s.store.db.ExecContext(r.Context(), `UPDATE mailbox SET read_at=IF(read_at=0,?,read_at) WHERE user_id=? AND campaign_key=?`, now, user, req.Key)
		if err != nil {
			w.WriteHeader(503)
			return
		}
		n, _ := res.RowsAffected()
		_ = n
		jsonReply(w, 200, map[string]bool{"ok": true})
		return
	}
	if req.Action != "claim" {
		w.WriteHeader(400)
		return
	}
	err := s.store.ClaimMail(r.Context(), user, req.Key, req.Revision, now)
	if err != nil {
		code := 503
		reason := "unavailable"
		switch {
		case errors.Is(err, sql.ErrNoRows):
			code = 404
			reason = "missing"
		case errors.Is(err, errMailRevision):
			code = 409
			reason = "revision"
		case errors.Is(err, errMailExpired):
			code = 410
			reason = "expired"
		case errors.Is(err, errMailCapacity):
			code = 422
			reason = "capacity"
		}
		jsonReply(w, code, map[string]string{"error": reason})
		return
	}
	d, err := s.store.LoadDump(r.Context(), user)
	if err != nil {
		w.WriteHeader(503)
		return
	}
	d.Now = gameNow()
	jsonReply(w, 200, map[string]interface{}{"ok": true, "dump": d.Build()})
}
func (s *Store) maintenance(ctx context.Context) (Maintenance, error) {
	var m Maintenance
	err := s.db.QueryRowContext(ctx, `SELECT title,message,starts_at,ends_at,enabled FROM service_maintenance WHERE singleton=1`).Scan(&m.Title, &m.Message, &m.Starts, &m.Ends, &m.Enabled)
	if err == sql.ErrNoRows {
		return m, nil
	}
	return m, err
}
func (s *server) handleStatus(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	m, err := s.store.maintenance(r.Context())
	if err != nil {
		w.WriteHeader(503)
		return
	}
	w.Header().Set("Cache-Control", "no-store")
	jsonReply(w, 200, map[string]interface{}{"now": time.Now().Unix(), "maintenance": m, "billing": s.billingCapabilities(), "features": releaseFeatures()})
}
func (s *server) maintenanceGate(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if strings.HasPrefix(r.URL.Path, "/v1/") && r.URL.Path != "/v1/status" {
			m, err := s.store.maintenance(r.Context())
			if err != nil {
				jsonReply(w, 503, map[string]string{"error": "status unavailable"})
				return
			}
			if m.active(time.Now().Unix()) {
				w.Header().Set("Retry-After", "30")
				jsonReply(w, 503, map[string]interface{}{"maintenance": m, "now": time.Now().Unix()})
				return
			}
		}
		next.ServeHTTP(w, r)
	})
}
func (s *server) handleOperations(w http.ResponseWriter, r *http.Request) {
	key := os.Getenv("INSAM_OPERATIONS_KEY")
	given := strings.TrimPrefix(r.Header.Get("Authorization"), "Bearer ")
	if len(key) < 32 || subtle.ConstantTimeCompare([]byte(key), []byte(given)) != 1 {
		w.WriteHeader(403)
		return
	}
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	if r.URL.Path == "/ops/mail" {
		var m MailIssue
		if !decodeOperation(w, r, &m) {
			return
		}
		if err := validateIssue(m, time.Now().Unix()); err != nil {
			jsonReply(w, 400, map[string]string{"error": err.Error()})
			return
		}
		count, err := s.store.IssueMail(r.Context(), m, time.Now().Unix())
		if err != nil {
			jsonReply(w, 409, map[string]string{"error": "issue failed; check campaign key and recipients"})
			return
		}
		jsonReply(w, 200, map[string]interface{}{"key": m.Key, "recipients": count})
		return
	}
	var m Maintenance
	if !decodeOperation(w, r, &m) {
		return
	}
	if len(m.Title) > 160 || len(m.Message) > 8192 || m.Starts < 0 || m.Ends < 0 || (m.Ends != 0 && m.Ends <= m.Starts) || (m.Enabled && strings.TrimSpace(m.Title) == "") {
		w.WriteHeader(400)
		return
	}
	_, err := s.store.db.ExecContext(r.Context(), `INSERT INTO service_maintenance(singleton,title,message,starts_at,ends_at,enabled) VALUES(1,?,?,?,?,?) ON DUPLICATE KEY UPDATE title=VALUES(title),message=VALUES(message),starts_at=VALUES(starts_at),ends_at=VALUES(ends_at),enabled=VALUES(enabled)`, m.Title, m.Message, m.Starts, m.Ends, m.Enabled)
	if err != nil {
		w.WriteHeader(503)
		return
	}
	jsonReply(w, 200, map[string]bool{"ok": true})
}
