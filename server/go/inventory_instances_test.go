package main

import (
	"context"
	"strconv"
	"testing"
)

func instanceRow(values ...string) []*string {
	row := make([]*string, len(values))
	for i, value := range values {
		v := value
		row[i] = &v
	}
	return row
}

func TestInventoryInstancesPreserveDuplicateKindsAndMetadata(t *testing.T) {
	s := linkTestStore(t)
	ctx := context.Background()
	var database string
	if err := s.db.QueryRow(`SELECT DATABASE()`).Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	user := tempAccount(t, s)
	owner := strconv.FormatInt(user, 10)
	dump := &Dump{Schema: s.Schema().Version, User: user, Tables: []Table{
		{Name: "player", Cols: []string{"user_id", "revision", "gold"}, Rows: [][]*string{instanceRow(owner, "0", "50")}},
		{Name: "inventory", Cols: []string{"item_uid", "user_id", "item_type", "detail", "grade", "lv", "cnt", "cooldown", "source_slot"}, Rows: [][]*string{
			instanceRow("101", owner, "0", "0", "0", "1", "1", "5", "999"),
			instanceRow("102", owner, "0", "0", "0", "1", "1", "7", "999"),
			instanceRow("103", owner, "0", "0", "0", "0", "0", "0", "999"),
		}},
		{Name: "inventory_option", Cols: []string{"item_uid", "slot", "opt_type", "opt_value"}, Rows: [][]*string{instanceRow("101", "0", "1", "12"), instanceRow("102", "0", "1", "34")}},
		{Name: "inventory_socket", Cols: []string{"item_uid", "slot", "gem"}, Rows: [][]*string{instanceRow("101", "0", "2"), instanceRow("102", "0", "3")}},
	}}
	if revision, _, err := s.SaveDump(ctx, user, dump); err != nil || revision != 1 {
		t.Fatalf("duplicate-kind save failed: revision=%d %v", revision, err)
	}
	var count, quantity int64
	if err := s.db.QueryRow(`SELECT COUNT(*),SUM(cnt) FROM inventory WHERE user_id=?`, user).Scan(&count, &quantity); err != nil {
		t.Fatal(err)
	}
	if count != 3 || quantity != 2 {
		t.Fatalf("ownership quantities changed: rows=%d quantity=%d", count, quantity)
	}
	rows, err := s.db.Query(`SELECT i.cooldown,o.opt_value,s.gem FROM inventory i JOIN inventory_option o ON o.item_uid=i.item_uid JOIN inventory_socket s ON s.item_uid=i.item_uid WHERE i.user_id=? ORDER BY i.cooldown`, user)
	if err != nil {
		t.Fatal(err)
	}
	defer rows.Close()
	actual := [][3]int{}
	for rows.Next() {
		var entry [3]int
		if err := rows.Scan(&entry[0], &entry[1], &entry[2]); err != nil {
			t.Fatal(err)
		}
		actual = append(actual, entry)
	}
	if err := rows.Err(); err != nil {
		t.Fatal(err)
	}
	if len(actual) != 2 || actual[0] != [3]int{5, 12, 2} || actual[1] != [3]int{7, 34, 3} {
		t.Fatalf("instance metadata attached to wrong item: %v", actual)
	}
	// A duplicate packet identity is invalid even though duplicate kinds are valid.
	dump.Revision = 1
	dump.Tables[0].Rows[0] = instanceRow(owner, "1", "999")
	dump.Tables[1].Rows[1][0] = dump.Tables[1].Rows[0][0]
	if _, _, err := s.SaveDump(ctx, user, dump); err == nil {
		t.Fatal("duplicate submitted item_uid accepted")
	}
	var gold, revision int64
	if err := s.db.QueryRow(`SELECT gold,revision FROM player WHERE user_id=?`, user).Scan(&gold, &revision); err != nil {
		t.Fatal(err)
	}
	if gold != 50 || revision != 1 {
		t.Fatalf("invalid inventory partially committed wallet: %d %d", gold, revision)
	}
	if err := s.db.QueryRow(`SELECT COUNT(*),SUM(cnt) FROM inventory WHERE user_id=?`, user).Scan(&count, &quantity); err != nil {
		t.Fatal(err)
	}
	if count != 3 || quantity != 2 {
		t.Fatalf("invalid request changed old inventory: rows=%d quantity=%d", count, quantity)
	}
}
