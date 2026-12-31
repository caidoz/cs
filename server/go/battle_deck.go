package main

// A verified maximum-deck entitlement includes every smaller deck. The paid
// flag remains authoritative; do not forge gem-purchase history or refunds.
func effectiveBattleDeckLevel(gemLevel int, paid bool) int {
	if paid {
		return 4
	}
	return gemLevel
}
