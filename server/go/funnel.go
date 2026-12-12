package main

import (
	"context"
	"database/sql"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"net/http"
	"os"
	"strconv"
	"strings"
	"sync"
	"time"
)

// Exactly one account row and at most one row/account/receipt-day. No raw log.
// These masks are client-reported UX observations, never economic authority.
func funnelMask() uint64 { return (uint64(1) << len(funnelEvents)) - 1 }
func parseFunnelMask(s string) (uint64, error) {
	if len(s) != 16 {
		return 0, errors.New("mask length")
	}
	n, err := strconv.ParseUint(s, 16, 64)
	if err != nil || n & ^funnelMask() != 0 {
		return 0, errors.New("unknown event")
	}
	return n, nil
}
func (s *Store) funnelReady() bool {
	return s.schema != nil && s.schema.Tables["funnel_account"] != nil && s.schema.Tables["funnel_day"] != nil
}

var errFunnelRate = errors.New("funnel cooldown")

func (s *Store) pruneFunnel(ctx context.Context, now time.Time) (int64, error) {
	if !s.funnelReady() {
		return 0, nil
	}
	result, err := s.db.ExecContext(ctx, `DELETE FROM funnel_day WHERE day<? LIMIT 2000`, addDays(kstDay(now), -89))
	if err != nil {
		return 0, err
	}
	return result.RowsAffected()
}

func (s *Store) acceptFunnel(ctx context.Context, user int64, first, daily uint64, now time.Time) error {
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return err
	}
	defer tx.Rollback()
	_, err = tx.ExecContext(ctx, `INSERT INTO funnel_account(user_id,enrolled_at,next_upload_at) VALUES(?,?,?) ON DUPLICATE KEY UPDATE user_id=VALUES(user_id)`, user, now.UTC(), now.Add(-time.Minute).UTC())
	if err != nil {
		return err
	}
	var old uint64
	var next time.Time
	if err = tx.QueryRowContext(ctx, `SELECT reached,next_upload_at FROM funnel_account WHERE user_id=? FOR UPDATE`, user).Scan(&old, &next); err != nil {
		return err
	}
	var prior uint64
	err = tx.QueryRowContext(ctx, `SELECT reached FROM funnel_day WHERE user_id=? AND day=?`, user, kstDay(now)).Scan(&prior)
	if err != nil && !errors.Is(err, sql.ErrNoRows) {
		return err
	}
	// Lost ACKs and retries are no-ops, even during the write cooldown.
	if first & ^old == 0 && daily & ^prior == 0 {
		return tx.Commit()
	}
	if now.UTC().Before(next) {
		return errFunnelRate
	}
	if _, err = tx.ExecContext(ctx, `UPDATE funnel_account SET reached=reached|?,next_upload_at=? WHERE user_id=?`, first, now.Add(10*time.Second).UTC(), user); err != nil {
		return err
	}
	if daily != 0 {
		if _, err = tx.ExecContext(ctx, `INSERT INTO funnel_day(user_id,day,reached) VALUES(?,?,?) ON DUPLICATE KEY UPDATE reached=reached|VALUES(reached)`, user, kstDay(now), daily); err != nil {
			return err
		}
	}
	return tx.Commit()
}
func (s *server) handleFunnel(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	if os.Getenv("FUNNEL_DISABLED") == "1" || !s.store.funnelReady() {
		w.WriteHeader(404)
		return
	}
	user, ok := s.auth(w, r)
	if !ok {
		return
	}
	var req struct {
		Version int    `json:"v"`
		First   string `json:"first"`
		Daily   string `json:"daily"`
	}
	dec := json.NewDecoder(http.MaxBytesReader(w, r.Body, 256))
	dec.DisallowUnknownFields()
	if err := dec.Decode(&req); err != nil {
		w.WriteHeader(400)
		return
	}
	var extra interface{}
	if dec.Decode(&extra) != io.EOF {
		w.WriteHeader(400)
		return
	}
	first, e1 := parseFunnelMask(req.First)
	daily, e2 := parseFunnelMask(req.Daily)
	if req.Version != 1 || e1 != nil || e2 != nil || daily & ^first != 0 {
		w.WriteHeader(400)
		return
	}
	ctx, cancel := context.WithTimeout(r.Context(), 2*time.Second)
	defer cancel()
	if err := s.store.acceptFunnel(ctx, user, first, daily, time.Now()); err != nil {
		w.Header().Set("Retry-After", "60")
		if errors.Is(err, errFunnelRate) {
			w.WriteHeader(429)
		} else {
			w.WriteHeader(503)
		}
		return
	}
	jsonReply(w, 200, map[string]interface{}{"v": 1, "first": req.First, "daily": req.Daily})
}

type funnelStep struct {
	Key   string  `json:"key"`
	Label string  `json:"label"`
	Users int     `json:"users"`
	Rate  float64 `json:"rate"`
}
type funnelGroup struct {
	Name  string       `json:"name"`
	Steps []funnelStep `json:"steps"`
}
type funnelReport struct {
	Days      int           `json:"days"`
	Observed  int           `json:"observed_accounts"`
	Generated string        `json:"generated"`
	Groups    []funnelGroup `json:"groups"`
	Events    []funnelStep  `json:"events"`
	Today     []funnelStep  `json:"today"`
	Scope     string        `json:"scope"`
}

