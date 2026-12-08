package main

import "testing"

func TestStoreReviewBillingCapability(t *testing.T) {
	for _, v := range []Verifier{nil, verifierUnavailable{}, verifierAllow{}, platformVerifier{}} {
		service := &server{verifier: v}
		for platform, ready := range service.billingCapabilities() {
			if ready {
				t.Fatalf("unconfigured %s enabled", platform)
			}
		}
	}
	service := &server{verifier: platformVerifier{android: verifierAllow{}}}
	flags := service.billingCapabilities()
	if !flags["android"] || flags["ios"] || flags["onestore"] {
		t.Fatal("capability leaked between stores")
	}
}
