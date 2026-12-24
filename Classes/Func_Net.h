#pragma once
#include "Core.h"

#ifndef _FUNC_NET_H_
#define _FUNC_NET_H_
bool NetCastleRepairRoundtripSelfTest();
bool NetEarlyProgressionRoundtripSelfTest();

//=============================================================================
// 서버 통신 계층
//
// 길이 둘이다. 고르는 기준은 Config/NetConfig.h 의 NET_SERVER_URL 한 줄이다.
//
//   비어 있으면  클라이언트 안의 "임시 서버"가 요청을 받아 파일로 처리한다.
//                예전과 한 글자도 다르지 않게 동작한다.
//   차 있으면    HttpClient 로 진짜 서버에 붙는다.
//
// 어느 쪽이든 오가는 것은 같은 덤프 텍스트다. 그 형식은 server/dumpformat.md
// 에 적힌 대로이고, MariaDB의 LOAD DATA INFILE이 그대로 읽을 수 있다. 그래서
// 갈아끼우는 데 변환 코드가 없었다.
//
// 임시 서버를 진짜 서버처럼 굴게 만들어 둔 것이 이 계층의 목적이었다.
//   - 요청하면 바로 답이 오지 않는다. 몇 프레임 뒤에 온다.
//   - 그 사이 게임은 계속 돌아야 한다.
//   - 실패할 수 있다. 충돌(NETRESULT_CONFLICT)로 거절당할 수 있다.
// 그 덕분에 진짜 서버를 붙이면서 이 아래 API 는 하나도 안 바뀌었다. 바뀐 것은
// 부팅뿐이다 — 기다릴 화면이 필요해져서 Begin/Poll 둘로 나뉘었다.
//=============================================================================

//요청 종류
typedef enum _netReq {
	NETREQ_NONE = 0,
	NETREQ_LOGIN,	//게스트 로그인. user_id를 받는다. 없으면 서버가 만든다.
	NETREQ_LOAD,	//세이브 내려받기
	NETREQ_SAVE,	//세이브 올리기
	NETREQ_TERMS,	//지금 약관이 몇 판인지 CDN 에 묻는다. 계정이 필요 없다.
	NETREQ_CONSENT,	//받아둔 동의를 서버에 남긴다. 로그인 뒤에 한다.
	NETREQ_PURCHASE,	//영수증을 보내 지급받는다. 답은 갱신된 판 전부다.
	TOTALNETREQ,
} NETREQDEF;

//요청 결과
typedef enum _netResult {
	NETRESULT_NONE = 0,		//아직 안 끝났다
	NETRESULT_OK,
	NETRESULT_ERR_NETWORK,	//못 붙었다
	NETRESULT_ERR_NOTFOUND,	//서버에 데이터가 없다(첫 실행)
	NETRESULT_ERR_CONFLICT,	//다른 기기가 먼저 저장했다. 이번 저장은 버려진다.
	NETRESULT_ERR_FORMAT,	//받은 것이 규격에 안 맞는다
	//토큰이 만료됐거나 거절당했다. 다시 로그인하면 이어진다.
	//"못 붙었다"와 갈라 두는 이유는, 이쪽은 기다린다고 나아지지 않고
	//로그인부터 다시 해야 풀리기 때문이다.
	NETRESULT_ERR_AUTH,
	TOTALNETRESULT,
} NETRESULTDEF;

//임시 서버가 쓰는 파일. 진짜 서버가 붙으면 이 파일은 캐시로만 남는다.
#define SERVERDBFILE	"serverdb.dat"
#define SERVERDBTEMP	"serverdb.new"

enum {
	//통신에 걸리는 시간. 진짜 서버를 붙이기 전에 "기다림"을 견디는 코드를
	//만들어 두려고 일부러 준다. 60프레임 = 1초.
	NETDELAY_MIN = 12,
	NETDELAY_MAX = 40,

	//저장 요청을 묶는 시간. SaveGame()이 32곳에서 불리는데 그때마다 보내면
	//초당 몇 번씩 나간다. 변경이 생긴 뒤 이만큼 조용하면 한 번에 보낸다.
	NETSAVE_HOLDFRAME = 45,

	//묶는 데도 상한이 필요하다. SaveGame()이 계속 불리면(전투 중이 그렇다)
	//조용해질 때를 기다리다 영영 못 보낸다. 처음 변경이 생긴 뒤 이만큼
	//지나면 잠잠해지길 기다리지 않고 보낸다.
	NETSAVE_MAXHOLDFRAME = 60 * 5,

	//판이 끝나길 기다리는 상한. 이만큼 지나도 안 끝나면 묶기를 포기하고
	//보낸다. 한 판은 길어야 몇 초라, 여기까지 왔다면 어딘가 멎은 것이다.
	NETSAVE_TURNHOLDMAX = 60 * 30,

	//못 보낸 저장을 다시 해볼 때까지 기다리는 시간. 오프라인이면 이 간격으로
	//계속 두드린다. 그동안 판은 캐시에 남으므로 잃지 않는다.
	NETSAVE_RETRYWAIT = 60 * 5,
};

