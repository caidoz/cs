# 우편함과 서버 점검 운영

우편함은 로비 환경설정 왼쪽의 봉투 아이콘이다. 새 우편은 빨간 점,
미수령 첨부 보상은 공통 금색 이동 테두리로 표시한다. 읽음과 수령은 별개이며
목록·본문 열기나 보상 연출 재생으로 재화를 지급하지 않는다.

## 서버 적용

1. 기존 MariaDB에 `server/migrations/009_mailbox.sql`을 적용한 뒤 서버를 재시작한다.
   신규 DB는 `server/schema.sql`에 포함되어 있다.
2. 서버에만 32자 이상의 별도 `INSAM_OPERATIONS_KEY`를 설정한다.
   이 값은 클라이언트·리포지터리에 넣지 않는다. 미설정 시 운영 API는 닫힌다.
   운영 경로 `/ops/`는 운영망에서만 접근하도록 프록시에서도 제한한다.
3. 배포 클라이언트의 기존 `NET_SERVER_URL`에 실제 서버 주소를 설정한다.
   현재 기본값은 빈 문자열인 로컬 모드다. 이 작업은 운영 서버 배포나
   실제 유저 보상 발송을 자동으로 수행하지 않는다.

일반 인증은 기존 Bearer 세션을 사용한다. `GET /v1/mail`로 목록을 받고,
`POST /v1/mail`의 `action: read` 또는 `action: claim`으로 읽음/수령한다.
수령에는 현재 `revision`이 필요하다. 클라이언트는 먼저 저장을 끝내고 수령하며
서버의 변경된 세이브를 적용한다. 보상과 수령 장부, revision은 같은 트랜잭션이다.
기한 초과·다른 계정·보유 한도 초과 시 전부 거절하고 우편을 소비하지 않는다.
동일 우편의 동시 요청과 응답 유실 후 재시도도 한 번만 지급한다.

운영 표 `mail_campaign`, `mailbox`, `service_maintenance`는 클라이언트 저장에서
제외한다. 계정 삭제 시 우편 수령 장부도 외래 키로 정리된다.

## 보상 우편 작성

별도 JSON 파일을 작성한다. 시간은 **Unix 초**이며 게임 내부 2000년 기준 시간이 아니다.
`coin`은 기존 파란 다이아, `heart`는 번개 행동력이다. 퇴역한 무지개 코인이나
옛 계정 하트 UI를 복원하지 않는다. 현재 지원 첨부는 골드·다이아·행동력·망치다.
장비·동료·재료 지급은 이번 API의 지원 대상이 아니며 임의의 아이템 ID를 받지 않는다.

```json
{
  "key": "maintenance-unique-campaign-id",
  "title": "정기 점검 보상",
  "body": "점검을 기다려 주셔서 감사합니다.",
  "sender": "캐슬서바이버 운영팀",
  "rewards": [{"kind": "gold", "amount": 1200}, {"kind": "coin", "amount": 30}],
  "expires_at": 0,
  "users": [12345]
}
```

예시의 `expires_at: 0`은 발송할 수 없다. 실제 미래 수령 기한으로 바꾼다.
최대 366일, 보상 1~4종, 종류별 양의 정수다. 특정 계정은 `users`,
전체는 `users` 대신 `all_existing_players: true`를 사용한다.
전체 발송은 **발송 당시 player 세이브가 있는 계정**만 대상으로 고정한다.
같은 `key`로 재시도하면 내용·대상이 같을 때 기존 결과를 돌려주고,
내용을 바꾸면 거절한다. 나중에 생성된 계정을 재시도 시 추가하지 않는다.
수령/미수령을 포함해 최근 최대 200통을 표시하며 미수령 만료 우편은 숨긴다.

```powershell
python tools/mailbox/operations.py mail --url https://YOUR-SERVER --file C:/ops/mail.json
# 위 명령으로 내용을 검토한 뒤 실제 전송:
python tools/mailbox/operations.py mail --url https://YOUR-SERVER --file C:/ops/mail.json --submit
```

발송 응답은 캠페인 키와 대상 계정 수다. 실패 또는 시간 초과 시 **같은 키**로 재시도한다.
운영 키는 도구 실행 환경변수에 설정한다. 명령 인자/로그에 키를 넣지 않는다.

## 점검 안내

```json
{
  "title": "정기 서버 점검",
  "message": "서버 안정화 작업을 진행합니다.\n점검 종료 후 다시 접속해 주세요.",
  "starts_at": 0,
  "ends_at": 0,
  "enabled": true
}
```

`starts_at`은 실제 시작 Unix 초로 설정한다. `ends_at: 0`은 종료 미정이다.
예정 종료가 있으면 시작보다 큰 Unix 초를 넣는다.

```powershell
python tools/mailbox/operations.py maintenance --url https://YOUR-SERVER --file C:/ops/maintenance.json
python tools/mailbox/operations.py maintenance --url https://YOUR-SERVER --file C:/ops/maintenance.json --submit
```

인증 없는 `GET /v1/status`를 로그인 전부터 30초 간격으로 확인한다.
진행 중인 점검은 고정 높이 공통 팝업으로 안내하고 게임 입력과 경제 상태 갱신을
잠시 멈춘다. 실제 경제 시간은 가속·초기화하지 않고, 닫힌 뒤 경과 시간을 정산한다.
서버는 해당 기간 모든 `/v1/` 계정 요청을 503과 점검 정보로 막으며,
상태 확인 및 인증된 운영 API는 계속 사용할 수 있다.
종료 시각 경과 또는 `enabled: false` 설정 후 클라이언트가 정상 화면으로 복귀한다.
연장하려면 같은 운영 경로로 종료 시각을 수정한다. 점검 보상은 별도 우편 캠페인으로
발송한다. 팝업을 보았다는 이유로 임의의 보상을 생성하지 않는다.

## 개발 검증

```powershell
python tools/mailbox/verify_mailbox.py
cd server/go
go test ./...
```

네이티브 검증은 640×850과 640×1408에서 실제 Core 포인터 콜백으로 입력하고
별도의 테스트 저장 경로만 사용한다. GAMEDEBUG 로컬 모드에서만
`CS_MAILBOX_DEV_PATH` JSON의 `mail` 배열과 선택적 `maintenance` 객체를 읽는다.
테스트 보상과 수령 장부는 동일한 로컬 세이브에 함께 기록한다.
기본/Release 빌드에는 가짜 점검 보상이나 자동 발송이 없다.

DB 통합 검증은 마이그레이션을 적용한 **별도의 시험 DB**에
`INSAM_TEST_DSN`을 지정하면 동시 수령 12건, 재발송, 타 계정 접근,
만료·revision 충돌·다중 보상 중간 한도 초과 롤백까지 실행한다.
환경변수가 없으면 이 DB 통합 검증은 건너뛰며, 일반 단위 검증만 실행한다.
