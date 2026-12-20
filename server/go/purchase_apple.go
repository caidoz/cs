// Apple App Store 영수증 검증.
//
// 클라이언트(StoreKit 2)가 보낸 거래 ID 를 Apple 의 App Store Server API 에
// 직접 물어 본다. 클라이언트가 한 말은 믿지 않는다. 확인하는 것은 다섯이다.
//
//   - 이 거래가 우리 앱(번들)의 것인가
//   - 요청한 상품이 그 거래의 상품인가
//   - 거래 ID(transactionId)가 요청과 같은가
//   - 환불·취소(revocationDate)되지 않았는가
//   - 환경(운영/샌드박스)은 Apple 이 알려 준 대로 받아들인다
//
// 판정이 안 나는 경우(네트워크, Apple 5xx, 인증 문제)는 재시도 가능한 오류로
// 돌려준다. 그래야 클라이언트가 대기 장부를 지우지 않는다. 거래가 없거나 값이
// 맞지 않는 경우만 영구 거절이다. 구글 검증기와 같은 약속이다.
//
// 클라이언트는 Platform "ios", OrderID 와 Receipt 에 거래 ID 를 보낸다.
// (StoreKit 2 의 Transaction.id. 복원된 비소모품도 같다.)
//
// Apple 은 TestFlight·샌드박스 거래를 운영 API 에 물으면 404 를 준다.
// 그래서 운영에서 404 이면 샌드박스에 한 번 더 묻는다(Apple 의 안내).
//
// 설정(환경 변수)
//
//	APPLE_IAP_KEY_FILE     앱 내 구입 키(.p8) 파일 경로. 없으면 검증 꺼짐.
//	APPLE_IAP_KEY_ID       키 ID (App Store Connect → 사용자 및 액세스 → 통합 → 앱 내 구입)
//	APPLE_IAP_ISSUER_ID    발급자 ID(Issuer ID)
//	APPLE_BUNDLE_ID        앱 번들 ID (기본 kr.bigpixel.cs)
package main

import (
	"context"
	"crypto/ecdsa"
	"crypto/rand"
	"crypto/sha256"
	"crypto/x509"
	"encoding/base64"
	"encoding/json"
	"encoding/pem"
	"errors"
	"fmt"
	"io"
	"net/http"
	"net/url"
	"os"
	"strconv"
	"strings"
	"sync"
	"time"
)

const (
	appleProductionURL = "https://api.storekit.itunes.apple.com"
	appleSandboxURL    = "https://api.storekit-sandbox.itunes.apple.com"
	appleDefaultBundle = "kr.bigpixel.cs"
)

type appleVerifier struct {
	bundle string
	keyID  string
	issuer string
	key    *ecdsa.PrivateKey
	http   *http.Client

	prodURL    string // 시험에서 바꾼다
	sandboxURL string

	mu      sync.Mutex
	token   string
	expires time.Time
}

// newAppleVerifier 는 .p8(PKCS#8 EC) 내용으로 검증기를 만든다.
func newAppleVerifier(bundle, keyID, issuer string, p8 []byte) (*appleVerifier, error) {
	if keyID == "" || issuer == "" {
		return nil, errors.New("APPLE_IAP_KEY_ID 와 APPLE_IAP_ISSUER_ID 가 필요하다")
	}

	block, _ := pem.Decode(p8)

	if block == nil {
		return nil, errors.New("앱 내 구입 키가 PEM 이 아니다")
	}

	parsed, err := x509.ParsePKCS8PrivateKey(block.Bytes)

	if err != nil {
		return nil, fmt.Errorf("앱 내 구입 키를 못 읽었다: %w", err)
	}

	key, ok := parsed.(*ecdsa.PrivateKey)

	if !ok {
		return nil, errors.New("앱 내 구입 키가 EC 키가 아니다")
	}

	if bundle == "" {
		bundle = appleDefaultBundle
	}

	return &appleVerifier{
		bundle:     bundle,
		keyID:      keyID,
		issuer:     issuer,
		key:        key,
		http:       &http.Client{Timeout: 15 * time.Second},
		prodURL:    appleProductionURL,
		sandboxURL: appleSandboxURL,
	}, nil
}

// authToken 은 App Store Server API 에 쓰는 ES256 JWT 다. 만료 전까지 재사용한다.
func (v *appleVerifier) authToken() (string, error) {
	v.mu.Lock()
	defer v.mu.Unlock()

	if v.token != "" && time.Now().Add(time.Minute).Before(v.expires) {
		return v.token, nil
	}

	now := time.Now()
	head, _ := json.Marshal(map[string]string{"alg": "ES256", "kid": v.keyID, "typ": "JWT"})
	claims, _ := json.Marshal(map[string]any{
		"iss": v.issuer,
		"iat": now.Unix(),
		"exp": now.Add(30 * time.Minute).Unix(), // Apple 은 60분 이하만 받는다
		"aud": "appstoreconnect-v1",
		"bid": v.bundle,
	})
	signing := b64(head) + "." + b64(claims)
	sum := sha256.Sum256([]byte(signing))
	r, s, err := ecdsa.Sign(rand.Reader, v.key, sum[:])

	if err != nil {
		return "", fmt.Errorf("%w: JWT 서명 실패: %v", errPurchaseVerificationUnavailable, err)
	}

	// JWS 의 ES256 서명은 DER 이 아니라 r||s 각 32바이트다.
	sig := make([]byte, 64)

	r.FillBytes(sig[:32])
	s.FillBytes(sig[32:])

	v.token = signing + "." + b64(sig)
	v.expires = now.Add(30 * time.Minute)

	return v.token, nil
}

