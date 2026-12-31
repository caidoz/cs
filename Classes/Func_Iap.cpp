#include "AppleNativeBridge.h"
#include "SeasonPass.h"
#include "Core.h"
#include "Data.h"
#include "Func.h"
#include "Config/IapConfig.h"
#include "Config/ShopConfig.h"
#include "Mailbox.h"
#include "MonthlySupplyAccess.h"
#include <chrono>
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "platform/android/jni/JniHelper.h"
#endif

//스토어 안쪽 신호. IapStorePoll() 이 돌려준다. 헤더의 IAPRESULT 와 겹치지 않는다.
enum { IAPSTORE_IDLE = 99 };
namespace {bool sRestoreAsked=false;std::chrono::steady_clock::time_point sRestoreAt;}
namespace {bool verificationReady=false;std::chrono::steady_clock::time_point verificationChecked;}
void IapSetVerificationReady(bool ready){verificationReady=ready;verificationChecked=std::chrono::steady_clock::now();}
bool IapVerificationReady(){return verificationReady&&std::chrono::steady_clock::now()-verificationChecked<std::chrono::seconds(90);}

//=============================================================================
// 대기 장부
//
// 이 파일에서 제일 중요한 부분이다. 나머지는 이 장부를 채우고 비우는 일이다.
//
// 규칙은 둘.
//   - 스토어에 값을 내기 전에 적는다.
//   - 서버가 "끝났다"고 답해야 지운다.
//
// 그래서 어느 지점에서 앱이 죽어도 장부가 남고, 다음 부팅이 이어서 한다.
// 장부가 비어 있지 않다는 것은 "돈은 나갔을 수 있는데 아직 못 받았다" 는
// 뜻이다.
//
// 파일 형식은 덤프와 같은 결이다. 탭으로 나누고, 값 안의 탭과 줄바꿈은
// 죽여서 넣는다. 영수증이 무엇을 담고 있을지 모르기 때문이다.
//=============================================================================

typedef struct _iapPending {
	int state;					//IAPSTATE_*
	int product;				//상품 번호
	std::string orderId;		//스토어가 준 거래 ID
	std::string receipt;		//스토어가 준 영수증
	long startTime;				//시작한 시각. 오래된 것을 알아보려고.
} IAPPENDING;

static IAPPENDING sPending[IAP_MAXPENDING];
static int sPendingCnt = 0;

static int sResult = IAPRESULT_NONE;
static int sResultProduct = -1;
static int sRetryWait = 0;
static int sSending = -1;		//지금 서버에 보내는 중인 대기 번호. 없으면 -1

//상품 문자열 표.
#define X(name, id, label, icon)		id,
static const char* sProductId[TOTALIAPPRODUCT] = {
	IAP_PRODUCT_LIST
};
#undef X

//스토어가 답하기 전에 띄울 이름.
#define X(name, id, label, icon)		label,
static const char* sProductLabel[TOTALIAPPRODUCT] = {
	IAP_PRODUCT_LIST
};
#undef X

//카드에 그릴 아이콘.
#define X(name, id, label, icon)		icon,
static const int sProductIcon[TOTALIAPPRODUCT] = {
	IAP_PRODUCT_LIST
};
#undef X

int IapProductIcon(int product)
{
	if (product < 0 || product >= TOTALIAPPRODUCT)
		return ICON_GOLD;

	return sProductIcon[product];
}

//스토어가 준 것. 답하기 전에는 비어 있다.
//
//나라마다 다른 말과 값으로 보여야 하므로 이쪽이 정답이다. 여기 값을 클라
//이언트에 적어두면 해외에서 틀린 값이 뜬다.
static std::string sStoreName[TOTALIAPPRODUCT];
static std::string sStorePrice[TOTALIAPPRODUCT];

const char* IapProductName(int product)
{
	if (product < 0 || product >= TOTALIAPPRODUCT)
		return "";

	if (!sStoreName[product].empty())
		return sStoreName[product].c_str();

	return sProductLabel[product];
}

const char* IapPriceText(int product)
{
	if (product < 0 || product >= TOTALIAPPRODUCT)
		return "";

	return sStorePrice[product].c_str();
}

