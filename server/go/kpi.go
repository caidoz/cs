// 운영 지표(KPI) 페이지.
//
// 외부 분석 SDK 없이 서버가 이미 가진 데이터로 만든다. 접속 기록은
// account_activity(계정 × 날짜 1줄), 매출은 purchase 원장이다. 날짜는 모두 KST.
//
// 정의
//   - 신규(코호트): 계정의 첫 활동일. 리텐션 Dn = 코호트 중 첫날+n일에 다시 접속한 비율.
//     그날이 아직 끝나지 않았으면(오늘 포함) 계산하지 않는다.
//   - DAU/WAU/MAU: 해당 기간에 접속한 서로 다른 계정 수.
//   - 매출: granted 인 android/ios 결제의 정가(KRW) 합. 스토어 수수료·부가세·환율 전이다.
//   - ARPU = 매출 ÷ 기간 활성 계정, ARPPU = 매출 ÷ 결제 계정, 전환율 = 결제 계정 ÷ 활성 계정.
//     "전체"는 활성 대신 누적 가입 계정으로 나눈다.
//
// 접근: 환경 변수 KPI_ADMIN_PASSWORD(12자 이상)가 있을 때만 열리고, HTTP Basic
// 인증(아이디 admin)이다. 없으면 404.
package main

import (
	"context"
	"crypto/sha256"
	"crypto/subtle"
	_ "embed"
	"encoding/json"
	"fmt"
	"log"
	"net/http"
	"os"
	"sort"
	"sync"
	"time"
)

//go:embed kpi.html
var kpiPage []byte

var kstZone = time.FixedZone("KST", 9*3600)

func kstDay(t time.Time) string { return t.In(kstZone).Format("2006-01-02") }

// 상품 정가(KRW). docs/store/play_products_*.csv 와 같아야 한다.
var kpiPriceKRW = map[string]int64{
	"coin_01": 1100, "coin_02": 2200, "coin_03": 5500, "coin_04": 22000,
	"coin_05": 55000, "coin_06": 110000, "coin_07": 11000,
	"starter":        1100,
	"pass_adventure": 9900, "pass_collection": 14900, "pass_boss": 19900,
	"growth_robin": 14900, "growth_diana": 14900, "growth_maxx": 14900,
	"grid": 19900,
	"grid_32": 19900,
}

var kpiRetentionDays = []int{1, 3, 7, 14, 30}

const kpiKSTExpr = `DATE(DATE_ADD(%s, INTERVAL (32400 - TIMESTAMPDIFF(SECOND, UTC_TIMESTAMP(), NOW())) SECOND))`

// touchActivity 는 오늘(KST) 접속했다고 적는다. 실패해도 로그인은 막지 않는다.
func (s *Store) touchActivity(ctx context.Context, userID int64) {
	if _, err := s.db.ExecContext(ctx,
		`INSERT IGNORE INTO account_activity(user_id,day) VALUES(?,?)`,
		userID, kstDay(time.Now())); err != nil {
		log.Printf("activity: user=%d %v", userID, err)
	}
}

// kpiRaw 는 DB 에서 읽은 집계 그대로다. 계산은 buildKPI 가 한다.
type kpiRaw struct {
	Today        string
	TotalAccount int
	NewUsers     map[string]int         // 첫 활동일 -> 가입 수
	Returned     map[string]map[int]int // 첫 활동일 -> n -> n일 뒤 접속한 수
	DAU          map[string]int
	Purchases    map[string]map[string]int // 날짜 -> 상품 -> 건수
	DayPayers    map[string]int
	ActiveWin    map[int]int // 7, 30 -> 서로 다른 활성 계정
	PayersWin    map[int]int // 7, 30, 0(전체) -> 결제 계정
	AllProducts  map[string]int
}

type KPIRetention struct {
	Day  int     `json:"day"`
	Rate float64 `json:"rate"` // -1 이면 아직 측정 불가
	Base int     `json:"base"` // 분모(측정 가능한 코호트의 가입 수)
}

type KPIWindow struct {
	Label      string  `json:"label"`
	Active     int     `json:"active"`
	Payers     int     `json:"payers"`
	Revenue    int64   `json:"revenue"`
	ARPU       float64 `json:"arpu"`
	ARPPU      float64 `json:"arppu"`
	Conversion float64 `json:"conversion"`
}

type KPIDay struct {
	Day     string  `json:"day"`
	New     int     `json:"new"`
	DAU     int     `json:"dau"`
	Payers  int     `json:"payers"`
	Orders  int     `json:"orders"`
	Revenue int64   `json:"revenue"`
	ARPDAU  float64 `json:"arpdau"`
}

