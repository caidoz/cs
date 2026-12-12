package main

import (
	"bytes"
	"context"
	"crypto/sha256"
	"encoding/base64"
	"net/http"
	"os"
	"time"
)

func adminCSP() string {
	page := bytes.ReplaceAll(kpiPage, []byte("\r\n"), []byte("\n"))
	start := bytes.Index(page, []byte("<script>"))
	end := bytes.Index(page, []byte("</script>"))
	scriptPolicy := "'none'"
	if start >= 0 && end > start {
		sum := sha256.Sum256(page[start+len("<script>") : end])
		scriptPolicy = "'sha256-" + base64.StdEncoding.EncodeToString(sum[:]) + "'"
	}
	return "default-src 'none'; script-src " + scriptPolicy + "; connect-src 'self'; style-src 'unsafe-inline'; img-src 'self' data:; base-uri 'none'; frame-ancestors 'none'; form-action 'none'"
}

// Read-only admin routes share the existing KPI authentication. No new credentials.
func (s *server) handleAdmin(w http.ResponseWriter, r *http.Request) {
	if r.URL.Path != "/admin" && r.URL.Path != "/admin/" {
		http.NotFound(w, r)
		return
	}
	s.handleKPI(w, r)
}
func (s *server) handleAdminStatus(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	ready := s.store != nil && s.store.funnelReady()
	last := ""
	if ready {
		ctx, cancel := context.WithTimeout(r.Context(), 2*time.Second)
		defer cancel()
		// MAX(day) uses ix_funnel_day, rather than scanning every account for a timestamp.
		if err := s.store.db.QueryRowContext(ctx, `SELECT COALESCE(DATE_FORMAT(MAX(day),'%Y-%m-%d'),'') FROM funnel_day`).Scan(&last); err != nil {
			w.WriteHeader(503)
			return
		}
	}
	w.Header().Set("Cache-Control", "no-store")
	w.Header().Set("X-Robots-Tag", "noindex, nofollow")
	jsonReply(w, 200, map[string]interface{}{"schema_ready": ready, "collection_enabled": ready && os.Getenv("FUNNEL_DISABLED") != "1", "last_record_day": last, "generated": time.Now().In(kstZone).Format(time.RFC3339), "report_cache_seconds": 60, "daily_retention_days": 90, "events": len(funnelEvents), "timezone": "Asia/Seoul"})
}
