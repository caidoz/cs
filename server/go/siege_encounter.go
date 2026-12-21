package main

import (
	"context"
	"crypto/rand"
	"database/sql"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"errors"
	"math/big"
	"net/http"
	"time"
)

// Counts derived from CastleInteriorParts::Offsets (structure excluded).
var siegeRoomCounts = [...]int{1, 4, 4, 5, 5, 6, 8, 8, 9, 10, 10, 10, 12, 12, 14, 16, 18, 19, 21}

func siegeDamageCandidates(ctx context.Context, tx *sql.Tx, user int64, castle int) ([]int, error) {
	if castle < 0 || castle >= len(siegeRoomCounts) {
		return nil, errAsyncInvalid
	}
	flags, e := siegeFlags(ctx, tx, user)
	if e != nil {
		return nil, e
	}
	var parts []int
	for part := 0; part < siegeRoomCounts[castle]; part++ {
		column := []int{0, 1, 2, 4}[part%4]
		if flags[[2]int{4, (part/4)*5 + column}] > 0 && flags[[2]int{13, 32 + part}] == 0 {
			parts = append(parts, part)
		}
	}
	kind, index := 4, castle*5+3
	if castle >= 10 {
		kind, index = 5, (castle-10)*5+4
	}
	if flags[[2]int{kind, index}] > 0 && flags[[2]int{13, 56}] == 0 {
		parts = append(parts, 24)
	}
	for i := len(parts) - 1; i > 0; i-- {
		n, e := rand.Int(rand.Reader, big.NewInt(int64(i+1)))
		if e != nil {
			return nil, e
		}
		j := int(n.Int64())
		parts[i], parts[j] = parts[j], parts[i]
	}
	if len(parts) > 3 {
		parts = parts[:3]
	}
	return parts, nil
}
func siegeFlags(ctx context.Context, tx *sql.Tx, user int64) (map[[2]int]int, error) {
	rows, e := tx.QueryContext(ctx, `SELECT flag_kind,flag_idx,value FROM player_flag WHERE user_id=? AND flag_kind IN(4,5,13)`, user)
	if e != nil {
		return nil, e
	}
	defer rows.Close()
	flags := map[[2]int]int{}
	for rows.Next() {
		var k, i, v int
		if e = rows.Scan(&k, &i, &v); e != nil {
			return nil, e
		}
		flags[[2]int{k, i}] = v
	}
	return flags, rows.Err()
}
func (s *Store) siegeChoices(ctx context.Context, user int64, id string) ([]int, error) {
	var raw string
	e := s.db.QueryRowContext(ctx, `SELECT damage_choices FROM siege_settlement WHERE battle_id=? AND user_id=? AND settled=1 AND damaged_part=-1`, id, user).Scan(&raw)
	if errors.Is(e, sql.ErrNoRows) {
		return []int{}, nil
	}
	var choices []int
	if e == nil {
		e = json.Unmarshal([]byte(raw), &choices)
	}
	return choices, e
}
func (s *Store) damageSiege(ctx context.Context, user int64, id string, choice int) (int, error) {
	if choice < 0 || choice >= 3 {
		return -1, errAsyncInvalid
	}
	tx, e := s.db.BeginTx(ctx, nil)
	if e != nil {
		return -1, e
	}
	defer tx.Rollback()
	var opponent int64
	var raw string
	var previous int
	if e = tx.QueryRowContext(ctx, `SELECT opponent_id,damage_choices,damaged_part FROM siege_settlement WHERE battle_id=? AND user_id=? AND settled=1 FOR UPDATE`, id, user).Scan(&opponent, &raw, &previous); e != nil {
		return -1, e
	}
	if previous >= 0 {
		return previous, tx.Commit()
	}
	var choices []int
	if json.Unmarshal([]byte(raw), &choices) != nil || choice >= len(choices) {
		return -1, errAsyncInvalid
	}
	part := choices[choice]
	var castle int
	if e = tx.QueryRowContext(ctx, `SELECT castle FROM player WHERE user_id=? FOR UPDATE`, opponent).Scan(&castle); e != nil {
		return -1, e
	}
	var frozen string
	if e = tx.QueryRowContext(ctx, `SELECT snapshot FROM async_siege_battle WHERE battle_id=?`, id).Scan(&frozen); e != nil {
		return -1, e
	}
	var profile asyncProfile
	if json.Unmarshal([]byte(frozen), &profile) != nil {
		return -1, errAsyncInvalid
	}
	if profile.Castle != castle {
		// An already expanded castle must never receive damage intended for an
		// unrelated structure in the old snapshot. Consume the choice only.
		_, e = tx.ExecContext(ctx, `UPDATE siege_settlement SET damaged_part=25 WHERE battle_id=?`, id)
		if e != nil {
			return -1, e
		}
		return 25, tx.Commit()
	}
	flags, e := siegeFlags(ctx, tx, opponent)
	if e != nil {
		return -1, e
	}
	// Match the existing packed CastleRepair::State (kind13, 269 bytes).
	state := make([]byte, 269)
	for i := range state {
		state[i] = byte(flags[[2]int{13, i}])
	}
	if binary.LittleEndian.Uint32(state[:4]) != 1 || int(binary.LittleEndian.Uint32(state[4:8])) != castle {
		for i := 0; i < 257; i++ {
			state[i] = 0
		}
		binary.LittleEndian.PutUint32(state[:4], 1)
		binary.LittleEndian.PutUint32(state[4:8], uint32(castle))
	}
	state[32+part] = 100
	for i := 0; i < 8; i++ {
		state[57+part*8+i] = 0
	}
	for i, b := range state {
		if _, e = tx.ExecContext(ctx, `INSERT INTO player_flag(user_id,flag_kind,flag_idx,value) VALUES(?,13,?,?) ON DUPLICATE KEY UPDATE value=VALUES(value)`, opponent, i, int(b)); e != nil {
			return -1, e
		}
	}
	if _, e = tx.ExecContext(ctx, `UPDATE player SET revision=revision+1 WHERE user_id=?`, opponent); e != nil {
		return -1, e
	}
	if _, e = tx.ExecContext(ctx, `UPDATE siege_settlement SET damaged_part=? WHERE battle_id=?`, part, id); e != nil {
		return -1, e
	}
	return part, tx.Commit()
}

