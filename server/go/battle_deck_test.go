package main

import "testing"

func TestMaximumBattleDeckIncludesEveryLowerLevel(t *testing.T) {
	for gem := 0; gem <= 3; gem++ {
		if got := effectiveBattleDeckLevel(gem, false); got != gem {
			t.Fatalf("unpaid level changed: gem=%d got=%d", gem, got)
		}
		if got := effectiveBattleDeckLevel(gem, true); got != 4 {
			t.Fatalf("verified maximum deck requires lower purchases: gem=%d got=%d", gem, got)
		}
	}
}
