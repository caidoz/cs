package main

import (
	"context"
	"crypto/ecdsa"
	"crypto/elliptic"
	"crypto/rand"
	"crypto/sha256"
	"crypto/subtle"
	"crypto/x509"
	"database/sql"
	"encoding/base64"
	"encoding/hex"
	"encoding/json"
	"encoding/pem"
	"errors"
	"fmt"
	"html"
	"io"
	"log"
	"net/http"
	"net/url"
	"os"
	"strconv"
	"strings"
	"time"
	"unicode"
	"unicode/utf8"

	"github.com/go-sql-driver/mysql"
)

// Provider credentials never pass through the browser return URL. A second
// one-use handoff proof must reach the initiating game (deep link/loopback), in
// addition to its private poll secret. Polling alone cannot steal a login.
type browserProvider struct {
	ID, Secret, Authorize, Token, Redirect string
	PrivateKey                             *ecdsa.PrivateKey
	Team, KeyID                            string
}

var browserProviders = map[Provider]browserProvider{}
var socialHTTP = &http.Client{Timeout: 10 * time.Second}

func randomProof() (string, error) {
	var b [32]byte
	_, err := rand.Read(b[:])
	return hex.EncodeToString(b[:]), err
}
func proofHash(s string) string { h := sha256.Sum256([]byte(s)); return hex.EncodeToString(h[:]) }
func validProof(s string) bool {
	if len(s) != 64 {
		return false
	}
	_, err := hex.DecodeString(s)
	return err == nil
}
func equalProof(hash, proof string) bool {
	return validProof(proof) && subtle.ConstantTimeCompare([]byte(hash), []byte(proofHash(proof))) == 1
}
func validReturn(raw string) bool {
	if raw == "castlesurvivor://auth/complete" {
		return true
	}
	u, err := url.Parse(raw)
	if err != nil || u.User != nil || u.RawQuery != "" || u.Fragment != "" || u.Scheme != "http" || u.Hostname() != "127.0.0.1" || u.Path != "/auth/complete" {
		return false
	}
	port, err := strconv.Atoi(u.Port())
	return err == nil && port >= 1024 && port <= 65535
}
func loadBrowserProviders() error {
	base := strings.TrimRight(os.Getenv("INSAM_PUBLIC_URL"), "/")
	if base == "" {
		return nil
	}
	u, err := url.Parse(base)
	if err != nil || u.User != nil || u.RawQuery != "" || u.Fragment != "" || u.Host == "" || (u.Scheme != "https" && !(u.Scheme == "http" && (u.Hostname() == "127.0.0.1" || u.Hostname() == "localhost"))) {
		return errors.New("INSAM_PUBLIC_URL must be HTTPS (HTTP localhost only for development)")
	}
	for _, p := range []Provider{ProviderGoogle, ProviderApple} {
		name := strings.ToUpper(p.Name())
		c := browserProvider{ID: os.Getenv("INSAM_" + name + "_CLIENT_ID"), Secret: os.Getenv("INSAM_" + name + "_CLIENT_SECRET"), Redirect: base + "/oauth/callback/" + p.Name()}
		if c.ID == "" {
			continue
		}
		if p == ProviderGoogle {
			c.Authorize = "https://accounts.google.com/o/oauth2/v2/auth"
			c.Token = "https://oauth2.googleapis.com/token"
		} else {
			c.Authorize = "https://appleid.apple.com/auth/authorize"
			c.Token = "https://appleid.apple.com/auth/token"
			c.Team = os.Getenv("INSAM_APPLE_TEAM_ID")
			c.KeyID = os.Getenv("INSAM_APPLE_KEY_ID")
			if path := os.Getenv("INSAM_APPLE_PRIVATE_KEY_FILE"); path != "" {
				data, e := os.ReadFile(path)
				if e != nil {
					return fmt.Errorf("read Apple signing key: %w", e)
				}
				block, _ := pem.Decode(data)
				if block == nil {
					return errors.New("invalid Apple PEM key")
				}
				key, e := x509.ParsePKCS8PrivateKey(block.Bytes)
				if e != nil {
					return e
				}
				c.PrivateKey, _ = key.(*ecdsa.PrivateKey)
				if c.PrivateKey == nil || c.PrivateKey.Curve != elliptic.P256() {
					return errors.New("Apple signing key must use P-256")
				}
			}
		}
		if c.Secret == "" && (c.PrivateKey == nil || c.Team == "" || c.KeyID == "") {
			continue
		}
		browserProviders[p] = c
		// The web client ID must be a valid audience too. Other existing native IDs
		// remain accepted by the native-token endpoint.
		old := issuers[p].aud
		all := append(append([]string{}, old...), c.ID)
		SetAudiences(p, strings.Join(all, ","))
	}
	return nil
}
func (c browserProvider) clientSecret(now time.Time) (string, error) {
	if c.PrivateKey == nil {
		return c.Secret, nil
	}
	enc := func(v interface{}) string { b, _ := json.Marshal(v); return base64.RawURLEncoding.EncodeToString(b) }
	body := enc(map[string]string{"alg": "ES256", "kid": c.KeyID, "typ": "JWT"}) + "." + enc(map[string]interface{}{"iss": c.Team, "sub": c.ID, "aud": "https://appleid.apple.com", "iat": now.Unix(), "exp": now.Add(10 * time.Minute).Unix()})
	h := sha256.Sum256([]byte(body))
	r, s, err := ecdsa.Sign(rand.Reader, c.PrivateKey, h[:])
	if err != nil {
		return "", err
	}
	sig := make([]byte, 64)
	r.FillBytes(sig[:32])
	s.FillBytes(sig[32:])
	return body + "." + base64.RawURLEncoding.EncodeToString(sig), nil
}

