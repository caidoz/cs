package main

import (
	"context"
	"database/sql"
	"errors"
	"fmt"
	"github.com/go-sql-driver/mysql"
	"log"
	"math"
	"net/http"
	"strconv"
	"strings"
	"time"
)

const socialDailyLimit = 10
const socialGuildLimit = 50
const socialGiftGold = 50
const socialGiftEnergy = 1
const socialHelpCooldown = int64(8 * 3600)
const socialHelpSlots = 5
const socialPageSize = 20

type socialError string

func (e socialError) Error() string { return string(e) }
func socialDuplicate(err error) bool {
	var m *mysql.MySQLError
	return errors.As(err, &m) && m.Number == 1062
}
func socialDay(now int64) int64  { return (now + 9*3600) / 86400 }
func socialCode(id int64) string { return "CS" + strings.ToUpper(strconv.FormatInt(id, 36)) }
func socialCodeID(s string) int64 {
	if !strings.HasPrefix(strings.ToUpper(s), "CS") {
		return 0
	}
	v, _ := strconv.ParseInt(s[2:], 36, 64)
	if v < 1 {
		return 0
	}
	return v
}

type socialOperation struct {
	Action   string `json:"action"`
	Target   int64  `json:"target"`
	ID       int64  `json:"id"`
	Text     string `json:"text"`
	Scope    string `json:"scope"`
	Cursor   int64  `json:"cursor"`
	Revision int64  `json:"revision"`
}
type socialPerson struct {
	Picture string `json:"picture,omitempty"`
	ID      int64  `json:"id"`
	Name    string `json:"name"`
	Code    string `json:"code"`
	Castle  int    `json:"castle"`
	Level   int    `json:"level"`
	Rank    int    `json:"rank"`
	Status  string `json:"status,omitempty"`
	Sent    bool   `json:"sent"`
	Leader  bool   `json:"leader"`
}
type socialGift struct {
	ID      int64  `json:"id"`
	Sender  int64  `json:"sender"`
	Name    string `json:"name"`
	Gold    int    `json:"gold"`
	Energy  int    `json:"energy"`
	Claimed int64  `json:"claimed"`
}
type socialGuild struct {
	ID      int64  `json:"id"`
	Name    string `json:"name"`
	Leader  int64  `json:"leader"`
	Members int    `json:"members"`
	Score   int64  `json:"score"`
}
type socialHelp struct {
	ID      int64  `json:"id"`
	User    int64  `json:"user"`
	Name    string `json:"name"`
	Given   int    `json:"given"`
	Helped  bool   `json:"helped"`
	Expires int64  `json:"expires"`
}

const socialNoBlock = ` NOT EXISTS(SELECT 1 FROM player_block bl WHERE (bl.user_id=? AND bl.target_id=p.user_id) OR (bl.target_id=? AND bl.user_id=p.user_id)) `

func socialLockPlayers(ctx context.Context, tx *sql.Tx, user, target int64) error {
	rows, err := tx.QueryContext(ctx, `SELECT user_id FROM player WHERE user_id IN(?,?) ORDER BY user_id FOR UPDATE`, user, target)
	if err != nil {
		return err
	}
	defer rows.Close()
	n := 0
	for rows.Next() {
		var id int64
		if err = rows.Scan(&id); err != nil {
			return err
		}
		n++
	}
	if err = rows.Err(); err != nil {
		return err
	}
	wanted := 1
	if target > 0 && target != user {
		wanted = 2
	}
	if n != wanted {
		return socialError("not_found")
	}
	return nil
}
func socialBlocked(ctx context.Context, tx *sql.Tx, a, b int64) error {
	var n int
	if err := tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM player_block WHERE (user_id=? AND target_id=?) OR (user_id=? AND target_id=?)`, a, b, b, a).Scan(&n); err != nil {
		return err
	}
	if n > 0 {
		return socialError("blocked")
	}
	return nil
}
func socialMember(ctx context.Context, tx *sql.Tx, user int64) (int64, error) {
	var id int64
	err := tx.QueryRowContext(ctx, `SELECT guild_id FROM social_guild_member WHERE user_id=?`, user).Scan(&id)
	if errors.Is(err, sql.ErrNoRows) {
		return 0, nil
	}
	return id, err
}
func socialLeader(ctx context.Context, tx *sql.Tx, guild int64) (int64, error) {
	var leader sql.NullInt64
	if err := tx.QueryRowContext(ctx, `SELECT leader_id FROM social_guild WHERE id=? FOR UPDATE`, guild).Scan(&leader); errors.Is(err, sql.ErrNoRows) {
		return 0, socialError("not_found")
	} else if err != nil {
		return 0, err
	}
	var exists int
	if leader.Valid {
		if err := tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_guild_member WHERE guild_id=? AND user_id=?`, guild, leader.Int64).Scan(&exists); err != nil {
			return 0, err
		}
		if exists > 0 {
			return leader.Int64, nil
		}
	}
	var next int64
	err := tx.QueryRowContext(ctx, `SELECT user_id FROM social_guild_member WHERE guild_id=? ORDER BY joined_at,user_id LIMIT 1`, guild).Scan(&next)
	if errors.Is(err, sql.ErrNoRows) {
		return 0, nil
	}
	if err != nil {
		return 0, err
	}
	_, err = tx.ExecContext(ctx, `UPDATE social_guild SET leader_id=? WHERE id=?`, next, guild)
	return next, err
}

