package main

import (
	"context"
	"crypto/ecdsa"
	"crypto/elliptic"
	"crypto/rand"
	"crypto/sha256"
	"crypto/x509"
	"encoding/base64"
	"encoding/json"
	"encoding/pem"
	"errors"
	"math/big"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
)

func appleSignedTx(t appleTransaction) string {
	head := b64([]byte(`{"alg":"ES256"}`))
	body, _ := json.Marshal(t)

	return head + "." + b64(body) + "." + b64([]byte("sig"))
}

func testAppleVerifier(t *testing.T, prod, sandbox *httptest.Server) (*appleVerifier, *ecdsa.PublicKey) {
	t.Helper()

	key, err := ecdsa.GenerateKey(elliptic.P256(), rand.Reader)

	if err != nil {
		t.Fatal(err)
	}

	der, _ := x509.MarshalPKCS8PrivateKey(key)
	pemKey := pem.EncodeToMemory(&pem.Block{Type: "PRIVATE KEY", Bytes: der})
	v, err := newAppleVerifier("kr.bigpixel.cs", "KEYID12345", "issuer-uuid", pemKey)

	if err != nil {
		t.Fatal(err)
	}

	v.prodURL = prod.URL
	v.sandboxURL = sandbox.URL

	return v, &key.PublicKey
}

func appleServer(t *testing.T, status int, tx *appleTransaction, calls *int) *httptest.Server {
	t.Helper()

	s := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if calls != nil {
			*calls++
		}

		if r.URL.Path != "/inApps/v1/transactions/2000000123456789" {
			t.Errorf("경로가 이상하다: %s", r.URL.Path)
		}

		if !strings.HasPrefix(r.Header.Get("Authorization"), "Bearer ") {
			t.Errorf("인증 헤더가 없다")
		}

		w.WriteHeader(status)

		if tx != nil {
			_ = json.NewEncoder(w).Encode(map[string]string{"signedTransactionInfo": appleSignedTx(*tx)})
		}
	}))

	t.Cleanup(s.Close)

	return s
}

func goodAppleTx() appleTransaction {
	return appleTransaction{BundleID: "kr.bigpixel.cs", ProductID: "coin_01",
		TransactionID: "2000000123456789", Environment: "Production"}
}

func appleReq() PurchaseReq {
	return PurchaseReq{Platform: "ios", ProductID: "coin_01", OrderID: "2000000123456789", Receipt: "2000000123456789"}
}

func TestAppleAuthTokenIsValidES256(t *testing.T) {
	none := appleServer(t, 404, nil, nil)
	v, pub := testAppleVerifier(t, none, none)
	tok, err := v.authToken()

	if err != nil {
		t.Fatal(err)
	}

	parts := strings.Split(tok, ".")

	if len(parts) != 3 {
		t.Fatalf("JWT 형식이 아니다: %q", tok)
	}

	var head map[string]string
	raw, _ := base64.RawURLEncoding.DecodeString(parts[0])
	_ = json.Unmarshal(raw, &head)

	if head["alg"] != "ES256" || head["kid"] != "KEYID12345" || head["typ"] != "JWT" {
		t.Fatalf("헤더가 틀렸다: %v", head)
	}

	var claims map[string]any
	raw, _ = base64.RawURLEncoding.DecodeString(parts[1])
	_ = json.Unmarshal(raw, &claims)

	if claims["iss"] != "issuer-uuid" || claims["aud"] != "appstoreconnect-v1" || claims["bid"] != "kr.bigpixel.cs" {
		t.Fatalf("클레임이 틀렸다: %v", claims)
	}

	sig, _ := base64.RawURLEncoding.DecodeString(parts[2])

	if len(sig) != 64 {
		t.Fatalf("서명은 r||s 64바이트여야 한다: %d", len(sig))
	}

	sum := sha256.Sum256([]byte(parts[0] + "." + parts[1]))

	if !ecdsa.Verify(pub, sum[:], new(big.Int).SetBytes(sig[:32]), new(big.Int).SetBytes(sig[32:])) {
		t.Fatal("서명이 공개키로 검증되지 않는다")
	}

	again, _ := v.authToken()

	if again != tok {
		t.Fatal("토큰을 재사용해야 한다")
	}
}

func TestAppleVerifyAccepts(t *testing.T) {
	tx := goodAppleTx()
	prod := appleServer(t, 200, &tx, nil)
	sandbox := appleServer(t, 404, nil, nil)
	v, _ := testAppleVerifier(t, prod, sandbox)

	if err := v.Verify(context.Background(), appleReq()); err != nil {
		t.Fatalf("정상 거래가 거절됐다: %v", err)
	}
}

