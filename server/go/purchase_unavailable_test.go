package main

import (
	"context"
	"errors"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
	"time"
)

func TestUnconfiguredReceiptVerifierDoesNotAcceptUnverifiedPurchase(t *testing.T) {
	err := (verifierUnavailable{}).Verify(context.Background(), PurchaseReq{
		Platform: "android", ProductID: "grid_32", OrderID: "not-a-store-order", Receipt: "not-a-store-receipt",
	})
	if !errors.Is(err, errPurchaseVerificationUnavailable) {
		t.Fatal(err)
	}
}

func TestPurchaseUnavailableRetainsReceiptAndAssets(t *testing.T) {
	s := linkTestStore(t)
	user := tempPlayer(t, s)
	product := tempProduct(t, s, "coin", 123)
	order := "unconfigured-" + randomHex(t, 8)
	req := PurchaseReq{Platform: "android", ProductID: product, OrderID: order, Receipt: "not-a-store-receipt"}
	for _, verifier := range []Verifier{nil, verifierUnavailable{}} {
		if _, err := s.Grant(context.Background(), verifier, user, req); !errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Fatal(err)
		}
	}
	previousKey := tokenKey
	tokenKey = []byte(strings.Repeat("local-test-key", 4))
	t.Cleanup(func() { tokenKey = previousKey })
	token, _ := MakeToken(user, time.Now())
	server := &server{store: s, verifier: verifierUnavailable{}}
	for attempt := 0; attempt < 2; attempt++ {
		body := "#platform\tandroid\n#product_id\t" + product + "\n#order_id\t" + order + "\n#receipt\tnot-a-store-receipt\n"
		r := httptest.NewRequest(http.MethodPost, "/v1/purchase", strings.NewReader(body))
		r.Header.Set("Authorization", "Bearer "+token)
		w := httptest.NewRecorder()
		server.handlePurchase(w, r)
		if w.Code != http.StatusServiceUnavailable || w.Header().Get("Retry-After") == "" || strings.Contains(w.Body.String(), "#purchase\trejected") {
			t.Fatalf("receipt was acknowledged or made terminal: %d %s", w.Code, w.Body.String())
		}
	}
	var receipts, gold, coin, revision int64
	if err := s.db.QueryRow(`SELECT COUNT(*) FROM purchase WHERE platform=? AND order_id=?`, req.Platform, order).Scan(&receipts); err != nil {
		t.Fatal(err)
	}
	if err := s.db.QueryRow(`SELECT gold,coin,revision FROM player WHERE user_id=?`, user).Scan(&gold, &coin, &revision); err != nil {
		t.Fatal(err)
	}
	if receipts != 0 || gold != 0 || coin != 0 || revision != 1 {
		t.Fatalf("unverified request changed receipt or assets: receipts=%d gold=%d coin=%d revision=%d", receipts, gold, coin, revision)
	}
}
