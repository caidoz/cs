package main

import (
	"context"
	"database/sql"
	"errors"
	"strconv"
	"strings"
)

func (s *Store) socialPeople(ctx context.Context, user int64, query string, args ...interface{}) ([]socialPerson, error) {
	rows, err := s.db.QueryContext(ctx, query, args...)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	list := []socialPerson{}
	for rows.Next() {
		var p socialPerson
		if err = rows.Scan(&p.ID, &p.Name, &p.Castle, &p.Level); err != nil {
			return nil, err
		}
		// Stored player levels are zero-based; public social labels match the HUD.
		p.Level++
		p.Code = socialCode(p.ID)
		p.Rank = len(list) + 1
		list = append(list, p)
	}
	if err = rows.Err(); err != nil {
		return nil, err
	}
	rows.Close()
	s.socialPictures(ctx, list)
	return list, nil
}
func (s *Store) socialRelations(ctx context.Context, user int64, list []socialPerson, now int64) error {
	// Lists are bounded to twenty rows (fifty only for ranked/guild views).
	for i := range list {
		p := &list[i]
		if p.ID == user {
			p.Status = "self"
			continue
		}
		a, b := user, p.ID
		if a > b {
			a, b = b, a
		}
		var requested int64
		var accepted int
		err := s.db.QueryRowContext(ctx, `SELECT requested_by,accepted FROM social_friend WHERE a=? AND b=?`, a, b).Scan(&requested, &accepted)
		if err == nil {
			if accepted == 1 {
				p.Status = "friend"
			} else if requested == user {
				p.Status = "outgoing"
			} else {
				p.Status = "incoming"
			}
		} else if !errors.Is(err, sql.ErrNoRows) {
			return err
		}
		var n int
		if err = s.db.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_gift WHERE receipt=?`, socialFriendReceipt(user, p.ID, now)).Scan(&n); err != nil {
			return err
		}
		p.Sent = n > 0
	}
	return nil
}
func socialFriendReceipt(sender, receiver, now int64) string {
	return "F:" + decimal(socialDay(now)) + ":" + decimal(sender) + ":" + decimal(receiver)
}

// Keep public friend codes unrelated to session/guest secrets.
func decimal(v int64) string { return strconv.FormatInt(v, 10) }

func (s *Store) socialGuildState(ctx context.Context, user, now int64) (*socialGuild, []socialPerson, []socialHelp, int64, error) {
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return nil, nil, nil, 0, err
	}
	defer tx.Rollback()
	id, err := socialMember(ctx, tx, user)
	if err != nil {
		return nil, nil, nil, 0, err
	}
	if id == 0 {
		return nil, []socialPerson{}, []socialHelp{}, 0, nil
	}
	leader, err := socialLeader(ctx, tx, id)
	if err != nil {
		return nil, nil, nil, 0, err
	}
	if err = tx.Commit(); err != nil {
		return nil, nil, nil, 0, err
	}
	g := &socialGuild{ID: id, Leader: leader}
	if err = s.db.QueryRowContext(ctx, `SELECT name FROM social_guild WHERE id=?`, id).Scan(&g.Name); err != nil {
		return nil, nil, nil, 0, err
	}
	members, err := s.socialPeople(ctx, user, `SELECT p.user_id,p.nickname,p.castle,p.lv FROM social_guild_member m JOIN player p ON p.user_id=m.user_id WHERE m.guild_id=? ORDER BY (p.user_id=?) DESC,m.joined_at,p.user_id LIMIT 50`, id, leader)
	if err != nil {
		return nil, nil, nil, 0, err
	}
	for i := range members {
		members[i].Leader = members[i].ID == leader
		g.Score += int64((members[i].Castle+1)*10000 + members[i].Level)
	}
	if err = s.socialRelations(ctx, user, members, now); err != nil {
		return nil, nil, nil, 0, err
	}
	g.Members = len(members)
	rows, err := s.db.QueryContext(ctx, `SELECT h.id,h.user_id,p.nickname,h.expires_at,(SELECT COUNT(*) FROM social_gift f WHERE f.request_id=h.id),(SELECT COUNT(*) FROM social_gift f WHERE f.request_id=h.id AND f.sender=?) FROM social_help_request h JOIN social_guild_member m ON m.user_id=h.user_id AND m.guild_id=h.guild_id JOIN player p ON p.user_id=h.user_id WHERE h.guild_id=? AND h.expires_at>? AND `+socialNoBlock+` ORDER BY h.id DESC LIMIT 50`, user, id, now, user, user)
	if err != nil {
		return nil, nil, nil, 0, err
	}
	help := []socialHelp{}
	for rows.Next() {
		var h socialHelp
		var given int
		if err = rows.Scan(&h.ID, &h.User, &h.Name, &h.Expires, &h.Given, &given); err != nil {
			rows.Close()
			return nil, nil, nil, 0, err
		}
		h.Helped = given > 0
		help = append(help, h)
	}
	err = rows.Err()
	rows.Close()
	if err != nil {
		return nil, nil, nil, 0, err
	}
	var last sql.NullInt64
	if err = s.db.QueryRowContext(ctx, `SELECT MAX(last_at) FROM social_help_clock WHERE user_id=?`, user).Scan(&last); err != nil {
		return nil, nil, nil, 0, err
	}
	next := int64(0)
	if last.Valid {
		next = last.Int64 + socialHelpCooldown
	}
	return g, members, help, next, nil
}

func (s *Store) socialView(ctx context.Context, user int64, r socialOperation, now int64) (interface{}, error) {
	result := map[string]interface{}{"now": now, "user": user, "code": socialCode(user), "friend_limit": 0, "guild_limit": socialGuildLimit, "daily_limit": socialDailyLimit, "gold": socialGiftGold, "energy": socialGiftEnergy, "cursor": r.Cursor}
	var sent, received int
	err := s.db.QueryRowContext(ctx, `SELECT sent,received FROM social_daily WHERE user_id=? AND day=?`, user, socialDay(now)).Scan(&sent, &received)
	if err != nil && !errors.Is(err, sql.ErrNoRows) {
		return nil, err
	}
	result["sent"] = sent
	result["received"] = received
	var incoming, pending int
	if err = s.db.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_friend f JOIN player p ON p.user_id=IF(f.a=?,f.b,f.a) WHERE f.accepted=0 AND f.requested_by<>? AND (f.a=? OR f.b=?) AND `+socialNoBlock, user, user, user, user, user, user).Scan(&incoming); err != nil {
		return nil, err
	}
	if err = s.db.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_gift f JOIN player p ON p.user_id=f.sender WHERE f.receiver=? AND f.claimed_at=0 AND f.expires_at>? AND `+socialNoBlock, user, now, user, user).Scan(&pending); err != nil {
		return nil, err
	}
	result["pending_friends"] = incoming
	result["pending_gifts"] = pending
	if r.Action == "summary" {
		return result, nil
	}
	const cols = `SELECT p.user_id,p.nickname,p.castle,p.lv FROM player p `
	list := []socialPerson{}
	switch r.Action {
	case "search":
		if strings.TrimSpace(r.Text) == "" {
			result["people"] = list
			return result, nil
		}
		list, err = s.socialPeople(ctx, user, cols+` WHERE p.user_id<>? AND p.nickname<>'' AND (p.user_id=? OR p.nickname=?) AND `+socialNoBlock+` ORDER BY p.user_id LIMIT 20`, user, socialCodeID(r.Text), r.Text, user, user)
	case "blocked":
		list, err = s.socialPeople(ctx, user, cols+` JOIN player_block b ON b.target_id=p.user_id WHERE b.user_id=? AND p.user_id>? ORDER BY p.user_id LIMIT 21`, user, r.Cursor)
	case "leaderboard":
		switch r.Scope {
		case "guilds":
			rows, e := s.db.QueryContext(ctx, `SELECT g.id,g.name,COALESCE(g.leader_id,0),COUNT(m.user_id),COALESCE(SUM((p.castle+1)*10000+p.lv+1),0) FROM social_guild g JOIN social_guild_member m ON m.guild_id=g.id JOIN player p ON p.user_id=m.user_id GROUP BY g.id,g.name,g.leader_id ORDER BY 5 DESC,g.id LIMIT 50`)
			if e != nil {
				return nil, e
			}
			defer rows.Close()
			guilds := []socialGuild{}
			for rows.Next() {
				var g socialGuild
				if e = rows.Scan(&g.ID, &g.Name, &g.Leader, &g.Members, &g.Score); e != nil {
					return nil, e
				}
				guilds = append(guilds, g)
			}
			result["guilds"] = guilds
			return result, rows.Err()
		case "friends":
			list, err = s.socialPeople(ctx, user, cols+` WHERE p.nickname<>'' AND (p.user_id=? OR EXISTS(SELECT 1 FROM social_friend f WHERE f.accepted=1 AND ((f.a=? AND f.b=p.user_id) OR (f.b=? AND f.a=p.user_id)))) AND `+socialNoBlock+` ORDER BY p.castle DESC,p.lv DESC,p.exps DESC,p.user_id LIMIT 50`, user, user, user, user, user)
		default:
			list, err = s.socialPeople(ctx, user, cols+` WHERE p.nickname<>'' AND `+socialNoBlock+` ORDER BY p.castle DESC,p.lv DESC,p.exps DESC,p.user_id LIMIT 50`, user, user)
		}
	case "guild_search":
		rows, e := s.db.QueryContext(ctx, `SELECT g.id,g.name,COALESCE(g.leader_id,0),COUNT(m.user_id),COALESCE(SUM((p.castle+1)*10000+p.lv+1),0) FROM social_guild g LEFT JOIN social_guild_member m ON m.guild_id=g.id LEFT JOIN player p ON p.user_id=m.user_id WHERE (?='' OR g.name=? OR g.id=?) GROUP BY g.id,g.name,g.leader_id HAVING COUNT(m.user_id)<50 ORDER BY COUNT(m.user_id) DESC,g.id LIMIT 20`, r.Text, r.Text, r.ID)
		if e != nil {
			return nil, e
		}
		defer rows.Close()
		guilds := []socialGuild{}
		for rows.Next() {
			var g socialGuild
			if e = rows.Scan(&g.ID, &g.Name, &g.Leader, &g.Members, &g.Score); e != nil {
				return nil, e
			}
			guilds = append(guilds, g)
		}
		result["guilds"] = guilds
		return result, rows.Err()
	default:
		var count int
		if err = s.db.QueryRowContext(ctx, `SELECT COUNT(*) FROM social_friend f WHERE accepted=1 AND (a=? OR b=?)`, user, user).Scan(&count); err != nil {
			return nil, err
		}
		result["friend_count"] = count
		where := ` f.accepted=1 `
		if r.Scope == "incoming" {
			where = `f.accepted=0 AND f.requested_by<>` + decimal(user)
		}
		if r.Scope == "outgoing" {
			where = `f.accepted=0 AND f.requested_by=` + decimal(user)
		}
		list, err = s.socialPeople(ctx, user, cols+` JOIN social_friend f ON (f.a=? AND f.b=p.user_id) OR (f.b=? AND f.a=p.user_id) WHERE `+where+` AND p.user_id>? AND `+socialNoBlock+` ORDER BY p.user_id LIMIT 21`, user, user, r.Cursor, user, user)
		if err != nil {
			return nil, err
		}
		if r.Action == "status" || r.Action == "guild_status" {
			g, members, help, next, e := s.socialGuildState(ctx, user, now)
			if e != nil {
				return nil, e
			}
			result["guild"] = g
			result["members"] = members
			result["help"] = help
			result["next_help"] = next
		}
		rows, e := s.db.QueryContext(ctx, `SELECT f.id,f.sender,p.nickname,f.gold,f.energy,f.claimed_at FROM social_gift f JOIN player p ON p.user_id=f.sender WHERE f.receiver=? AND f.claimed_at=0 AND f.expires_at>? AND f.id>? AND `+socialNoBlock+` ORDER BY f.id LIMIT 21`, user, now, func() int64 {
			if r.Scope == "gifts" {
				return r.Cursor
			}
			return 0
		}(), user, user)
		if e != nil {
			return nil, e
		}
		gifts := []socialGift{}
		for rows.Next() {
			var gift socialGift
			if e = rows.Scan(&gift.ID, &gift.Sender, &gift.Name, &gift.Gold, &gift.Energy, &gift.Claimed); e != nil {
				rows.Close()
				return nil, e
			}
			gifts = append(gifts, gift)
		}
		e = rows.Err()
		rows.Close()
		if e != nil {
			return nil, e
		}
		result["gifts_next"] = int64(0)
		if len(gifts) > 20 {
			gifts = gifts[:20]
			result["gifts_next"] = gifts[19].ID
		}
		result["gifts"] = gifts
	}
	if err != nil {
		return nil, err
	}
	result["next"] = int64(0)
	if len(list) > 20 && r.Action != "leaderboard" {
		list = list[:20]
		result["next"] = list[19].ID
	}
	if err = s.socialRelations(ctx, user, list, now); err != nil {
		return nil, err
	}
	result["people"] = list
	return result, nil
}

// Pictures are optional decoration. Batch the permitted IDs and keep the list
// usable with defaults if photo metadata is unavailable.
func (s *Store) socialPictures(ctx context.Context, list []socialPerson) {
	if len(list) == 0 {
		return
	}
	args := []interface{}{int(ProviderGoogle)}
	index := map[int64]int{}
	for i, p := range list {
		args = append(args, p.ID)
		index[p.ID] = i
	}
	query := `SELECT user_id,picture_url FROM account_profile WHERE provider=? AND user_id IN (` + strings.TrimRight(strings.Repeat("?,", len(list)), ",") + `)`
	rows, err := s.db.QueryContext(ctx, query, args...)
	if err != nil {
		return
	}
	defer rows.Close()
	for rows.Next() {
		var id int64
		var photo string
		if rows.Scan(&id, &photo) == nil {
			if at, ok := index[id]; ok {
				list[at].Picture = cleanProfilePicture(photo)
			}
		}
	}
}
