package main

import (
	"net/http"
	"net/http/httptest"
	"testing"
	"time"
)

func TestBuildKPIRetentionAndRevenue(t *testing.T) {
	now := time.Date(2026, 12, 20, 12, 0, 0, 0, kstZone)
	raw := kpiRaw{
		Today:        "2026-12-20",
		TotalAccount: 120,
		NewUsers:     map[string]int{"2026-12-10": 100, "2026-12-19": 20},
		Returned: map[string]map[int]int{
			"2026-12-10": {1: 40, 3: 30, 7: 20},
			"2026-12-19": {1: 5},
		},
		DAU:         map[string]int{"2026-12-20": 50, "2026-12-19": 40},
		Purchases:   map[string]map[string]int{"2026-12-20": {"coin_01": 3, "grid_32": 1}, "2026-12-19": {"mystery": 1}},
		DayPayers:   map[string]int{"2026-12-20": 3},
		ActiveWin:   map[int]int{7: 80, 30: 110},
		PayersWin:   map[int]int{7: 4, 30: 6, 0: 8},
		AllProducts: map[string]int{"coin_01": 10, "starter": 2},
	}

	rep := buildKPI(raw, now)
	byDay := map[int]KPIRetention{}

	for _, r := range rep.Retention {
		byDay[r.Day] = r
	}

	// D1: 2026-12-19 코호트의 D1 날짜는 오늘(12-20)이라 아직 끝나지 않았다 → 제외.
	if r := byDay[1]; r.Base != 100 || r.Rate != 0.40 {
		t.Fatalf("D1 = %+v", r)
	}
	if r := byDay[7]; r.Base != 100 || r.Rate != 0.20 {
		t.Fatalf("D7 = %+v", r)
	}
	if r := byDay[14]; r.Rate != -1 {
		t.Fatalf("D14 는 측정 불가여야 한다: %+v", r)
	}

	// 오늘 매출 = 3×1100 + 19900.
	last := rep.Daily[len(rep.Daily)-1]
	if last.Revenue != 3*1100+19900 || last.Orders != 4 || last.ARPDAU != float64(last.Revenue)/50 {
		t.Fatalf("오늘 = %+v", last)
	}

	w7 := rep.Windows[0]
	if w7.Revenue != 3*1100+19900 || w7.Active != 80 || w7.Payers != 4 {
		t.Fatalf("7일 = %+v", w7)
	}
	if w7.ARPPU != float64(w7.Revenue)/4 || w7.Conversion != 4.0/80 {
		t.Fatalf("7일 비율 = %+v", w7)
	}

	all := rep.Windows[2]
	if all.Revenue != 10*1100+2*1100 || all.Active != 120 || all.ARPU != float64(all.Revenue)/120 {
		t.Fatalf("전체 = %+v", all)
	}

	if len(rep.UnpricedItems) != 1 || rep.UnpricedItems[0] != "mystery" {
		t.Fatalf("가격표에 없는 상품을 알려야 한다: %v", rep.UnpricedItems)
	}
}

func TestBuildKPIEmptyIsSafe(t *testing.T) {
	rep := buildKPI(kpiRaw{Today: "2026-12-20", NewUsers: map[string]int{}, Returned: map[string]map[int]int{},
		DAU: map[string]int{}, Purchases: map[string]map[string]int{}, DayPayers: map[string]int{},
		ActiveWin: map[int]int{}, PayersWin: map[int]int{}, AllProducts: map[string]int{}}, time.Now())

	for _, w := range rep.Windows {
		if w.ARPU != 0 || w.ARPPU != 0 || w.Conversion != 0 {
			t.Fatalf("0 으로 나누면 안 된다: %+v", w)
		}
	}
}

func TestKPIAuth(t *testing.T) {
	s := &server{}
	call := func(setup func(*http.Request)) int {
		rec := httptest.NewRecorder()
		req := httptest.NewRequest(http.MethodGet, "/admin/kpi", nil)

		if setup != nil {
			setup(req)
		}

		s.handleKPI(rec, req)

		return rec.Code
	}

	t.Setenv("KPI_ADMIN_PASSWORD", "")

	if c := call(nil); c != http.StatusNotFound {
		t.Fatalf("비밀번호가 없으면 404, got %d", c)
	}

	t.Setenv("KPI_ADMIN_PASSWORD", "short")

	if c := call(nil); c != http.StatusNotFound {
		t.Fatalf("짧은 비밀번호는 거부, got %d", c)
	}

	t.Setenv("KPI_ADMIN_PASSWORD", "correct-horse-battery")

	if c := call(nil); c != http.StatusUnauthorized {
		t.Fatalf("인증 없으면 401, got %d", c)
	}

	if c := call(func(r *http.Request) { r.SetBasicAuth("admin", "wrong-password-xx") }); c != http.StatusUnauthorized {
		t.Fatalf("틀린 비밀번호는 401, got %d", c)
	}

	if c := call(func(r *http.Request) { r.SetBasicAuth("admin", "correct-horse-battery") }); c != http.StatusOK {
		t.Fatalf("맞으면 200, got %d", c)
	}
}