type socialFlow struct {
	ID, PollHash, TicketHash, Intent, UID, Nonce, Verifier, Return, Status, Error string
	Provider                                                                      Provider
	Owner, Result, Expires                                                        int64
}

func scanFlow(row *sql.Row) (socialFlow, error) {
	var f socialFlow
	err := row.Scan(&f.ID, &f.PollHash, &f.TicketHash, &f.Provider, &f.Intent, &f.Owner, &f.Result, &f.UID, &f.Nonce, &f.Verifier, &f.Return, &f.Status, &f.Error, &f.Expires)
	return f, err
}

const flowCols = "flow_id,poll_hash,ticket_hash,provider,intent,owner_id,result_id,provider_uid,nonce,verifier,return_uri,status,error_code,expires_at"

func authorizeURL(p Provider, c browserProvider, f socialFlow) string {
	q := url.Values{"client_id": {c.ID}, "redirect_uri": {c.Redirect}, "response_type": {"code"}, "scope": {"openid"}, "state": {f.ID}, "nonce": {f.Nonce}}
	if p == ProviderGoogle {
		h := sha256.Sum256([]byte(f.Verifier))
		q.Set("code_challenge", base64.RawURLEncoding.EncodeToString(h[:]))
		q.Set("code_challenge_method", "S256")
		q.Set("prompt", "select_account")
		// profile requests optional display name/picture, without email scope.
		q.Set("scope", "openid profile")
	} else {
		q.Del("scope")
		q.Set("response_mode", "form_post")
	}
	return c.Authorize + "?" + q.Encode()
}

// cleanProfileName 은 신분증의 name 을 화면에 쓸 수 있게 다듬는다.
// 제어 문자와 줄바꿈을 걷고 앞뒤 공백을 자르며 글자 수(룬)를 60 으로 제한한다.
func cleanProfileName(raw string) string {
	if !utf8.ValidString(raw) {
		return ""
	}
	out := make([]rune, 0, 60)
	space := false
	for _, r := range raw {
		// 탭·줄바꿈도 공백 하나로 접는다. 제어 문자 검사보다 먼저 봐야 한다.
		if unicode.IsSpace(r) {
			space = len(out) > 0
			continue
		}
		if unicode.IsControl(r) || unicode.Is(unicode.Cf, r) {
			continue
		}
		if space {
			out = append(out, ' ')
			space = false
		}
		out = append(out, r)
		if len(out) >= 60 {
			break
		}
	}
	return string(out)
}

func exchangeBrowserCode(ctx context.Context, p Provider, c browserProvider, f socialFlow, code string) (string, error) {
	uid, _, err := exchangeBrowserProfile(ctx, p, c, f, code)
	return uid, err
}

// exchangeBrowserProfile 은 exchangeBrowserCode 와 같되 표시 이름도 돌려준다.
func exchangeBrowserProfile(ctx context.Context, p Provider, c browserProvider, f socialFlow, code string) (string, string, error) {
	uid, name, _, err := exchangeBrowserIdentity(ctx, p, c, f, code)
	return uid, name, err
}