func (s *Store) socialMutate(ctx context.Context, user int64, r socialOperation, now int64) error {
	if r.Action == "guild_join" && r.ID <= 0 {
		return socialError("invalid_target")
	}
	// Membership is read before waiting for the guild/player locks. Under
	// REPEATABLE READ that establishes a stale snapshot for later quota reads,
	// even after a concurrent donor commits. Locks serialize mutations; read
	// committed makes their subsequent counts observe that committed result.
	tx, err := s.db.BeginTx(ctx, &sql.TxOptions{Isolation: sql.LevelReadCommitted})
	if err != nil {
		return err
	}
	defer tx.Rollback()
	target, guild, leader := r.Target, int64(0), int64(0)
	switch r.Action {
	case "guild_join":
		guild = r.ID
	case "guild_leave", "guild_kick", "guild_leader", "help_request", "help_give":
		guild, err = socialMember(ctx, tx, user)
		if err != nil {
			return err
		}
		if guild == 0 {
			return socialError("not_in_guild")
		}
	}
	if guild > 0 {
		leader, err = socialLeader(ctx, tx, guild)
		if err != nil {
			return err
		}
		if r.Action == "guild_join" && leader > 0 {
			if err = socialBlocked(ctx, tx, user, leader); err != nil {
				return err
			}
		}
	}
	if r.Action == "claim" {
		if err = tx.QueryRowContext(ctx, `SELECT sender FROM social_gift WHERE id=? AND receiver=?`, r.ID, user).Scan(&target); errors.Is(err, sql.ErrNoRows) {
			return socialError("not_found")
		} else if err != nil {
			return err
		}
	}
	if r.Action == "help_give" {
		var requestGuild, expires int64
		if err = tx.QueryRowContext(ctx, `SELECT user_id,guild_id,expires_at FROM social_help_request WHERE id=? FOR UPDATE`, r.ID).Scan(&target, &requestGuild, &expires); err != nil {
			return socialError("not_found")
		}
		if requestGuild != guild || expires <= now {
			return socialError("expired")
		}
	}
	if err = socialLockPlayers(ctx, tx, user, target); err != nil {
		return err
	}
	if target > 0 && target != user {
		if err = socialBlocked(ctx, tx, user, target); err != nil && r.Action != "unblock" && r.Action != "block" && r.Action != "report" && r.Action != "claim" && r.Action != "guild_kick" {
			return err
		}
	}
	if guild > 0 && r.Action != "guild_join" {
		actual, e := socialMember(ctx, tx, user)
		if e != nil {
			return e
		}
		if actual != guild {
			return socialError("not_in_guild")
		}
	}
	var name string
	if err = tx.QueryRowContext(ctx, `SELECT nickname FROM player WHERE user_id=?`, user).Scan(&name); err != nil {
		return err
	}
	if name == "" {
		return socialError("need_nickname")
	}
	day := socialDay(now)
	if _, err = tx.ExecContext(ctx, `INSERT IGNORE INTO social_daily(user_id,day) VALUES(?,?)`, user, day); err != nil {
		return err
	}
	var sent, received, requests int
	if err = tx.QueryRowContext(ctx, `SELECT sent,received,requests_sent FROM social_daily WHERE user_id=? AND day=?`, user, day).Scan(&sent, &received, &requests); err != nil {
		return err
	}
	a, b := user, target
	if a > b {
		a, b = b, a
	}
	switch r.Action {
	case "friend_request", "friend_accept", "friend_decline", "friend_cancel", "friend_remove":
		if target <= 0 || target == user {
			return socialError("invalid_target")
		}
		var requester int64
		var accepted int
		found := true
		err = tx.QueryRowContext(ctx, `SELECT requested_by,accepted FROM social_friend WHERE a=? AND b=? FOR UPDATE`, a, b).Scan(&requester, &accepted)
		if errors.Is(err, sql.ErrNoRows) {
			found = false
			err = nil
		} else if err != nil {
			return err
		}
		switch r.Action {
		case "friend_request":
			if found {
				if accepted == 0 && requester != user {
					_, err = tx.ExecContext(ctx, `UPDATE social_friend SET accepted=1 WHERE a=? AND b=?`, a, b)
				}
				break
			}
			if requests >= 20 {
				return socialError("request_limit")
			}
			var pending int
			if err = tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_friend WHERE accepted=0 AND requested_by<>? AND (a=? OR b=?)`, target, target, target).Scan(&pending); err != nil {
				return err
			}
			if pending >= 100 {
				return socialError("request_limit")
			}
			var targetName string
			if err = tx.QueryRowContext(ctx, `SELECT nickname FROM player WHERE user_id=?`, target).Scan(&targetName); err != nil {
				return err
			}
			if targetName == "" {
				return socialError("not_found")
			}
			_, err = tx.ExecContext(ctx, `INSERT INTO social_friend(a,b,requested_by,accepted,created_at) VALUES(?,?,?,0,?)`, a, b, user, now)
			if err == nil {
				_, err = tx.ExecContext(ctx, `UPDATE social_daily SET requests_sent=requests_sent+1 WHERE user_id=? AND day=?`, user, day)
			}
		case "friend_accept":
			if !found {
				return socialError("not_found")
			}
			if accepted == 0 && requester != user {
				_, err = tx.ExecContext(ctx, `UPDATE social_friend SET accepted=1 WHERE a=? AND b=?`, a, b)
			} else if accepted == 0 {
				return socialError("not_request_recipient")
			}
		case "friend_decline":
			if found && accepted == 0 && requester != user {
				_, err = tx.ExecContext(ctx, `DELETE FROM social_friend WHERE a=? AND b=?`, a, b)
			}
		case "friend_cancel":
			if found && accepted == 0 && requester == user {
				_, err = tx.ExecContext(ctx, `DELETE FROM social_friend WHERE a=? AND b=?`, a, b)
			}
		case "friend_remove":
			if found && accepted == 1 {
				_, err = tx.ExecContext(ctx, `DELETE FROM social_friend WHERE a=? AND b=?`, a, b)
			}
		}
	case "gift_send", "help_give":
		if target <= 0 || target == user {
			return socialError("invalid_target")
		}
		receipt := fmt.Sprintf("F:%d:%d:%d", day, user, target)
		requestID := int64(0)
		gold := socialGiftGold
		if r.Action == "help_give" {
			receipt = fmt.Sprintf("G:%d:%d", r.ID, user)
			requestID = r.ID
			gold = 0
		}
		var duplicate int
		if err = tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_gift WHERE receipt=?`, receipt).Scan(&duplicate); err != nil {
			return err
		}
		if duplicate > 0 {
			return tx.Commit()
		}
		if sent >= socialDailyLimit {
			return socialError("send_limit")
		}
		if r.Action == "gift_send" {
			var friends int
			if err = tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_friend WHERE a=? AND b=? AND accepted=1`, a, b).Scan(&friends); err != nil {
				return err
			}
			if friends != 1 {
				return socialError("not_friends")
			}
		}
		if r.Action == "help_give" {
			member, err := socialMember(ctx, tx, target)
			if err != nil {
				return err
			}
			if member != guild {
				return socialError("not_in_guild")
			}
			var n int
			if err = tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_gift WHERE request_id=?`, r.ID).Scan(&n); err != nil {
				return err
			}
			if n >= socialHelpSlots {
				return socialError("help_full")
			}
		}
		_, err = tx.ExecContext(ctx, `INSERT INTO social_gift(receipt,sender,receiver,request_id,gold,energy,created_at,expires_at) VALUES(?,?,?,?,?,?,?,?)`, receipt, user, target, requestID, gold, socialGiftEnergy, now, now+7*86400)
		if err == nil {
			_, err = tx.ExecContext(ctx, `UPDATE social_daily SET sent=sent+1 WHERE user_id=? AND day=?`, user, day)
		}
	case "claim":
		var gold, energy, claimed, expires, revision, currentGold, currentEnergy int64
		if err = tx.QueryRowContext(ctx, `SELECT gold,energy,claimed_at,expires_at FROM social_gift WHERE id=? AND receiver=? FOR UPDATE`, r.ID, user).Scan(&gold, &energy, &claimed, &expires); err != nil {
			return err
		}
		if claimed > 0 {
			return tx.Commit()
		}
		if expires <= now {
			return socialError("expired")
		}
		if received >= socialDailyLimit {
			return socialError("receive_limit")
		}
		if err = tx.QueryRowContext(ctx, `SELECT revision,gold,heart FROM player WHERE user_id=?`, user).Scan(&revision, &currentGold, &currentEnergy); err != nil {
			return err
		}
		if revision != r.Revision {
			return socialError("revision")
		}
		if currentGold < 0 || currentGold > 99990000-gold || currentEnergy < 0 || currentEnergy > math.MaxInt64-energy {
			return socialError("capacity")
		}
		if _, err = tx.ExecContext(ctx, `UPDATE player SET gold=gold+?,heart=heart+?,revision=revision+1 WHERE user_id=?`, gold, energy, user); err != nil {
			return err
		}
		if _, err = tx.ExecContext(ctx, `UPDATE social_gift SET claimed_at=? WHERE id=?`, now, r.ID); err != nil {
			return err
		}
		_, err = tx.ExecContext(ctx, `UPDATE social_daily SET received=received+1 WHERE user_id=? AND day=?`, user, day)
	case "guild_create":
		if !validGuildName(r.Text) {
			return socialError("invalid_name")
		}
		member, e := socialMember(ctx, tx, user)
		if e != nil {
			return e
		}
		if member != 0 {
			return socialError("already_in_guild")
		}
		result, e := tx.ExecContext(ctx, `INSERT INTO social_guild(name,name_key,leader_id,created_at) VALUES(?,?,?,?)`, r.Text, nicknameKey(r.Text), user, now)
		if socialDuplicate(e) {
			return socialError("name_taken")
		}
		if e != nil {
			return e
		}
		id, e := result.LastInsertId()
		if e != nil {
			return e
		}
		_, err = tx.ExecContext(ctx, `INSERT INTO social_guild_member(user_id,guild_id,joined_at) VALUES(?,?,?)`, user, id, now)
	case "guild_join":
		member, e := socialMember(ctx, tx, user)
		if e != nil {
			return e
		}
		if member == guild {
			return tx.Commit()
		}
		if member != 0 {
			return socialError("already_in_guild")
		}
		var count int
		if err = tx.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_guild_member WHERE guild_id=?`, guild).Scan(&count); err != nil {
			return err
		}
		if count >= socialGuildLimit {
			return socialError("guild_full")
		}
		if _, err = tx.ExecContext(ctx, `INSERT INTO social_guild_member(user_id,guild_id,joined_at) VALUES(?,?,?)`, user, guild, now); err != nil {
			return err
		}
		if leader == 0 {
			_, err = tx.ExecContext(ctx, `UPDATE social_guild SET leader_id=? WHERE id=?`, user, guild)
		}
	case "guild_leave", "guild_kick", "guild_leader":
		member, e := socialMember(ctx, tx, user)
		if e != nil {
			return e
		}
		if member != guild {
			return socialError("not_in_guild")
		}
		if r.Action != "guild_leave" && leader != user {
			return socialError("leader_only")
		}
		who := user
		if r.Action != "guild_leave" {
			who = target
			if who == user || who <= 0 {
				return socialError("invalid_target")
			}
			member, e = socialMember(ctx, tx, who)
			if e != nil {
				return e
			}
			if member != guild {
				return socialError("not_in_guild")
			}
		}
		if r.Action == "guild_leader" {
			_, err = tx.ExecContext(ctx, `UPDATE social_guild SET leader_id=? WHERE id=?`, who, guild)
			break
		}
		if _, err = tx.ExecContext(ctx, `DELETE FROM social_guild_member WHERE user_id=? AND guild_id=?`, who, guild); err != nil {
			return err
		}
		if _, err = tx.ExecContext(ctx, `UPDATE social_help_request SET expires_at=LEAST(expires_at,?) WHERE user_id=? AND guild_id=?`, now, who, guild); err != nil {
			return err
		}
		if who == leader {
			var next int64
			e = tx.QueryRowContext(ctx, `SELECT user_id FROM social_guild_member WHERE guild_id=? ORDER BY joined_at,user_id LIMIT 1`, guild).Scan(&next)
			if errors.Is(e, sql.ErrNoRows) {
				_, err = tx.ExecContext(ctx, `DELETE FROM social_guild WHERE id=?`, guild)
			} else if e != nil {
				return e
			} else {
				_, err = tx.ExecContext(ctx, `UPDATE social_guild SET leader_id=? WHERE id=?`, next, guild)
			}
		}
	case "help_request":
		member, e := socialMember(ctx, tx, user)
		if e != nil {
			return e
		}
		if member != guild {
			return socialError("not_in_guild")
		}
		var last sql.NullInt64
		if err = tx.QueryRowContext(ctx, `SELECT MAX(last_at) FROM social_help_clock WHERE user_id=?`, user).Scan(&last); err != nil {
			return err
		}
		if last.Valid && now-last.Int64 < socialHelpCooldown {
			return socialError("help_cooldown")
		}
		_, err = tx.ExecContext(ctx, `INSERT INTO social_help_request(user_id,guild_id,created_at,expires_at) VALUES(?,?,?,?)`, user, guild, now, now+socialHelpCooldown)
		if err == nil {
			_, err = tx.ExecContext(ctx, `INSERT INTO social_help_clock(user_id,last_at) VALUES(?,?) ON DUPLICATE KEY UPDATE last_at=VALUES(last_at)`, user, now)
		}
	case "block", "unblock", "report":
		if target <= 0 || target == user {
			return socialError("invalid_target")
		}
		if r.Action == "block" {
			if _, err = tx.ExecContext(ctx, `INSERT IGNORE INTO player_block(user_id,target_id) VALUES(?,?)`, user, target); err != nil {
				return err
			}
			_, err = tx.ExecContext(ctx, `DELETE FROM social_friend WHERE a=? AND b=?`, a, b)
		}
		if r.Action == "unblock" {
			_, err = tx.ExecContext(ctx, `DELETE FROM player_block WHERE user_id=? AND target_id=?`, user, target)
		}
		if r.Action == "report" {
			_, err = tx.ExecContext(ctx, `INSERT IGNORE INTO player_report(user_id,target_id,reason,reported_name) SELECT ?,?,'nickname',nickname FROM player WHERE user_id=?`, user, target, target)
		}
	default:
		return socialError("invalid_action")
	}
	if err != nil {
		return err
	}
	return tx.Commit()
}

func (s *server) handleSocial(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	if !releaseFeatures().SocialFriends {
		featureClosed(w, "social_friends")
		return
	}
	user, ok := s.auth(w, r)
	if !ok {
		return
	}
	if s.store.Schema().Tables["social_friend"] == nil || s.store.Schema().Tables["social_help_clock"] == nil {
		jsonReply(w, 503, map[string]string{"error": "social_unavailable"})
		return
	}
	var request socialOperation
	if !decodeOperation(w, r, &request) {
		return
	}
	if len(request.Text) > 96 || request.Cursor < 0 {
		jsonReply(w, 400, map[string]string{"error": "invalid_request"})
		return
	}
	now := time.Now().Unix()
	var result interface{}
	var err error
	switch request.Action {
	case "summary", "status", "friends", "search", "leaderboard", "guild_search", "guild_status", "blocked":
		result, err = s.store.socialView(r.Context(), user, request, now)
	default:
		err = s.store.socialMutate(r.Context(), user, request, now)
		result = map[string]interface{}{"recorded": true, "now": now}
	}
	if err != nil {
		var domain socialError
		if errors.As(err, &domain) {
			jsonReply(w, 409, map[string]string{"error": string(domain)})
			return
		}
		log.Printf("social action=%s user=%d: %v", request.Action, user, err)
		jsonReply(w, 503, map[string]string{"error": "social_unavailable"})
		return
	}
	if request.Action == "claim" {
		dump, e := s.store.LoadDump(r.Context(), user)
		if e != nil {
			jsonReply(w, 503, map[string]string{"error": "reload_required"})
			return
		}
		dump.Now = gameNow()
		result = map[string]interface{}{"recorded": true, "dump": dump.Build()}
	}
	jsonReply(w, 200, result)
}
