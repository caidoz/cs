package main

import (
	"context"
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
	"time"
)

func TestAdminReadOnlyRoutes(t *testing.T) {
	api := &server{}
	call := func(method, path string, auth bool) *httptest.ResponseRecorder {
		r := httptest.NewRequest(method, path, nil)
		if auth {
			r.SetBasicAuth("admin", "admin-page-test-only")
		}
		w := httptest.NewRecorder()
		api.handleAdmin(w, r)
		return w
	}
	t.Setenv("KPI_ADMIN_PASSWORD", "")
	if call("GET", "/admin", false).Code != 404 {
		t.Fatal("unconfigured admin exposed")
	}
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-page-test-only")
	if call("GET", "/admin", false).Code != 401 {
		t.Fatal("missing auth")
	}
	for _, path := range []string{"/admin", "/admin/"} {
		w := call("GET", path, true)
		if w.Code != 200 || !strings.Contains(w.Body.String(), "활동·리텐션") || !strings.Contains(w.Body.String(), "ARPPU") {
			t.Fatal(path, w.Code)
		}
		if !strings.Contains(w.Header().Get("Content-Security-Policy"), "script-src 'sha256-") || w.Header().Get("Cache-Control") != "no-store" {
			t.Fatal("page headers")
		}
	}
	if call("GET", "/admin/unregistered", true).Code != 404 || call("POST", "/admin", true).Code != 405 {
		t.Fatal("unexpected admin action")
	}
	// No schema is a setup state, never a fabricated zero-traffic measurement.
	r := httptest.NewRequest("GET", "/admin/status.json", nil)
	r.SetBasicAuth("admin", "admin-page-test-only")
	w := httptest.NewRecorder()
	api.handleAdminStatus(w, r)
	var d struct {
		Ready   bool   `json:"schema_ready"`
		Enabled bool   `json:"collection_enabled"`
		Last    string `json:"last_record_day"`
	}
	if json.Unmarshal(w.Body.Bytes(), &d) != nil || w.Code != 200 || d.Ready || d.Enabled || d.Last != "" {
		t.Fatal(w.Code, w.Body.String())
	}
}
func TestAdminSQL(t *testing.T) {
	st := nicknameTestStore(t)
	user := tempAccount(t, st)
	api := &server{store: st}
	now := time.Now()
	t.Setenv("KPI_ADMIN_PASSWORD", "admin-sql-test-only")
	if err := st.acceptFunnel(context.Background(), user, 1, 1, now); err != nil {
		t.Fatal(err)
	}
	call := func(path string, handler http.HandlerFunc) *httptest.ResponseRecorder {
		r := httptest.NewRequest("GET", path, nil)
		r.SetBasicAuth("admin", "admin-sql-test-only")
		w := httptest.NewRecorder()
		handler(w, r)
		return w
	}
	w := call("/admin/status.json", api.handleAdminStatus)
	var d struct {
		Ready   bool   `json:"schema_ready"`
		Enabled bool   `json:"collection_enabled"`
		Last    string `json:"last_record_day"`
	}
	if json.Unmarshal(w.Body.Bytes(), &d) != nil || w.Code != 200 || !d.Ready || !d.Enabled || d.Last != kstDay(now) {
		t.Fatal(w.Code, w.Body.String())
	}
	t.Setenv("FUNNEL_DISABLED", "1")
	w = call("/admin/status.json", api.handleAdminStatus)
	if json.Unmarshal(w.Body.Bytes(), &d) != nil || d.Enabled || !d.Ready || d.Last != kstDay(now) {
		t.Fatal("disabled collection lost historical state")
	}
	first := call("/admin/kpi.json", api.handleKPIJSON)
	if first.Code != 200 {
		t.Fatal(first.Code, first.Body.String())
	}
	tempAccount(t, st)
	cached := call("/admin/kpi.json", api.handleKPIJSON)
	if first.Body.String() != cached.Body.String() {
		t.Fatal("KPI did not use its 60-second cache")
	}
	kpiReportCache.Lock()
	kpiReportCache.at = time.Time{}
	kpiReportCache.Unlock()
	fresh := call("/admin/kpi.json", api.handleKPIJSON)
	var a, b KPIReport
	if json.Unmarshal(first.Body.Bytes(), &a) != nil || json.Unmarshal(fresh.Body.Bytes(), &b) != nil || b.TotalAccounts != a.TotalAccounts+1 {
		t.Fatal("cache expiry did not reload", fresh.Code)
	}
}