const siegeEncounterPercent = 15
const siegeGoldCap int64 = 99990000

func siegeDay(now int64) int64  { return (now + 9*3600) / 86400 }
func siegeFee(castle int) int64 { return 300 * int64(castle+1) }
func siegeLoot(gold int64, castle int) int64 {
	n := gold / 10
	cap := 1500 * int64(castle+1)
	if n > cap {
		n = cap
	}
	if n < 0 {
		return 0
	}
	return n
}
func siegeNonce() (string, error) {
	var b [16]byte
	_, e := rand.Read(b[:])
	return hex.EncodeToString(b[:]), e
}
func validSiegeNonce(s string) bool { b, e := hex.DecodeString(s); return e == nil && len(b) == 16 }

type siegeDecision struct {
	Decision string         `json:"decision"`
	Battle   string         `json:"battle,omitempty"`
	Opponent *asyncOpponent `json:"opponent,omitempty"`
	Fee      int64          `json:"fee"`
	Loot     int64          `json:"quoted_loot"`
}

// Must be called while the player row is locked. No daily refill is granted
// more than once, and offline defenders do not acquire invented login shields.
func siegeEnsure(ctx context.Context, tx *sql.Tx, user, now int64, login bool) error {
	_, e := tx.ExecContext(ctx, `INSERT IGNORE INTO siege_economy(user_id) VALUES(?)`, user)
	if e != nil {
		return e
	}
	_, e = tx.ExecContext(ctx, `UPDATE siege_economy SET attacks_received=IF(day_key=?,attacks_received,0),losses_received=IF(day_key=?,losses_received,0),day_key=? WHERE user_id=?`, siegeDay(now), siegeDay(now), siegeDay(now), user)
	if e != nil {
		return e
	}
	if login {
		_, e = tx.ExecContext(ctx, `UPDATE siege_economy SET shields=LEAST(3,shields+1),shield_day=? WHERE user_id=? AND shield_day<>?`, siegeDay(now), user, siegeDay(now))
	}
	return e
}

