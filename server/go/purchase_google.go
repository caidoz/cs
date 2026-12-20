// Google Play 영수증 검증.
//
// 클라이언트가 보낸 구매 토큰을 Google 에 직접 물어 본다. 클라이언트가 한 말은
// 믿지 않는다. 확인하는 것은 넷이다.
//
//   - 이 토큰이 우리 앱(패키지)의 구매인가
//   - 구매 상태가 "결제 완료"인가 (취소·승인 대기가 아닌가)
//   - 요청한 상품이 그 구매에 들어 있는가
//   - 거래 ID(orderId)가 요청과 같은가
//
// 판정이 안 나는 경우(네트워크, Google 5xx, 인증 문제)는 재시도 가능한 오류로
// 돌려준다. 그래야 클라이언트가 대기 장부를 지우지 않는다. 토큰이 가짜이거나
// 상태가 맞지 않는 경우만 영구 거절이다.
//
// 설정(환경 변수)
//
//	GOOGLE_PLAY_PACKAGE     앱 패키지명 (기본 kr.bigpixel.cs)
//	GOOGLE_PLAY_SA_FILE     서비스 계정 JSON 파일 경로. 없으면 검증 꺼짐.
//
// 서비스 계정은 Play Console 의 사용자 및 권한에서 "재무 데이터 보기"와
// "주문 및 구독 관리" 권한을 받아야 한다.
package main

import (
	"context"
	"crypto"
	"crypto/rand"
	"crypto/rsa"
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
	"strings"
	"sync"
	"time"
)

const (
	googlePlayScope    = "https://www.googleapis.com/auth/androidpublisher"
	googleTokenURL     = "https://oauth2.googleapis.com/token"
	googlePlayAPIBase  = "https://androidpublisher.googleapis.com"
	googlePlayDefaultP = "kr.bigpixel.cs"
)

type googleServiceAccount struct {
	Email      string `json:"client_email"`
	PrivateKey string `json:"private_key"`
	TokenURI   string `json:"token_uri"`
}

type googlePlayVerifier struct {
	pkg    string
	sa     googleServiceAccount
	key    *rsa.PrivateKey
	http   *http.Client
	apiURL string // 시험에서 바꾼다

	mu      sync.Mutex
	token   string
	expires time.Time
}

// newGooglePlayVerifier 는 서비스 계정 JSON 을 읽어 검증기를 만든다.
func newGooglePlayVerifier(pkg string, saJSON []byte) (*googlePlayVerifier, error) {
	var sa googleServiceAccount

	if err := json.Unmarshal(saJSON, &sa); err != nil {
		return nil, fmt.Errorf("서비스 계정 JSON 을 못 읽었다: %w", err)
	}

	if sa.Email == "" || sa.PrivateKey == "" {
		return nil, errors.New("서비스 계정 JSON 에 client_email/private_key 가 없다")
	}

	if sa.TokenURI == "" {
		sa.TokenURI = googleTokenURL
	}

	block, _ := pem.Decode([]byte(sa.PrivateKey))

	if block == nil {
		return nil, errors.New("private_key 가 PEM 이 아니다")
	}

	parsed, err := x509.ParsePKCS8PrivateKey(block.Bytes)

	if err != nil {
		return nil, fmt.Errorf("private_key 를 못 읽었다: %w", err)
	}

	key, ok := parsed.(*rsa.PrivateKey)

	if !ok {
		return nil, errors.New("private_key 가 RSA 가 아니다")
	}

	if pkg == "" {
		pkg = googlePlayDefaultP
	}

	return &googlePlayVerifier{
		pkg:    pkg,
		sa:     sa,
		key:    key,
		http:   &http.Client{Timeout: 15 * time.Second},
		apiURL: googlePlayAPIBase,
	}, nil
}

func b64(b []byte) string {
	return base64.RawURLEncoding.EncodeToString(b)
}

// accessToken 은 서비스 계정으로 받은 토큰이다. 만료 전까지 재사용한다.
func (v *googlePlayVerifier) accessToken(ctx context.Context) (string, error) {
	v.mu.Lock()
	defer v.mu.Unlock()

	if v.token != "" && time.Now().Add(time.Minute).Before(v.expires) {
		return v.token, nil
	}

	now := time.Now()
	head := b64([]byte(`{"alg":"RS256","typ":"JWT"}`))
	claims, _ := json.Marshal(map[string]any{
		"iss":   v.sa.Email,
		"scope": googlePlayScope,
		"aud":   v.sa.TokenURI,
		"iat":   now.Unix(),
		"exp":   now.Add(time.Hour).Unix(),
	})
	signing := head + "." + b64(claims)
	sum := sha256.Sum256([]byte(signing))
	sig, err := rsa.SignPKCS1v15(rand.Reader, v.key, crypto.SHA256, sum[:])

	if err != nil {
		return "", fmt.Errorf("%w: JWT 서명 실패: %v", errPurchaseVerificationUnavailable, err)
	}

	form := url.Values{
		"grant_type": {"urn:ietf:params:oauth:grant-type:jwt-bearer"},
		"assertion":  {signing + "." + b64(sig)},
	}
	req, err := http.NewRequestWithContext(ctx, http.MethodPost, v.sa.TokenURI,
		strings.NewReader(form.Encode()))

	if err != nil {
		return "", err
	}

	req.Header.Set("Content-Type", "application/x-www-form-urlencoded")

	resp, err := v.http.Do(req)

	if err != nil {
		return "", fmt.Errorf("%w: 토큰 요청 실패: %v", errPurchaseVerificationUnavailable, err)
	}

	defer resp.Body.Close()

	body, _ := io.ReadAll(io.LimitReader(resp.Body, 64*1024))

	if resp.StatusCode != http.StatusOK {
		return "", fmt.Errorf("%w: 토큰 응답 %d", errPurchaseVerificationUnavailable, resp.StatusCode)
	}

	var out struct {
		AccessToken string `json:"access_token"`
		ExpiresIn   int    `json:"expires_in"`
	}

	if err := json.Unmarshal(body, &out); err != nil || out.AccessToken == "" {
		return "", fmt.Errorf("%w: 토큰 응답을 못 읽었다", errPurchaseVerificationUnavailable)
	}

	v.token = out.AccessToken
	v.expires = now.Add(time.Duration(out.ExpiresIn) * time.Second)

	return v.token, nil
}

