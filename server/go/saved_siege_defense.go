package main

import (
	"context"
	"database/sql"
	"encoding/json"
)

// Public, read-only loadout assembled from the latest acknowledged account.
// Numeric combat quotes are evaluated by the native content engine; this is
// never an inventory grant, an account dump, or a client-selected opponent.
type savedSiegeDefense struct {
	Version    int           `json:"version"`
	Revision   int64         `json:"revision"`
	Castle     int           `json:"castle"`
	Grid       int           `json:"grid"`
	Heroes     int           `json:"heroes"`
	Equipment  [][]asyncGear `json:"equipment"`
	Experience [3]int64      `json:"experience"`
	Skills     [3][][2]int   `json:"skills"`
	Crew       [][2]int      `json:"crew"`
	Presets    [3]int        `json:"presets"`
	Flags      [][3]int      `json:"flags"`
}

func (s *Store) savedSiegeDefense(ctx context.Context, tx *sql.Tx, user int64) (savedSiegeDefense, error) {
	p := savedSiegeDefense{Version: 2, Heroes: 1, Presets: [3]int{-1, -1, -1}}
	var cash int
	if e := tx.QueryRowContext(ctx, `SELECT revision,castle,own_grid32 FROM player WHERE user_id=?`, user).Scan(&p.Revision, &p.Castle, &cash); e != nil {
		return p, e
	}
	if p.Castle < 0 || p.Castle > 18 {
		return p, errAsyncInvalid
	}
	flags := map[[2]int]int{}
	rows, e := tx.QueryContext(ctx, `SELECT flag_kind,flag_idx,value FROM player_flag WHERE user_id=? AND flag_kind IN(2,4,5,6,7,12,13,15,17)`, user)
	if e != nil {
		return p, e
	}
	for rows.Next() {
		var k, i, v int
		if e = rows.Scan(&k, &i, &v); e != nil {
			rows.Close()
			return p, e
		}
		flags[[2]int{k, i}] = v
		if k == 2 || k == 4 || k == 5 || k == 6 || k == 7 || k == 13 {
			p.Flags = append(p.Flags, [3]int{k, i, v})
		}
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return p, e
	}
	word := func(k, o int) int {
		v := uint32(0)
		for b := 0; b < 4; b++ {
			v |= uint32(flags[[2]int{k, o + b}]&255) << uint(8*b)
		}
		return int(v)
	}
	p.Grid = word(12, 0)
	if p.Grid < 0 || p.Grid > 3 {
		return p, errAsyncInvalid
	}
	p.Grid = effectiveBattleDeckLevel(p.Grid, cash > 0)
	if word(15, 5) >= 100 {
		p.Heroes |= 2
	}
	if word(15, 9) >= 100 {
		p.Heroes |= 4
	}
	rows, e = tx.QueryContext(ctx, `SELECT hero_idx,exps FROM hero WHERE user_id=? AND hero_idx<3`, user)
	if e != nil {
		return p, e
	}
	for rows.Next() {
		var h int
		var xp int64
		if e = rows.Scan(&h, &xp); e != nil {
			rows.Close()
			return p, e
		}
		if h >= 0 && h < 3 {
			p.Experience[h] = xp
		}
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return p, e
	}
	rows, e = tx.QueryContext(ctx, `SELECT hero_idx,skill_idx,skill_lv FROM hero_skill WHERE user_id=? AND hero_idx<3`, user)
	if e != nil {
		return p, e
	}
	for rows.Next() {
		var h, i, v int
		if e = rows.Scan(&h, &i, &v); e != nil {
			rows.Close()
			return p, e
		}
		if h >= 0 && h < 3 && i >= 0 && i < 2048 && v >= -128 && v <= 127 {
			p.Skills[h] = append(p.Skills[h], [2]int{i, v})
		}
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return p, e
	}
	levels := map[int]int{}
	rows, e = tx.QueryContext(ctx, `SELECT detail,MAX(lv) FROM inventory WHERE user_id=? AND item_type=39 AND cnt>0 AND lv>0 AND detail<64 GROUP BY detail`, user)
	if e != nil {
		return p, e
	}
	for rows.Next() {
		var id, lv int
		if e = rows.Scan(&id, &lv); e != nil {
			rows.Close()
			return p, e
		}
		if id >= 0 && id < 64 {
			levels[id] = lv
			p.Crew = append(p.Crew, [2]int{id, lv})
		}
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return p, e
	}
	collected := len(levels)
	if n := word(12, 7*4); n > collected {
		collected = n
	}
	seats := 0
	if collected >= 1 {
		seats = 1
	}
	if collected >= 10 {
		seats = 2
	}
	if collected >= 30 {
		seats = 3
	}
	packed := word(12, 31*4)
	seen := map[int]bool{}
	for seat := 0; seat < seats; seat++ {
		id := ((packed >> uint(seat*7)) & 127) - 1
		if id >= 0 && id < 64 && levels[id] > 0 && !seen[id] && (p.Heroes&(1<<asyncCrewOwner[id])) != 0 {
			p.Presets[seat] = id
			seen[id] = true
		}
	}
	p.Equipment = make([][]asyncGear, 3)
	for h := 0; h < 3; h++ {
		p.Equipment[h] = make([]asyncGear, 8)
		for slot := 0; slot < 8; slot++ {
			p.Equipment[h][slot].Type = 255
		}
	}
	rows, e = tx.QueryContext(ctx, `SELECT hero_idx,slot,item_type,detail,grade,lv,cooldown FROM hero_equip WHERE user_id=? AND hero_idx<3 AND slot<8`, user)
	if e != nil {
		return p, e
	}
	for rows.Next() {
		var h, slot int
		var gear asyncGear
		if e = rows.Scan(&h, &slot, &gear.Type, &gear.Detail, &gear.Grade, &gear.Level, &gear.Enhance); e != nil {
			rows.Close()
			return p, e
		}
		if h >= 0 && h < 3 && slot >= 0 && slot < 8 {
			p.Equipment[h][slot] = gear
		}
	}
	e = rows.Err()
	rows.Close()
	if e != nil {
		return p, e
	}
	for h := 0; h < 3; h++ {
		for slot := 0; slot < 8; slot++ {
			g := &p.Equipment[h][slot]
			if g.Type == 255 {
				continue
			}
			var physical uint64
			for b := 0; b < 8; b++ {
				physical |= uint64(flags[[2]int{17, (h*8+slot)*8 + b}]&255) << uint(8*b)
			}
			var uid int64
			var count int
			if physical != 0 {
				e = tx.QueryRowContext(ctx, `SELECT COUNT(*),COALESCE(MAX(i.item_uid),0),COALESCE(MAX(i.lv),0),COALESCE(MAX(i.cooldown),0) FROM inventory i JOIN inventory_option lo ON lo.item_uid=i.item_uid AND lo.slot=128 AND lo.opt_type=-32760 JOIN inventory_option hi ON hi.item_uid=i.item_uid AND hi.slot=129 AND hi.opt_type=-32760 WHERE i.user_id=? AND i.item_type=? AND i.detail=? AND i.grade=? AND i.cnt>0 AND lo.opt_value=? AND hi.opt_value=?`, user, g.Type, g.Detail, g.Grade, int32(physical), int32(physical>>32)).Scan(&count, &uid, &g.Level, &g.Enhance)
			} else {
				// Legacy saves without physical-ID metadata are accepted only when the
				// equipped copy can be resolved uniquely, never by selecting stronger gear.
				e = tx.QueryRowContext(ctx, `SELECT COUNT(*),COALESCE(MAX(item_uid),0) FROM inventory WHERE user_id=? AND item_type=? AND detail=? AND grade=? AND lv=? AND cooldown=? AND cnt>0`, user, g.Type, g.Detail, g.Grade, g.Level, g.Enhance).Scan(&count, &uid)
			}
			if e != nil {
				return p, e
			}
			if count != 1 {
				return p, errAsyncInvalid
			}
			g.Source = 0
			meta, err := tx.QueryContext(ctx, `SELECT slot,opt_value FROM inventory_option WHERE item_uid=? AND opt_type=-32760 AND slot IN(130,131,132,135)`, uid)
			if err != nil {
				return p, err
			}
			for meta.Next() {
				var slot, value int
				if err = meta.Scan(&slot, &value); err != nil {
					meta.Close()
					return p, err
				}
				switch slot {
				case 130:
					n := value
					g.NativeValue = &n
				case 131:
					g.SubType = value
				case 132:
					g.SubValue = value
				case 135:
					g.Set = value
				}
			}
			err = meta.Err()
			meta.Close()
			if err != nil {
				return p, err
			}
			g.Options = make([][]int, 12)
			g.Sockets = make([]int, 6)
			for i := range g.Options {
				g.Options[i] = []int{16777215, 0}
			}
			for i := range g.Sockets {
				g.Sockets[i] = 16777215
			}
			rows, e = tx.QueryContext(ctx, `SELECT slot,opt_type,opt_value FROM inventory_option WHERE item_uid=? AND slot<12`, uid)
			if e != nil {
				return p, e
			}
			for rows.Next() {
				var i, k, v int
				if e = rows.Scan(&i, &k, &v); e != nil {
					rows.Close()
					return p, e
				}
				if i >= 0 && i < 12 {
					g.Options[i] = []int{k, v}
				}
			}
			e = rows.Err()
			rows.Close()
			if e != nil {
				return p, e
			}
			rows, e = tx.QueryContext(ctx, `SELECT slot,gem FROM inventory_socket WHERE item_uid=? AND slot<6`, uid)
			if e != nil {
				return p, e
			}
			for rows.Next() {
				var i, v int
				if e = rows.Scan(&i, &v); e != nil {
					rows.Close()
					return p, e
				}
				if i >= 0 && i < 6 {
					g.Sockets[i] = v
				}
			}
			e = rows.Err()
			rows.Close()
			if e != nil {
				return p, e
			}
		}
	}
	return p, nil
}
func savedSiegeJSON(p savedSiegeDefense) (string, error) {
	b, e := json.Marshal(p)
	return string(b), e
}