var funnelGroups = []struct {
	name string
	ids  []int
}{
	{"시작·등록", []int{0, 4, 5, 1, 2, 3, 6}},
	{"전투 조작 습득", []int{6, 7, 8, 9, 10, 11, 13}},
	{"장비 성장", []int{14, 15}},
	{"성 건설", []int{16, 17, 18, 19}},
	{"초기 정착", []int{0, 6, 11, 20, 21, 22}},
	{"상점·결제", []int{23, 24, 25, -1}},
	{"모험 성장", []int{6, 22, 47, 48, 49, 50}},
	{"성 전체 확장", []int{16, 17, 18, 51}},
	{"거너 획득", []int{52, 29, 54}},
	{"부메랑헌터 획득", []int{53, 30, 55}},
	{"전투 진형 확장", []int{32, 33}},
	{"보스 레이드", []int{34, 35, 36}},
	{"실제 공성전", []int{37, 39}},
	{"연습 공성전", []int{37, 38}},
}

func makeFunnelReport(masks []uint64, paid []bool, days int, now time.Time) funnelReport {
	out := funnelReport{Days: days, Observed: len(masks), Generated: now.In(kstZone).Format(time.RFC3339), Scope: "계정의 최초 관측 이후 누적 도달. 선행 단계 교집합이며 순서·동일 세션을 검증하지 않음. 설치 수/세션 수가 아님. 결제 완료만 서버 purchase 원장. 오늘은 서버 수신일(KST), DAU/리텐션은 기존 KPI 참고."}
	for id, event := range funnelEvents {
		n := 0
		for _, m := range masks {
			if m&(uint64(1)<<id) != 0 {
				n++
			}
		}
		out.Events = append(out.Events, funnelStep{event.Key, event.Label, n, ratio(n, len(masks))})
	}
	for _, definition := range funnelGroups {
		group := funnelGroup{Name: definition.name}
		required := uint64(0)
		prior := 0
		for i, id := range definition.ids {
			key, label := "verified_purchase", "서버 검증 결제 완료"
			if id >= 0 {
				required |= uint64(1) << id
				key, label = funnelEvents[id].Key, funnelEvents[id].Label
			}
			n := 0
			for j, m := range masks {
				if m&required == required && (id >= 0 || (j < len(paid) && paid[j])) {
					n++
				}
			}
			rate := -1.
			if i > 0 && prior > 0 {
				rate = ratio(n, prior)
			}
			group.Steps = append(group.Steps, funnelStep{key, label, n, rate})
			prior = n
		}
		out.Groups = append(out.Groups, group)
	}
	return out
}
func (s *Store) loadFunnelReport(ctx context.Context, days int, now time.Time) (funnelReport, error) {
	// One bounded cohort query, not a query per event or per user. No identities leave the server.
	rows, err := s.db.QueryContext(ctx, `SELECT f.reached,EXISTS(SELECT 1 FROM purchase p WHERE p.user_id=f.user_id AND p.state='granted' AND p.platform IN ('android','ios') AND p.granted_at>=DATE_ADD(f.enrolled_at, INTERVAL TIMESTAMPDIFF(SECOND,UTC_TIMESTAMP(),NOW()) SECOND)) FROM funnel_account f WHERE f.enrolled_at>=?`, now.AddDate(0, 0, -days).UTC())
	if err != nil {
		return funnelReport{}, err
	}
	var masks []uint64
	var paid []bool
	for rows.Next() {
		var mask uint64
		var payer bool
		if err = rows.Scan(&mask, &payer); err != nil {
			rows.Close()
			return funnelReport{}, err
		}
		masks = append(masks, mask)
		paid = append(paid, payer)
	}
	err = rows.Err()
	rows.Close()
	if err != nil {
		return funnelReport{}, err
	}
	out := makeFunnelReport(masks, paid, days, now)
	columns := make([]string, len(funnelEvents))
	for i := range columns {
		columns[i] = fmt.Sprintf("COALESCE(SUM((reached & %d)<>0),0)", uint64(1)<<i)
	}
	counts := make([]int, len(funnelEvents))
	dest := make([]interface{}, len(counts))
	for i := range counts {
		dest[i] = &counts[i]
	}
	if err = s.db.QueryRowContext(ctx, `SELECT `+strings.Join(columns, ",")+` FROM funnel_day WHERE day=?`, kstDay(now)).Scan(dest...); err != nil {
		return funnelReport{}, err
	}
	for i, n := range counts {
		out.Today = append(out.Today, funnelStep{funnelEvents[i].Key, funnelEvents[i].Label, n, -1})
	}
	return out, nil
}

var funnelCache = struct {
	sync.Mutex
	owner *Store
	at    time.Time
	days  int
	data  []byte
}{}

func (s *server) handleFunnelReport(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	if !s.store.funnelReady() {
		http.Error(w, "apply migrations/021_funnel.sql", 503)
		return
	}
	days := 30
	if value := r.URL.Query().Get("days"); value != "" {
		var err error
		days, err = strconv.Atoi(value)
		if err != nil || (days != 1 && days != 7 && days != 30 && days != 90) {
			w.WriteHeader(400)
			return
		}
	}
	funnelCache.Lock()
	defer funnelCache.Unlock()
	now := time.Now()
	if funnelCache.owner != s.store || funnelCache.days != days || now.Sub(funnelCache.at) > time.Minute {
		ctx, cancel := context.WithTimeout(r.Context(), 5*time.Second)
		defer cancel()
		report, err := s.store.loadFunnelReport(ctx, days, now)
		if err != nil {
			w.WriteHeader(503)
			return
		}
		data, err := json.Marshal(report)
		if err != nil {
			w.WriteHeader(503)
			return
		}
		funnelCache.owner = s.store
		funnelCache.days = days
		funnelCache.at = now
		funnelCache.data = data
	}
	w.Header().Set("Cache-Control", "no-store")
	w.Header().Set("X-Robots-Tag", "noindex, nofollow")
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	_, _ = w.Write(funnelCache.data)
}
