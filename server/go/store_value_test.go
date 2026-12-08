package main

import (
	"context"
	"fmt"
	"os"
	"testing"
)

// Uses a disposable database seeded with the actual catalog, not synthetic SKUs.
func TestStoreValueCatalogPurchases(t *testing.T) {
	if os.Getenv("CS_TEST_STORE_CATALOG") != "1" {
		t.Skip("requires isolated actual catalog")
	}
	s := linkTestStore(t)
	user := tempPlayer(t, s)
	var expected int64
	for i, amount := range []int64{110, 240, 750, 3500, 10000, 25000} {
		req := PurchaseReq{Platform: "android", ProductID: fmt.Sprintf("coin_%02d", i+1), OrderID: "catalog-" + randomHex(t, 10)}
		got, err := s.Grant(context.Background(), verifierAllow{}, user, req)
		if err != nil || got.State != purchaseGranted || got.Granted != fmt.Sprintf("coin:%d", amount) {
			t.Fatalf("catalog grant: %+v %v", got, err)
		}
		expected += amount
		if coinOf(t, s, user) != expected {
			t.Fatal("wrong actual wallet grant")
		}
		replay, err := s.Grant(context.Background(), verifierAllow{}, user, req)
		if err != nil || !replay.Repeat || coinOf(t, s, user) != expected {
			t.Fatal("receipt replay granted twice")
		}
	}
}

func TestStoreValueCachedEntitlementsAreNotAuthority(t *testing.T) {
	if os.Getenv("CS_TEST_STORE_CATALOG") != "1" {
		t.Skip("requires isolated catalog")
	}
	s := linkTestStore(t)
	ctx := context.Background()
	user := tempPlayer(t, s)
	var database string
	if err := s.db.QueryRow("SELECT DATABASE()").Scan(&database); err != nil {
		t.Fatal(err)
	}
	if err := s.LoadSchema(ctx, database); err != nil {
		t.Fatal(err)
	}
	if _, err := s.db.Exec("UPDATE player SET own_adventure=1 WHERE user_id=?", user); err != nil {
		t.Fatal(err)
	}
	zero, one := "0", "1"
	var version int64
	if err := s.db.QueryRow("SELECT MAX(version) FROM schema_version").Scan(&version); err != nil {
		t.Fatal(err)
	}
	d := &Dump{Schema: version, User: user, Revision: 1, Tables: []Table{{Name: "player", Cols: []string{"gold", "own_adventure", "own_grid32"}, Rows: [][]*string{{&zero, &zero, &one}}}}}
	if _, _, err := s.SaveDump(ctx, user, d); err != nil {
		t.Fatal(err)
	}
	var adventure, grid int
	if err := s.db.QueryRow("SELECT own_adventure,own_grid32 FROM player WHERE user_id=?", user).Scan(&adventure, &grid); err != nil || adventure != 1 || grid != 0 {
		t.Fatalf("client cache changed authority: %d %d %v", adventure, grid, err)
	}
}
