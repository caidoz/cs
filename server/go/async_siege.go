package main

// Unranked asynchronous defense. Ownership and snapshot revisions are checked
// against SQL. Expedition encounters use server-owned fees/settlement receipts;
// legacy unpriced battles remain unpriced. Outcomes remain client-reported.
import (
	"context"
	"crypto/rand"
	"database/sql"
	"encoding/hex"
	"encoding/json"
	"errors"
	"log"
	"net/http"
	"time"
)

type asyncGear struct {
	NativeValue *int    `json:"native_value,omitempty"`
	SubType     int     `json:"sub_type,omitempty"`
	SubValue    int     `json:"sub_value,omitempty"`
	Set         int     `json:"set,omitempty"`
	Type        int     `json:"type"`
	Detail      int     `json:"detail"`
	Grade       int     `json:"grade"`
	Level       int     `json:"level"`
	Enhance     int     `json:"enhance"`
	Source      int64   `json:"source"`
	Options     [][]int `json:"options"`
	Sockets     []int   `json:"sockets"`
}
type asyncCrew struct {
	Power  int64 `json:"power"`
	Trait  int   `json:"trait"`
	Summon bool  `json:"summon"`
}
type asyncBlock struct {
	Rot    bool  `json:"rot"`
	Family int   `json:"family"`
	Level  int   `json:"level"`
	Crew   int   `json:"crew"`
	X      int   `json:"x"`
	Y      int   `json:"y"`
	W      int   `json:"w"`
	H      int   `json:"h"`
	Detail int   `json:"detail"`
	Grade  int   `json:"grade"`
	Power  int64 `json:"power"`
}
type asyncProfile struct {
	Version   int           `json:"version"`
	Revision  int64         `json:"revision"`
	Castle    int           `json:"castle"`
	Grid      int           `json:"grid"`
	Heroes    int           `json:"heroes"`
	Cannon    int64         `json:"cannon"`
	Bonus     int           `json:"bonus"`
	Weapon    int64         `json:"weapon"`
	Health    int64         `json:"health"`
	Guard     int64         `json:"guard"`
	Party     []int64       `json:"party"`
	Armor     [][]int64     `json:"armor"`
	Crews     []asyncCrew   `json:"crews"`
	Equipment [][]asyncGear `json:"equipment"`
	Roster    []int         `json:"roster"`
	Pool      []int         `json:"pool"`
	Board     []asyncBlock  `json:"board"`
}
type asyncOpponent struct {
	ID       int64           `json:"id"`
	Name     string          `json:"name"`
	Picture  string          `json:"picture,omitempty"`
	Version  int             `json:"version"`
	Castle   int             `json:"castle"`
	Grid     int             `json:"grid"`
	Updated  int64           `json:"updated"`
	Snapshot json.RawMessage `json:"snapshot,omitempty"`
}

var errAsyncInvalid = errors.New("invalid_snapshot")
var errAsyncStale = errors.New("stale_profile")
var errAsyncLocked = errors.New("mode_locked")
var errAsyncName = errors.New("need_nickname")