type KPICohort struct {
	Day  string    `json:"day"`
	Size int       `json:"size"`
	Ret  []float64 `json:"ret"` // kpiRetentionDays 순서. -1 이면 측정 불가
}

type KPIReport struct {
	Generated     string         `json:"generated"`
	Today         string         `json:"today"`
	TotalAccounts int            `json:"total_accounts"`
	DAU           int            `json:"dau"`
	WAU           int            `json:"wau"`
	MAU           int            `json:"mau"`
	Retention     []KPIRetention `json:"retention"`
	RetentionDays []int          `json:"retention_days"`
	Windows       []KPIWindow    `json:"windows"`
	Daily         []KPIDay       `json:"daily"`
	Cohorts       []KPICohort    `json:"cohorts"`
	UnpricedItems []string       `json:"unpriced_products"`
}

func parseDay(s string) time.Time {
	t, _ := time.ParseInLocation("2006-01-02", s, kstZone)
	return t
}

func addDays(s string, n int) string { return parseDay(s).AddDate(0, 0, n).Format("2006-01-02") }

func ratio(a, b int) float64 {
	if b <= 0 {
		return 0
	}
	return float64(a) / float64(b)
}

func revenueOf(p map[string]int, unpriced map[string]bool) (rev int64, orders int) {
	for id, n := range p {
		price, ok := kpiPriceKRW[id]
		if !ok {
			unpriced[id] = true
		}
		rev += price * int64(n)
		orders += n
	}
	return
}

// buildKPI 는 순수 계산이다. DB 를 몰라서 시험할 수 있다.
func buildKPI(raw kpiRaw, now time.Time) KPIReport {
	rep := KPIReport{
		Generated:     now.In(kstZone).Format("2006-01-02 15:04:05"),
		Today:         raw.Today,
		TotalAccounts: raw.TotalAccount,
		DAU:           raw.DAU[raw.Today],
		WAU:           raw.ActiveWin[7],
		MAU:           raw.ActiveWin[30],
		RetentionDays: kpiRetentionDays,
	}
	unpriced := map[string]bool{}

	// 일별(최근 30일)
	for i := 29; i >= 0; i-- {
		d := addDays(raw.Today, -i)
		rev, orders := revenueOf(raw.Purchases[d], unpriced)
		row := KPIDay{Day: d, New: raw.NewUsers[d], DAU: raw.DAU[d], Payers: raw.DayPayers[d],
			Orders: orders, Revenue: rev}
		if row.DAU > 0 {
			row.ARPDAU = float64(rev) / float64(row.DAU)
		}
		rep.Daily = append(rep.Daily, row)
	}

	// 코호트(최근 30개 가입일)와 전체 리텐션(최근 90일 코호트 중 측정 가능한 것)
	sums := map[int][2]int{} // n -> {returned, base}
	for i := 0; i < 90; i++ {
		d0 := addDays(raw.Today, -i)
		size := raw.NewUsers[d0]
		if size == 0 {
			continue
		}
		for _, n := range kpiRetentionDays {
			if addDays(d0, n) >= raw.Today {
				continue
			}
			v := sums[n]
			v[0] += raw.Returned[d0][n]
			v[1] += size
			sums[n] = v
		}
	}
	for _, n := range kpiRetentionDays {
		r := KPIRetention{Day: n, Rate: -1}
		if v := sums[n]; v[1] > 0 {
			r.Rate = float64(v[0]) / float64(v[1])
			r.Base = v[1]
		}
		rep.Retention = append(rep.Retention, r)
	}
	for i := 0; i < 30; i++ {
		d0 := addDays(raw.Today, -i)
		size := raw.NewUsers[d0]
		if size == 0 {
			continue
		}
		c := KPICohort{Day: d0, Size: size}
		for _, n := range kpiRetentionDays {
			if addDays(d0, n) >= raw.Today {
				c.Ret = append(c.Ret, -1)
			} else {
				c.Ret = append(c.Ret, ratio(raw.Returned[d0][n], size))
			}
		}
		rep.Cohorts = append(rep.Cohorts, c)
	}

	// 기간별 ARPU/ARPPU
	for _, w := range []struct {
		label string
		days  int
	}{{"최근 7일", 7}, {"최근 30일", 30}, {"전체", 0}} {
		win := KPIWindow{Label: w.label, Payers: raw.PayersWin[w.days]}
		if w.days > 0 {
			win.Active = raw.ActiveWin[w.days]
			total := map[string]int{}
			for i := 0; i < w.days; i++ {
				for id, n := range raw.Purchases[addDays(raw.Today, -i)] {
					total[id] += n
				}
			}
			win.Revenue, _ = revenueOf(total, unpriced)
		} else {
			win.Active = raw.TotalAccount
			win.Revenue, _ = revenueOf(raw.AllProducts, unpriced)
		}
		if win.Active > 0 {
			win.ARPU = float64(win.Revenue) / float64(win.Active)
			win.Conversion = float64(win.Payers) / float64(win.Active)
		}
		if win.Payers > 0 {
			win.ARPPU = float64(win.Revenue) / float64(win.Payers)
		}
		rep.Windows = append(rep.Windows, win)
	}

	for id := range unpriced {
		rep.UnpricedItems = append(rep.UnpricedItems, id)
	}
	sort.Strings(rep.UnpricedItems)

	return rep
}

