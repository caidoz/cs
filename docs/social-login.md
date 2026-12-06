# 구글·애플 소셜 로그인

## 구현 범위

이전에는 서버의 토큰 검증/계정 연결 일부만 존재했고, 클라이언트에서는
게스트만 사용할 수 있었다. 이제 다음 경로를 연결했다.

- 타이틀의 Google/Apple 로그인 → 시스템 브라우저 인증 → 게임 복귀 → 서버 계정 로드.
- 처음 인증한 소셜 계정은 새 게임 계정을 만든다. 연결된 계정은 기존 모험을 복원한다.
- 설정 우측 상단의 **계정 연결**에서 현재 서버 게스트의 모험을 Google/Apple에 연결한다.
  연결 여부는 서버에서 조회한다. 다른 계정에 이미 연결된 ID는 거절하고 데이터를 합치지 않는다.
- PC는 해당 게임이 먼저 연 127.0.0.1 임시 포트로 복귀한다. Android/iOS는
  `castlesurvivor://auth/complete` 링크로 복귀한다. 제공자 토큰을 이 링크에 넣지 않는다.
- 취소·거절·만료·통신 실패를 게스트 성공으로 처리하지 않는다. 신규 소셜 계정에
  다른 게스트의 캐시나 이전 save.dat을 자동 이관하지 않는다.
- 세션이 만료되면 같은 계정으로 재인증한다. 미저장 진행 상황을 유지하며,
  다른 소셜 ID로 현재 계정을 바꾸거나 게스트 키로 재로그인하지 않는다.

현재 기본 `NET_SERVER_URL`은 비어 있다. 이 상태는 기존 로컬 플레이를 유지하며
소셜 버튼은 비활성이다. 개발자 앱 등록 정보는 나중에 설정하도록 요청받았으므로
실제 계정이나 운영 서버에 접속하거나 앱 등록 정보를 새로 만들지는 않았다.

## 서버와 등록 정보 설정

1. 기존 DB에는 `server/migrations/009_mailbox.sql`과 `010_social_browser.sql`을 순서대로
   적용한다. 새 DB는 `server/schema.sql`에 모두 들어 있다.
2. 기존 `INSAM_DSN`, `INSAM_TOKEN_KEY`를 설정한다. 세션 서명 키는 32바이트 이상이다.
3. 아래 공통 값과 사용할 제공자의 값을 **서버 환경변수에만** 설정하고 서버를 재시작한다.
4. `Classes/Config/NetConfig.h`의 `NET_SERVER_URL`에 같은 서버 주소를 넣어 클라이언트를 빌드한다.
   온라인에서는 예전 로그인 건너뛰기/로컬 게스트 시험 설정으로 소셜 인증을 우회하지 않는다.

| 환경변수 | 값 |
|---|---|
| `INSAM_PUBLIC_URL` | 공개 HTTPS 서버 주소. 끝의 `/`는 생략 |
| `INSAM_GOOGLE_CLIENT_ID` | Google OAuth **웹 애플리케이션** 클라이언트 ID |
| `INSAM_GOOGLE_CLIENT_SECRET` | 해당 웹 클라이언트의 서버 비밀 키 |
| `INSAM_APPLE_CLIENT_ID` | Sign in with Apple **Services ID** |
| `INSAM_APPLE_TEAM_ID` | Apple 팀 ID |
| `INSAM_APPLE_KEY_ID` | Sign in with Apple 키 ID |
| `INSAM_APPLE_PRIVATE_KEY_FILE` | 서버에만 보관한 Apple `.p8` 파일의 절대 경로 |

Apple은 위 개인키로 짧은 수명의 ES256 client secret을 자동 생성한다.
이미 발급한 값을 쓰려면 개인키 대신 `INSAM_APPLE_CLIENT_SECRET`을 지정할 수도 있다.
그 경우 해당 값의 만료 전에 운영자가 교체해야 한다. 키를 앱 리소스나 Git에 넣지 않는다.

제공자 개발자 콘솔에 정확히 등록할 반환 주소:

```text
https://YOUR-SERVER/oauth/callback/google
https://YOUR-SERVER/oauth/callback/apple
```

Google은 위 주소를 승인된 redirect URI로 등록한다. Apple은 해당 Services ID를
앱의 기본 App ID에 연결하고, 서버 도메인 및 return URL을 등록한다.
기존 네이티브 토큰 연동을 쓰는 경우 `INSAM_GOOGLE_AUD`, `INSAM_APPLE_AUD`의
기존 audience 목록은 유지된다. 웹 클라이언트 ID는 서버가 추가한다.

