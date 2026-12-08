package main

import (
	"context"
	"crypto/rand"
	"crypto/rsa"
	"crypto/x509"
	"encoding/json"
	"encoding/pem"
	"errors"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
)

func testGoogleVerifier(t *testing.T, api *httptest.Server, tokenStatus int) *googlePlayVerifier {
	t.Helper()

	key, err := rsa.GenerateKey(rand.Reader, 2048)

	if err != nil {
		t.Fatal(err)
	}

	der, _ := x509.MarshalPKCS8PrivateKey(key)
	pemKey := string(pem.EncodeToMemory(&pem.Block{Type: "PRIVATE KEY", Bytes: der}))
	tokens := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.Method != http.MethodPost || !strings.Contains(r.FormValue("assertion"), ".") {
			t.Errorf("토큰 요청이 이상하다")
		}

		w.WriteHeader(tokenStatus)
		_, _ = w.Write([]byte(`{"access_token":"tok","expires_in":3600}`))
	}))

	t.Cleanup(tokens.Close)

	raw, _ := json.Marshal(map[string]string{
		"client_email": "sa@example.iam.gserviceaccount.com",
		"private_key":  pemKey,
		"token_uri":    tokens.URL,
	})
	v, err := newGooglePlayVerifier("kr.bigpixel.cs", raw)

	if err != nil {
		t.Fatal(err)
	}

	v.apiURL = api.URL

	return v
}

func playServer(t *testing.T, status int, body string) *httptest.Server {
	t.Helper()

	s := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		want := "/androidpublisher/v3/applications/kr.bigpixel.cs/purchases/productsv2/tokens/TOKEN1"

		if r.URL.Path != want || r.Header.Get("Authorization") != "Bearer tok" {
			t.Errorf("요청이 이상하다: %s %q", r.URL.Path, r.Header.Get("Authorization"))
		}

		w.WriteHeader(status)
		_, _ = w.Write([]byte(body))
	}))

	t.Cleanup(s.Close)

	return s
}

var goodPurchase = `{"productLineItem":[{"productId":"coin_01"}],
	"purchaseStateContext":{"purchaseState":"PURCHASED"},"orderId":"GPA.1"}`

func playReq() PurchaseReq {
	return PurchaseReq{Platform: "android", ProductID: "coin_01", OrderID: "GPA.1", Receipt: "TOKEN1"}
}

func TestGoogleVerifierAcceptsRealPurchase(t *testing.T) {
	v := testGoogleVerifier(t, playServer(t, 200, goodPurchase), 200)

	if err := v.Verify(context.Background(), playReq()); err != nil {
		t.Fatalf("정상 구매가 거절됐다: %v", err)
	}
}

func TestGoogleVerifierRejectsMismatches(t *testing.T) {
	cases := map[string]PurchaseReq{}

	r := playReq()
	r.ProductID = "coin_06"
	cases["다른 상품"] = r

	r = playReq()
	r.OrderID = "GPA.2"
	cases["다른 거래 ID"] = r

	for name, req := range cases {
		v := testGoogleVerifier(t, playServer(t, 200, goodPurchase), 200)
		err := v.Verify(context.Background(), req)

		if err == nil || errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Fatalf("%s: 영구 거절이어야 한다, got %v", name, err)
		}
	}

	for _, state := range []string{"PENDING", "CANCELLED", ""} {
		body := strings.Replace(goodPurchase, "PURCHASED", state, 1)
		v := testGoogleVerifier(t, playServer(t, 200, body), 200)
		err := v.Verify(context.Background(), playReq())

		if err == nil || errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Fatalf("상태 %q: 영구 거절이어야 한다, got %v", state, err)
		}
	}
}

func TestGoogleVerifierUnknownTokenIsPermanentButOutageIsRetryable(t *testing.T) {
	for _, status := range []int{400, 404, 410} {
		v := testGoogleVerifier(t, playServer(t, status, `{}`), 200)
		err := v.Verify(context.Background(), playReq())

		if err == nil || errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Fatalf("%d: 가짜 토큰은 영구 거절이어야 한다, got %v", status, err)
		}
	}

	for _, status := range []int{401, 403, 500, 503} {
		v := testGoogleVerifier(t, playServer(t, status, `{}`), 200)
		err := v.Verify(context.Background(), playReq())

		if !errors.Is(err, errPurchaseVerificationUnavailable) {
			t.Fatalf("%d: 재시도 가능 오류여야 한다, got %v", status, err)
		}
	}

	v := testGoogleVerifier(t, playServer(t, 200, goodPurchase), 500)

	if err := v.Verify(context.Background(), playReq()); !errors.Is(err, errPurchaseVerificationUnavailable) {
		t.Fatalf("토큰 발급 실패는 재시도 가능 오류여야 한다, got %v", err)
	}
}

func TestPlatformVerifierOnlyServesAndroid(t *testing.T) {
	v := testGoogleVerifier(t, playServer(t, 200, goodPurchase), 200)
	pv := platformVerifier{android: v}
	req := playReq()
	req.Platform = "test"

	if err := pv.Verify(context.Background(), req); !errors.Is(err, errPurchaseVerificationUnavailable) {
		t.Fatalf("android 가 아닌 영수증은 지급하면 안 된다, got %v", err)
	}

	if err := pv.Verify(context.Background(), playReq()); err != nil {
		t.Fatalf("android 영수증은 통과해야 한다: %v", err)
	}
}

func TestVerifierFromEnvDefaultsOff(t *testing.T) {
	t.Setenv("GOOGLE_PLAY_SA_FILE", "")

	v, on, err := verifierFromEnv()

	if err != nil || on {
		t.Fatalf("설정이 없으면 꺼져야 한다: on=%v err=%v", on, err)
	}

	if verr := v.Verify(context.Background(), playReq()); !errors.Is(verr, errPurchaseVerificationUnavailable) {
		t.Fatalf("꺼진 검증기는 재시도 가능 오류, got %v", verr)
	}
}