// googleProductPurchase 는 purchases.productsv2.getproductpurchasev2 응답 중 쓰는 칸이다.
type googleProductPurchase struct {
	ProductLineItem []struct {
		ProductID string `json:"productId"`
	} `json:"productLineItem"`
	PurchaseStateContext struct {
		PurchaseState string `json:"purchaseState"`
	} `json:"purchaseStateContext"`
	OrderID string `json:"orderId"`
}

// checkGooglePurchase 는 응답이 요청과 맞는지 본다. 네트워크와 무관한 순수 판정이다.
func checkGooglePurchase(p googleProductPurchase, req PurchaseReq) error {
	if p.PurchaseStateContext.PurchaseState != "PURCHASED" {
		return fmt.Errorf("구매 상태가 %q", p.PurchaseStateContext.PurchaseState)
	}

	found := false

	for _, li := range p.ProductLineItem {
		if li.ProductID == req.ProductID {
			found = true
		}
	}

	if !found {
		return errors.New("구매에 요청한 상품이 없다")
	}

	if p.OrderID != req.OrderID {
		return errors.New("거래 ID 가 다르다")
	}

	return nil
}

// Verify 는 Verifier 를 채운다.
func (v *googlePlayVerifier) Verify(ctx context.Context, req PurchaseReq) error {
	if req.Platform != "android" {
		// 다른 플랫폼 영수증은 이 검증기가 못 본다. 재시도 가능 오류로 둬서 아무것도 지급하지 않는다.
		return errPurchaseVerificationUnavailable
	}

	if req.Receipt == "" {
		return errors.New("구매 토큰이 없다")
	}

	token, err := v.accessToken(ctx)

	if err != nil {
		return err
	}

	endpoint := fmt.Sprintf("%s/androidpublisher/v3/applications/%s/purchases/productsv2/tokens/%s",
		v.apiURL, url.PathEscape(v.pkg), url.PathEscape(req.Receipt))
	hreq, err := http.NewRequestWithContext(ctx, http.MethodGet, endpoint, nil)

	if err != nil {
		return err
	}

	hreq.Header.Set("Authorization", "Bearer "+token)

	resp, err := v.http.Do(hreq)

	if err != nil {
		return fmt.Errorf("%w: %v", errPurchaseVerificationUnavailable, err)
	}

	defer resp.Body.Close()

	body, _ := io.ReadAll(io.LimitReader(resp.Body, 256*1024))

	switch {
	case resp.StatusCode == http.StatusOK:
	case resp.StatusCode == http.StatusBadRequest, resp.StatusCode == http.StatusNotFound,
		resp.StatusCode == http.StatusGone:
		// 없는 토큰이거나 형식이 틀렸다. 가짜 영수증이다.
		return fmt.Errorf("Google 이 토큰을 모른다 (%d)", resp.StatusCode)
	default:
		// 401/403 은 서버 설정(권한) 문제이므로 영구 거절이 아니다. 5xx 도 마찬가지.
		return fmt.Errorf("%w: Google 응답 %d", errPurchaseVerificationUnavailable, resp.StatusCode)
	}

	var p googleProductPurchase

	if err := json.Unmarshal(body, &p); err != nil {
		return fmt.Errorf("%w: 응답을 못 읽었다", errPurchaseVerificationUnavailable)
	}

	return checkGooglePurchase(p, req)
}

// platformVerifier 는 플랫폼마다 검증기를 고른다. 없는 플랫폼은 지급하지 않는다.
type platformVerifier struct {
	android Verifier
	ios     Verifier
}

func (p platformVerifier) Verify(ctx context.Context, req PurchaseReq) error {
	if req.Platform == "android" && p.android != nil {
		return p.android.Verify(ctx, req)
	}

	if req.Platform == "ios" && p.ios != nil {
		return p.ios.Verify(ctx, req)
	}

	return errPurchaseVerificationUnavailable
}

// verifierFromEnv 는 환경 변수로 검증기를 만든다. 아무 스토어도 설정이 없으면 검증 꺼짐(false).
// Google·Apple 은 각자 설정된 것만 켜진다.
func verifierFromEnv() (Verifier, bool, error) {
	var android, ios Verifier

	if path := strings.TrimSpace(os.Getenv("GOOGLE_PLAY_SA_FILE")); path != "" {
		raw, err := os.ReadFile(path)

		if err != nil {
			return nil, false, fmt.Errorf("GOOGLE_PLAY_SA_FILE 을 못 읽었다: %w", err)
		}

		g, err := newGooglePlayVerifier(strings.TrimSpace(os.Getenv("GOOGLE_PLAY_PACKAGE")), raw)

		if err != nil {
			return nil, false, err
		}

		android = g
	}

	apple, err := appleKeyFromEnv()

	if err != nil {
		return nil, false, err
	}

	ios = apple

	if android == nil && ios == nil {
		return verifierUnavailable{}, false, nil
	}

	return platformVerifier{android: android, ios: ios}, true, nil
}
