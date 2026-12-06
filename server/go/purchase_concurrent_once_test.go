package main

import (
	"context"
	"fmt"
	"sync"
	"testing"
	"time"
)

type verifierFunc func(context.Context, PurchaseReq) error

func (f verifierFunc) Verify(ctx context.Context, req PurchaseReq) error { return f(ctx, req) }

func TestPurchaseOnceDifferentOrdersConcurrent(t *testing.T) {
	s := linkTestStore(t)
	user := tempPlayer(t, s)
	product := tempProduct(t, s, "coin", 500)
	if _, err := s.db.Exec(`UPDATE product SET kind='noncon' WHERE product_id=?`, product); err != nil {
		t.Fatal(err)
	}
	ctx, cancel := context.WithTimeout(context.Background(), 15*time.Second)
	defer cancel()
	const count = 8
	s.db.SetMaxOpenConns(count) // All grant transactions can occupy the whole pool.
	var ready, finished sync.WaitGroup
	ready.Add(count)
	finished.Add(count)
	release := make(chan struct{})
	verifier := verifierFunc(func(ctx context.Context, req PurchaseReq) error {
		ready.Done()
		select {
		case <-release:
			return nil
		case <-ctx.Done():
			return ctx.Err()
		}
	})
	results := make(chan PurchaseResult, count)
	errors := make(chan error, count)
	for i := 0; i < count; i++ {
		go func(i int) {
			defer finished.Done()
			result, err := s.Grant(ctx, verifier, user, PurchaseReq{Platform: "ios", ProductID: product, OrderID: fmt.Sprintf("once-%s-%d", product, i)})
			results <- result
			errors <- err
		}(i)
	}
	allReady := make(chan struct{})
	go func() { ready.Wait(); close(allReady) }()
	select {
	case <-allReady:
	case <-ctx.Done():
		close(release)
		finished.Wait()
		t.Fatal("purchase verification did not reach concurrent boundary")
	}
	close(release)
	finished.Wait()
	close(results)
	close(errors)
	for err := range errors {
		if err != nil {
			t.Fatal(err)
		}
	}
	granted := 0
	for result := range results {
		if result.State == purchaseGranted {
			granted++
		}
	}
	if got := coinOf(t, s, user); got != 500 || granted != 1 {
		t.Fatalf("one-time SKU granted for different concurrent orders: grants=%d coin=%d", granted, got)
	}
}