// Only the verified Google identity token can supply a public CDN picture.
func cleanProfilePicture(raw string) string {
	if len(raw) > 2048 {
		return ""
	}
	u, err := url.Parse(raw)
	if err != nil || u.Scheme != "https" || u.User != nil || u.Fragment != "" || (u.Port() != "" && u.Port() != "443") {
		return ""
	}
	host := strings.ToLower(u.Hostname())
	if host != "googleusercontent.com" && !strings.HasSuffix(host, ".googleusercontent.com") {
		return ""
	}
	normalized := u.String()
	if len(normalized) > 2048 {
		return ""
	}
	return normalized
}
func exchangeBrowserIdentity(ctx context.Context, p Provider, c browserProvider, f socialFlow, code string) (string, string, string, error) {
	uid, name, picture, _, err := exchangeBrowserGrant(ctx, p, c, f, code)
	return uid, name, picture, err
}

// exchangeBrowserGrant 는 exchangeBrowserIdentity 와 같되 Apple 의 refresh token 도
// 준다. 계정 삭제 때 Apple 에 회수(revoke)하려면 이 토큰이 필요하다.
func exchangeBrowserGrant(ctx context.Context, p Provider, c browserProvider, f socialFlow, code string) (string, string, string, string, error) {
	secret, err := c.clientSecret(time.Now())
	if err != nil {
		return "", "", "", "", err
	}
	q := url.Values{"grant_type": {"authorization_code"}, "code": {code}, "client_id": {c.ID}, "client_secret": {secret}, "redirect_uri": {c.Redirect}}
	if p == ProviderGoogle {
		q.Set("code_verifier", f.Verifier)
	}
	req, err := http.NewRequestWithContext(ctx, http.MethodPost, c.Token, strings.NewReader(q.Encode()))
	if err != nil {
		return "", "", "", "", err
	}
	req.Header.Set("Content-Type", "application/x-www-form-urlencoded")
	response, err := socialHTTP.Do(req)
	if err != nil {
		return "", "", "", "", errors.New("identity provider unavailable")
	}
	defer response.Body.Close()
	raw, err := io.ReadAll(io.LimitReader(response.Body, 64*1024))
	if err != nil || response.StatusCode != 200 {
		return "", "", "", "", errors.New("identity exchange rejected")
	}
	var token struct {
		IDToken string `json:"id_token"`
		Refresh string `json:"refresh_token"`
	}
	if json.Unmarshal(raw, &token) != nil || token.IDToken == "" {
		return "", "", "", "", ErrBadIDToken
	}
	uid, err := VerifyIDToken(p, token.IDToken, time.Now())
	if err != nil {
		return "", "", "", "", err
	}
	parts := strings.Split(token.IDToken, ".")
	body, err := decodeSeg(parts[1])
	if err != nil {
		return "", "", "", "", err
	}
	var claims struct {
		Nonce   string          `json:"nonce"`
		Aud     json.RawMessage `json:"aud"`
		Name    string          `json:"name"`
		Picture json.RawMessage `json:"picture"`
	}
	if json.Unmarshal(body, &claims) != nil || subtle.ConstantTimeCompare([]byte(claims.Nonce), []byte(f.Nonce)) != 1 {
		return "", "", "", "", ErrBadIDToken
	}
	auds, err := readAud(claims.Aud)
	if err != nil || !oneOfConst(auds, c.ID) {
		return "", "", "", "", ErrBadIDToken
	}
	// Only fully verified claims supply the optional name and picture.
	refresh := ""
	if p == ProviderApple && len(token.Refresh) <= 1024 {
		refresh = token.Refresh
	}
	picture := ""
	if p == ProviderGoogle {
		var rawPicture string
		_ = json.Unmarshal(claims.Picture, &rawPicture)
		picture = cleanProfilePicture(rawPicture)
	}
	return uid, cleanProfileName(claims.Name), picture, refresh, nil
}
func (s *server) handleSocialProviders(w http.ResponseWriter, r *http.Request) {
	if r.Method != "GET" {
		w.WriteHeader(405)
		return
	}
	list := []string{}
	for _, p := range []Provider{ProviderGoogle, ProviderApple} {
		if _, ok := browserProviders[p]; ok {
			list = append(list, p.Name())
		}
	}
	out := map[string]interface{}{"providers": list}
	if tok := bearer(r); tok != "" && s.store != nil {
		if user, _, err := ReadToken(tok, time.Now()); err == nil {
			if links, err := s.store.Links(r.Context(), user); err == nil {
				names := []string{}
				for _, p := range links {
					names = append(names, p.Name())
				}
				out["linked"] = names
			}
			if name, pr, err := s.store.ProfileName(r.Context(), user); err == nil {
				picture, _ := s.store.ProfilePicture(r.Context(), user)
				out["profile"] = map[string]string{"provider": pr.Name(), "name": name, "picture": picture}
			}
		}
	}
	jsonReply(w, 200, out)
}

