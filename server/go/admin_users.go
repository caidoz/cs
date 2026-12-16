package main

import (
	"context"
	"log"
	"database/sql"
	_ "embed"
	"net/http"
	"strconv"
	"strings"
	"time"
)

// 운영 유저 목록. 최근에 들어온 순으로 계정을 나열하고, 줄을 누르면 CS 문의 조회
// 화면(/admin/user?code=...)이 그 유저의 상세를 연다. 목록에는 닉네임·진행·재화
// 요약만 있고, 소셜 식별값·영수증·기기 키는 나가지 않는다. 읽기 전용, KPI 인증.

//go:embed admin_users.html
var adminUsersPage []byte

const adminUsersPerPage = 50

type adminUserRow struct {
	Code        string `json:"code"`
	Nickname    string `json:"nickname"`
	HasSave     bool   `json:"has_save"`
	Level       int64  `json:"level"`
	Castle      int64  `json:"castle"`
	Stage       int64  `json:"stage"`
	Gold        int64  `json:"gold"`
	Coin        int64  `json:"coin"`
	CreatedAt   string `json:"created_at"`
	LastLoginAt string `json:"last_login_at"`
	Banned      bool   `json:"banned"`
	Deleting    bool   `json:"deleting"`
}

// 검색어를 WHERE 조각으로 바꾼다. CS 코드·숫자 번호는 정확히, 그 밖에는 닉네임 일부.
func adminUserFilter(q string) (string, []interface{}, bool) {
	q = strings.TrimSpace(q)
	if q == "" {
		return "", nil, true
	}
	up := strings.ToUpper(q)
	if strings.HasPrefix(up, "CS") {
		id, ok := supportCodeDecode(q)
		if !ok {
			return "", nil, false
		}
		return " WHERE a.user_id=?", []interface{}{id}, true
	}
	if n, err := strconv.ParseInt(q, 10, 64); err == nil && n > 0 && len(q) >= 6 {
		return " WHERE a.user_id=?", []interface{}{n}, true
	}
	esc := strings.NewReplacer(`\`, `\\`, `%`, `\%`, `_`, `\_`).Replace(q)
	return " WHERE p.nickname LIKE ?", []interface{}{"%" + esc + "%"}, true
}

func (s *server) handleAdminUsersPage(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	adminPageReply(w, adminUsersPage)
}

func (s *server) handleAdminUsersJSON(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodGet {
		w.WriteHeader(405)
		return
	}
	if !kpiAuthorized(w, r) {
		return
	}
	adminHeaders(w)
	if s.store == nil {
		w.WriteHeader(503)
		return
	}
	where, args, ok := adminUserFilter(r.URL.Query().Get("q"))
	if !ok {
		jsonReply(w, 400, map[string]interface{}{"error": "invalid_code"})
		return
	}
	page, _ := strconv.Atoi(r.URL.Query().Get("page"))
	if page < 1 {
		page = 1
	}
	if page > 100000 {
		page = 100000
	}
	ctx, cancel := context.WithTimeout(r.Context(), 5*time.Second)
	defer cancel()

	const from = ` FROM account a LEFT JOIN player p ON p.user_id=a.user_id`
	var total int64
	if err := s.store.db.QueryRowContext(ctx, `SELECT COUNT(*)`+from+where, args...).Scan(&total); err != nil {
		log.Printf("admin users count: %v", err)
		w.WriteHeader(503)
		return
	}
	rows, err := s.store.db.QueryContext(ctx,
		`SELECT a.user_id,a.created_at,a.last_login_at,a.banned_until,a.delete_at,
		 COALESCE(p.nickname,''),p.user_id IS NOT NULL,COALESCE(p.lv,0),COALESCE(p.castle,0),COALESCE(p.stage,0),COALESCE(p.gold,0),COALESCE(p.coin,0)`+
			from+where+` ORDER BY a.last_login_at IS NULL, a.last_login_at DESC, a.user_id DESC LIMIT ? OFFSET ?`,
		append(append([]interface{}{}, args...), adminUsersPerPage, (page-1)*adminUsersPerPage)...)
	if err != nil {
		log.Printf("admin users query: %v", err)
		w.WriteHeader(503)
		return
	}
	defer rows.Close()
	list := []adminUserRow{}
	now := time.Now()
	for rows.Next() {
		var id int64
		var created, login, banned, del sql.NullTime
		var u adminUserRow
		if err := rows.Scan(&id, &created, &login, &banned, &del, &u.Nickname, &u.HasSave, &u.Level, &u.Castle, &u.Stage, &u.Gold, &u.Coin); err != nil {
			log.Printf("admin users scan: %v", err)
			w.WriteHeader(503)
			return
		}
		u.Code = supportCodeEncode(id)
		u.CreatedAt, u.LastLoginAt = nullTime(created), nullTime(login)
		u.Banned = banned.Valid && banned.Time.After(now)
		u.Deleting = del.Valid
		list = append(list, u)
	}
	if rows.Err() != nil {
		w.WriteHeader(503)
		return
	}
	jsonReply(w, 200, map[string]interface{}{"total": total, "page": page, "per_page": adminUsersPerPage, "users": list})
}
