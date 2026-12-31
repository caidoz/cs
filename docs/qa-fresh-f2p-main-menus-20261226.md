# 메인 메뉴 수정 후 새 무과금 테스트

사용자는 전체 화면 메인 메뉴 수정이 끝나면 초기화 후 무과금 테스트를 재개하도록 명시적으로 요청했다. 이번 새 격리 계정에 한해 초기화 1회를 승인한 것으로 기록하며, 별도 기한 없이 사용자 중단 요청까지 같은 계정으로 계속한다.

현재 경로와 supervisor PID, 계정 및 STOP 경로는 output/balance/continuous-f2p-current.json을 따른다. 이번 output 이름은 f2p-native-reset-main-menus-로 시작하며 reset-authorization.json에 요청, 계정 보존 증거, 640×1408, cash/ads/funding/forced_wins/shortened_receipts=false가 기록된다. UTC 타임스탬프와 한국 날짜는 다를 수 있다.

과거 canonical 12월 24일 캠페인은 이미 stopped_by_user 상태이며 기존 STOP을 그대로 보존했다. 12월 25일 continued-play 계정의 supervisor 기록은 남았지만 실제 관련 프로세스는 없었다. 해당 STOP을 기록하고 두 이전 계정을 output/balance/reset-f2p-20261226/previous에 복사해 각 파일 해시를 검증했다. 원본 계정, 실패, 로그는 원래 위치에도 남긴다.

새 supervisor는 최신 소스로 전용 QA 실행 파일을 빌드하고, native NewGame으로 새 계정을 1회 생성한다. 재시도는 이후 같은 계정을 --resume으로 사용하며 실패를 보존한다. 도구 run_continuous_f2p.py는 --height를 기본 1408로 받고 하위 캠페인에 전달하도록 수정했다. build_f2p_native.py의 오래된 첫 상자 코드 탐색은 최신 native 드라이버가 이미 사용하는 wave 1/Energy 조건도 명시적으로 허용한다. 보상 검사·게임 로직을 완화하거나 변경하지 않는다. 이전 빌드 실패 로그도 남긴다.

기존 실제 Core 입력, 정상 보상·건설/구매 영수증, 일반 QA 시계/오프라인 일정, 자연 패배, 패배 재시도와 close-win 기록 규칙을 유지한다. 유료 entitlement나 재화를 주입하지 않는다. 테스트를 중단할 때는 현재 pointer의 STOP 파일을 만들고 native 저장 단계가 끝나도록 기다린다. 계정을 지우거나 전투 중 강제 종료하지 않는다.

첫 native phase는 나무 몽둥이 1개/동료 0명의 실제 새 계정 조건과 640×1408을 확인했다. 첫 전투 준비에 단일 포인터만 보내던 기존 드라이버가 준비 화면을 열지 못한 두 phase의 실패·after 저장본을 보존했다. QA overlay는 준비 화면이 열리지 않은 동안에만 12프레임 간격으로 보이는 로비/입장 버튼에 Core 포인터를 재전송하고, 최대 300프레임 후에도 열리지 않으면 실패 캡처를 남긴다. 직접 전투/준비 함수를 호출하지 않는다. 같은 계정 --resume을 유지하며 추가 초기화는 하지 않는다.

그 다음 재개에서는 실제 입장비 5가 차감되고 MR3 준비 저장본이 생성됐지만, 기존 cold-resume overlay가 준비 화면의 수동 입력 드라이버보다 먼저 로비 입력을 반복하는 문제가 드러났다. overlay는 SupplyScene이 열렸으면 개입하지 않고 원래 수동 적재 드라이버로 넘기도록 수정했다. 저장된 첫 전투는 실제 Run::decode로 wave 0, attacking false, shots 0, damage 0, 양측 최대 HP를 확인했다. 안정된 저장 체크포인트와 입장비 차감을 별도 복사·해시로 보존한 뒤, 실제 테스트 드라이버 실패임을 명시해 표준 runner가 실패 evidence를 마무리하도록 했다. 승패로 계산하거나 입장비를 환불하지 않았다. native가 종료되고 state.active가 비워진 뒤 idle supervisor만 교체했으며, idle-controller-handoff에 전후 control과 PID를 기록했다. 사용자 STOP은 만들거나 해제하지 않았다.
