package main

import (
	"encoding/json"
	"os"
	"testing"
)

func asyncTestProfile() asyncProfile {
	p := asyncProfile{Version: 1, Revision: 1, Castle: 0, Grid: 0, Heroes: 1, Cannon: 1, Weapon: 20, Health: 100, Party: []int64{0, 0}, Armor: make([][]int64, 6), Crews: make([]asyncCrew, 64), Equipment: make([][]asyncGear, 3), Pool: []int{4, 5, 6}, Board: []asyncBlock{{Family: 4, Level: 1, Crew: -1, X: 0, Y: 0, W: 1, H: 2, Detail: 0, Grade: 0, Power: 20}}}
	for g := range p.Armor {
		p.Armor[g] = make([]int64, 6)
	}
	for h := range p.Equipment {
		p.Equipment[h] = make([]asyncGear, 8)
		for g := range p.Equipment[h] {
			p.Equipment[h][g].Type = 255
		}
	}
	e := asyncGear{Type: 0, Level: 1, Source: 1, Options: make([][]int, 12), Sockets: make([]int, 6)}
	for n := range e.Options {
		e.Options[n] = []int{16777215, 0}
	}
	for n := range e.Sockets {
		e.Sockets[n] = 16777215
	}
	p.Equipment[0][0] = e
	return p
}
func TestAsyncSnapshotValidation(t *testing.T) {
	p := asyncTestProfile()
	if !validAsyncProfile(&p) {
		t.Fatal("owned club-only profile should be valid")
	}
	tests := map[string]func(*asyncProfile){
		"shape outside entitlement": func(p *asyncProfile) { p.Board[0].X = 5 },
		"overlap":                   func(p *asyncProfile) { p.Board = append(p.Board, p.Board[0]) },
		"wrong worn type":           func(p *asyncProfile) { p.Equipment[0][0].Type = 1 },
		"foreign automatic hero":    func(p *asyncProfile) { p.Party[1] = 20 },
		"empty options vector":      func(p *asyncProfile) { p.Equipment[0][0].Options = nil },
		"extra pool family":         func(p *asyncProfile) { p.Pool = append(p.Pool, 10) },
		"wrong gear detail":         func(p *asyncProfile) { p.Board[0].Detail = 1 },
		"unowned hero roster":       func(p *asyncProfile) { p.Roster = []int{0} },
		"large cannon":              func(p *asyncProfile) { p.Cannon = 1000000000000001 },
	}
	for label, mutate := range tests {
		t.Run(label, func(t *testing.T) {
			raw, _ := json.Marshal(p)
			var q asyncProfile
			json.Unmarshal(raw, &q)
			mutate(&q)
			if validAsyncProfile(&q) {
				t.Fatal("invalid snapshot accepted")
			}
		})
	}
}
func TestAsyncServiceTablesNeverComeFromClientDump(t *testing.T) {
	for _, name := range []string{"async_siege_defense", "async_siege_battle"} {
		if !serverOnlyTables[name] {
			t.Fatalf("%s must remain server-owned", name)
		}
	}
}

func TestAsyncNativeExportFixture(t *testing.T) {
	path := os.Getenv("CS_QA_ASYNC_PROFILE")
	if path == "" {
		t.Skip("optional isolated native snapshot")
	}
	raw, err := os.ReadFile(path)
	if err != nil {
		t.Fatal(err)
	}
	var p asyncProfile
	if err = json.Unmarshal(raw, &p); err != nil {
		t.Fatal(err)
	}
	if !validAsyncProfile(&p) {
		t.Fatal("native exported snapshot fails structural validation")
	}
}

func TestAsyncAccountLevelGate(t *testing.T) {
	for _, c := range []struct {
		level, tutorial int
		want            bool
	}{
		{0, 18, false}, {8, 18, false}, {9, 18, true}, {10, 18, true}, {99, 18, true}, {99, 17, false},
	} {
		if got := asyncAccountModeUnlocked(c.level, c.tutorial); got != c.want {
			t.Fatalf("level=%d tutorial=%d got=%v want=%v", c.level, c.tutorial, got, c.want)
		}
	}
}