func (s *Store) loadKPIRaw(ctx context.Context, now time.Time) (kpiRaw, error) {
	today := kstDay(now)
	raw := kpiRaw{
		Today:       today,
		NewUsers:    map[string]int{},
		Returned:    map[string]map[int]int{},
		DAU:         map[string]int{},
		Purchases:   map[string]map[string]int{},
		DayPayers:   map[string]int{},
		ActiveWin:   map[int]int{},
		PayersWin:   map[int]int{},
		AllProducts: map[string]int{},
	}
	since120 := addDays(today, -120)
	grantedDay := fmt.Sprintf(kpiKSTExpr, "p.granted_at")
	realStore := `p.state='granted' AND p.platform IN ('android','ios')`

	if err := s.db.QueryRowContext(ctx, `SELECT COUNT(*) FROM account`).Scan(&raw.TotalAccount); err != nil {
		return raw, err
	}

	// 코호트: 첫 활동일별 가입 수, 그리고 n일 뒤 접속 수.
	rows, err := s.db.QueryContext(ctx, `
		SELECT DATE_FORMAT(f.d0,'%Y-%m-%d'), COUNT(*) FROM
		  (SELECT user_id, MIN(day) d0 FROM account_activity GROUP BY user_id) f
		 WHERE f.d0 >= ? GROUP BY f.d0`, since120)
	if err != nil {
		return raw, err
	}
	for rows.Next() {
		var d string
		var n int
		if err := rows.Scan(&d, &n); err != nil {
			rows.Close()
			return raw, err
		}
		raw.NewUsers[d] = n
	}
	rows.Close()

	rows, err = s.db.QueryContext(ctx, `
		SELECT DATE_FORMAT(f.d0,'%Y-%m-%d'), DATEDIFF(a.day, f.d0), COUNT(*) FROM
		  (SELECT user_id, MIN(day) d0 FROM account_activity GROUP BY user_id) f
		  JOIN account_activity a ON a.user_id = f.user_id
		 WHERE f.d0 >= ? AND DATEDIFF(a.day, f.d0) IN (1,3,7,14,30)
		 GROUP BY f.d0, DATEDIFF(a.day, f.d0)`, since120)
	if err != nil {
		return raw, err
	}
	for rows.Next() {
		var d string
		var n, c int
		if err := rows.Scan(&d, &n, &c); err != nil {
			rows.Close()
			return raw, err
		}
		if raw.Returned[d] == nil {
			raw.Returned[d] = map[int]int{}
		}
		raw.Returned[d][n] = c
	}
	rows.Close()

	rows, err = s.db.QueryContext(ctx,
		`SELECT DATE_FORMAT(day,'%Y-%m-%d'), COUNT(*) FROM account_activity WHERE day >= ? GROUP BY day`,
		addDays(today, -31))
	if err != nil {
		return raw, err
	}
	for rows.Next() {
		var d string
		var n int
		if err := rows.Scan(&d, &n); err != nil {
			rows.Close()
			return raw, err
		}
		raw.DAU[d] = n
	}
	rows.Close()

	for _, w := range []int{7, 30} {
		var active, payers int

		if err := s.db.QueryRowContext(ctx,
			`SELECT COUNT(DISTINCT user_id) FROM account_activity WHERE day > ?`,
			addDays(today, -w)).Scan(&active); err != nil {
			return raw, err
		}
		if err := s.db.QueryRowContext(ctx,
			`SELECT COUNT(DISTINCT p.user_id) FROM purchase p WHERE `+realStore+` AND `+grantedDay+` > ?`,
			addDays(today, -w)).Scan(&payers); err != nil {
			return raw, err
		}

		raw.ActiveWin[w] = active
		raw.PayersWin[w] = payers
	}

	var allPayers int

	if err := s.db.QueryRowContext(ctx,
		`SELECT COUNT(DISTINCT p.user_id) FROM purchase p WHERE `+realStore).Scan(&allPayers); err != nil {
		return raw, err
	}

	raw.PayersWin[0] = allPayers

	rows, err = s.db.QueryContext(ctx, `
		SELECT DATE_FORMAT(`+grantedDay+`,'%Y-%m-%d'), p.product_id, COUNT(*) FROM purchase p
		 WHERE `+realStore+` AND `+grantedDay+` >= ? GROUP BY 1, 2`, addDays(today, -31))
	if err != nil {
		return raw, err
	}
	for rows.Next() {
		var d, id string
		var n int
		if err := rows.Scan(&d, &id, &n); err != nil {
			rows.Close()
			return raw, err
		}
		if raw.Purchases[d] == nil {
			raw.Purchases[d] = map[string]int{}
		}
		raw.Purchases[d][id] = n
	}
	rows.Close()

	rows, err = s.db.QueryContext(ctx, `
		SELECT DATE_FORMAT(`+grantedDay+`,'%Y-%m-%d'), COUNT(DISTINCT p.user_id) FROM purchase p
		 WHERE `+realStore+` AND `+grantedDay+` >= ? GROUP BY 1`, addDays(today, -31))
	if err != nil {
		return raw, err
	}
	for rows.Next() {
		var d string
		var n int
		if err := rows.Scan(&d, &n); err != nil {
			rows.Close()
			return raw, err
		}
		raw.DayPayers[d] = n
	}
	rows.Close()

	rows, err = s.db.QueryContext(ctx,
		`SELECT p.product_id, COUNT(*) FROM purchase p WHERE `+realStore+` GROUP BY p.product_id`)
	if err != nil {
		return raw, err
	}
	for rows.Next() {
		var id string
		var n int
		if err := rows.Scan(&id, &n); err != nil {
			rows.Close()
			return raw, err
		}
		raw.AllProducts[id] = n
	}
	rows.Close()

	return raw, nil
}