func validAsyncProfile(p *asyncProfile) bool {
	if p.Version != 1 || p.Revision < 0 || p.Castle < 0 || p.Castle > 18 || p.Grid < 0 || p.Grid > 4 || p.Heroes < 1 || p.Heroes > 7 || p.Heroes&1 == 0 || p.Cannon < 1 || p.Cannon > 1000000000000000 || p.Bonus < 0 || p.Bonus > 10000 || p.Weapon < 1 || p.Weapon > 100000000 || p.Health < 1 || p.Health > 1000000000000000 || p.Guard < 0 || p.Guard > 1000000000000000 || len(p.Party) != 2 || len(p.Armor) != 6 || len(p.Crews) != 64 || len(p.Equipment) != 3 || len(p.Pool) < 3 || len(p.Pool) > 10 || len(p.Roster) > 64 || len(p.Board) < 1 || len(p.Board) > 36 {
		return false
	}
	for h, power := range p.Party {
		if power < 0 || power > 100000000 || (p.Heroes&(1<<(h+1)) == 0 && power != 0) {
			return false
		}
	}
	for _, row := range p.Armor {
		if len(row) != 6 {
			return false
		}
		for _, n := range row {
			if n < 0 || n > 1000000000000000 {
				return false
			}
		}
	}
	for _, c := range p.Crews {
		if c.Power < 0 || c.Power > 100000000000 || c.Trait < 0 || c.Trait > 5 {
			return false
		}
	}
	gearTypes := []int{0, 3, 6, 9, 12, 15, 18, 19}
	for h, row := range p.Equipment {
		if len(row) != 8 {
			return false
		}
		for g, e := range row {
			if e.Type == 255 {
				if e.Source != 0 {
					return false
				}
				continue
			}
			expected := gearTypes[g]
			if g < 6 {
				expected += h
			}
			if e.Type != expected || e.Detail < 0 || e.Detail > 255 || e.Grade < 0 || e.Grade > 5 || e.Level < 1 || e.Level > 255 || e.Enhance < 0 || e.Enhance > 65535 || e.Source < 0 || len(e.Options) != 12 || len(e.Sockets) != 6 {
				return false
			}
			for _, option := range e.Options {
				if len(option) != 2 {
					return false
				}
			}
		}
	}
	seen := map[int]bool{}
	for _, c := range p.Roster {
		if c < 0 || c >= 64 || seen[c] || p.Heroes&(1<<asyncCrewOwner[c]) == 0 {
			return false
		}
		seen[c] = true
	}
	seen = map[int]bool{}
	for _, f := range p.Pool {
		if f < 0 || f > 9 || seen[f] {
			return false
		}
		seen[f] = true
	}
	if !seen[4] {
		return false
	}
	cells := uint64(0)
	crewSeen := map[int]bool{}
	gearSeen := map[int]bool{}
	for _, b := range p.Board {
		if b.Family < 0 || b.Family > 9 || b.Level < 1 || b.Level > 6 || b.X < 0 || b.Y < 0 || b.W < 1 || b.H < 1 || b.X+b.W > 5+p.Grid || b.Y+b.H > 4 || b.Power < 0 || b.Power > 100000000 {
			return false
		}
		if b.Family < 4 {
			if b.Crew < 0 || b.Crew >= 64 || crewSeen[b.Crew] || asyncCrewRole[b.Crew] != b.Family || asyncCrewStar[b.Crew] != b.Level || b.W != 1 || b.H != 2 || b.Rot || p.Heroes&(1<<asyncCrewOwner[b.Crew]) == 0 {
				return false
			}
			crewSeen[b.Crew] = true
		} else {
			g := b.Family - 4
			e := p.Equipment[0][[]int{0, 2, 5, 1, 3, 4}[g]]
			if gearSeen[g] || e.Type == 255 || b.Level != 1 || b.Detail != e.Detail || b.Grade != e.Grade {
				return false
			}
			gearSeen[g] = true
		}
		for y := b.Y; y < b.Y+b.H; y++ {
			for x := b.X; x < b.X+b.W; x++ {
				mask := uint64(1) << uint(y*(5+p.Grid)+x)
				if cells&mask != 0 {
					return false
				}
				cells |= mask
			}
		}
	}
	return true
}