// Existing native terms parsing is shared with CDN deployments. A server-only
// installation must not try to resolve the empty CDN's relative "terms.tsv".
func (s *server) handleTermsInfo(w http.ResponseWriter, r *http.Request) {
	if r.Method != "GET" {
		w.WriteHeader(405)
		return
	}
	version := int64(1)
	if raw := os.Getenv("INSAM_TERMS_VERSION"); raw != "" {
		n, err := strconv.ParseInt(raw, 10, 64)
		if err != nil || n <= 0 {
			w.WriteHeader(503)
			return
		}
		version = n
	}
	keys := []string{"SERVICE", "PRIVACY", "RATES"}
	defaults := []string{"https://cdn.bigpixel.kr/terms.html", "https://cdn.bigpixel.kr/privacy.html", "https://cdn.bigpixel.kr/rates.html"}
	values := make([]string, 3)
	for i, k := range keys {
		values[i] = os.Getenv("INSAM_TERMS_" + k + "_URL")
		if values[i] == "" {
			values[i] = defaults[i]
		}
		u, err := url.Parse(values[i])
		if err != nil || u.Scheme != "https" || u.Host == "" || u.User != nil {
			w.WriteHeader(503)
			return
		}
	}
	w.Header().Set("Cache-Control", "no-store")
	writeText(w, 200, fmt.Sprintf("#terms\t%d\nurl_service\t%s\nurl_privacy\t%s\nurl_rates\t%s\n", version, values[0], values[1], values[2]))
}
func (s *server) handleSocialStart(w http.ResponseWriter, r *http.Request) {
	if r.Method != "POST" {
		w.WriteHeader(405)
		return
	}
	var req struct {
		Provider string `json:"provider"`
		Intent   string `json:"intent"`
		Return   string `json:"return_uri"`
	}
	if !decodeOperation(w, r, &req) {
		return
	}
	p, ok := ProviderByName(req.Provider)
	c, enabled := browserProviders[p]
	if !ok || !enabled {
		jsonReply(w, 501, map[string]string{"error": "not_configured"})
		return
	}
	if (req.Intent != "login" && req.Intent != "link" && req.Intent != "reauth") || !validReturn(req.Return) {
		w.WriteHeader(400)
		return
	}
	var owner int64
	if req.Intent == "link" {
		owner, ok = s.auth(w, r)
		if !ok {
			return
		}
	}
	id, err := randomProof()
	if err != nil {
		w.WriteHeader(503)
		return
	}
	poll, err := randomProof()
	if err != nil {
		w.WriteHeader(503)
		return
	}
	nonce, err := randomProof()
	if err != nil {
		w.WriteHeader(503)
		return
	}
	verifier, err := randomProof()
	if err != nil {
		w.WriteHeader(503)
		return
	}
	f := socialFlow{ID: id, PollHash: proofHash(poll), Provider: p, Intent: req.Intent, Owner: owner, Nonce: nonce, Verifier: verifier, Return: req.Return, Expires: time.Now().Unix() + 300}
	// Expired flows contain no provider tokens and are removed opportunistically.
	_, err = s.store.db.ExecContext(r.Context(), `DELETE FROM social_auth_flow WHERE expires_at<? LIMIT 1000`, time.Now().Unix())
	if err != nil {
		w.WriteHeader(503)
		return
	}
	_, err = s.store.db.ExecContext(r.Context(), `INSERT INTO social_auth_flow(flow_id,poll_hash,provider,intent,owner_id,nonce,verifier,return_uri,expires_at) VALUES(?,?,?,?,?,?,?,?,?)`, f.ID, f.PollHash, f.Provider, f.Intent, f.Owner, f.Nonce, f.Verifier, f.Return, f.Expires)
	if err != nil {
		w.WriteHeader(503)
		return
	}
	jsonReply(w, 200, map[string]interface{}{"flow": id, "poll_secret": poll, "url": authorizeURL(p, c, f), "expires_at": f.Expires})
}
func callbackPage(w http.ResponseWriter, status int, returnURL, message string) {
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.Header().Set("Cache-Control", "no-store")
	w.Header().Set("Referrer-Policy", "no-referrer")
	w.Header().Set("Content-Security-Policy", "default-src 'none'; style-src 'unsafe-inline'; base-uri 'none'; frame-ancestors 'none'")
	w.WriteHeader(status)
	fmt.Fprint(w, `<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>캐슬서바이버 로그인</title><style>body{background:#101820;color:white;font:18px sans-serif;max-width:480px;margin:80px auto;padding:24px}a{display:block;padding:20px;background:#76bc2b;color:#333;text-align:center;margin-top:32px}</style><h1>캐슬서바이버</h1><p>`+html.EscapeString(message)+`</p>`)
	if returnURL != "" {
		fmt.Fprint(w, `<a href="`+html.EscapeString(returnURL)+`">게임으로 돌아가기</a>`)
	}
	fmt.Fprint(w, `</html>`)
}
func (s *server) handleSocialCallback(w http.ResponseWriter, r *http.Request) {
	if r.Method != "GET" && r.Method != "POST" {
		w.WriteHeader(405)
		return
	}
	r.Body = http.MaxBytesReader(w, r.Body, 16*1024)
	if err := r.ParseForm(); err != nil {
		w.WriteHeader(400)
		return
	}
	id := r.Form.Get("state")
	if !validProof(id) {
		callbackPage(w, 400, "", "유효하지 않은 로그인 요청입니다.")
		return
	}
	f, err := scanFlow(s.store.db.QueryRowContext(r.Context(), "SELECT "+flowCols+" FROM social_auth_flow WHERE flow_id=?", id))
	if err != nil || f.Expires <= time.Now().Unix() || r.URL.Path != "/oauth/callback/"+f.Provider.Name() {
		callbackPage(w, 400, "", "로그인 요청이 만료되었거나 일치하지 않습니다.")
		return
	}
	// CAS prevents simultaneous/replayed callbacks exchanging the same code.
	result, err := s.store.db.ExecContext(r.Context(), `UPDATE social_auth_flow SET status='exchanging' WHERE flow_id=? AND status='pending' AND expires_at>?`, id, time.Now().Unix())
	if err != nil {
		w.WriteHeader(503)
		return
	}
	n, _ := result.RowsAffected()
	if n != 1 {
		callbackPage(w, 409, "", "이미 처리된 요청입니다. 게임에서 상태를 확인해 주세요.")
		return
	}
	fail := func(code string) {
		s.store.db.ExecContext(r.Context(), `UPDATE social_auth_flow SET status='error',error_code=? WHERE flow_id=?`, code, id)
		callbackPage(w, 200, f.Return, "인증을 완료하지 못했습니다. 게임에서 다시 시도해 주세요.")
	}
	if r.Form.Get("error") != "" {
		fail("cancelled")
		return
	}
	code := r.Form.Get("code")
	if code == "" || len(code) > 8192 {
		fail("invalid_code")
		return
	}
	c, ok := browserProviders[f.Provider]
	if !ok {
		fail("not_configured")
		return
	}
	uid, profile, picture, refresh, err := exchangeBrowserGrant(r.Context(), f.Provider, c, f, code)
	if err != nil {
		fail("identity_rejected")
		return
	}
	if refresh != "" {
		// 저장하지 못하면 나중에 회수할 수 없다. 로그인은 막지 않고 남긴다.
		if err := s.store.SaveAppleGrant(r.Context(), uid, refresh); err != nil {
			log.Printf("apple grant save failed: %v", err)
		}
	}
	ticket, err := randomProof()
	if err != nil {
		fail("unavailable")
		return
	}
	if _, err = s.store.db.ExecContext(r.Context(), `UPDATE social_auth_flow SET status='verified',provider_uid=?,ticket_hash=?,profile_name=?,profile_picture=? WHERE flow_id=? AND status='exchanging'`, uid, proofHash(ticket), profile, picture, id); err != nil {
		w.WriteHeader(503)
		return
	}
	dest, _ := url.Parse(f.Return)
	q := dest.Query()
	q.Set("flow", f.ID)
	q.Set("ticket", ticket)
	dest.RawQuery = q.Encode()
	// Loopback is already owned by the waiting desktop game. Mobile schemes use
	// a user gesture because browsers may block an automatic app launch.
	if dest.Scheme == "http" {
		w.Header().Set("Cache-Control", "no-store")
		w.Header().Set("Referrer-Policy", "no-referrer")
		http.Redirect(w, r, dest.String(), http.StatusSeeOther)
		return
	}
	callbackPage(w, 200, dest.String(), "인증이 완료되었습니다. 아래 버튼을 눌러 게임에서 로그인을 완료해 주세요.")
}
func (s *Store) resolveSocial(ctx context.Context, p Provider, uid string, owner int64) (int64, error) {
	if owner != 0 {
		if err := s.Link(ctx, owner, p, uid); err != nil {
			return 0, err
		}
		return owner, nil
	}
	user, err := s.FindLinked(ctx, p, uid)
	if err == nil || !errors.Is(err, ErrNoLink) {
		return user, err
	}
	key, err := randomProof()
	if err != nil {
		return 0, err
	}
	tx, err := s.db.BeginTx(ctx, nil)
	if err != nil {
		return 0, err
	}
	defer tx.Rollback()
	// Social accounts have an unguessable, server-only guest key. Never derive it
	// from an email or public provider subject, and never merge another save.
	result, err := tx.ExecContext(ctx, `INSERT INTO account(guest_key,last_login_at) VALUES(?,NOW())`, key[:36])
	if err != nil {
		return 0, err
	}
	user, err = result.LastInsertId()
	if err != nil {
		return 0, err
	}
	_, err = tx.ExecContext(ctx, `INSERT INTO account_link(user_id,provider,provider_uid) VALUES(?,?,?)`, user, p, uid)
	if err != nil {
		var me *mysql.MySQLError
		if errors.As(err, &me) && me.Number == 1062 {
			tx.Rollback()
			return s.FindLinked(ctx, p, uid)
		}
		return 0, err
	}
	if err = tx.Commit(); err != nil {
		return 0, err
	}
	s.touchActivity(ctx, user)
	return user, nil
}
func (s *server) handleSocialPoll(w http.ResponseWriter, r *http.Request) {
	if r.Method != "POST" {
		w.WriteHeader(405)
		return
	}
	var req struct {
		Flow   string `json:"flow"`
		Secret string `json:"poll_secret"`
		Ticket string `json:"ticket"`
		Cancel bool   `json:"cancel"`
	}
	if !decodeOperation(w, r, &req) {
		return
	}
	if !validProof(req.Flow) || !validProof(req.Secret) {
		w.WriteHeader(400)
		return
	}
	tx, err := s.store.db.BeginTx(r.Context(), nil)
	if err != nil {
		w.WriteHeader(503)
		return
	}
	defer tx.Rollback()
	f, err := scanFlow(tx.QueryRowContext(r.Context(), "SELECT "+flowCols+" FROM social_auth_flow WHERE flow_id=? FOR UPDATE", req.Flow))
	if err != nil || !equalProof(f.PollHash, req.Secret) {
		w.WriteHeader(403)
		return
	}
	if f.Expires <= time.Now().Unix() {
		jsonReply(w, 410, map[string]string{"error": "expired"})
		return
	}
	if req.Cancel {
		if f.Status != "ready" {
			_, err = tx.ExecContext(r.Context(), `UPDATE social_auth_flow SET status='error',error_code='cancelled' WHERE flow_id=?`, f.ID)
			if err != nil {
				w.WriteHeader(503)
				return
			}
		}
		tx.Commit()
		jsonReply(w, 200, map[string]string{"status": "cancelled"})
		return
	}
	if f.Status == "verified" || f.Status == "ready" {
		// A private polling token is insufficient: the app must also receive the
		// browser handoff through its registered URI or bound loopback listener.
		if req.Ticket == "" {
			tx.Commit()
			jsonReply(w, 200, map[string]string{"status": "waiting_return"})
			return
		}
		if !equalProof(f.TicketHash, req.Ticket) {
			w.WriteHeader(403)
			return
		}
		if f.Status == "verified" {
			// Hold the flow row lock while resolving. Account_link's unique key makes
			// retries across flows idempotent too; no client-selected identity is used.
			var user int64
			var e error
			if f.Intent == "reauth" {
				user, e = s.store.FindLinked(r.Context(), f.Provider, f.UID)
			} else {
				user, e = s.store.resolveSocial(r.Context(), f.Provider, f.UID, f.Owner)
			}
			if e != nil {
				reason := "unavailable"
				if errors.Is(e, ErrLinkTaken) {
					reason = "link_taken"
				}
				if errors.Is(e, ErrBanned) {
					reason = "banned"
				}
				tx.ExecContext(r.Context(), `UPDATE social_auth_flow SET status='error',error_code=? WHERE flow_id=?`, reason, f.ID)
				tx.Commit()
				jsonReply(w, 409, map[string]string{"status": "error", "error": reason})
				return
			}
			f.Result = user
			f.Status = "ready"
			// 표시 이름은 로그인할 때마다 최신으로 덮는다. 이름이 없으면 기존 값을 지우지 않는다.
			var profileName, profilePicture string
			if err = tx.QueryRowContext(r.Context(), `SELECT profile_name,profile_picture FROM social_auth_flow WHERE flow_id=?`, f.ID).Scan(&profileName, &profilePicture); err != nil {
				w.WriteHeader(503)
				return
			}
			if err = storeVerifiedProfile(r.Context(), tx, user, f.Provider, profileName, profilePicture); err != nil {
				w.WriteHeader(503)
				return
			}

			if _, err = tx.ExecContext(r.Context(), `UPDATE social_auth_flow SET status='ready',result_id=?,provider_uid='',verifier='',profile_name='',profile_picture='' WHERE flow_id=?`, user, f.ID); err != nil {
				w.WriteHeader(503)
				return
			}
		}
		if err = tx.Commit(); err != nil {
			w.WriteHeader(503)
			return
		}
		var banned bool
		var rev int64
		if err = s.store.db.QueryRowContext(r.Context(), `SELECT IFNULL(banned_until>NOW(),0) FROM account WHERE user_id=?`, f.Result).Scan(&banned); err != nil || banned {
			w.WriteHeader(403)
			return
		}
		err = s.store.db.QueryRowContext(r.Context(), `SELECT revision FROM player WHERE user_id=?`, f.Result).Scan(&rev)
		if err != nil && !errors.Is(err, sql.ErrNoRows) {
			w.WriteHeader(503)
			return
		}
		jsonReply(w, 200, map[string]string{"status": "ready", "intent": f.Intent, "meta": s.loginMeta(r.Context(), f.Result, rev)})
		return
	}
	tx.Commit()
	jsonReply(w, 200, map[string]string{"status": f.Status, "error": f.Error})
}

