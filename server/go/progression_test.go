package main

import "testing"

func TestProgressionEntitlementGrants(t *testing.T) {
	keys := []string{"adventure", "collection", "boss", "robin", "diana", "maxx", "grid32"}
	for _, key := range keys {
		if grantColumn[key] != "own_"+key && seasonPassColumns[key] != "own_"+key {
			t.Fatalf("missing receipt entitlement %s", key)
		}
		if !knownGrants([]GrantLine{{Kind: key, Amount: 1}}) {
			t.Fatalf("entitlement rejected %s", key)
		}
	}
	if knownGrants([]GrantLine{{Kind: "own_grid32 = 1; DROP TABLE player", Amount: 1}}) {
		t.Fatal("untrusted grant accepted")
	}
}