func (s *Store) publishAsyncDefense(ctx context.Context, user int64, p asyncProfile) error {
	if !validAsyncProfile(&p) {
		return errAsyncInvalid
	}
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return err
	}
	defer tx.Rollback()
	var rev int64
	var castle, own32, accountLevel int
	var nickname string
	if err = tx.QueryRowContext(ctx, `SELECT revision,castle,own_grid32,nickname,lv FROM player WHERE user_id=? FOR UPDATE`, user).Scan(&rev, &castle, &own32, &nickname, &accountLevel); err != nil {
		return err
	}
	if rev != p.Revision {
		return errAsyncStale
	}
	if castle != p.Castle {
		return errAsyncInvalid
	}
	if nickname == "" {
		return errAsyncName
	}
	flags := map[[2]int]int{}
	rows, err := tx.QueryContext(ctx, `SELECT flag_kind,flag_idx,value FROM player_flag WHERE user_id=? AND flag_kind IN(12,14,15,17,20)`, user)
	if err != nil {
		return err
	}
	for rows.Next() {
		var k, i, v int
		if err = rows.Scan(&k, &i, &v); err != nil {
			rows.Close()
			return err
		}
		flags[[2]int{k, i}] = v
	}
	err = rows.Err()
	rows.Close()
	if err != nil {
		return err
	}
	word := func(kind, offset int) int64 {
		var n int64
		for b := 0; b < 4; b++ {
			n |= int64(flags[[2]int{kind, offset + b}]) << uint(8*b)
		}
		return n
	}
	if !asyncAccountModeUnlocked(accountLevel, flags[[2]int{14, 0}]) {
		return errAsyncLocked
	}
	grid := int(word(12, 0))
	if grid < 0 || grid > 3 {
		return errAsyncInvalid
	}
	grid = effectiveBattleDeckLevel(grid, own32 > 0)
	if grid != p.Grid {
		return errAsyncInvalid
	}
	heroes := 1
	if word(15, 5) >= 100 {
		heroes |= 2
	}
	if word(15, 9) >= 100 {
		heroes |= 4
	}
	if heroes != p.Heroes {
		return errAsyncInvalid
	}
	owned := map[int]bool{}
	rows, err = tx.QueryContext(ctx, `SELECT detail FROM inventory WHERE user_id=? AND item_type=39 AND cnt>0 AND lv>0`, user)
	if err != nil {
		return err
	}
	for rows.Next() {
		var c int
		if err = rows.Scan(&c); err != nil {
			rows.Close()
			return err
		}
		if c >= 0 && c < 64 {
			owned[c] = true
		}
	}
	err = rows.Err()
	rows.Close()
	if err != nil {
		return err
	}
	for _, c := range p.Roster {
		if asyncCrewStar[c] == 1 && !owned[c] {
			return errAsyncInvalid
		}
	}
	for _, b := range p.Board {
		if b.Family < 4 && !owned[b.Crew] {
			return errAsyncInvalid
		}
	}
	for _, f := range p.Pool {
		if f < 4 {
			found := false
			for c := range owned {
				found = found || (asyncCrewRole[c] == f && asyncCrewStar[c] == 1 && heroes&(1<<asyncCrewOwner[c]) != 0)
			}
			if !found {
				return errAsyncInvalid
			}
		}
	}
	for h, row := range p.Equipment {
		for g, e := range row {
			if e.Type == 255 {
				continue
			}
			var count int
			var worn uint64
			for b := 0; b < 8; b++ {
				worn |= uint64(flags[[2]int{17, (h*8+g)*8 + b}]) << uint(8*b)
			}
			if worn == 0 || worn != uint64(e.Source) {
				return errAsyncInvalid
			}
			// source_slot is the client row number, not native ITEM.id. Resolve the
			// physical ID through the canonical reserved metadata before joining.
			var sourceSlot int64
			err = tx.QueryRowContext(ctx, `SELECT COUNT(*),COALESCE(MAX(i.source_slot),0) FROM inventory i JOIN inventory_option lo ON lo.item_uid=i.item_uid AND lo.slot=128 AND lo.opt_type=-32760 JOIN inventory_option hi ON hi.item_uid=i.item_uid AND hi.slot=129 AND hi.opt_type=-32760 JOIN hero_equip e ON e.user_id=i.user_id AND e.hero_idx=? AND e.slot=? AND e.item_type=i.item_type AND e.detail=i.detail AND e.grade=i.grade WHERE i.user_id=? AND lo.opt_value=? AND hi.opt_value=? AND i.item_type=? AND i.detail=? AND i.grade=? AND i.lv=? AND i.cooldown=? AND i.cnt>0`, h, g, user, int32(uint64(e.Source)), int32(uint64(e.Source)>>32), e.Type, e.Detail, e.Grade, e.Level, e.Enhance).Scan(&count, &sourceSlot)
			if err != nil {
				return err
			}
			if count != 1 {
				return errAsyncInvalid
			}
			options := make([][2]int, 12)
			for n := range options {
				options[n][0] = 16777215
			}
			rows, err = tx.QueryContext(ctx, `SELECT o.slot,o.opt_type,o.opt_value FROM inventory_option o JOIN inventory i ON i.item_uid=o.item_uid WHERE i.user_id=? AND i.source_slot=? AND o.slot<12`, user, sourceSlot)
			if err != nil {
				return err
			}
			for rows.Next() {
				var slot, kind, value int
				if err = rows.Scan(&slot, &kind, &value); err != nil {
					rows.Close()
					return err
				}
				if slot < 0 || slot >= 12 {
					rows.Close()
					return errAsyncInvalid
				}
				options[slot] = [2]int{kind, value}
			}
			err = rows.Err()
			rows.Close()
			if err != nil {
				return err
			}
			for n, option := range options {
				if e.Options[n][0] != option[0] || (option[0] != 16777215 && e.Options[n][1] != option[1]) {
					return errAsyncInvalid
				}
			}
			sockets := [6]int{16777215, 16777215, 16777215, 16777215, 16777215, 16777215}
			rows, err = tx.QueryContext(ctx, `SELECT o.slot,o.gem FROM inventory_socket o JOIN inventory i ON i.item_uid=o.item_uid WHERE i.user_id=? AND i.source_slot=?`, user, sourceSlot)
			if err != nil {
				return err
			}
			for rows.Next() {
				var slot, value int
				if err = rows.Scan(&slot, &value); err != nil {
					rows.Close()
					return err
				}
				if slot < 0 || slot >= 6 {
					rows.Close()
					return errAsyncInvalid
				}
				sockets[slot] = value
			}
			err = rows.Err()
			rows.Close()
			if err != nil {
				return err
			}
			for n, value := range sockets {
				if e.Sockets[n] != value {
					return errAsyncInvalid
				}
			}
			p.Equipment[h][g].Source = 0 // Never publish physical inventory identities.
		}
	}
	raw, err := json.Marshal(p)
	if err != nil {
		return err
	}
	if len(raw) > 65536 {
		return errAsyncInvalid
	}
	_, err = tx.ExecContext(ctx, `INSERT INTO async_siege_defense(user_id,version,castle,grid_cells,snapshot,updated_at) VALUES(?,1,?,?,?,?) ON DUPLICATE KEY UPDATE version=version+1,castle=VALUES(castle),grid_cells=VALUES(grid_cells),snapshot=VALUES(snapshot),updated_at=VALUES(updated_at)`, user, castle, 20+4*grid, string(raw), time.Now().Unix())
	if err != nil {
		return err
	}
	return tx.Commit()
}