func siegeReadBattle(ctx context.Context, tx *sql.Tx, user int64, id string) (siegeDecision, error) {
	d := siegeDecision{Decision: "online", Battle: id}
	o := asyncOpponent{}
	var raw string
	e := tx.QueryRowContext(ctx, `SELECT b.opponent_id,COALESCE((SELECT n.name FROM account_nickname n WHERE n.user_id=p.user_id),p.nickname),b.defense_version,b.snapshot,COALESCE(s.fee,0),COALESCE(s.quoted_loot,0) FROM async_siege_battle b JOIN player p ON p.user_id=b.opponent_id LEFT JOIN siege_settlement s ON s.battle_id=b.battle_id WHERE b.battle_id=? AND b.user_id=?`, id, user).Scan(&o.ID, &o.Name, &o.Version, &raw, &d.Fee, &d.Loot)
	if e != nil {
		return d, e
	}
	var p asyncProfile
	if e = json.Unmarshal([]byte(raw), &p); e != nil {
		return d, e
	}
	o.Castle = p.Castle
	o.Grid = 20 + 4*p.Grid
	o.Snapshot = json.RawMessage(raw)
	d.Opponent = &o
	return d, nil
}

func (s *Store) decideSiegeEncounter(ctx context.Context, user int64, key string, revision int64, forced bool, nativeDefense int, allowNew bool) (siegeDecision, error) {
	d := siegeDecision{Decision: "normal"}
	if !validSiegeNonce(key) {
		return d, errAsyncInvalid
	}
	tx, e := s.db.BeginTx(ctx, nil)
	if e != nil {
		return d, e
	}
	defer tx.Rollback()
	var gold, rev int64
	var castle, level int
	if e = tx.QueryRowContext(ctx, `SELECT gold,revision,castle,lv FROM player WHERE user_id=? FOR UPDATE`, user).Scan(&gold, &rev, &castle, &level); e != nil {
		return d, e
	}
	if castle < 0 || castle > 18 {
		return d, errAsyncInvalid
	}
	// Lost HTTP replies replay the same decision before checking the new revision.
	e = tx.QueryRowContext(ctx, `SELECT decision,battle_id FROM siege_encounter WHERE user_id=? AND request_id=?`, user, key).Scan(&d.Decision, &d.Battle)
	if e == nil {
		if d.Battle != "" {
			d, e = siegeReadBattle(ctx, tx, user, d.Battle)
			if e != nil {
				return d, e
			}
		}
		return d, tx.Commit()
	}
	if !errors.Is(e, sql.ErrNoRows) {
		return d, e
	}
	if rev != revision {
		return d, errAsyncStale
	}
	// Resume the exact frozen opponent without charging again or rerolling.
	var pending string
	e = tx.QueryRowContext(ctx, `SELECT battle_id FROM async_siege_battle WHERE user_id=? AND result='open'`, user).Scan(&pending)
	if e == nil {
		d, e = siegeReadBattle(ctx, tx, user, pending)
		if e != nil {
			return d, e
		}
		return d, tx.Commit()
	}
	if !errors.Is(e, sql.ErrNoRows) {
		return d, e
	}
	if !allowNew {
		return d, errFeatureClosed
	}
	eligible := level >= 9
	if eligible {
		e = asyncModeGate(ctx, tx, user)
		if errors.Is(e, errAsyncLocked) {
			eligible = false
		} else if e != nil {
			return d, e
		}
	}
	now := time.Now().Unix()
	if eligible {
		if e = siegeEnsure(ctx, tx, user, now, true); e != nil {
			return d, e
		}
		roll, err := rand.Int(rand.Reader, big.NewInt(100))
		if err != nil {
			return d, err
		}
		if forced || roll.Int64() < siegeEncounterPercent {
			if gold < siegeFee(castle) {
				d.Decision = "insufficient"
			} else {
				// Reservations count towards defense limits, including still-open battles.
				rows, err := tx.QueryContext(ctx, `SELECT p.user_id FROM player p LEFT JOIN siege_economy e ON e.user_id=p.user_id WHERE p.user_id<>? AND p.lv>=9 AND (p.nickname<>'' OR EXISTS(SELECT 1 FROM account_nickname n WHERE n.user_id=p.user_id AND n.name<>'')) AND EXISTS(SELECT 1 FROM player_flag f WHERE f.user_id=p.user_id AND f.flag_kind=14 AND f.flag_idx=0 AND f.value>=18) AND ABS(CAST(p.castle AS SIGNED)-?)<=1 AND COALESCE(e.protected_until,0)<=? AND NOT EXISTS(SELECT 1 FROM player_block k WHERE (k.user_id=? AND k.target_id=p.user_id) OR (k.user_id=p.user_id AND k.target_id=?)) AND NOT EXISTS(SELECT 1 FROM siege_settlement s JOIN async_siege_battle b ON b.battle_id=s.battle_id WHERE s.user_id=? AND s.opponent_id=p.user_id AND b.started_at>=?) AND (SELECT COUNT(*) FROM siege_settlement s JOIN async_siege_battle b ON b.battle_id=s.battle_id WHERE s.opponent_id=p.user_id AND b.started_at>=?)<5 ORDER BY p.user_id LIMIT 100`, user, castle, now, user, user, user, siegeDay(now)*86400-9*3600, siegeDay(now)*86400-9*3600)
				if err != nil {
					return d, err
				}
				var ids []int64
				for rows.Next() {
					var id int64
					if err = rows.Scan(&id); err != nil {
						rows.Close()
						return d, err
					}
					ids = append(ids, id)
				}
				err = rows.Err()
				rows.Close()
				if err != nil {
					return d, err
				}
				d.Decision = "practice"
				if len(ids) > 0 {
					pick, err := rand.Int(rand.Reader, big.NewInt(int64(len(ids))))
					if err != nil {
						return d, err
					}
					opponent := ids[pick.Int64()]
					// Concurrent opposing starts may deadlock; rollback is retried with the
					// same request ID. No fee or battle survives an aborted transaction.
					var foeGold int64
					var foeCastle int
					if err = tx.QueryRowContext(ctx, `SELECT gold,castle FROM player WHERE user_id=? FOR UPDATE`, opponent).Scan(&foeGold, &foeCastle); err != nil {
						return d, err
					}
					if err = siegeEnsure(ctx, tx, opponent, now, false); err != nil {
						return d, err
					}
					var attacks, losses int
					var protection int64
					if err = tx.QueryRowContext(ctx, `SELECT attacks_received,losses_received,protected_until FROM siege_economy WHERE user_id=? FOR UPDATE`, opponent).Scan(&attacks, &losses, &protection); err != nil {
						return d, err
					}
					if attacks < 5 && losses < 3 && protection <= now && foeCastle >= castle-1 && foeCastle <= castle+1 {
						var raw string
						var version int
						if nativeDefense >= 2 {
							saved, err := s.savedSiegeDefense(ctx, tx, opponent)
							if err != nil {
								return d, err
							}
							raw, err = savedSiegeJSON(saved)
							if err != nil {
								return d, err
							}
							version = 2
						} else {
							// Compatibility: do not charge an older client for a
							// native account snapshot that it cannot decode.
							err = tx.QueryRowContext(ctx, `SELECT snapshot,version FROM async_siege_defense WHERE user_id=?`, opponent).Scan(&raw, &version)
							if errors.Is(err, sql.ErrNoRows) {
								if _, err = tx.ExecContext(ctx, `INSERT INTO siege_encounter(user_id,request_id,decision,battle_id,created_at) VALUES(?,?,'practice','',?)`, user, key, now); err != nil {
									return d, err
								}
								return d, tx.Commit()
							}
							if err != nil {
								return d, err
							}
						}
						id, err := siegeNonce()
						if err != nil {
							return d, err
						}
						if _, err = tx.ExecContext(ctx, `INSERT INTO async_siege_battle(battle_id,user_id,opponent_id,defense_version,snapshot,started_at) VALUES(?,?,?,?,?,?)`, id, user, opponent, version, raw, now); err != nil {
							return d, err
						}
						if _, err = tx.ExecContext(ctx, `INSERT INTO siege_settlement(battle_id,user_id,opponent_id,fee,quoted_loot) VALUES(?,?,?,?,?)`, id, user, opponent, siegeFee(castle), siegeLoot(foeGold, castle)); err != nil {
							return d, err
						}
						if _, err = tx.ExecContext(ctx, `UPDATE player SET gold=gold-?,revision=revision+1 WHERE user_id=?`, siegeFee(castle), user); err != nil {
							return d, err
						}
						if _, err = tx.ExecContext(ctx, `UPDATE siege_economy SET attacks_received=attacks_received+1 WHERE user_id=?`, opponent); err != nil {
							return d, err
						}
						d, e = siegeReadBattle(ctx, tx, user, id)
						if e != nil {
							return d, e
						}
					}
				}
			}
		}
	}
	if _, e = tx.ExecContext(ctx, `INSERT INTO siege_encounter(user_id,request_id,decision,battle_id,created_at) VALUES(?,?,?,?,?)`, user, key, d.Decision, d.Battle, now); e != nil {
		return d, e
	}
	return d, tx.Commit()
}