// kpiAuthorized 는 Basic 인증을 본다. 비밀번호가 설정되지 않았으면 페이지 자체가 없다.
func kpiAuthorized(w http.ResponseWriter, r *http.Request) bool {
	pw := os.Getenv("KPI_ADMIN_PASSWORD")

	if len(pw) < 12 {
		http.NotFound(w, r)
		return false
	}

	user, got, ok := r.BasicAuth()
	a := sha256.Sum256([]byte(got))
	b := sha256.Sum256([]byte(pw))
	good := ok && user == "admin" && subtle.ConstantTimeCompare(a[:], b[:]) == 1

	if !good {
		time.Sleep(500 * time.Millisecond) // 무차별 대입을 늦춘다
		w.Header().Set("WWW-Authenticate", `Basic realm="kpi", charset="UTF-8"`)
		http.Error(w, "인증이 필요합니다", http.StatusUnauthorized)
		return false
	}

	return true
}

func (s *server) handleKPI(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(http.StatusMethodNotAllowed)
		return
	}

	if !kpiAuthorized(w, r) {
		return
	}

	w.Header().Set("Cache-Control", "no-store")
	w.Header().Set("X-Robots-Tag", "noindex, nofollow")
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.Header().Set("X-Content-Type-Options", "nosniff")
	w.Header().Set("Referrer-Policy", "no-referrer")
	w.Header().Set("Content-Security-Policy", adminCSP())
	_, _ = w.Write(kpiPage)
}

func (s *server) handleKPIJSON(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(http.StatusMethodNotAllowed)
		return
	}

	if !kpiAuthorized(w, r) {
		return
	}

	kpiReportCache.Lock()
	defer kpiReportCache.Unlock()
	now := time.Now()
	if kpiReportCache.owner != s.store || now.Sub(kpiReportCache.at) > time.Minute {
		ctx, cancel := context.WithTimeout(r.Context(), 5*time.Second)
		defer cancel()
		raw, err := s.store.loadKPIRaw(ctx, now)
		if err != nil {
			log.Printf("kpi: %v", err)
			http.Error(w, "집계를 못 했다", 503)
			return
		}
		data, err := json.Marshal(buildKPI(raw, now))
		if err != nil {
			w.WriteHeader(503)
			return
		}
		kpiReportCache.owner = s.store
		kpiReportCache.at = now
		kpiReportCache.data = data
	}

	w.Header().Set("Cache-Control", "no-store")
	w.Header().Set("X-Robots-Tag", "noindex, nofollow")
	w.Header().Set("Content-Type", "application/json; charset=utf-8")
	_, _ = w.Write(kpiReportCache.data)
}

var kpiReportCache = struct {
	sync.Mutex
	owner *Store
	at    time.Time
	data  []byte
}{}
