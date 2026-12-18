package main

import "testing"

func TestSiegeEconomicBounds(t *testing.T) {
	for stage := 0; stage < 19; stage++ {
		if siegeFee(stage) != 300*int64(stage+1) {
			t.Fatal("fee", stage)
		}
		for _, gold := range []int64{0, 1, 9, 10, 999, 99990000} {
			loot := siegeLoot(gold, stage)
			if loot < 0 || loot > gold/10 || loot > 1500*int64(stage+1) {
				t.Fatal("loot", stage, gold, loot)
			}
		}
	}
	for _, bad := range []string{"", "bad", "0000000000000000000000000000000z"} {
		if validSiegeNonce(bad) {
			t.Fatal("invalid receipt", bad)
		}
	}
	n, e := siegeNonce()
	if e != nil || !validSiegeNonce(n) {
		t.Fatal("receipt generation", e)
	}
	if siegeDay(15*3600-1) != 0 || siegeDay(15*3600) != 1 {
		t.Fatal("KST boundary")
	}
	for _, name := range []string{"siege_encounter", "siege_settlement", "siege_economy"} {
		if !serverOnlyTables[name] {
			t.Fatal("client must not own", name)
		}
	}
}