func (s *server) handleAsyncSiege(w http.ResponseWriter, r *http.Request) {
	if r.Method != http.MethodPost {
		w.WriteHeader(405)
		return
	}
	user, ok := s.auth(w, r)
	if !ok {
		return
	}
	var req struct {
		Action         string       `json:"action"`
		Profile        asyncProfile `json:"profile"`
		Opponent       int64        `json:"opponent"`
		Battle         string       `json:"battle"`
		Result         string       `json:"result"`
		Request        string       `json:"request"`
		Revision       int64        `json:"revision"`
		DefenseVersion int          `json:"defense_version"`
		Choice         int          `json:"choice"`
	}
	if !decodeOperation(w, r, &req) {
		return
	}
	// Existing paid requests/battles may be recovered below; their no-record
	// branches reject closure before any new match or fee can be committed.
	if !releaseFeatures().allowSiegeAction(req.Action) && req.Action != "encounter" && req.Action != "spin" && req.Action != "start" {
		featureClosed(w, "pvp")
		return
	}
	fail := func(err error) {
		switch {
		case errors.Is(err, errAsyncInvalid):
			jsonReply(w, 400, map[string]string{"error": "invalid_snapshot"})
		case errors.Is(err, errAsyncStale):
			jsonReply(w, 409, map[string]string{"error": "stale_profile"})
		case errors.Is(err, errAsyncLocked):
			jsonReply(w, 409, map[string]string{"error": "mode_locked"})
		case errors.Is(err, errAsyncName):
			jsonReply(w, 409, map[string]string{"error": "need_nickname"})
		default:
			log.Printf("async siege action=%s user=%d: %v", req.Action, user, err)
			w.WriteHeader(503)
		}
	}
	switch req.Action {
	case "damage":
		part, err := s.store.damageSiege(r.Context(), user, req.Battle, req.Choice)
		if err != nil {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"part": part})
		return
	case "encounter", "spin":
		s.handleSiegeEncounter(w, r, user, req.Request, req.Revision, req.Action == "spin", req.DefenseVersion)
		return
	case "blocked":
		rows, err := s.store.db.QueryContext(r.Context(), `SELECT p.user_id,p.nickname,p.castle FROM player_block b JOIN player p ON p.user_id=b.target_id WHERE b.user_id=? ORDER BY b.created_at DESC,b.target_id LIMIT 20`, user)
		if err != nil {
			fail(err)
			return
		}
		defer rows.Close()
		list := []asyncOpponent{}
		for rows.Next() {
			var o asyncOpponent
			o.Grid = 20
			if err = rows.Scan(&o.ID, &o.Name, &o.Castle); err != nil {
				fail(err)
				return
			}
			list = append(list, o)
		}
		if err = rows.Err(); err != nil {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"opponents": list})
		return
	case "block", "unblock", "report":
		if req.Opponent <= 0 || req.Opponent == user {
			w.WriteHeader(400)
			return
		}
		var name string
		if err := s.store.db.QueryRowContext(r.Context(), `SELECT nickname FROM player WHERE user_id=?`, req.Opponent).Scan(&name); err != nil {
			w.WriteHeader(404)
			return
		}
		var err error
		if req.Action == "block" {
			_, err = s.store.db.ExecContext(r.Context(), `INSERT IGNORE INTO player_block(user_id,target_id) VALUES(?,?)`, user, req.Opponent)
		}
		if req.Action == "unblock" {
			_, err = s.store.db.ExecContext(r.Context(), `DELETE FROM player_block WHERE user_id=? AND target_id=?`, user, req.Opponent)
		}
		if req.Action == "report" {
			var count int
			if err = s.store.db.QueryRowContext(r.Context(), `SELECT COUNT(*) FROM player_report WHERE user_id=? AND created_at>=DATE_SUB(NOW(),INTERVAL 1 DAY)`, user).Scan(&count); err != nil {
				fail(err)
				return
			}
			if count >= 20 {
				w.WriteHeader(429)
				return
			}
			_, err = s.store.db.ExecContext(r.Context(), `INSERT IGNORE INTO player_report(user_id,target_id,reason,reported_name) VALUES(?,?,'nickname',?)`, user, req.Opponent, name)
		}
		if err != nil {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]string{"moderation": req.Action})
		return
	case "publish":
		if err := s.store.publishAsyncDefense(r.Context(), user, req.Profile); err != nil {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]bool{"registered": true})
	case "withdraw":
		if _, err := s.store.db.ExecContext(r.Context(), `DELETE FROM async_siege_defense WHERE user_id=?`, user); err != nil {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]bool{"registered": false})
	case "list":
		var own int
		if err := s.store.db.QueryRowContext(r.Context(), `SELECT COUNT(*) FROM async_siege_defense WHERE user_id=?`, user).Scan(&own); err != nil {
			fail(err)
			return
		}
		rows, err := s.store.db.QueryContext(r.Context(), `SELECT d.user_id,p.nickname,d.version,d.castle,d.grid_cells,d.updated_at FROM async_siege_defense d JOIN player p ON p.user_id=d.user_id WHERE d.user_id<>? AND NOT EXISTS(SELECT 1 FROM player_block b WHERE (b.user_id=? AND b.target_id=d.user_id) OR (b.user_id=d.user_id AND b.target_id=?)) ORDER BY ABS(CAST(d.castle AS SIGNED)-CAST((SELECT castle FROM player WHERE user_id=?) AS SIGNED)),d.updated_at DESC,d.user_id LIMIT 20`, user, user, user, user)
		if err != nil {
			fail(err)
			return
		}
		defer rows.Close()
		list := []asyncOpponent{}
		for rows.Next() {
			var opponent asyncOpponent
			if err = rows.Scan(&opponent.ID, &opponent.Name, &opponent.Version, &opponent.Castle, &opponent.Grid, &opponent.Updated); err != nil {
				fail(err)
				return
			}
			list = append(list, opponent)
		}
		if err = rows.Err(); err != nil {
			fail(err)
			return
		}
		rows.Close()
		pending := map[string]interface{}{}
		var battle string
		var opponent int64
		err = s.store.db.QueryRowContext(r.Context(), `SELECT battle_id,opponent_id FROM async_siege_battle WHERE user_id=? AND result='open'`, user).Scan(&battle, &opponent)
		if err == nil {
			pending["battle"] = battle
			pending["opponent"] = opponent
		} else if !errors.Is(err, sql.ErrNoRows) {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"registered": own > 0, "opponents": list, "pending": pending, "ranked": false})
	case "start":
		if req.Opponent <= 0 || req.Opponent == user {
			fail(errAsyncInvalid)
			return
		}
		tx, err := s.store.db.BeginTx(r.Context(), nil)
		if err != nil {
			fail(err)
			return
		}
		defer tx.Rollback()
		var actor int64
		if err = tx.QueryRowContext(r.Context(), `SELECT user_id FROM player WHERE user_id=? FOR UPDATE`, user).Scan(&actor); err != nil {
			fail(err)
			return
		}
		if err = asyncModeGate(r.Context(), tx, user); err != nil {
			fail(err)
			return
		}
		var blocks int
		if err = tx.QueryRowContext(r.Context(), `SELECT COUNT(*) FROM player_block WHERE (user_id=? AND target_id=?) OR (user_id=? AND target_id=?)`, user, req.Opponent, req.Opponent, user).Scan(&blocks); err != nil {
			fail(err)
			return
		}
		if blocks > 0 {
			jsonReply(w, 403, map[string]string{"error": "blocked"})
			return
		}
		var opponent asyncOpponent
		var raw, id string
		var prior int64
		err = tx.QueryRowContext(r.Context(), `SELECT battle_id,opponent_id,defense_version,snapshot FROM async_siege_battle WHERE user_id=? AND result='open'`, user).Scan(&id, &prior, &opponent.Version, &raw)
		if err == nil {
			if prior != req.Opponent {
				jsonReply(w, 409, map[string]string{"error": "active_battle"})
				return
			}
			opponent.ID = prior
			if err = tx.QueryRowContext(r.Context(), `SELECT nickname FROM player WHERE user_id=?`, prior).Scan(&opponent.Name); err != nil {
				fail(err)
				return
			}
			var profile asyncProfile
			if err = json.Unmarshal([]byte(raw), &profile); err != nil {
				fail(err)
				return
			}
			opponent.Castle = profile.Castle
			opponent.Grid = 20 + 4*profile.Grid
		} else if errors.Is(err, sql.ErrNoRows) {
			if !releaseFeatures().PVP {
				featureClosed(w, "pvp")
				return
			}
			err = tx.QueryRowContext(r.Context(), `SELECT d.user_id,p.nickname,d.version,d.castle,d.grid_cells,d.updated_at,d.snapshot FROM async_siege_defense d JOIN player p ON p.user_id=d.user_id WHERE d.user_id=?`, req.Opponent).Scan(&opponent.ID, &opponent.Name, &opponent.Version, &opponent.Castle, &opponent.Grid, &opponent.Updated, &raw)
			if errors.Is(err, sql.ErrNoRows) {
				w.WriteHeader(404)
				return
			}
			if err != nil {
				fail(err)
				return
			}
			var nonce [16]byte
			if _, err = rand.Read(nonce[:]); err != nil {
				fail(err)
				return
			}
			id = hex.EncodeToString(nonce[:])
			if _, err = tx.ExecContext(r.Context(), `INSERT INTO async_siege_battle(battle_id,user_id,opponent_id,defense_version,snapshot,started_at) VALUES(?,?,?,?,?,?)`, id, user, opponent.ID, opponent.Version, raw, time.Now().Unix()); err != nil {
				fail(err)
				return
			}
		} else {
			fail(err)
			return
		}
		if err = tx.Commit(); err != nil {
			fail(err)
			return
		}
		identity := []socialPerson{{ID: opponent.ID}}
		s.store.socialPictures(r.Context(), identity)
		opponent.Picture = identity[0].Picture
		opponent.Snapshot = json.RawMessage(raw)
		var fee, loot int64
		err = s.store.db.QueryRowContext(r.Context(), `SELECT fee,quoted_loot FROM siege_settlement WHERE battle_id=?`, id).Scan(&fee, &loot)
		if err != nil && !errors.Is(err, sql.ErrNoRows) {
			fail(err)
			return
		}
		jsonReply(w, 200, map[string]interface{}{"battle": id, "opponent": opponent, "fee": fee, "quoted_loot": loot, "ranked": false, "result_authority": "client-reported"})

	case "finish":
		if len(req.Battle) != 32 || (req.Result != "win" && req.Result != "loss" && req.Result != "abandon") {
			fail(errAsyncInvalid)
			return
		}
		paid, amount, shielded, err := s.store.settleSiege(r.Context(), user, req.Battle, req.Result)
		if err != nil {
			jsonReply(w, 409, map[string]string{"error": err.Error()})
			return
		}
		if paid {
			dump, err := s.store.LoadDump(r.Context(), user)
			if err != nil {
				fail(err)
				return
			}
			dump.Now = gameNow()
			choices, err := s.store.siegeChoices(r.Context(), user, req.Battle)
			if err != nil {
				fail(err)
				return
			}
			jsonReply(w, 200, map[string]interface{}{"recorded": true, "ranked": false, "reward_granted": amount > 0, "gold": amount, "shielded": shielded, "damage_choices": choices, "dump": dump.Build()})
			return
		}
		result, err := s.store.db.ExecContext(r.Context(), `UPDATE async_siege_battle SET result=?,finished_at=? WHERE battle_id=? AND user_id=? AND result='open'`, req.Result, time.Now().Unix(), req.Battle, user)
		if err != nil {
			fail(err)
			return
		}
		count, _ := result.RowsAffected()
		if count == 0 {
			var previous string
			err = s.store.db.QueryRowContext(r.Context(), `SELECT result FROM async_siege_battle WHERE battle_id=? AND user_id=?`, req.Battle, user).Scan(&previous)
			if errors.Is(err, sql.ErrNoRows) {
				w.WriteHeader(404)
				return
			}
			if err != nil {
				fail(err)
				return
			}
			if previous != req.Result {
				w.WriteHeader(409)
				return
			}
		}
		jsonReply(w, 200, map[string]interface{}{"recorded": true, "ranked": false, "reward_granted": false})
	default:
		w.WriteHeader(400)
	}
}

// Gates combat from acknowledged SQL flags, never a client menu assertion.
func asyncModeGate(ctx context.Context, tx *sql.Tx, user int64) error {
	rows, err := tx.QueryContext(ctx, `SELECT flag_kind,flag_idx,value FROM player_flag WHERE user_id=? AND flag_kind IN(12,14,20)`, user)
	if err != nil {
		return err
	}
	defer rows.Close()
	flags := map[[2]int]int{}
	for rows.Next() {
		var k, i, v int
		if err = rows.Scan(&k, &i, &v); err != nil {
			return err
		}
		flags[[2]int{k, i}] = v
	}
	if err = rows.Err(); err != nil {
		return err
	}
	var accountLevel int
	if err := tx.QueryRowContext(ctx, `SELECT lv FROM player WHERE user_id=?`, user).Scan(&accountLevel); err != nil {
		return err
	}
	if !asyncAccountModeUnlocked(accountLevel, flags[[2]int{14, 0}]) {
		return errAsyncLocked
	}
	return nil
}

// Saved player.lv is zero-based. Neither elapsed play nor wins bypass Lv10.
func asyncAccountModeUnlocked(savedLevel, tutorialStep int) bool {
	return savedLevel >= 9 && tutorialStep >= 18
}