func TestAppleVerifyFallsBackToSandbox(t *testing.T) {
	tx := goodAppleTx()
	tx.Environment = "Sandbox"
	prodCalls := 0
	prod := appleServer(t, 404, nil, &prodCalls)
	sandbox := appleServer(t, 200, &tx, nil)
	v, _ := testAppleVerifier(t, prod, sandbox)

	if err := v.Verify(context.Background(), appleReq()); err != nil {
		t.Fatalf("샌드박스 거래가 거절됐다: %v", err)
	}

	if prodCalls != 1 {
		t.Fatalf("운영에 먼저 물어야 한다: %d", prodCalls)
	}
}

func TestAppleVerifyRejectsUnknownTransactionPermanently(t *testing.T) {
	prod := appleServer(t, 404, nil, nil)
	sandbox := appleServer(t, 404, nil, nil)
	v, _ := testAppleVerifier(t, prod, sandbox)
	err := v.Verify(context.Background(), appleReq())

	if err == nil || errors.Is(err, errPurchaseVerificationUnavailable) {
		t.Fatalf("없는 거래는 영구 거절이어야 한다: %v", err)
	}
}

func TestAppleVerifyMismatchesAreRejected(t *testing.T) {
	cases := map[string]func(*appleTransaction){
		"다른 번들":  func(x *appleTransaction) { x.BundleID = "com.other.app" },
		"다른 상품":  func(x *appleTransaction) { x.ProductID = "coin_06" },
		"다른 거래":  func(x *appleTransaction) { x.TransactionID = "1" },
		"환불된 거래": func(x *appleTransaction) { x.RevocationDate = 1700000000000 },
	}

	for name, mutate := range cases {
		tx := goodAppleTx()
		mutate(&tx)
		prod := appleServer(t, 200, &tx, nil)
		sandbox := appleServer(t, 404, nil, nil)
		v, _ := testAppleVerifier(t, prod, sandbox)
		err := v.Verify(context.Background(), appleReq())

		if err == nil || errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Errorf("%s: 영구 거절이어야 한다: %v", name, err)
		}
	}
}

func TestAppleVerifyServerTroubleIsRetryable(t *testing.T) {
	for _, status := range []int{401, 403, 429, 500, 503} {
		prod := appleServer(t, status, nil, nil)
		sandbox := appleServer(t, 404, nil, nil)
		v, _ := testAppleVerifier(t, prod, sandbox)
		err := v.Verify(context.Background(), appleReq())

		if !errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Errorf("상태 %d 는 재시도 가능 오류여야 한다: %v", status, err)
		}
	}
}

func TestAppleVerifyRejectsBadInput(t *testing.T) {
	prod := appleServer(t, 200, nil, nil)
	v, _ := testAppleVerifier(t, prod, prod)

	for _, id := range []string{"", "abc", "../../etc"} {
		req := appleReq()
		req.OrderID = id
		err := v.Verify(context.Background(), req)

		if err == nil || errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Errorf("거래 ID %q 는 영구 거절이어야 한다: %v", id, err)
		}
	}

	android := appleReq()
	android.Platform = "android"

	if err := v.Verify(context.Background(), android); !errors.Is(err, errPurchaseVerificationUnavailable) {
		t.Errorf("다른 플랫폼은 이 검증기가 못 본다: %v", err)
	}
}

func TestAppleVerifierRejectsBadKey(t *testing.T) {
	if _, err := newAppleVerifier("", "KEY", "issuer", []byte("not pem")); err == nil {
		t.Error("PEM 이 아닌 키를 받았다")
	}

	if _, err := newAppleVerifier("", "", "issuer", nil); err == nil {
		t.Error("키 ID 없이 만들어졌다")
	}
}

func TestPlatformVerifierRoutesIOS(t *testing.T) {
	pv := platformVerifier{ios: verifierAllow{}}

	if err := pv.Verify(context.Background(), PurchaseReq{Platform: "ios"}); err != nil {
		t.Errorf("ios 는 ios 검증기로 가야 한다: %v", err)
	}

	if err := pv.Verify(context.Background(), PurchaseReq{Platform: "android"}); !errors.Is(err, errPurchaseVerificationUnavailable) {
		t.Errorf("android 검증기가 없으면 지급 불가여야 한다: %v", err)
	}
}