//---- 켜고 끄기 ----
void NetInit(void);
// Before ContentBoot and the first frame: select/create the writable account path.
void NetPrepareWritableDirectory(void);
void NetUpdate(void);	//매 프레임 한 번. Core::Run()이 부른다.

//---- 요청 ----
//이미 다른 요청이 도는 중이면 false를 주고 아무것도 하지 않는다.
bool NetRequest(int reqType);

bool NetIsBusy(void);
int NetLastRequest(void);
int NetLastResult(void);

//---- 저장 ----
//SaveGame()이 부른다. 바로 보내지 않고 "보낼 것이 생겼다"고 표시만 한다.
//실제 전송은 NetUpdate()가 NETSAVE_HOLDFRAME 뒤에 묶어서 한다.
void NetMarkDirty(void);

//지금 당장 보낸다. 기다릴 수 없을 때 쓴다.
void NetFlush(void);

// Persist a completed reward/purchase and its receipt before showing success.
// This writes the unsent cache synchronously; transmission still uses NetUpdate.
bool NetCheckpoint(void);

//앱이 화면 밖으로 나간다. AppDelegate 가 부른다.
//
//백그라운드로 가면 메인 루프가 멎어 NetUpdate() 가 안 돈다. 그래서 쌓인
//변경을 여기서 직접 캐시에 남긴다. 돌아오지 못하고 정리당해도, 다음
//부팅이 그 캐시를 보고 이어간다.
void NetSuspend(void);

//---- 한 판을 한 덩어리로 ----
//
// 공격 한 번은 하트를 내고 시작해서 여러 프레임에 걸쳐 결과가 쌓인다.
// 그 사이에 저장이 나가면, 하트는 냈는데 결과는 아직인 상태가 서버에
// 남을 수 있다. 거기서 앱이 죽으면 값만 치르고 아무것도 못 얻는다.
//
// 그래서 판이 도는 동안에는 안 보낸다. 판이 끝나면 그때 한 번에 보낸다.
// 하트와 그 판의 결과가 같이 저장되거나, 둘 다 안 되거나 — 둘 중 하나다.
// 중간이 없다.
//
// 판이 끝나는 자리는 열여섯 군데라 일일이 부를 수가 없다. 그래서 부르는
// 쪽이 끝을 알리지 않는다. NetUpdate() 가 attackSequence 를 보고 스스로
// 판단한다. 어떤 경로로 끝나든 저절로 풀린다.
//
// 다만 판이 어딘가에서 멎으면 영영 못 보내므로 상한을 둔다. 그때는
// 묶기를 포기하고 보낸다 — 안 보내는 것보다는 낫다.
bool NetTurnHolding(void);

//---- 부팅 ----
//
// 로그인 다음에 첫 로드를 한다. 둘 다 끝나야 robin 이 채워진다.
//
// 임시 서버(NET_SERVER_URL 이 비었을 때)는 파일이라 Begin() 하나로 끝난다.
// 진짜 서버면 답을 기다려야 하므로 두 걸음으로 나뉜다. 부르는 쪽은 이렇게
// 쓴다 — Begin() 을 한 번 부르고, 매 프레임 NetUpdate() 뒤에 Poll() 을 보다가
// NETRESULT_NONE 이 아니면 그때 게임을 세운다.
//
// Poll() 이 주는 값은 NETRESULT_*. NETRESULT_ERR_NOTFOUND 면 서버에 세이브가
// 없다는 뜻이므로 새 게임을 시작하면 된다.
void NetBootstrapBegin(void);
int NetBootstrapPoll(void);
// Read-only presentation stage; does not advance or retry a request.
enum NetLoginDisplayStage { NET_LOGIN_CONNECT, NET_LOGIN_ACCOUNT, NET_LOGIN_DATA, NET_LOGIN_FINISHED };
NetLoginDisplayStage NetLoginDisplayState(void);
bool NetLoginUsesLocalData(void);
bool NetDailySupplySelfTest(void);

//---- 약관 ----
//
// 동의는 계정을 만들기 전에 받아야 한다. 게스트 계정도 기기가 만든 UUID 를
// 서버에 남기는 것이라 개인정보 처리에 해당한다. 그래서 부팅이 로그인 앞에서
// 한 번 멈춘다.
//
// 화면 쪽은 이렇게 쓴다.
//
//     if (NetTermsPending()) {
//         //약관 화면을 띄운다. 전문 주소는 NetTermsUrl() 로 얻는다.
//         //사용자가 동의하면
//         NetAgreeTerms(ageOk, marketing, marketingNight);
//     }
//
// 동의하면 부팅이 알아서 이어진다. 받아둔 동의는 로그인 뒤에 서버로 보내
// 증빙으로 남는다. 그것까지 이 계층이 한다.
//
// 서버를 안 쓰는 빌드(NET_SERVER_URL 이 빈 줄)에서는 멈추지 않는다.
// 밖으로 나가는 것이 없으므로 받을 것도 없다.

//약관 동의를 기다리며 멈춰 있는가.
bool NetTermsPending(void);

//약관 전문 주소. privacy 가 true 면 개인정보 처리방침.
const char* NetTermsUrl(bool privacy);