일반 콘텐츠 CDN이 설정되어 있으면 기존 `terms.tsv`를 사용한다. 비어 있으면
동일 서버의 `/v1/terms`에서 기존 형식의 약관 메타데이터를 받는다.
운영 시 실제 게시한 약관/개인정보/확률 페이지와 판번호를 확인한다.

| 선택 환경변수 | 기본값 |
|---|---|
| `INSAM_TERMS_VERSION` | `1` |
| `INSAM_TERMS_SERVICE_URL` | 기존 `https://cdn.bigpixel.kr/terms.html` |
| `INSAM_TERMS_PRIVACY_URL` | 기존 `https://cdn.bigpixel.kr/privacy.html` |
| `INSAM_TERMS_RATES_URL` | 기존 `https://cdn.bigpixel.kr/rates.html` |

클라이언트는 기존 약관 동의 화면과 서버 동의 기록을 사용한다. CDN으로 약관을
요청할 때 게임 세션이나 게스트 키를 보내지 않는다.

## 인증과 계정 보존

`GET /v1/auth/providers`는 완전히 설정된 제공자만 반환한다. 인증된 요청에는
현재 계정의 연결 상태도 반환하며, 앱 비밀 키나 사용자 이메일은 반환하지 않는다.

`POST /v1/auth/start`는 5분짜리 인증 요청을 만든다. Google의 authorization code
교환에는 PKCE S256을 사용하고, Google/Apple 모두 state, 서명, issuer, 정확한 웹 앱의
audience, 만료 및 nonce를 검증한다. Apple의 form_post 반환도 처리한다.

인증 완료 시 브라우저는 게임의 등록 링크/로컬 포트로 별도의 handoff ticket을 전달한다.
게임이 `/v1/auth/poll`에 원래의 비공개 poll secret과 이 ticket을 **둘 다** 보내야
계정 생성/연결을 완료하고 게임 세션을 받는다. 브라우저 링크를 다른 기기에
전달하거나 폴링 키만 가진 상태로는 해당 사용자의 게임 세션을 받을 수 없다.

OAuth flow와 소셜 연결 표는 서버만 관리한다. 동시 callback과 재시도는 상태 전이와
고유 키로 처리하고, 완료 응답을 잃어버린 경우에도 같은 요청으로 다시 확인할 수 있다.
연결 충돌은 계정 병합이나 저장 데이터 복사로 해결하지 않는다.

`intent: reauth`는 이미 연결된 ID만 찾으며 신규 계정을 만들지 않는다.
재인증 응답의 계정 ID가 원래 계정과 다르면 클라이언트는 적용하지 않는다.

## 검증

```powershell
cd server/go
go test ./...
# 아래는 저장소 루트에서:
python tools/social/verify_social.py
python tools/social/verify_social.py --signin
python tools/ui/check_button_contract.py
python tools/ui/check_reward_contract.py
```

Go의 로컬 가짜 발급자는 실제 RSA 서명 토큰과 JWKS HTTP 서버를 사용해 서명,
nonce·audience·만료·issuer 오류를 검사한다. Apple client secret의 실제 서명도 검증한다.
네이티브 검증은 별도 계정 저장 경로와 HTTP 시험 서버를 사용하며 실제 Core 입력,
Windows 로컬 포트 복귀, 연결 성공/충돌/취소/늦은 callback, 신규 로그인과 저장,
미저장 진행이 있는 세션 재인증을 확인한다. 두 화면 비율은 640×850, 640×1408이다.

`INSAM_TEST_DSN`을 별도 시험 DB로 설정하면 DB 통합 검증도 실행한다.
미설정 시 동시 소셜 가입과 실제 flow/계정 연결 트랜잭션 검사는 건너뛴다.
실제 Google/Apple 앱 등록 후에는 각 플랫폼 실기기에서 브라우저 동의,
게임 복귀, 새 설치에서 기존 계정 복원을 추가 확인해야 한다.
Windows에서 iOS 빌드/실기기 인증 검증은 수행할 수 없다.

공식 프로토콜 참고:
[Google 웹 서버 인증](https://developers.google.com/identity/protocols/oauth2/web-server),
[Apple authorization 요청](https://developer.apple.com/documentation/signinwithapplerestapi/request-an-authorization-to-the-sign-in-with-apple-server.),
[Apple 사용자 검증](https://developer.apple.com/documentation/signinwithapple/verifying-a-user).