//---- 패스 ----
//
//기기 시계가 아니라 게임 시각으로 본다. MC_knlCurrentTimeStamp() 는 서버가
//알려준 시각으로 맞춰져 있어서(gNetTimeOffset), 시계를 앞으로 돌려도 패스가
//늘어나지 않고 뒤로 돌려도 줄지 않는다.
static bool IapPassOn(long until)
{
	return until > 0 && (long)MC_knlCurrentTimeStamp() < until;
}

bool IapHeartPass(void)
{
	return IapPassOn(robin.heartPassTs);
}

bool IapGrowthPass(void)
{
	return IapPassOn(robin.growthPassTs);
}
bool ShopMonthlyUnlocked(int kind){return MonthlySupplyAccess::unlocked(kind,robin.adventureCleared,robin.lv,kind?robin.heartPassTs:robin.growthPassTs);}
bool ShopMonthlyExperienced(int kind){return kind>=0&&kind<2&&MonthlySupplyAccess::experienced(robin.dailySupplyClaimDay[0],kind?robin.heartPassTs:robin.growthPassTs);}
bool ShopMonthlyUpgradeEligible(int kind){return MonthlySupplyAccess::canUpgrade(kind,robin.adventureCleared,robin.lv,robin.dailySupplyClaimDay[0],kind?robin.heartPassTs:robin.growthPassTs,MC_knlCurrentTimeStamp());}

const char* IapProductId(int product)
{
	if (product < 0 || product >= TOTALIAPPRODUCT)
		return "";

	return sProductId[product];
}

//---- 파일 ----

static std::string IapPath(const char* name)
{
	return cocos2d::FileUtils::getInstance()->getWritablePath() + name;
}

static std::string IapEscape(const std::string& s)
{
	std::string out;
	size_t i;

	for (i = 0; i < s.size(); i++) {
		switch (s[i]) {
		case '\\': out += "\\\\"; break;
		case '\t': out += "\\t"; break;
		case '\n': out += "\\n"; break;
		case '\r': out += "\\r"; break;
		default:   out += s[i]; break;
		}
	}

	return out;
}

static std::string IapUnescape(const std::string& s)
{
	std::string out;
	size_t i;

	for (i = 0; i < s.size(); i++) {
		if (s[i] != '\\' || i + 1 >= s.size()) {
			out += s[i];
			continue;
		}

		i++;

		switch (s[i]) {
		case 't': out += '\t'; break;
		case 'n': out += '\n'; break;
		case 'r': out += '\r'; break;
		default:  out += s[i]; break;
		}
	}

	return out;
}

