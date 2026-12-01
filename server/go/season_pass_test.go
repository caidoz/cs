package main

import (
	"context"
	"testing"
	"time"
)

func TestPassSeasonBoundaries(t *testing.T) {
	cases := []struct{ now, want int64 }{
		{passSeasonStart - 1, 0}, {passSeasonStart, 1}, {passSeasonStart + passSeasonDuration - 1, 1},
		{passSeasonStart + passSeasonDuration, 2}, {passSeasonStart + 2*passSeasonDuration, 3},
	}
	for _, c := range cases {
		if got := passSeasonID(c.now); got != c.want {
			t.Fatalf("season(%d)=%d want %d", c.now, got, c.want)
		}
	}
	for _, kind := range []string{"adventure", "collection", "boss"} {
		if !knownGrants([]GrantLine{{Kind: kind, Amount: 1}}) || knownGrants([]GrantLine{{Kind: kind, Amount: 2}}) {
			t.Fatalf("season grant validation: %s", kind)
		}
	}
}

func TestPurchaseSeasonPassRenewal(t *testing.T) {
	s := linkTestStore(t)
	oldEpoch := GameEpoch
	GameEpoch = time.Now().Unix() - passSeasonStart - 86400
	defer func() { GameEpoch = oldEpoch }()
	user := tempPlayer(t, s)
	product := tempProduct(t, s, "adventure", 1)
	ctx := context.Background()
	req := PurchaseReq{Platform: "android", ProductID: product, OrderID: "season-" + randomHex(t, 8)}
	first, err := s.Grant(ctx, verifierAllow{}, user, req)
	if err != nil || first.State != purchaseGranted {
		t.Fatalf("first season grant: %+v %v", first, err)
	}
	replay, err := s.Grant(ctx, verifierAllow{}, user, req)
	if err != nil || !replay.Repeat || replay.State != purchaseGranted {
		t.Fatalf("receipt replay: %+v %v", replay, err)
	}
	req.OrderID = "season-" + randomHex(t, 8)
	duplicate, err := s.Grant(ctx, verifierAllow{}, user, req)
	if err != nil || duplicate.State != purchaseRejected {
		t.Fatalf("second order in same season: %+v %v", duplicate, err)
	}
	GameEpoch -= passSeasonDuration
	req.OrderID = "season-" + randomHex(t, 8)
	renewal, err := s.Grant(ctx, verifierAllow{}, user, req)
	if err != nil || renewal.State != purchaseGranted {
		t.Fatalf("next season renewal: %+v %v", renewal, err)
	}
	var entitlement int
	if err = s.db.QueryRow("SELECT own_adventure FROM player WHERE user_id = ?", user).Scan(&entitlement); err != nil || entitlement != 2 {
		t.Fatalf("season entitlement=%d %v", entitlement, err)
	}
}