// appleTransaction 은 서명된 거래 정보(JWS) 중 쓰는 칸이다.
type appleTransaction struct {
	BundleID       string `json:"bundleId"`
	ProductID      string `json:"productId"`
	TransactionID  string `json:"transactionId"`
	RevocationDate int64  `json:"revocationDate"`
	Environment    string `json:"environment"`
}

// checkAppleTransaction 은 거래가 요청과 맞는지 본다. 네트워크와 무관한 순수 판정이다.
func checkAppleTransaction(t appleTransaction, bundle string, req PurchaseReq) error {
	if t.BundleID != bundle {
		return errors.New("다른 앱의 거래다")
	}

	if t.ProductID != req.ProductID {
		return errors.New("거래의 상품이 요청과 다르다")
	}

	if t.TransactionID != req.OrderID {
		return errors.New("거래 ID 가 다르다")
	}

	if t.RevocationDate != 0 {
		return errors.New("환불·취소된 거래다")
	}

	return nil
}

// decodeAppleJWS 는 JWS 의 본문만 읽는다. 이 값은 Apple 서버가 TLS 로 직접 준 것이다.
func decodeAppleJWS(jws string) (appleTransaction, error) {
	var t appleTransaction
	parts := strings.Split(jws, ".")

	if len(parts) != 3 {
		return t, errors.New("서명된 거래 정보 형식이 아니다")
	}

	raw, err := base64.RawURLEncoding.DecodeString(parts[1])

	if err != nil {
		return t, err
	}

	return t, json.Unmarshal(raw, &t)
}

// lookup 은 한 환경(base)에 거래를 묻는다. found=false 는 Apple 이 모른다는 뜻(404)이다.
func (v *appleVerifier) lookup(ctx context.Context, base, transactionID string) (t appleTransaction, found bool, err error) {
	token, err := v.authToken()

	if err != nil {
		return t, false, err
	}

	endpoint := base + "/inApps/v1/transactions/" + url.PathEscape(transactionID)
	hreq, err := http.NewRequestWithContext(ctx, http.MethodGet, endpoint, nil)

	if err != nil {
		return t, false, err
	}

	hreq.Header.Set("Authorization", "Bearer "+token)

	resp, err := v.http.Do(hreq)

	if err != nil {
		return t, false, fmt.Errorf("%w: %v", errPurchaseVerificationUnavailable, err)
	}

	defer resp.Body.Close()

	body, _ := io.ReadAll(io.LimitReader(resp.Body, 256*1024))

	switch {
	case resp.StatusCode == http.StatusOK:
	case resp.StatusCode == http.StatusNotFound:
		return t, false, nil
	case resp.StatusCode == http.StatusBadRequest:
		// 거래 ID 형식이 틀렸다. 가짜 요청이다.
		return t, false, fmt.Errorf("Apple 이 거래 ID 를 거절했다 (%d)", resp.StatusCode)
	default:
		// 401 은 키·발급자 설정 문제이므로 영구 거절이 아니다. 429·5xx 도 마찬가지.
		return t, false, fmt.Errorf("%w: Apple 응답 %d", errPurchaseVerificationUnavailable, resp.StatusCode)
	}

	var out struct {
		Signed string `json:"signedTransactionInfo"`
	}

	if err := json.Unmarshal(body, &out); err != nil || out.Signed == "" {
		return t, false, fmt.Errorf("%w: 응답을 못 읽었다", errPurchaseVerificationUnavailable)
	}

	t, err = decodeAppleJWS(out.Signed)

	if err != nil {
		return t, false, fmt.Errorf("%w: 거래 정보를 못 읽었다", errPurchaseVerificationUnavailable)
	}

	return t, true, nil
}

// Verify 는 Verifier 를 채운다.
func (v *appleVerifier) Verify(ctx context.Context, req PurchaseReq) error {
	if req.Platform != "ios" {
		return errPurchaseVerificationUnavailable
	}

	id := strings.TrimSpace(req.OrderID)

	if _, err := strconv.ParseUint(id, 10, 64); err != nil || id == "" {
		return errors.New("거래 ID 가 숫자가 아니다")
	}

	t, found, err := v.lookup(ctx, v.prodURL, id)

	if err != nil {
		return err
	}

	if !found {
		// TestFlight·샌드박스 거래는 운영에 없다.
		t, found, err = v.lookup(ctx, v.sandboxURL, id)

		if err != nil {
			return err
		}

		if !found {
			return errors.New("Apple 이 거래를 모른다")
		}
	}

	return checkAppleTransaction(t, v.bundle, req)
}

// appleKeyFromEnv 는 환경 변수로 Apple 검증기를 만든다. 설정이 없으면 nil.
func appleKeyFromEnv() (Verifier, error) {
	path := strings.TrimSpace(os.Getenv("APPLE_IAP_KEY_FILE"))

	if path == "" {
		return nil, nil
	}

	raw, err := os.ReadFile(path)

	if err != nil {
		return nil, fmt.Errorf("APPLE_IAP_KEY_FILE 을 못 읽었다: %w", err)
	}

	return newAppleVerifier(strings.TrimSpace(os.Getenv("APPLE_BUNDLE_ID")),
		strings.TrimSpace(os.Getenv("APPLE_IAP_KEY_ID")),
		strings.TrimSpace(os.Getenv("APPLE_IAP_ISSUER_ID")), raw)
}