func (s *server) handleSiegeEncounter(w http.ResponseWriter, r *http.Request, user int64, key string, revision int64, forced bool, nativeDefense int) {
	d, e := s.store.decideSiegeEncounter(r.Context(), user, key, revision, forced, nativeDefense, releaseFeatures().PVP)
	if e != nil {
		if errors.Is(e, errFeatureClosed) {
			featureClosed(w, "pvp")
			return
		}
		code := 503
		if errors.Is(e, errAsyncStale) || errors.Is(e, errAsyncLocked) {
			code = 409
		}
		if errors.Is(e, errAsyncInvalid) {
			code = 400
		}
		jsonReply(w, code, map[string]string{"error": e.Error()})
		return
	}
	dump, e := s.store.LoadDump(r.Context(), user)
	if e != nil {
		w.WriteHeader(503)
		return
	}
	dump.Now = gameNow()
	jsonReply(w, 200, map[string]interface{}{"encounter": d, "dump": dump.Build(), "ranked": false, "result_authority": "client-reported"})
}

// Economic matches have one immutable settlement, retried HTTP responses never
// move currency twice. Older unpriced battles retain their historical behavior.
func (s *Store) settleSiege(ctx context.Context, user int64, id, outcome string) (bool, int64, bool, error) {
	var opponent int64
	e := s.db.QueryRowContext(ctx, `SELECT opponent_id FROM siege_settlement WHERE battle_id=? AND user_id=?`, id, user).Scan(&opponent)
	if errors.Is(e, sql.ErrNoRows) {
		return false, 0, false, nil
	}
	if e != nil {
		return true, 0, false, e
	}
	tx, e := s.db.BeginTx(ctx, nil)
	if e != nil {
		return true, 0, false, e
	}
	defer tx.Rollback()
	first, second := user, opponent
	if first > second {
		first, second = second, first
	}
	var ignored int64
	for _, uid := range []int64{first, second} {
		if e = tx.QueryRowContext(ctx, `SELECT user_id FROM player WHERE user_id=? FOR UPDATE`, uid).Scan(&ignored); e != nil {
			return true, 0, false, e
		}
	}
	var settled, shielded int
	var quote, paid, started int64
	var previous string
	e = tx.QueryRowContext(ctx, `SELECT s.settled,s.quoted_loot,s.paid_loot,s.shielded,b.result,b.started_at FROM siege_settlement s JOIN async_siege_battle b ON b.battle_id=s.battle_id WHERE s.battle_id=? FOR UPDATE`, id).Scan(&settled, &quote, &paid, &shielded, &previous, &started)
	if e != nil {
		return true, 0, false, e
	}
	if settled != 0 {
		if previous != outcome {
			return true, 0, false, errAsyncInvalid
		}
		return true, paid, shielded != 0, tx.Commit()
	}
	now := time.Now().Unix()
	if outcome == "win" && now-started < 20 {
		return true, 0, false, errors.New("battle_too_short")
	}
	if e = siegeEnsure(ctx, tx, opponent, now, false); e != nil {
		return true, 0, false, e
	}
	var shields, losses int
	var protection int64
	if e = tx.QueryRowContext(ctx, `SELECT shields,losses_received,protected_until FROM siege_economy WHERE user_id=? FOR UPDATE`, opponent).Scan(&shields, &losses, &protection); e != nil {
		return true, 0, false, e
	}
	if outcome == "win" && losses < 3 && protection <= now {
		var actorGold, foeGold int64
		if e = tx.QueryRowContext(ctx, `SELECT gold FROM player WHERE user_id=?`, user).Scan(&actorGold); e != nil {
			return true, 0, false, e
		}
		if e = tx.QueryRowContext(ctx, `SELECT gold FROM player WHERE user_id=?`, opponent).Scan(&foeGold); e != nil {
			return true, 0, false, e
		}
		if shields > 0 {
			shielded = 1
			paid = quote * 30 / 100
			if _, e = tx.ExecContext(ctx, `UPDATE siege_economy SET shields=shields-1 WHERE user_id=?`, opponent); e != nil {
				return true, 0, false, e
			}
		} else {
			paid = quote
			if paid > foeGold {
				paid = foeGold
			}
		}
		if paid > siegeGoldCap-actorGold {
			paid = siegeGoldCap - actorGold
		}
		if paid < 0 {
			paid = 0
		}
		if shielded == 0 {
			if _, e = tx.ExecContext(ctx, `UPDATE player SET gold=gold-?,revision=revision+1 WHERE user_id=?`, paid, opponent); e != nil {
				return true, 0, false, e
			}
			if _, e = tx.ExecContext(ctx, `UPDATE siege_economy SET losses_received=losses_received+1,protected_until=? WHERE user_id=?`, now+3600, opponent); e != nil {
				return true, 0, false, e
			}
			var castle int
			if e = tx.QueryRowContext(ctx, `SELECT castle FROM player WHERE user_id=?`, opponent).Scan(&castle); e != nil {
				return true, 0, false, e
			}
			choices, err := siegeDamageCandidates(ctx, tx, opponent, castle)
			if err != nil {
				return true, 0, false, err
			}
			raw, _ := json.Marshal(choices)
			if _, e = tx.ExecContext(ctx, `UPDATE siege_settlement SET damage_choices=? WHERE battle_id=?`, string(raw), id); e != nil {
				return true, 0, false, e
			}
		}
		if _, e = tx.ExecContext(ctx, `UPDATE player SET gold=gold+?,revision=revision+1 WHERE user_id=?`, paid, user); e != nil {
			return true, 0, false, e
		}
	}
	if _, e = tx.ExecContext(ctx, `UPDATE siege_settlement SET settled=1,paid_loot=?,shielded=? WHERE battle_id=?`, paid, shielded, id); e != nil {
		return true, 0, false, e
	}
	if _, e = tx.ExecContext(ctx, `UPDATE async_siege_battle SET result=?,finished_at=? WHERE battle_id=?`, outcome, now, id); e != nil {
		return true, 0, false, e
	}
	return true, paid, shielded != 0, tx.Commit()
}
