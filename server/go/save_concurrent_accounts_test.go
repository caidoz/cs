package main

import (
	"context"
	"errors"
	"fmt"
	"os"
	"strconv"
	"sync"
	"testing"
	"time"
)

// Real native table shapes exercise cross-account child-table locking, including
// empty child ranges. This is not the same-account optimistic-revision race.
func TestSaveDifferentNativeAccountsConcurrent(t *testing.T) {
	path := os.Getenv("INSAM_TEST_DUMP")
	if path == "" {
		t.Skip("INSAM_TEST_DUMP is required for native table shapes")
	}
	raw, err := os.ReadFile(path)
	if err != nil {
		t.Fatal(err)
	}
	s := linkTestStore(t)
	ctx, cancel := context.WithTimeout(context.Background(), 90*time.Second)
	defer cancel()
	var database string
	if err := s.db.QueryRowContext(ctx, "SELECT DATABASE()").Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	const workers, rounds = 12, 4
	s.db.SetMaxOpenConns(workers)
	users := make([]int64, workers)
	dumps := make([]*Dump, workers)
	for i := range users {
		users[i] = tempAccount(t, s)
		dumps[i], err = ParseDump(string(raw))
		if err != nil {
			t.Fatal(err)
		}
		dumps[i].User, dumps[i].Revision = users[i], 0
		if i%2 == 0 {
			if _, _, err := s.SaveDump(ctx, users[i], dumps[i]); err != nil {
				t.Fatal(err)
			}
		}
	}
	for round := 0; round < rounds; round++ {
		start := make(chan struct{})
		results := make(chan error, workers)
		var finished sync.WaitGroup
		for i := range users {
			finished.Add(1)
			go func(i int) {
				defer finished.Done()
				d := dumps[i]
				seed := int64(0)
				if i%2 == 0 {
					seed = 1
				}
				d.Revision = int64(round) + seed
				player := findTable(d.Tables, "player")
				for c, name := range player.Cols {
					if name == "gold" {
						v := strconv.Itoa(1000 + i*10 + round)
						player.Rows[0][c] = &v
					}
				}
				<-start
				revision, _, err := s.SaveDump(ctx, users[i], d)
				if err != nil {
					results <- fmt.Errorf("account %d round %d: %w", i, round, err)
					return
				}
				if revision != int64(round)+seed+1 {
					results <- fmt.Errorf("account %d revision=%d", i, revision)
					return
				}
				results <- nil
			}(i)
		}
		close(start)
		finished.Wait()
		close(results)
		failed := false
		for err := range results {
			if err != nil {
				failed = true
				t.Error(err)
			}
		}
		if failed {
			return
		}
	}
	for i, user := range users {
		var gold, revision, count int64
		if err := s.db.QueryRowContext(ctx, "SELECT gold,revision FROM player WHERE user_id=?", user).Scan(&gold, &revision); err != nil {
			t.Fatal(err)
		}
		seed := int64(0)
		if i%2 == 0 {
			seed = 1
		}
		if gold != int64(1000+i*10+rounds-1) || revision != rounds+seed {
			t.Fatalf("account %d crossed wallet/revision: %d/%d", i, gold, revision)
		}
		if err := s.db.QueryRowContext(ctx, "SELECT COUNT(*) FROM inventory WHERE user_id=?", user).Scan(&count); err != nil {
			t.Fatal(err)
		}
		if count != int64(len(findTable(dumps[i].Tables, "inventory").Rows)) {
			t.Fatalf("account %d lost inventory rows: %d", i, count)
		}
	}
}

func TestSaveSameAccountStillRejectsStaleConcurrentRevisions(t *testing.T) {
	s := linkTestStore(t)
	ctx, cancel := context.WithTimeout(context.Background(), 20*time.Second)
	defer cancel()
	var database string
	if err := s.db.QueryRowContext(ctx, "SELECT DATABASE()").Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	user := tempAccount(t, s)
	owner := strconv.FormatInt(user, 10)
	seed := &Dump{Schema: s.Schema().Version, User: user, Tables: []Table{{Name: "player", Cols: []string{"user_id", "revision", "gold"}, Rows: [][]*string{instanceRow(owner, "0", "50")}}}}
	if _, _, err := s.SaveDump(ctx, user, seed); err != nil {
		t.Fatal(err)
	}
	const workers = 8
	s.db.SetMaxOpenConns(workers)
	start := make(chan struct{})
	type result struct {
		gold                     int64
		revision, serverRevision int64
		err                      error
	}
	results := make(chan result, workers)
	for i := 0; i < workers; i++ {
		go func(i int) {
			gold := int64(100 + i)
			d := &Dump{Schema: s.Schema().Version, User: user, Revision: 1, Tables: []Table{{Name: "player", Cols: []string{"user_id", "revision", "gold"}, Rows: [][]*string{instanceRow(owner, "1", strconv.FormatInt(gold, 10))}}}}
			<-start
			r, server, err := s.SaveDump(ctx, user, d)
			results <- result{gold, r, server, err}
		}(i)
	}
	close(start)
	wins, conflicts := 0, 0
	var winningGold int64
	for i := 0; i < workers; i++ {
		r := <-results
		if r.err == nil {
			wins++
			winningGold = r.gold
			if r.revision != 2 {
				t.Errorf("wrong committed revision %d", r.revision)
			}
		} else if errors.Is(r.err, ErrConflict) && r.serverRevision == 2 {
			conflicts++
		} else {
			t.Errorf("unexpected save result %+v", r)
		}
	}
	var gold, revision int64
	if err := s.db.QueryRowContext(ctx, "SELECT gold,revision FROM player WHERE user_id=?", user).Scan(&gold, &revision); err != nil {
		t.Fatal(err)
	}
	if wins != 1 || conflicts != workers-1 || gold != winningGold || revision != 2 {
		t.Fatalf("wins=%d conflicts=%d wallet=%d/%d revision=%d", wins, conflicts, gold, winningGold, revision)
	}
}