//장부를 쓴다. 원자적으로 바꾼다 — 쓰다 만 장부는 없는 것만 못하다.
static bool IapSaveJournal(void)
{
	std::string text = "#iap\t1\n";
	std::string tmp = IapPath(IAP_JOURNALFILE ".new");
	std::string dst = IapPath(IAP_JOURNALFILE);
	char line[128];
	int i;

	//빈 장부는 파일을 지운다. 남겨두면 부팅마다 읽고 버리는 일을 한다.
	if (sPendingCnt == 0) {
		remove(dst.c_str());
		return true;
	}

	for (i = 0; i < sPendingCnt; i++) {
		sprintf(line, "%d\t%d\t%ld\t", sPending[i].state, sPending[i].product,
			sPending[i].startTime);

		text += line;
		text += IapEscape(sPending[i].orderId);
		text += "\t";
		text += IapEscape(sPending[i].receipt);
		text += "\n";
	}

	FILE* fp = fopen(tmp.c_str(), "wb");

	if (!fp) {
		CCLOG("Iap: 장부를 못 연다 %s", tmp.c_str());
		return false;
	}

	if (fwrite(text.c_str(), 1, text.size(), fp) != text.size()) {
		fclose(fp);
		remove(tmp.c_str());
		CCLOG("Iap: 장부를 다 못 썼다");
		return false;
	}

	const bool flushed = fflush(fp) == 0;
	const bool closed = fclose(fp) == 0;
	if (!flushed || !closed) {
		remove(tmp.c_str());
		return false;
	}

#ifdef GAMEDEBUG
	// Explicit crash boundary in an isolated QA account, never a normal store path.
	if (getenv("CS_QA_IAP_PUBLISH_BOUNDARY") && sPendingCnt == 1 &&
		dst.find("/output/reward-restart/") != std::string::npos &&
		dst.find("/account-") != std::string::npos) {
		FILE* marker = fopen(IapPath("iap-publish-boundary.txt").c_str(), "wb");
		if (marker) { fputs("1", marker); fclose(marker); }
		return false;
	}
#endif

#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
	// Never unlink the live receipt ledger before publishing its replacement.
	const bool published = MoveFileExA(tmp.c_str(), dst.c_str(),
		MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
	const bool published = rename(tmp.c_str(), dst.c_str()) == 0;
#endif
	if (!published) {
		remove(tmp.c_str());
		CCLOG("Iap: 장부 rename 실패");
		return false;
	}

	return true;
}

static void IapLoadJournal(void)
{
	std::string path = IapPath(IAP_JOURNALFILE);
	std::string text;

	sPendingCnt = 0;

	FILE* fp = fopen(path.c_str(), "rb");

	if (!fp)
		return;

	char buf[4096];
	size_t n;

	while ((n = fread(buf, 1, sizeof(buf), fp)) > 0)
		text.append(buf, n);

	fclose(fp);

	//줄 단위로 읽는다. 첫 줄은 머리다.
	size_t at = 0;

	while (at < text.size() && sPendingCnt < IAP_MAXPENDING) {
		size_t end = text.find('\n', at);

		if (end == std::string::npos)
			end = text.size();

		std::string line = text.substr(at, end - at);
		at = end + 1;

		if (line.empty() || line[0] == '#')
			continue;

		//state \t product \t startTime \t orderId \t receipt
		std::string f[5];
		size_t p = 0;
		int i;

		for (i = 0; i < 5; i++) {
			size_t t = line.find('\t', p);

			if (i == 4 || t == std::string::npos) {
				f[i] = line.substr(p);
				break;
			}

			f[i] = line.substr(p, t - p);
			p = t + 1;
		}

		IAPPENDING* e = &sPending[sPendingCnt];

		e->state = atoi(f[0].c_str());
		e->product = atoi(f[1].c_str());
		e->startTime = atol(f[2].c_str());
		e->orderId = IapUnescape(f[3]);
		e->receipt = IapUnescape(f[4]);

		if (e->product < 0 || e->product >= TOTALIAPPRODUCT) {
			CCLOG("Iap: 모르는 상품이 장부에 있다 (%d). 버린다", e->product);
			continue;
		}

		//물어보던 중에 죽었으면 결과를 모른다. 스토어에 다시 물어야 하는데
		//그 길은 스토어 붙일 때 만든다. 지금은 남겨두고 사람이 보게 한다.
		sPendingCnt++;
	}

	if (sPendingCnt > 0)
		CCLOG("Iap: 아직 못 받은 결제가 %d건 있다", sPendingCnt);
}

static void IapRemovePending(int idx)
{
	int i;

	if (idx < 0 || idx >= sPendingCnt)
		return;

	for (i = idx; i < sPendingCnt - 1; i++)
		sPending[i] = sPending[i + 1];

	sPendingCnt--;
	IapSaveJournal();
}

//=============================================================================
// 스토어
//
// 진짜 스토어는 플랫폼마다 다르다(StoreKit, Play Billing). 그 둘을 여기서
// 갈라 쓰지 않고, 아래 세 함수만 맞춰 두면 위쪽은 안 바뀌게 한다.
//
//   IapStoreBuy()   결제를 시작한다
//   IapStorePoll()  끝났는지 본다
//   IapStoreDone()  다 받았다고 스토어에 알린다 (소비 처리)
//
// IapStoreDone() 이 중요하다. 이걸 안 부르면 스토어가 "아직 안 끝난 결제"로
// 알고 다음 실행마다 다시 내놓는다. 반대로 서버 지급 전에 부르면, 그 사이
// 앱이 죽었을 때 결제가 영영 사라진다. 그래서 서버가 답한 뒤에 부른다.
//
// 지금 들어 있는 것은 흉내내기다. 실기 없이 흐름 전체를 돌려보려고 둔다.
//=============================================================================

#if IAP_FAKESTORE

static int sFakeFrame = 0;
static int sFakeProduct = -1;

static bool IapStoreBuy(int product)
{
	sFakeProduct = product;
	sFakeFrame = IAP_FAKEDELAY;

	CCLOG("Iap(가짜): %s 결제 시작", IapProductId(product));

	return true;
}

//아직이면 IAPRESULT_NONE. 끝났으면 결과와 함께 orderId/receipt 를 채운다.
static int IapStorePoll(std::string& orderId, std::string& receipt, std::string& productId)
{
	char buf[64];

	if (sFakeProduct < 0)
		return IAPRESULT_NONE;

	if (sFakeFrame > 0) {
		sFakeFrame--;
		return IAPRESULT_NONE;
	}

	//거래 ID 는 스토어가 준다. 흉내내기는 시각과 난수로 만든다. 같은 값이
	//두 번 나오면 서버가 "이미 준 것"으로 보고 안 준다. 그건 진짜 스토어의
	//동작과 같으므로 흉내로서도 맞다.
	sprintf(buf, "fake-%ld-%d", (long)MC_knlCurrentTimeStamp(), Random(100000));

	orderId = buf;
	receipt = "fake-receipt";
	productId.clear();
	sFakeProduct = -1;

	CCLOG("Iap(가짜): 결제됐다 order=%s", orderId.c_str());

	return IAPRESULT_OK;
}

static void IapStoreDone(const std::string& orderId, bool ok)
{
	CCLOG("Iap(가짜): 소비 처리 order=%s ok=%d", orderId.c_str(), ok ? 1 : 0);
}

static void IapStoreRefresh(void)
{
}

#elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)

//Google Play 결제. 실제 일은 PlayBilling.java 가 한다. 여기는 그 static 함수를
//부르는 얇은 다리다. Play 는 결과를 콜백으로 주므로, 자바 쪽이 줄 단위로 쌓아
//두고 이쪽이 매 프레임 한 줄씩 꺼낸다.
#define IAP_BILLING_CLASS "org/cocos2dx/cpp/PlayBilling"

static std::string IapJavaString(const char* name, const char* sig, const char* arg1, int mode)
{
	cocos2d::JniMethodInfo m;
	std::string out;

	if (!cocos2d::JniHelper::getStaticMethodInfo(m, IAP_BILLING_CLASS, name, sig))
		return out;

	jobject r = nullptr;

	if (mode == 0) {
		r = m.env->CallStaticObjectMethod(m.classID, m.methodID);
	}
	else {
		jstring a = m.env->NewStringUTF(arg1 ? arg1 : "");
		r = m.env->CallStaticObjectMethod(m.classID, m.methodID, a);
		m.env->DeleteLocalRef(a);
	}

	if (r) {
		out = cocos2d::JniHelper::jstring2string((jstring)r);
		m.env->DeleteLocalRef(r);
	}

	m.env->DeleteLocalRef(m.classID);

	return out;
}

static bool IapStoreBuy(int product)
{
	cocos2d::JniMethodInfo m;

	if (!cocos2d::JniHelper::getStaticMethodInfo(m, IAP_BILLING_CLASS, "buy", "(Ljava/lang/String;)Z"))
		return false;

	jstring id = m.env->NewStringUTF(IapProductId(product));
	const bool started = m.env->CallStaticBooleanMethod(m.classID, m.methodID, id) == JNI_TRUE;

	m.env->DeleteLocalRef(id);
	m.env->DeleteLocalRef(m.classID);

	if (!started)
		CCLOG("Iap: Play 결제를 못 열었다 (%s). 상품 정보를 아직 못 받았거나 이미 결제 중이다", IapProductId(product));

	return started;
}

static int IapProductIndex(const std::string& id)
{
	int i;

	for (i = 0; i < TOTALIAPPRODUCT; i++) {
		if (id == sProductId[i])
			return i;
	}

	return -1;
}

//한 줄: "OK	상품	거래ID	토큰", "CANCEL	상품", "FAIL	상품", "IDLE", 없으면 "".
static int IapStorePoll(std::string& orderId, std::string& receipt, std::string& productId)
{
	const std::string line = IapJavaString("poll", "()Ljava/lang/String;", nullptr, 0);

	if (line.empty())
		return IAPRESULT_NONE;

	if (line == "IDLE")
		return IAPSTORE_IDLE;

	std::string f[4];
	size_t p = 0;
	int i;

	for (i = 0; i < 4; i++) {
		size_t t = line.find('\t', p);

		if (i == 3 || t == std::string::npos) {
			f[i] = line.substr(p);
			break;
		}

		f[i] = line.substr(p, t - p);
		p = t + 1;
	}

	productId = f[1];

	if (f[0] == "OK") {
		orderId = f[2];
		receipt = f[3];
		return IAPRESULT_OK;
	}

	if (f[0] == "CANCEL")
		return IAPRESULT_CANCEL;

	return IAPRESULT_FAIL;
}

static void IapStoreDone(const std::string& orderId, bool ok)
{
	cocos2d::JniMethodInfo m;

	if (!cocos2d::JniHelper::getStaticMethodInfo(m, IAP_BILLING_CLASS, "finish", "(Ljava/lang/String;Z)V"))
		return;

	jstring id = m.env->NewStringUTF(orderId.c_str());

	m.env->CallStaticVoidMethod(m.classID, m.methodID, id, ok ? JNI_TRUE : JNI_FALSE);
	m.env->DeleteLocalRef(id);
	m.env->DeleteLocalRef(m.classID);
}

//스토어가 현지화한 이름과 가격을 받아 둔다. 이 값이 있어야 상품이 팔린다.
static void IapStoreRefresh(void)
{
	const std::string text = IapJavaString("info", "()Ljava/lang/String;", nullptr, 0);
	size_t at = 0;

	while (at < text.size()) {
		size_t end = text.find('\n', at);

		if (end == std::string::npos)
			end = text.size();

		const std::string line = text.substr(at, end - at);
		at = end + 1;

		size_t a = line.find('\t');
		size_t b = (a == std::string::npos) ? a : line.find('\t', a + 1);

		if (b == std::string::npos)
			continue;

		const int product = IapProductIndex(line.substr(0, a));

		if (product < 0)
			continue;

		sStoreName[product] = line.substr(a + 1, b - a - 1);
		sStorePrice[product] = line.substr(b + 1);
	}
}

#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)

//App Store 결제. 실제 일은 NativeInterface.mm 의 StoreKit 코드가 한다. 안드로이드와
//같은 약속이다: 결과를 줄 단위로 쌓아 두고 이쪽이 반 초마다 한 줄씩 꺼낸다.
//거래 ID(transactionIdentifier)가 주문 ID 이고 영수증 칸에도 같은 값을 넣는다.
//서버가 그 값을 App Store Server API 에 직접 물어 확인한다.

static bool IapStoreBuy(int product)
{
	const bool started = CSIapBuy(IapProductId(product));

	if (!started)
		CCLOG("Iap: App Store 결제를 못 열었다 (%s). 상품 정보를 아직 못 받았거나 이미 결제 중이다", IapProductId(product));

	return started;
}

static int IapProductIndex(const std::string& id)
{
	int i;

	for (i = 0; i < TOTALIAPPRODUCT; i++) {
		if (id == sProductId[i])
			return i;
	}

	return -1;
}

//한 줄: "OK	상품	거래ID	거래ID", "CANCEL	상품", "FAIL	상품", "IDLE", 없으면 "".
static int IapStorePoll(std::string& orderId, std::string& receipt, std::string& productId)
{
	char buffer[1024];

	if (CSIapPoll(buffer, (int)sizeof(buffer)) <= 0)
		return IAPRESULT_NONE;

	const std::string line = buffer;

	if (line == "IDLE")
		return IAPSTORE_IDLE;

	std::string f[4];
	size_t p = 0;
	int i;

	for (i = 0; i < 4; i++) {
		size_t t = line.find('	', p);

		if (i == 3 || t == std::string::npos) {
			f[i] = line.substr(p);
			break;
		}

		f[i] = line.substr(p, t - p);
		p = t + 1;
	}

	productId = f[1];

	if (f[0] == "OK") {
		orderId = f[2];
		receipt = f[3];
		return IAPRESULT_OK;
	}

	if (f[0] == "CANCEL")
		return IAPRESULT_CANCEL;

	return IAPRESULT_FAIL;
}

static void IapStoreDone(const std::string& orderId, bool ok)
{
	CSIapFinish(orderId.c_str(), ok);
}

//스토어가 현지화한 이름과 가격을 받아 둔다. 이 값이 있어야 상품이 팔린다.
static void IapStoreRefresh(void)
{
	static char buffer[8192];

	CSIapInfo(buffer, (int)sizeof(buffer));

	const std::string text = buffer;
	size_t at = 0;

	while (at < text.size()) {
		size_t end = text.find('
', at);

		if (end == std::string::npos)
			end = text.size();

		const std::string line = text.substr(at, end - at);
		at = end + 1;

		size_t a = line.find('	');
		size_t b = (a == std::string::npos) ? a : line.find('	', a + 1);

		if (b == std::string::npos)
			continue;

		const int product = IapProductIndex(line.substr(0, a));

		if (product < 0)
			continue;

		sStoreName[product] = line.substr(a + 1, b - a - 1);
		sStorePrice[product] = line.substr(b + 1);
	}
}

//구매 복원. 앱스토어 심사 규정상 비소모품(starter, growth_*, grid)이 있으면 사용자가
//누를 수 있는 복원 수단이 있어야 한다. 복원된 거래는 일반 결제와 같은 길(IapStorePoll)로
//서버에 가고, 서버는 계정당 1회 규칙으로 중복 지급을 막는다.
void IapRestorePurchases(void)
{
	sRestoreAt = std::chrono::steady_clock::now();
	sRestoreAsked = true;
	CSIapRestore();
}

#else

//스토어가 없는 빌드(Steam, 리눅스 등).
static bool IapStoreBuy(int product)
{
	CCLOG("Iap: 스토어가 아직 안 붙었다");
	return false;
}

static int IapStorePoll(std::string& orderId, std::string& receipt, std::string& productId)
{
	return IAPRESULT_NONE;
}

static void IapStoreDone(const std::string& orderId, bool ok)
{
}

static void IapStoreRefresh(void)
{
}

#endif

#if (CC_TARGET_PLATFORM != CC_PLATFORM_IOS)
void IapRestorePurchases(void)
{
}
#endif

bool IapRestoreRecent(void)
{
	return sRestoreAsked && std::chrono::steady_clock::now() - sRestoreAt < std::chrono::seconds(4);
}

//=============================================================================
// 흐름
//=============================================================================

void IapInit(void)
{
	sResult = IAPRESULT_NONE;
	sResultProduct = -1;
	sSending = -1;
	sRetryWait = 0;

	IapLoadJournal();
}

bool IapIsBusy(void)
{
	int i;

	for (i = 0; i < sPendingCnt; i++) {
		if (sPending[i].state == IAPSTATE_ASKING)
			return true;
	}

	return false;
}

int IapPendingCount(void)
{
	return sPendingCnt;
}

bool IapCanPurchase(int product)
{
    if(!IapProductVisible(product))return false;
	// Both mobile adapter and production receipt verifier are currently placeholders.
	// Existing pending journals still recover through IapUpdate; only new sales stop.
	if(product<0||product>=TOTALIAPPRODUCT||product==IAP_INVEN_20)return false;
    if((product==IAP_PASS_HEART||product==IAP_PASS_GROWTH)&&!ShopMonthlyUpgradeEligible(product==IAP_PASS_HEART?1:0))return false;
	// Retired product numbers remain receipt-journal compatible; never sell them.
	if(product>=IAP_HEART_01&&product<=IAP_CASH_06)return false;
	if(product==IAP_STARTER&&robin.progression[29])return false;
	if(product==IAP_GRID_32&&robin.progressionOwned[6]>0)return false;
	if(product>=IAP_ADV_PASS&&product<=IAP_BOSS_PASS&&(!SeasonPass::id(MC_knlCurrentTimeStamp())||SeasonPass::owned(robin.progressionOwned[product-IAP_ADV_PASS],MC_knlCurrentTimeStamp())))return false;
	return SHOP_STORE_CONNECTED&&SHOP_RECEIPTS_VERIFIED&&IapVerificationReady()&&!Mailbox::maintenance()&&gNetUserId>0&&!NetLoginUsesLocalData()&&IapPriceText(product)[0]!=0;
}

bool IapProductVisible(int product){return product>=0&&product<TOTALIAPPRODUCT&&FeatureAvailability::productAllowed(IapProductId(product));}

bool IapBuy(int product)
{
	if(!IapCanPurchase(product)) return false;
#if !IAP_ENABLED
	CCLOG("Iap: 결제가 꺼져 있다 (IapConfig.h 의 IAP_ENABLED)");
	return false;
#else
	if (product < 0 || product >= TOTALIAPPRODUCT)
		return false;

	//한 번에 하나만. 두 개를 동시에 걸면 어느 답이 어느 것인지 헷갈린다.
	if (IapIsBusy())
		return false;

	if (sPendingCnt >= IAP_MAXPENDING) {
		CCLOG("Iap: 대기가 %d건이라 더 못 받는다", sPendingCnt);
		return false;
	}

	//----------------------------------------------------------------------
	// 스토어를 부르기 전에 적는다.
	//
	// 순서가 뒤집히면 안 된다. 스토어를 먼저 부르고 적으려 하면, 그 사이에
	// 앱이 죽었을 때 결제는 됐는데 아무 기록도 없는 상태가 된다.
	//----------------------------------------------------------------------
	IAPPENDING* e = &sPending[sPendingCnt];

	e->state = IAPSTATE_ASKING;
	e->product = product;
	e->orderId.clear();
	e->receipt.clear();
	e->startTime = (long)MC_knlCurrentTimeStamp();

	sPendingCnt++;

	if (!IapSaveJournal()) {
		//장부를 못 적었으면 시작하지 않는다. 적지 못한 채로 사면 잃는다.
		sPendingCnt--;
		CCLOG("Iap: 장부를 못 적어 결제를 시작하지 않는다");
		return false;
	}

	Funnel::Mark(Funnel::PurchaseStart);
	if (!IapStoreBuy(product)) {
  Funnel::Mark(Funnel::PurchaseError);
		sPendingCnt--;
		IapSaveJournal();
		return false;
	}

	return true;
#endif
}

//서버에 보낼 것을 하나 고른다. 오래 기다린 것부터.
static int IapPickToSend(void)
{
	int i;

	for (i = 0; i < sPendingCnt; i++) {
		if (sPending[i].state == IAPSTATE_BOUGHT)
			return i;
	}

	return -1;
}

void IapUpdate(void)
{
	std::string orderId, receipt;
	int i;

	//---- 1. 스토어 답 ----
	//
	//결제 중이면 매 프레임, 아니면 반 초에 한 번 본다. 결제 중이 아니어도 볼 것이
	//있다 - 지난 실행에서 돈은 나갔는데 앱이 죽어 장부에 못 적은 결제를 Play 가
	//다시 내놓는다.
	static int sStoreWait = 0;
	static int sInfoWait = 0;

	if (sInfoWait-- <= 0) {
		sInfoWait = 120;
		IapStoreRefresh();
	}

	if (IapIsBusy() || sStoreWait-- <= 0) {
		sStoreWait = 30;

		std::string productId;
		int got = IapStorePoll(orderId, receipt, productId);

		if (got == IAPSTORE_IDLE) {
			//스토어가 "결제 중인 것이 없다"고 한다. 그런데 장부에 물어보는 중인 것이
			//남아 있으면 지난 실행에서 취소됐거나 돈이 안 나간 것이다. 치운다.
			for (i = sPendingCnt - 1; i >= 0; i--) {
				if (sPending[i].state == IAPSTATE_ASKING)
					IapRemovePending(i);
			}
		}
		else if (got != IAPRESULT_NONE) {
			int at = -1;

			for (i = 0; i < sPendingCnt; i++) {
				if (sPending[i].state != IAPSTATE_ASKING)
					continue;

				//어느 상품의 답인지 스토어가 말해 주면 그 상품을 기다리던 것에 붙인다.
				if (productId.empty() || productId == IapProductId(sPending[i].product)) {
					at = i;
					break;
				}
			}

			if (got == IAPRESULT_OK) {
				//----------------------------------------------------------
				// 돈이 나갔다. 이 순간부터는 반드시 줘야 한다.
				//
				// 장부부터 고친다. 서버에 보내는 것은 그 다음이다.
				// 여기서 죽어도 다음 부팅이 이어서 보낸다.
				//----------------------------------------------------------
				bool dup = false;

				for (i = 0; i < sPendingCnt; i++) {
					if (i != at && !orderId.empty() && sPending[i].orderId == orderId)
						dup = true;
				}

				if (dup) {
					//이미 장부에 있는 결제를 스토어가 다시 알려 준 것이다.
					if (at >= 0)
						IapRemovePending(at);
				}
				else {
					if (at < 0) {
						//장부에 없는 결제다. 지난 실행이 장부에 적기 전에 죽었다.
						int found = -1;
						int k;

						for (k = 0; k < TOTALIAPPRODUCT; k++) {
							if (productId == IapProductId(k)) {
								found = k;
								break;
							}
						}

						if (found >= 0 && sPendingCnt < IAP_MAXPENDING) {
							at = sPendingCnt++;
							sPending[at].product = found;
							sPending[at].startTime = (long)MC_knlCurrentTimeStamp();
						}
					}

					if (at >= 0) {
						sPending[at].state = IAPSTATE_BOUGHT;
						sPending[at].orderId = orderId;
						sPending[at].receipt = receipt;

						IapSaveJournal();
					}
				}
			}
			else if (at >= 0) {
    Funnel::Mark(got==IAPRESULT_CANCEL?Funnel::PurchaseCancel:Funnel::PurchaseError);
				//취소나 실패다. 돈이 안 나갔으므로 장부에서 지운다.
				sResult = got;
				sResultProduct = sPending[at].product;

				IapRemovePending(at);
			}
		}
	}

	//---- 2. 서버에 보내기 ----
	if (sSending >= 0) {
		//답을 기다리는 중이다.
		if (NetLastRequest() != NETREQ_PURCHASE || NetIsBusy())
			return;

		int res = NetLastResult();
		const char* state = NetTakePurchaseState();
		int idx = sSending;

		sSending = -1;

		if (idx >= sPendingCnt)
			return;

		if (res == NETRESULT_OK && state[0]) {
			//------------------------------------------------------------
			// 서버가 답했다. granted 든 rejected 든 "그 거래는 끝났다".
			//
			// 거절도 장부에서 지운다. 안 지우면 영영 다시 보낸다. 다만
			// 사용자에게는 알려야 한다 — 돈이 나갔을 수 있기 때문이다.
			//------------------------------------------------------------
			bool ok = (strcmp(state, "granted") == 0);

			IapStoreDone(sPending[idx].orderId, ok);

			sResult = ok ? IAPRESULT_OK : IAPRESULT_REJECT;
			sResultProduct = sPending[idx].product;
			// Presentation state comes only from a confirmed server grant. The
			// server's existing non-consumable purchase ledger still gates resale.
			if(ok&&sPending[idx].product==IAP_STARTER){robin.progression[29]=1;SaveGame();}

			CCLOG("Iap: %s -> %s", IapProductId(sPending[idx].product), state);

			IapRemovePending(idx);
		}
		else {
			//못 붙었다. 장부는 그대로 두고 나중에 다시 보낸다.
			sPending[idx].state = IAPSTATE_BOUGHT;
			sRetryWait = IAP_RETRYWAIT;

			CCLOG("Iap: 서버에 못 보냈다. %d초 뒤에 다시 한다",
				IAP_RETRYWAIT / FPS);
		}

		return;
	}

	if (sRetryWait > 0) {
		sRetryWait--;
		return;
	}

	//보낼 것이 있으면 보낸다. 다른 요청이 도는 중이면 다음 프레임에.
	i = IapPickToSend();

	if (i < 0 || NetIsBusy())
		return;

	if (!NetPurchaseBegin(NetPlatformName(), IapProductId(sPending[i].product),
		sPending[i].orderId.c_str(), sPending[i].receipt.c_str())) {
		return;
	}

	sPending[i].state = IAPSTATE_SENDING;
	sSending = i;
}