//약관을 바깥 브라우저로 연다. 설정 메뉴의 버튼이 부른다.
void NetOpenTerms(bool privacy);

//확률 정보 주소와, 그것을 바깥 브라우저로 여는 것.
//
//게임산업법이 확률형 아이템의 확률을 게임 안과 밖 양쪽에 알리라고 한다.
//표는 tools/content/gacha_rates.py 가 확률 데이터에서 직접 뽑아 만들고
//CDN 에 올린다 — 사람이 옮겨 적으면 밸런스를 고칠 때 반드시 어긋난다.
const char* NetRatesUrl(void);
void NetOpenRates(void);

//동의를 받았다. 부팅이 이어진다.
//
//ageOk 는 만 14세 이상 확인이다. 이것이 false 면 서버가 거절한다 —
//미만은 법정대리인 동의가 따로 필요한데 그 흐름이 아직 없다.
void NetAgreeTerms(bool ageOk, bool marketing, bool marketingNight);

//첫 동의 직후 로그인 방식을 고르는 동안 true다. 현재 서버 인증은 게스트
//UUID만 구현되어 있으므로 provider는 TOTAL_LOGIN의 순서를 받고, 지원하지
//않는 방식이면 false를 돌려준다.
bool NetLoginChoicePending(void);
bool NetChooseLogin(int provider);
bool NetHasRememberedGuestLogin(void);
bool NetRememberGuestLogin(void);
bool NetLoginProviderAvailable(int provider);

//---- 충돌 ----
//
// 다른 기기가 먼저 저장하면 서버가 이쪽 저장을 거절한다(NETRESULT_ERR_CONFLICT).
// 그러면 이 계층이 알아서 서버 것을 다시 받아 덮는다. 이 기기에서 마지막 저장
// 뒤에 한 일은 사라진다. 먼저 저장한 쪽을 남기기로 정했기 때문이다.
//
// 사라진다는 것을 사용자가 알아야 한다. 아래 둘로 알린다.
//   - NetIndicatorDraw()가 잠시 문구를 띄운다.
//   - 게임 쪽에서 제대로 된 팝업을 띄우고 싶으면 NetTakeConflictNotice()를 쓴다.

//---- 화면 ----
//통신 중이라는 것을 구석에 표시한다. 지연이 눈에 보여야 한다.
void NetIndicatorDraw(void);

//---- 서버 시간 ----
//
// 게임 시간을 기기 시계에 맡기면 안 된다. 시계를 앞으로 돌리면 일일 초기화,
// 하트 회복, 쿨타임을 공짜로 건너뛴다. 뒤로 돌리면 반대로 꼬인다.
//
// 그래서 서버가 답할 때마다 서버의 지금 시각을 같이 받아, 기기 시계와의
// 차이를 기억한다. MC_knlCurrentTimeStamp() 가 그 차이를 더해 돌려주므로
// 시간을 보는 코드는 하나도 안 고쳐도 된다.
//
//     게임이 보는 시각 = 기기 시계 + gNetTimeOffset
//
// 서버에 못 붙었으면 0이다. 그러면 기기 시계를 그대로 쓴다. 오프라인에서도
// 게임은 돌아야 하므로 막지는 않는다.

//서버 시각 - 기기 시각. 초 단위.
extern long gNetTimeOffset;

//서버가 알려준 지금 시각으로 오프셋을 다시 잡는다.
//임시 로컬 서버는 자기가 곧 이 기기라 오프셋이 0이 된다. 진짜 서버가 붙으면
//여기서 처음으로 0이 아닌 값이 나온다.
void NetSetServerTime(long serverNow);

//---- 결제 ----
//
// 영수증을 서버에 보내고, 서버가 지급한 뒤 돌려주는 판으로 덮는다.
// 지급량은 안 보낸다 — 그건 서버가 product 표에서 찾는다.
//
// 부르는 쪽은 Func_Iap.cpp 하나뿐이다. 대기 장부를 들고 있는 것도 그쪽이라
// 여기서는 한 건을 보내고 답을 주는 것까지만 한다.
//
// 시작되면 true. 이미 다른 요청이 도는 중이면 false.
bool NetPurchaseBegin(const char* platform, const char* productId,
	const char* orderId, const char* receipt);

// 서버가 답한 결제 결과. "granted" / "rejected" / 빈 문자열(아직).
//
// 한 번 물으면 지워진다.
const char* NetTakePurchaseState(void);

// 이 기기가 어느 스토어를 쓰는가. "ios" / "android" / "test".
const char* NetPlatformName(void);

//서버가 준 것들
extern long long gNetUserId;
extern long long gNetRevision;

#endif

//서버에서 받아 둔 히어로 상태이상을 ao[] 에 얹는다.
//히어로를 다 세운 뒤에 한 번 부른다.
void NetApplyHeroEffects(void);
// Headless development check of the actual dump encoder and decoder.
bool NetCastleProtocolSelfTest(void);
bool NetInventoryProtocolSelfTest(void);

bool NetMonsterJournalRoundtripSelfTest();
bool NetCrewChestRoundtripSelfTest();
bool NetBossInvasionRoundtripSelfTest();