// ProfileName 은 그 계정에 저장된 소셜 표시 이름을 준다.
func (s *Store) ProfileName(ctx context.Context, userID int64) (string, Provider, error) {
	var name string
	var p int
	err := s.db.QueryRowContext(ctx, `SELECT display_name,provider FROM account_profile WHERE user_id=? AND display_name<>'' ORDER BY provider LIMIT 1`, userID).Scan(&name, &p)
	if errors.Is(err, sql.ErrNoRows) {
		return "", ProviderGuest, nil
	}
	return name, Provider(p), err
}

func storeVerifiedProfile(ctx context.Context, tx *sql.Tx, user int64, provider Provider, name, picture string) error {
	if provider != ProviderGoogle {
		picture = ""
	}
	picture = cleanProfilePicture(picture)
	_, err := tx.ExecContext(ctx, `INSERT INTO account_profile(user_id,provider,display_name,picture_url) VALUES(?,?,?,?) ON DUPLICATE KEY UPDATE display_name=IF(VALUES(display_name)='',display_name,VALUES(display_name)),picture_url=VALUES(picture_url)`, user, int(provider), cleanProfileName(name), picture)
	return err
}
func (s *Store) ProfilePicture(ctx context.Context, user int64) (string, error) {
	var picture string
	err := s.db.QueryRowContext(ctx, `SELECT picture_url FROM account_profile WHERE user_id=? AND provider=?`, user, int(ProviderGoogle)).Scan(&picture)
	if errors.Is(err, sql.ErrNoRows) {
		return "", nil
	}
	return cleanProfilePicture(picture), err
}
