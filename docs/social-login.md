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

현재 클라이언트 서버 주소는 `Classes/Config/NetConfig.h`를 기준으로 한다.
2026-12-09 확인 시 주소가 설정되어 있으며, 공개 제공자 조회는 Google만 반환했다.
Apple은 운영 제공자 조회에서 활성화되지 않았다. 실제 Google/Apple 계정의 브라우저
인증 완료와 앱 등록 정보 생성은 이번 QA에 포함하지 않는다. 로컬 인증 서비스 대역을
사용한 네이티브 로그인/연결 검사와 실제 서명 검증 서버 검사를 별도로 수행한다.
`NET_SERVER_URL`을 비우면 기존 로컬 플레이를 유지하고 소셜 버튼은 비활성이다.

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

## 프로필 사진 (2026-12-09)

기존 구현은 검증된 토큰에서 표시 이름만 받았고 사진 주소는 수집하지 않았다. 이제 Google의 서명·nonce·대상 검증을 통과한 ID 토큰의 선택적 `picture`를 함께 처리한다. 추가 이메일 권한은 요청하지 않는다. 사진 필드가 없거나 형식이 잘못돼도 로그인은 유지하고 기본 아바타를 사용한다. [Google OpenID Connect 문서](https://developers.google.com/identity/openid-connect/openid-connect?hl=en)도 `picture` 제공을 보장하지 않는다.

- `020_social_profile_picture.sql`이 `account_profile.picture_url`과 임시 인증 흐름의 `profile_picture`를 추가한다. 이름/사진 저장은 계정 연결 트랜잭션에 포함하고, 완료된 흐름에서는 사진 주소를 비운다. 기존 계정·아이템·지갑은 변경하지 않는다.
- 사진 주소는 Google HTTPS CDN만 허용한다. 서버는 사진을 대신 다운로드하지 않는다. 일반 저장 덤프는 서버 소유 프로필을 수정하거나 포함하지 못한다. 친구/성단/순위의 허용된 조회 결과에만 사진 주소를 함께 전달하며, 여러 사람의 사진 메타데이터는 한 번에 조회한다.
- 클라이언트는 로비·설정·친구 목록/상세에서 같은 사진 렌더러를 사용한다. 주소 없음, 사진 다운로드 중, 404/네트워크 실패, 잘못된 이미지에는 기존 `res/profile.png` 첫 아바타를 즉시 표시한다. 임시 실루엣과 매번 달라지는 임의 기본 선택은 사용하지 않는다.
- 사진 요청에 게임 인증 헤더를 보내지 않는다. 게임 서버의 요청 큐와 별도로 가져오며 이미지 크기·메모리 캐시 수·실패 재시도 간격을 제한한다. 계정이 바뀌면 캐시와 이전 요청 결과를 분리한다. 사진은 메모리에서만 보관한다.
- 이전에 이름만 저장한 계정은 다음 소셜 로그인/재인증 때 사진 정보가 갱신된다. 사진을 받지 못하는 제공자나 게스트도 기본 아바타를 표시한다. 운영 적용에는 새 서버와 마이그레이션 020이 필요하다. 이번 작업에서 운영 배포는 하지 않았다.

검증: 검증된/잘못된 토큰, 사진 필드 없음·잘못된 타입, CDN URL 정책, DB 보존·공개 친구 전달·사진 제거·저장 덤프 제외를 확인했다. 실제 클라이언트에서는 정상 PNG/사진 없음/404/이미지가 아닌 200 응답을 640×850와 640×1408에서 각각 확인했다(8회). 사진 테스트는 명시적인 로컬 제공자 대역과 기존 이미지 fixture이며 실제 개인 Google 계정 사진 인증은 아니다. 전체 소셜 SQL 26개와 기존 실제 Core 수령/재시작 4회도 통과했다.

결과: `reports/profile-photo-native-build.log`, `reports/profile-photo-{valid,default,broken,invalid}.log`, `reports/profile-photo-sql-native.log`, `reports/profile-photo-final-metadata.log`. 사진 상태별 실제 화면은 `output/social-signin/profile-photo-*`에 있다.

## Apple 토큰 회수와 서버 알림 (2026-12-14)

Apple은 계정을 삭제하는 앱이 Apple 로그인 토큰도 회수(revoke)하도록 요구한다. 이를 위해:

- Apple 로그인 때 받은 refresh token을 서버 전용 표 `apple_grant`(키 = Apple 계정 번호)에 보관한다.
  게임 덤프·클라이언트 응답에는 싣지 않는다. 마이그레이션 `024_apple_grant.sql`이 필요하다(새 DB는 `schema.sql`에 포함).
- 탈퇴 유예가 끝나 계정을 지우기 **직전** `PurgeDeleted`가 `https://appleid.apple.com/auth/revoke`로
  토큰을 회수한다. 회수에 실패한 계정은 이번 주기에 지우지 않고 다음 주기(15분)에 다시 시도한다.
  Apple 로그인이 서버에 설정돼 있지 않으면 회수할 방법이 없으므로 막지 않고 로그만 남긴다.
- `POST /oauth/apple/notify`가 Apple의 서버 알림을 받는다(서명·발급처·대상·24시간 이내 발급 검증).
  `consent-revoked`는 보관한 토큰을 버린다. `account-delete`는 토큰을 버리고, 연결된 로그인이 Apple 하나뿐인
  게임 계정에 한해 평소 탈퇴와 같은 유예를 건다(취소 가능). 다른 로그인이 남아 있으면 계정을 지우지 않는다.
- 알림 주소는 Apple 개발자 페이지 → Services ID의 Sign in with Apple 설정에 등록한다:
  `https://YOUR-SERVER/oauth/apple/notify`

운영 적용 순서: 마이그레이션 024 → 서버 배포 → Apple 개발자 페이지에 알림 주소 등록.
이번 작업은 코드와 로컬 시험(`go test ./...`)까지이며 운영 배포는 하지 않았다.
refresh token은 서버 DB에 평문으로 있다. DB는 로컬 접속만 받지만, 필요하면 `INSAM_TOKEN_KEY`로 감싸는 암호화를 추가한다.
