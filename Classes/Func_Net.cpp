#if defined(_WIN32)
#include <winsock2.h>
#pragma comment(lib,"ws2_32.lib")
#endif
#include "cocos2d.h"

#include "MergeRouletteModel.h"
#include "AccountLevelModel.h"
#include "ProgressionEconomy.h"
#include "SocialAuth.h"
#include "AsyncSiege.h"
#include <thread>
#include <atomic>
#include <climits>
#include "CastleTutorialModel.h"
#ifndef _FUNC_H_
#include "Func.h"
#endif

#ifndef _CORE_H_
#include "Core.h"
#endif

#ifndef _FUNC_NET_H_
#include "Func_Net.h"
#endif

#ifndef _TEXT_H_
#include "Text.h"
#endif

#ifndef _CONFIG_NET_H_
#include "Config/NetConfig.h"
#endif

#ifndef _CONFIG_CONTENT_H_
//약관을 CDN 에서 받는다. 왜 게임 서버가 아닌지는 HttpBegin() 주석 참고.
#include "Config/ContentConfig.h"
#endif

#include "network/HttpClient.h"

#include <map>
#include <string>
#include <vector>
#include <chrono>
#include <climits>
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"
#include "Mailbox.h"
static bool UsingServer(void);
// Offline development receipts are stored atomically with the account, never
// accepted as the online authority. No ROBINDATA/save ABI change is needed.
static std::map<std::string,int> sLocalMailReceipts;

USING_NS_CC;

//=============================================================================
// 서버 통신 계층
//
// 구역은 여섯이다.
//   1. 문자열 유틸      - 덤프 형식의 이스케이프 규칙
//   2. 덤프 만들기      - robin -> 텍스트
//   3. 덤프 읽기        - 텍스트 -> robin
//   4. 임시 로컬 서버   - NET_SERVER_URL 이 비어 있을 때 쓰는 길
//   5. 진짜 서버        - HttpClient. NET_SERVER_URL 이 있을 때 쓰는 길
//   6. 클라이언트 API   - 요청 큐와 지연
//
// 4와 5는 같은 일을 하는 두 갈래이고, 고르는 기준은 NET_SERVER_URL 한 줄이다
// (Config/NetConfig.h). 비어 있으면 예전과 한 글자도 다르지 않게 동작한다.
// Content.cpp 가 CDN 을 그렇게 다루고 있어서 같은 꼴로 맞췄다.
//=============================================================================

long long gNetUserId = 0;
long long gNetRevision = 0;

//서버 시각 - 기기 시각. 서버에 못 붙었으면 0이라 기기 시계를 그대로 쓴다.
//자세한 이유는 Func_Net.h 주석을 보라.
long gNetTimeOffset = 0;

void NetSetServerTime(long serverNow)
{
	long before = gNetTimeOffset;

	//기기 시계 원본과 견준다. 여기서 MC_knlCurrentTimeStamp() 를 쓰면 이미
	//더해둔 오프셋이 또 들어가서 값이 자기를 물고 커진다.
	gNetTimeOffset = serverNow - MC_knlRawTimeStamp();

	//많이 틀어져 있으면 남겨 둔다. 기기 시계가 이상하다는 뜻이라 나중에
	//"왜 시간이 안 맞나" 를 볼 때 실마리가 된다. 1분 미만은 흔한 오차다.
	if (gNetTimeOffset > 60 || gNetTimeOffset < -60)
		CCLOG("NetSetServerTime: 기기 시계가 서버와 %ld초 차이난다", gNetTimeOffset);
	else if (before != gNetTimeOffset)
		CCLOG("NetSetServerTime: 오프셋 %ld초", gNetTimeOffset);
}

//서버가 마지막으로 준 몸통. 저장할 때 여기에 새로 만들어 넣고 보낸다.
static std::string sNetBody;
// A transport receipt, independent of gameplay RNG and account progression.
// It identifies one uncertain cloud save across retries and a killed process.
static std::array<unsigned char,16> sSaveAttemptNonce={};
static bool sSaveAttemptUncertain=false;
static bool NetSaveHasPendingRequest();

//=============================================================================
// 1. 문자열 유틸
//
// 규칙은 전부 MariaDB LOAD DATA INFILE의 기본값이다. 직접 정한 것이 없다.
// 그래야 이 파일이 나중에 변환 없이 그대로 DB로 들어간다.
//   필드 구분 \t / 행 구분 \n / 이스케이프 \ / NULL은 \N
//=============================================================================

static void NetEscape(const char* src, std::string& out)
{
	if (src == NULL)
		return;

	for (const unsigned char* p = (const unsigned char*)src; *p; p++) {
		switch (*p) {
		case '\\': out += "\\\\"; break;
		case '\t': out += "\\t"; break;
		case '\n': out += "\\n"; break;
		case '\r': out += "\\r"; break;
		case 0x1a: out += "\\Z"; break;
		default:   out += (char)*p; break;
		}
	}
}

static std::string NetUnescape(const std::string& s)
{
	std::string out;
	size_t i;

	out.reserve(s.size());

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
		case '0': out += '\0'; break;
		case 'Z': out += (char)0x1a; break;
		//\N(NULL)은 값이 없다는 뜻이라 빈 문자열이 된다.
		case 'N': break;
		default:  out += s[i]; break;
		}
	}

	return out;
}

//CRC32. zlib을 끌어오지 않으려고 여기서 만든다. 표준 다항식(0xEDB88320).
static unsigned int NetCrc32(const char* buf, size_t len)
{
	unsigned int crc = 0xFFFFFFFFu;
	size_t i;
	int k;

	for (i = 0; i < len; i++) {
		crc ^= (unsigned char)buf[i];

		for (k = 0; k < 8; k++)
			crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
	}

	return ~crc;
}

//=============================================================================
// 2. 덤프 만들기
//=============================================================================

//표 하나를 쌓는 동안 쓰는 것. 행 수를 미리 알 수 없어서 모았다가 한 번에 붙인다.
struct NetTableOut {
	std::string name;
	std::string cols;
	std::vector<std::string> rows;
	std::string cur;	//지금 쌓고 있는 행
};

static NetTableOut sOut;

static void TableBegin(const char* name, const char* cols)
{
	sOut.name = name;
	sOut.cols = cols;
	sOut.rows.clear();
	sOut.cur.clear();
}

//한 행 안에서 값을 이어 붙인다. 첫 값이 아니면 앞에 탭을 넣는다.
static void PutSep(void)
{
	if (!sOut.cur.empty())
		sOut.cur += '\t';
}

static void PutNum(long long v)
{
	char buf[32];

	PutSep();
	sprintf(buf, "%lld", v);
	sOut.cur += buf;
}

static void PutStr(const char* s)
{
	PutSep();
	NetEscape(s, sOut.cur);
}

static void RowEnd(void)
{
	sOut.rows.push_back(sOut.cur);
	sOut.cur.clear();
}

static void TableEnd(std::string& body)
{
	char head[128];
	size_t i;

	body += "\n#table\t";
	body += sOut.name;
	body += "\n#cols\t";
	body += sOut.cols;

	sprintf(head, "\n#rows\t%d\n", (int)sOut.rows.size());
	body += head;

	for (i = 0; i < sOut.rows.size(); i++) {
		body += sOut.rows[i];
		body += '\n';
	}
}

/* 서버에서 받아 둔 히어로 상태이상.
 *
 * 받는 시점과 쓰는 시점이 다르다. 받을 때는 아직 히어로가 없고, 나중에
 * LoadHeroObj() 가 ao[] 를 새로 만들며 InitStat/RefreshStat 으로 상태를
 * 지운다. 그래서 여기 담아 두었다가 히어로가 다 선 뒤에 얹는다. */
static struct {
	int frame;
	int owner;
	int turn;
} gHeroEffect[TOTALPLAYER][TOTALDEBUF];

static bool gHeroEffectLoaded = false;

//---- robin 전체를 덤프 문자열로 ----
static void NetBuildDump(std::string& out)
{
	CastleProgressEnsure();
	int i, j;
	char head[256];

	std::string body;

	sprintf(head, "#insamdb\t1\n#schema\t11\n#user\t%lld\n#revision\t%lld\n#written\t%ld\n",
		gNetUserId, gNetRevision, (long)MC_knlCurrentTimeStamp());
	body = head;

	//---- account ----
	TableBegin("account", "user_id");
	PutNum(gNetUserId);
	RowEnd();
	TableEnd(body);

	//---- player ----
	TableBegin("player",
		"user_id\trevision\tnickname\tlv\texps\tgold\theart\tmedal\tstar\thammer\tcoin"
		"\theart_pass_ts\tgrowth_pass_ts\town_adventure\town_collection\town_boss\town_robin\town_diana\town_maxx\town_grid32\tshield"
		"\tcastle\tstage\troom\tboss_room\tmax_inven\tmax_status_cnt\tplaytime\tevent_cnt"
		"\tcurrent_day\tlife_remaining\tcrew_miss_cnt\tequip_miss_cnt"
		"\tstart_ts\theart_ts\tfree_reward_ts\tcalendar_ts\tcalendar_month_day");
	PutNum(gNetUserId);
	PutNum(gNetRevision);
	PutStr(robin.nickname.c_str());
	PutNum(robin.lv);
	PutNum(robin.exps);
	PutNum(robin.gold);
	PutNum(robin.heart);
	PutNum(robin.medal);
	PutNum(robin.star);
	PutNum(robin.hammer);
	PutNum(robin.coin);
	PutNum(robin.heartPassTs);
	PutNum(robin.growthPassTs);
	// Preserve acknowledged purchase access in suspend/offline caches. The remote
	// SaveDump ignores all own_* inputs; only its verified receipt grants own them.
	for(int owned:robin.progressionOwned)PutNum(owned);
	PutNum(robin.shield);
	PutNum(robin.castle);
	PutNum(robin.stage);
	PutNum(robin.room);
	PutNum(robin.bossRoom);
	PutNum(robin.maxInven);
	PutNum(robin.maxStatusCnt);
	PutNum(robin.playtime);
	PutNum(robin.eventCnt);
	PutNum(robin.currentDay);
	PutNum(robin.lifeRemaining);
	PutNum(robin.crewHighGradeMissCount);
	PutNum(robin.equipHighGradeMissCount);
	PutNum(robin.startTime);
	PutNum(robin.heartTimeStamp);
	PutNum(robin.freeRewardTimeStamp);
	PutNum(robin.calendarTimeStamp);
	PutNum(robin.calendarMonthDay);
	RowEnd();
	TableEnd(body);

	//---- player_castle ----
	TableBegin("player_castle", "user_id\tcastle_idx\tmax_stage\tmax_room");
	for (i = 0; i < gTotalCastle; i++) {
		if (robin.maxStage[i] == 0 && robin.maxRoom[i] == 0)
			continue;

		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.maxStage[i]);
		PutNum(robin.maxRoom[i]);
		RowEnd();
	}
	TableEnd(body);

	//---- player_flag ----
	//켜진 것만 넣는다. 배열을 통째로 넣으면 대부분 0인 수백 행이 된다.
	TableBegin("player_flag", "user_id\tflag_kind\tflag_idx\tvalue");
 EarlyProgressionEnsure();
 PutNum(gNetUserId);PutNum(26);PutNum(0);PutNum(robin.adventureCleared);RowEnd();
 for(int n=0;n<BossInvasion::WireSize;++n){PutNum(gNetUserId);PutNum(25);PutNum(n);PutNum(BossInvasion::byte(robin.bossInvasion,n));RowEnd();}
 CrewChestUnlock::migrate(robin.crewChestUnlock);
 for(int n=0;n<CrewChestUnlock::WireSize;++n){PutNum(gNetUserId);PutNum(24);PutNum(n);PutNum(CrewChestUnlock::byte(robin.crewChestUnlock,n));RowEnd();}
 GrowthJourney::initialize(robin.growthJourney);
 for(int n=0;n<(int)sizeof(robin.growthJourney);++n){PutNum(gNetUserId);PutNum(21);PutNum(n);PutNum(((const unsigned char*)&robin.growthJourney)[n]);RowEnd();}
 for(int n=0;n<GrowthJourney::JournalSize-1&&robin.journeyChallenge[n];++n){PutNum(gNetUserId);PutNum(22);PutNum(n);PutNum((unsigned char)robin.journeyChallenge[n]);RowEnd();}
 {const int values[]={robin.earlyProgression.version,robin.earlyProgression.seconds,robin.earlyProgression.legacy,robin.earlyProgression.regionClears,robin.earlyProgression.lastEntryCost};for(int n=0;n<20;++n){PutNum(gNetUserId);PutNum(20);PutNum(n);PutNum(((unsigned int)values[n/4]>>(8*(n%4)))&255);RowEnd();}}
 // Keep gold production independent of the material clock (kind 13).
 for(int b=0;b<8;++b){PutNum(gNetUserId);PutNum(18);PutNum(b);PutNum(((unsigned long long)Max(0L,robin.castleIncomeTs)>>(8*b))&255);RowEnd();}
 for(int b=0;b<8;++b){PutNum(gNetUserId);PutNum(18);PutNum(8+b);PutNum(((unsigned long long)Max(0LL,robin.castleGoldCarry)>>(8*b))&255);RowEnd();}
 if(UsingServer())for(int b=0;b<16;++b){PutNum(gNetUserId);PutNum(19);PutNum(b);PutNum(sSaveAttemptNonce[b]);RowEnd();}
 for(int h=0;h<TOTALCHAR;++h)for(int s=0;s<TOTALEQUIP;++s){const auto& worn=robin.charData[h].equip[s];if(worn.type==EMPTY||!worn.id)continue;for(int b=0;b<8;++b){PutNum(gNetUserId);PutNum(17);PutNum((h*TOTALEQUIP+s)*8+b);PutNum(((unsigned long long)worn.id>>(8*b))&255);RowEnd();}}
 for(int n=0;n<(int)sizeof(robin.castleConstruction);++n){PutNum(gNetUserId);PutNum(16);PutNum(n);PutNum(((const unsigned char*)&robin.castleConstruction)[n]);RowEnd();}
 HeroFragmentsEnsure();
 PutNum(gNetUserId);PutNum(15);PutNum(0);PutNum(robin.heroFragmentVersion);RowEnd();
 for(int n=0;n<12;++n){PutNum(gNetUserId);PutNum(15);PutNum(n+1);PutNum(((unsigned int)robin.heroFragments[n/4]>>(8*(n%4)))&255);RowEnd();}
 PutNum(gNetUserId);PutNum(15);PutNum(13);PutNum(robin.heroUnlockSeen&6);RowEnd();
 PutNum(gNetUserId);PutNum(14);PutNum(0);PutNum(robin.railStory);RowEnd();
 for(int n=0;n<8;++n){PutNum(gNetUserId);PutNum(14);PutNum(n+1);PutNum(((unsigned long long)robin.railStoryGear>>(n*8))&255);RowEnd();}
 PutNum(gNetUserId);PutNum(14);PutNum(9);PutNum(robin.railStoryRoomLevel);RowEnd();
 PutNum(gNetUserId);PutNum(14);PutNum(10);PutNum(robin.railStoryDeferredSupplies?1:0);RowEnd();
 for(int n=0;n<(int)sizeof(robin.castleRepair);++n){PutNum(gNetUserId);PutNum(13);PutNum(n);PutNum(((const unsigned char*)&robin.castleRepair)[n]);RowEnd();}
    for(int n=0;n<MonsterJournal::WireSize;++n){PutNum(gNetUserId);PutNum(23);PutNum(n);PutNum(MonsterJournal::byte(robin.monsterJournal,n));RowEnd();}
	for(int n=0;n<128;++n){PutNum(gNetUserId);PutNum(12);PutNum(n);PutNum(((unsigned int)robin.progression[n/4]>>(8*(n%4)))&255);RowEnd();}
	// kind 11: three claim-day integers encoded as bytes for the existing flag schema.
	for(int n=0;n<12;++n){PutNum(gNetUserId);PutNum(11);PutNum(n);PutNum(((unsigned int)robin.dailySupplyClaimDay[n/4]>>(8*(n%4)))&255);RowEnd();}
	for(int n=0;n<(int)sizeof(robin.mergeRouletteRun)-1 && robin.mergeRouletteRun[n];++n) {
		PutNum(gNetUserId);PutNum(9);PutNum(n);PutNum((unsigned char)robin.mergeRouletteRun[n]);RowEnd();
	}
	if(robin.mergeRouletteRun[0] && robin.mergeRouletteHero>=0 && robin.mergeRouletteHero<3) {
		PutNum(gNetUserId);PutNum(9);PutNum(sizeof(robin.mergeRouletteRun)-1);PutNum(robin.mergeRouletteHero+1);RowEnd();
	}
	if(robin.mergeStageCleared){
		PutNum(gNetUserId);PutNum(10);PutNum(0);PutNum(robin.mergeStageCleared);RowEnd();
	}
	if(gCastleTutorialStep>=0){
		PutNum(gNetUserId);PutNum(8);PutNum(0);PutNum(CastleTutorial::Version);RowEnd();
		PutNum(gNetUserId);PutNum(8);PutNum(1);PutNum(gCastleTutorialStep);RowEnd();
		PutNum(gNetUserId);PutNum(8);PutNum(2);PutNum(gCastleTutorialHints&255);RowEnd();
		PutNum(gNetUserId);PutNum(8);PutNum(3);PutNum((gCastleTutorialHints>>8)&255);RowEnd();
		PutNum(gNetUserId);PutNum(8);PutNum(4);PutNum((gCastleTutorialHints>>16)&63);RowEnd(); // All tactical lessons, byte-safe.
	}
	CastleProgressEnsure();
	PutNum(gNetUserId); PutNum(7); PutNum(0); PutNum(robin.castleProgress.version); RowEnd();
	for(int c=0;c<CastleMenuModel::VisualCount;++c) {
		if(CastleMenuModel::Owned(robin.castleProgress,c)) {
			PutNum(gNetUserId); PutNum(6); PutNum(c); PutNum(1); RowEnd();
		}
		if(c>=CastleMenuModel::Count)continue;
		for(int k=0;k<5;++k) {
			PutNum(gNetUserId); PutNum(4); PutNum(c*5+k); PutNum(robin.castleProgress.parts[c][k]); RowEnd();
			PutNum(gNetUserId); PutNum(5); PutNum(c*5+k); PutNum(robin.castleProgress.rooms[c][k]); RowEnd();
		}
	}

	for (i = 0; i < TOTALDEMO; i++)
		if (robin.demoSeen[i]) {
			PutNum(gNetUserId); PutNum(0); PutNum(i); PutNum(1); RowEnd();
		}

	for (i = 0; i < TOTAL_MENU; i++)
		if (robin.openedMenu[i]) {
			PutNum(gNetUserId); PutNum(1); PutNum(i); PutNum(robin.openedMenu[i]); RowEnd();
		}

	for (i = 0; i < TOTAL_STATUE; i++)
		if (robin.statue[i]) {
			PutNum(gNetUserId); PutNum(2); PutNum(i); PutNum(1); RowEnd();
		}

	for (i = 0; i < ITEM_GEM_START; i++)
		if (robin.equipGet[i]) {
			PutNum(gNetUserId); PutNum(3); PutNum(i); PutNum(1); RowEnd();
		}

	TableEnd(body);

	//---- player_consumable ----
	TableBegin("player_consumable", "user_id\twaste_idx\tcnt");
	for (i = 0; i < TOTAL_WASTE; i++) {
		if (robin.buffItem[i] == 0)
			continue;

		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.buffItem[i]);
		RowEnd();
	}
	TableEnd(body);

	//---- inventory ----
	TableBegin("inventory",
		"item_uid\tuser_id\titem_type\tdetail\tgrade\tlv\tcnt\tcooldown\texp\tseen");

	for (i = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type == EMPTY)
			continue;

		PutNum(i + 1);
		PutNum(gNetUserId);
		PutNum(robin.inven[i].type);
		PutNum(robin.inven[i].detail);
		PutNum(robin.inven[i].grade);
		PutNum(robin.inven[i].lv);
		PutNum(robin.inven[i].count);
		PutNum(robin.inven[i].cooldown);
		PutNum(robin.inven[i].exp);
		PutNum(robin.inven[i].seen ? 1 : 0);
		RowEnd();
	}
	TableEnd(body);

	//---- inventory_option / inventory_socket ----
	TableBegin("inventory_option", "item_uid\tslot\topt_type\topt_value");
	for (i = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type == EMPTY)
			continue;

		for (j = 0; j < 12; j++) {
			if (robin.inven[i].option[j][0] == EMPTYINT)
				continue;

			PutNum(i + 1);
			PutNum(j);
			PutNum(robin.inven[i].option[j][0]);
			PutNum(robin.inven[i].option[j][1]);
			RowEnd();
		}
        // Reserved option slots preserve each instance without changing the
        // server schema or the legacy ROBINDATA byte layout. Old clients skip them.
        const ITEM& item=robin.inven[i];
        const int metadata[]={ (int)(unsigned int)item.id,(int)((unsigned long long)item.id>>32),item.value,item.subValueType,item.subValue,item.icon,(int)item.gold,(int)item.set,item.broken?1:0,item.locked?1:0 };
        for(int m=0;m<20;++m){
            int value=0;if(m<10)value=metadata[m];else memcpy(&value,item.name+(m-10)*4,4);
            if(m>=10&&!value)continue;
            PutNum(i+1);PutNum(128+m);PutNum(-32760);PutNum(value);RowEnd();
        }
	}
	TableEnd(body);

	TableBegin("inventory_socket", "item_uid\tslot\tgem");
	for (i = 0; i < GetMaxInven(); i++) {
		if (robin.inven[i].type == EMPTY)
			continue;

		for (j = 0; j < MAXSOCKET; j++) {
			if (robin.inven[i].socket[j] == EMPTYINT)
				continue;

			PutNum(i + 1);
			PutNum(j);
			PutNum(robin.inven[i].socket[j]);
			RowEnd();
		}
	}
	TableEnd(body);

	//---- hero ----
	TableBegin("hero", "user_id\thero_idx\tis_set\texps\thp\tmp\tap\tsp");
	for (i = 0; i < TOTALPLAYER; i++) {
		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.heroesSetting[i] ? 1 : 0);
		PutNum(robin.charData[i].exps);
		PutNum(robin.charData[i].hp);
		PutNum(robin.charData[i].mp);
		PutNum(robin.charData[i].ap);
		PutNum(robin.charData[i].sp);
		RowEnd();
	}
	TableEnd(body);

	//---- hero_equip ----
	//장착품은 인벤 항목의 사본이다(EquipItem()이 복사만 하고 인벤에서 빼지 않는다).
	//그래서 인벤 행을 가리키지 않고 종류/세부/등급을 그대로 적는다.
	TableBegin("hero_equip",
		"user_id\thero_idx\tslot\titem_type\tdetail\tgrade\tlv\tcooldown");
	for (i = 0; i < TOTALPLAYER; i++) {
		for (j = 0; j < TOTALEQUIP; j++) {
			if (robin.charData[i].equip[j].type == EMPTY)
				continue;

			PutNum(gNetUserId);
			PutNum(i);
			PutNum(j);
			PutNum(robin.charData[i].equip[j].type);
			PutNum(robin.charData[i].equip[j].detail);
			PutNum(robin.charData[i].equip[j].grade);
			PutNum(robin.charData[i].equip[j].lv);
			PutNum(robin.charData[i].equip[j].cooldown);
			RowEnd();
		}
	}
	TableEnd(body);

	//---- hero_hotkey ----
	TableBegin("hero_hotkey", "user_id\thero_idx\tslot\thk_type\thk_idx");
	for (i = 0; i < TOTALPLAYER; i++) {
		for (j = 0; j < MAXHOTKEY; j++) {
			if (robin.charData[i].hotKey[j].type == 0)
				continue;

			PutNum(gNetUserId);
			PutNum(i);
			PutNum(j);
			PutNum(robin.charData[i].hotKey[j].type);
			PutNum(robin.charData[i].hotKey[j].idx);
			RowEnd();
		}
	}
	TableEnd(body);

	//---- hero_skill ----
	//skillLv는 TOTAL_SKILL(=1787)칸짜리다. 0이 아닌 것만 넣는다.
	TableBegin("hero_skill", "user_id\thero_idx\tskill_idx\tskill_lv");
	for (i = 0; i < TOTALPLAYER; i++) {
		for (j = 0; j < gTotalSkill; j++) {
			if (robin.charData[i].skillLv[j] == 0)
				continue;

			PutNum(gNetUserId);
			PutNum(i);
			PutNum(j);
			PutNum(robin.charData[i].skillLv[j]);
			RowEnd();
		}
	}
	TableEnd(body);

	//---- hero_skill_slot ----
	TableBegin("hero_skill_slot", "user_id\thero_idx\tslot\tskill_idx");
	for (i = 0; i < TOTALPLAYER; i++) {
		for (j = 0; j < MAXCHARSKILL; j++) {
			if (robin.charData[i].getSkillList[j] == 0)
				continue;

			PutNum(gNetUserId);
			PutNum(i);
			PutNum(j);
			PutNum(robin.charData[i].getSkillList[j]);
			RowEnd();
		}
	}
	TableEnd(body);

	//---- crew_slot ----
	TableBegin("crew_slot", "user_id\tslot\tcrew_type");
	for (i = 0; i < MAXCREW; i++) {
		if (robin.slotCrew[i] < 0)
			continue;

		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.slotCrew[i]);
		RowEnd();
	}
	TableEnd(body);

	//---- quest_progress ----
	TableBegin("quest_progress",
		"user_id\tkind\tquest\tsub_quest\tdetail_quest\tcnt\tstarted_ts\tremain_item\tthis_time_item");

	PutNum(gNetUserId); PutNum(0);
	PutNum(robin.quest); PutNum(robin.subQuest); PutNum(0); PutNum(robin.questCnt);
	PutNum(robin.questTimeStamp);
	PutNum(robin.remainQuestItem); PutNum(robin.thisTimeQuestItem);
	RowEnd();

	PutNum(gNetUserId); PutNum(1);
	PutNum(robin.pvpQuest); PutNum(robin.pvpSubQuest); PutNum(robin.pvpDetailQuest); PutNum(robin.pvpQuestCnt);
	PutNum(robin.pvpQuestTimeStamp);
	PutNum(robin.remainPvpQuestItem); PutNum(robin.thisTimePvpQuestItem);
	RowEnd();

	TableEnd(body);

	//---- game_event ----
	//연출 필드(x, y, dx, speed, zoom, frame, touchFunc ...)는 넣지 않는다.
	//화면에서 바가 튀어나오는 애니메이션 상태라 저장할 이유가 없다.
	TableBegin("game_event",
		"user_id\tslot\tev_type\tsub_type\ticon\tstarted_ts\tlimit_sec\tstatus\tbar_status");
	for (i = 0; i < MAXGAMEEVENT; i++) {
		if (robin.gameEvent[i].type == 0)
			continue;

		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.gameEvent[i].type);
		PutNum(robin.gameEvent[i].subType);
		PutNum(robin.gameEvent[i].icon);
		PutNum(robin.gameEvent[i].timeStamp);
		PutNum(robin.gameEvent[i].limitTime);
		PutNum(robin.gameEvent[i].status);
		PutNum(robin.gameEvent[i].barStatus);
		RowEnd();
	}
	TableEnd(body);

	//---- calendar_day ----
	TableBegin("calendar_day", "user_id\tday_idx\tstatus");
	for (i = 0; i < WEEK; i++) {
		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.calendarDayStatus[i]);
		RowEnd();
	}
	TableEnd(body);

	//---- battle_session ----
	TableBegin("battle_session",
		"user_id\twave_idx\tcur_wave_idx\twave_ts\tenemy_user_idx");
	PutNum(gNetUserId);
	PutNum(robin.waveIdx);
	PutNum(robin.curWaveIdx);
	PutNum(robin.waveTimeStamp);
	PutNum(robin.enemyUserIdx);
	RowEnd();
	TableEnd(body);

	//---- battle_enemy ----
	//살아 있는 놈만 넣는다. 위치와 프레임은 넣지 않는다. 복원하는
	//CopyEnemyObj()가 어차피 x/y를 nx/ny로 되돌리고 프레임을 0으로 리셋한다.
	TableBegin("battle_enemy",
		"user_id\tslot\tmom\tenemy_type\tcmf\thp\tmax_hp\tstatus\tetc"
		"\tnx\tny\tdir_f\tlv\tstr\tdef\tattr\tskill_idx\tcur_skill\tcool_time\ttarget\tdead");

	for (i = 0; i < MAXENEMY * MAXENEMYOBJ; i++) {
		if (robin.enemyObj[i].active == false)
			continue;

		PutNum(gNetUserId);
		PutNum(i);
		PutNum(robin.enemyObj[i].mom);
		PutNum(robin.enemyObj[i].type);
		PutNum(robin.enemyObj[i].cmf);
		PutNum(robin.enemyObj[i].hp);
		PutNum(robin.enemyObj[i].maxhp);
		PutNum(robin.enemyObj[i].status);
		PutNum(robin.enemyObj[i].etc);
		PutNum(robin.enemyObj[i].nx);
		PutNum(robin.enemyObj[i].ny);
		PutNum(robin.enemyObj[i].dirF);
		PutNum(robin.enemyObj[i].lv);
		PutNum(robin.enemyObj[i].str);
		PutNum(robin.enemyObj[i].def);
		PutNum(robin.enemyObj[i].attr);
		PutNum(robin.enemyObj[i].skillIdx);
		PutNum(robin.enemyObj[i].currentSkill);
		PutNum(robin.enemyObj[i].coolTime);
		PutNum(robin.enemyObj[i].target);
		PutNum(robin.enemyObj[i].dead ? 1 : 0);
		RowEnd();
	}
	TableEnd(body);

	//---- battle_enemy_effect ----
	//걸린 것만. 이걸 빼면 재접속으로 독과 기절이 풀린다.
	//remain 은 프레임, remain_turn 은 남은 턴 수다. 둘은 다른 값이고 화면에
	//숫자로 보이는 것은 턴 쪽이다. 전에는 턴을 안 넣어서 재접속하면
	//아이콘은 남는데 숫자가 0 으로 돌아갔다.
	TableBegin("battle_enemy_effect",
		"user_id\tslot\tkind\teff_idx\tremain\towner\tremain_turn");
	for (i = 0; i < MAXENEMY * MAXENEMYOBJ; i++) {
		if (robin.enemyObj[i].active == false)
			continue;

		for (j = 0; j < TOTALBUFF; j++) {
			if (robin.enemyObj[i].buff[j] == 0)
				continue;

			PutNum(gNetUserId); PutNum(i); PutNum(0); PutNum(j);
			PutNum(robin.enemyObj[i].buff[j]);
			PutNum(robin.enemyObj[i].buffOwner[j]);
			PutNum(0);		//버프에는 턴 수가 없다
			RowEnd();
		}

		for (j = 0; j < TOTALDEBUF; j++) {
			if (robin.enemyObj[i].debuf[j] == 0)
				continue;

			PutNum(gNetUserId); PutNum(i); PutNum(1); PutNum(j);
			PutNum(robin.enemyObj[i].debuf[j]);
			PutNum(robin.enemyObj[i].debufOwner[j]);
			PutNum(robin.enemyObj[i].debufRemainTurn[j]);
			RowEnd();
		}
	}
	TableEnd(body);

	/*---- hero_effect ----
	 *
	 * 히어로에게 걸린 상태이상. 전에는 아예 안 담았다.
	 *
	 * CHARDATA 에는 buff/debuf 칸이 주석으로 막혀 있는데, RefreshStat 한 번
	 * 하면 다시 채워지는 임시값 이라는 이유였다. 버프는 장비와 스킬에서
	 * 다시 계산되니 맞는 말이지만, 상태이상은 맞은 결과라 어디서도 안 나온다.
	 * 그래서 재접속하면 히어로만 멀쩡해졌다.
	 *
	 * 구조체를 늘리지 않고 ao[] 에서 바로 읽는다. ROBINDATA 크기가 바뀌면
	 * 예전 save.dat 을 읽는 자리가 어긋나기 때문이다. */
	TableBegin("hero_effect", "user_id\thero_idx\teff_idx\tremain\towner\tremain_turn");

	for (i = PLAYER; i < CREW; i++) {
		for (j = 0; j < TOTALDEBUF; j++) {
			if (ao[i].debuf[j] == 0)
				continue;

			PutNum(gNetUserId);
			PutNum(i - PLAYER);
			PutNum(j);
			PutNum(ao[i].debuf[j]);
			PutNum(ao[i].debufOwner[j]);
			PutNum(ao[i].debufRemainTurn[j]);
			RowEnd();
		}
	}
	TableEnd(body);

	if(!UsingServer()){
	 TableBegin("local_mail","key\tstate");
	 for(const auto& entry:sLocalMailReceipts){PutStr(entry.first.c_str());PutNum(entry.second);RowEnd();}
	 TableEnd(body);
	}
	//---- 꼬리 ----
	sprintf(head, "#end\t%08x\n", NetCrc32(body.c_str(), body.size()));

	out = body;
	out += head;
}

//=============================================================================
// 3. 덤프 읽기
//=============================================================================

struct NetTableIn {
	std::vector<std::string> cols;
	std::vector<std::vector<std::string> > rows;
};

typedef std::map<std::string, NetTableIn> NetTableMap;

static void SplitTab(const std::string& line, std::vector<std::string>& out)
{
	size_t from = 0, at;

	out.clear();

	while ((at = line.find('\t', from)) != std::string::npos) {
		out.push_back(line.substr(from, at - from));
		from = at + 1;
	}

	out.push_back(line.substr(from));
}

//컬럼 이름으로 자리번호를 찾는다. 없으면 -1.
//순서가 바뀌거나 컬럼이 빠져도 읽히게 하려고 이름으로 찾는다.
static int ColIdx(const NetTableIn& t, const char* name)
{
	size_t i;

	for (i = 0; i < t.cols.size(); i++)
		if (t.cols[i] == name)
			return (int)i;

	return -1;
}

static long long RowNum(const std::vector<std::string>& row, int idx, long long def)
{
	if (idx < 0 || idx >= (int)row.size() || row[idx].empty() || row[idx] == "\\N")
		return def;

	return atoll(row[idx].c_str());
}

static std::string RowStr(const std::vector<std::string>& row, int idx)
{
	if (idx < 0 || idx >= (int)row.size())
		return std::string();

	return NetUnescape(row[idx]);
}

//덤프 텍스트를 표 묶음으로 쪼갠다. 규격에 안 맞으면 false.
static bool NetParseDump(const std::string& text, NetTableMap& out,
	long long* userId, long long* revision)
{
	std::vector<std::string> lines;
	std::vector<std::string> f;
	size_t from = 0, at;
	size_t i = 0;

	//행 구분은 LF다. CRLF로 들어오면 규격 위반이라 여기서 걸린다.
	while ((at = text.find('\n', from)) != std::string::npos) {
		lines.push_back(text.substr(from, at - from));
		from = at + 1;
	}

	if (from < text.size())
		lines.push_back(text.substr(from));

	//---- 헤더 ----
	while (i < lines.size() && lines[i].empty())
		i++;

	if (i >= lines.size() || lines[i].compare(0, 9, "#insamdb\t") != 0) {
		CCLOG("NetParseDump: #insamdb 줄이 없다");
		return false;
	}

	while (i < lines.size() && !lines[i].empty() && lines[i][0] == '#') {
		SplitTab(lines[i], f);

		if (f[0] == "#table")
			break;

		if (f[0] == "#user" && f.size() > 1 && userId)
			*userId = atoll(f[1].c_str());

		if (f[0] == "#revision" && f.size() > 1 && revision)
			*revision = atoll(f[1].c_str());

		i++;

		while (i < lines.size() && lines[i].empty())
			i++;
	}

	//---- 표들 ----
	for (;;) {
		while (i < lines.size() && lines[i].empty())
			i++;

		if (i >= lines.size())
			break;

		if (lines[i].compare(0, 4, "#end") == 0)
			break;

		if (lines[i].compare(0, 7, "#table\t") != 0) {
			CCLOG("NetParseDump: #table이 와야 하는데 다른 줄이 나왔다");
			return false;
		}

		SplitTab(lines[i], f);
		std::string name = f.size() > 1 ? f[1] : "";
		i++;

		if (i >= lines.size() || lines[i].compare(0, 6, "#cols\t") != 0) {
			CCLOG("NetParseDump: %s 표에 #cols가 없다", name.c_str());
			return false;
		}

		NetTableIn t;
		SplitTab(lines[i], f);
		t.cols.assign(f.begin() + 1, f.end());
		i++;

		if (i >= lines.size() || lines[i].compare(0, 6, "#rows\t") != 0) {
			CCLOG("NetParseDump: %s 표에 #rows가 없다", name.c_str());
			return false;
		}

		SplitTab(lines[i], f);
		int count = f.size() > 1 ? atoi(f[1].c_str()) : 0;
		i++;

		//데이터는 개수로 읽는다. 줄 첫 글자로 판단하지 않으므로 값 안에
		//#이 있어도 상관없다.
		for (int n = 0; n < count; n++) {
			if (i >= lines.size()) {
				CCLOG("NetParseDump: %s 표가 %d행이라는데 모자란다", name.c_str(), count);
				return false;
			}

			std::vector<std::string> row;
			SplitTab(lines[i], row);
			t.rows.push_back(row);
			i++;
		}

		out[name] = t;
	}

	return true;
}

//---- 표 묶음을 robin에 붓는다 ----
static void NetApplyDump(NetTableMap& tables)
{
	sLocalMailReceipts.clear();
	if(!UsingServer()) {auto local=tables.find("local_mail");if(local!=tables.end())for(const auto& row:local->second.rows)sLocalMailReceipts[RowStr(row,ColIdx(local->second,"key"))]=(int)RowNum(row,ColIdx(local->second,"state"),0);}
	for(int n=0;n<3;++n)robin.dailySupplyClaimDay[n]=0;
	memset(robin.progression,0,sizeof(robin.progression));memset(robin.progressionOwned,0,sizeof(robin.progressionOwned));
 robin.earlyProgression=EarlyProgression::State();
 robin.growthJourney=GrowthJourney::State();memset(robin.journeyChallenge,0,sizeof(robin.journeyChallenge));
 robin.monsterJournal=MonsterJournal::State();
 robin.crewChestUnlock=CrewChestUnlock::State();
 robin.bossInvasion=BossInvasion::State();robin.adventureCleared=0;
	memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));robin.mergeRouletteHero=-1;
	robin.mergeStageCleared=0;
	CastleTutorialLoad(-1);
	robin.castleProgress=CastleMenuModel::Progress();
 robin.castleConstruction=CastleConstruction::State();robin.castleRepair=CastleRepair::State();robin.railStory=0;robin.railStoryGear=0;robin.railStoryRoomLevel=0;robin.railStoryDeferredSupplies=false;memset(robin.heroFragments,0,sizeof(robin.heroFragments));robin.heroFragmentVersion=0;robin.heroUnlockSeen=0;robin.castleGoldCarry=0;
	NetTableMap::iterator it;
	size_t r;
	int i, j;

	//player
	if ((it = tables.find("player")) != tables.end() && !it->second.rows.empty()) {
		NetTableIn& t = it->second;
		std::vector<std::string>& v = t.rows[0];

		robin.nickname = RowStr(v, ColIdx(t, "nickname"));
		robin.lv = (int)RowNum(v, ColIdx(t, "lv"), robin.lv);
		robin.exps = (int)RowNum(v, ColIdx(t, "exps"), 0);
		robin.gold = RowNum(v, ColIdx(t, "gold"), 0);
		robin.heart = RowNum(v, ColIdx(t, "heart"), 0);
		robin.medal = RowNum(v, ColIdx(t, "medal"), 0);
		robin.star = RowNum(v, ColIdx(t, "star"), 0);
		robin.hammer = RowNum(v, ColIdx(t, "hammer"), 0);
		robin.coin = RowNum(v, ColIdx(t, "coin"), 0);
		robin.heartPassTs = (long)RowNum(v, ColIdx(t, "heart_pass_ts"), 0);
		robin.growthPassTs = (long)RowNum(v, ColIdx(t, "growth_pass_ts"), 0);
		const char* owns[]={"own_adventure","own_collection","own_boss","own_robin","own_diana","own_maxx","own_grid32"};
		for(int n=0;n<7;++n)robin.progressionOwned[n]=(int)RowNum(v,ColIdx(t,owns[n]),0);
		robin.shield = (int)RowNum(v, ColIdx(t, "shield"), 0);
		robin.castle = (int)RowNum(v, ColIdx(t, "castle"), 0);
		robin.stage = (int)RowNum(v, ColIdx(t, "stage"), 0);
		robin.room = (int)RowNum(v, ColIdx(t, "room"), 0);
		robin.bossRoom = (signed char)RowNum(v, ColIdx(t, "boss_room"), 0);
		robin.maxInven = (unsigned short)RowNum(v, ColIdx(t, "max_inven"), robin.maxInven);
		robin.maxStatusCnt = (int)RowNum(v, ColIdx(t, "max_status_cnt"), 0);
		robin.playtime = (int)RowNum(v, ColIdx(t, "playtime"), 0);
		robin.eventCnt = (int)RowNum(v, ColIdx(t, "event_cnt"), 0);
		robin.currentDay = (int)RowNum(v, ColIdx(t, "current_day"), 0);
		robin.lifeRemaining = (int)RowNum(v, ColIdx(t, "life_remaining"), 0);
		robin.crewHighGradeMissCount = (int)RowNum(v, ColIdx(t, "crew_miss_cnt"), 0);
		robin.equipHighGradeMissCount = (int)RowNum(v, ColIdx(t, "equip_miss_cnt"), 0);
		robin.startTime = RowNum(v, ColIdx(t, "start_ts"), 0);
		robin.heartTimeStamp = (long)RowNum(v, ColIdx(t, "heart_ts"), 0);
		robin.freeRewardTimeStamp = (long)RowNum(v, ColIdx(t, "free_reward_ts"), 0);
		robin.calendarTimeStamp = (long)RowNum(v, ColIdx(t, "calendar_ts"), 0);
		robin.calendarMonthDay = (int)RowNum(v, ColIdx(t, "calendar_month_day"), 0);
	}

	//player_castle
	if ((it = tables.find("player_castle")) != tables.end()) {
		NetTableIn& t = it->second;
		int cIdx = ColIdx(t, "castle_idx"), cS = ColIdx(t, "max_stage"), cR = ColIdx(t, "max_room");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cIdx, -1);

			if (i < 0 || i >= CAP_CASTLE)
				continue;

			robin.maxStage[i] = (int)RowNum(t.rows[r], cS, 0);
			robin.maxRoom[i] = (int)RowNum(t.rows[r], cR, 0);
		}
	}

	//player_flag
 for(int h=0;h<TOTALCHAR;++h)for(int s=0;s<TOTALEQUIP;++s)robin.charData[h].equip[s].id=0;
	if ((it = tables.find("player_flag")) != tables.end()) {
		NetTableIn& t = it->second;
		int cK = ColIdx(t, "flag_kind"), cI = ColIdx(t, "flag_idx"), cV = ColIdx(t, "value");
		int tutorial[5] = { 1, -1, 0, 0, 0 }; // kind 8: version, step, original hints, crew lessons.
		unsigned long long incomeClock=0,incomeCarry=0;unsigned incomeClockBytes=0,incomeCarryBytes=0;
 unsigned earlyBytes=0;int earlyValues[5]={};
 GrowthJourney::State journey;unsigned long long journeyBytes=0;
 unsigned crewChestBytes=0;
 BossInvasion::State invasion;unsigned long long invasionBytes=0;

		for (r = 0; r < t.rows.size(); r++) {
			int kind = (int)RowNum(t.rows[r], cK, -1);
			int idx = (int)RowNum(t.rows[r], cI, -1);
			int val = (int)RowNum(t.rows[r], cV, 1);

			if (idx < 0)
				continue;

			switch (kind) {
            case 21: if(idx<(int)sizeof(journey)&&val>=0&&val<=255){((unsigned char*)&journey)[idx]=(unsigned char)val;journeyBytes|=1ULL<<idx;}break;
            case 23: MonsterJournal::read(robin.monsterJournal,idx,val);break;
            case 26: if(idx==0&&val>=0&&val<=1500)robin.adventureCleared=val;break;
            case 25: if(idx<BossInvasion::WireSize&&val>=0&&val<=255){BossInvasion::read(invasion,idx,val);invasionBytes|=1ULL<<idx;}break;
            case 24: if(idx<CrewChestUnlock::WireSize&&val>=0&&val<=255){CrewChestUnlock::read(robin.crewChestUnlock,idx,val);crewChestBytes|=1u<<idx;}break;
            case 22: if(idx<GrowthJourney::JournalSize-1&&val>0&&val<=127)robin.journeyChallenge[idx]=(char)val;break;
            case 20: if(idx<20&&val>=0&&val<=255){earlyValues[idx/4]|=(unsigned int)val<<(8*(idx%4));earlyBytes|=1u<<idx;}break;
			case 18: if(idx<16&&val>=0&&val<=255){if(idx<8){incomeClock|=(unsigned long long)val<<(8*idx);incomeClockBytes|=1u<<idx;}else{incomeCarry|=(unsigned long long)val<<(8*(idx-8));incomeCarryBytes|=1u<<(idx-8);}}break;
			case 17: if(idx<TOTALCHAR*TOTALEQUIP*8&&val>=0&&val<=255){auto& id=robin.charData[idx/(TOTALEQUIP*8)].equip[(idx/8)%TOTALEQUIP].id;id=(long long)((unsigned long long)id|((unsigned long long)val<<(8*(idx%8))));}break;
			case 16: if(idx>=0&&idx<(int)sizeof(robin.castleConstruction)&&val>=0&&val<=255)((unsigned char*)&robin.castleConstruction)[idx]=(unsigned char)val;break;
            case 15: if(idx==0&&val==1)robin.heroFragmentVersion=1;else if(idx==13&&val>=0&&val<=6)robin.heroUnlockSeen=val&6;else if(idx>=1&&idx<=12&&val>=0&&val<=255)robin.heroFragments[(idx-1)/4]|=(unsigned int)val<<(8*((idx-1)%4));break;
            case 14: if(idx==10&&val>=0&&val<=1)robin.railStoryDeferredSupplies=val!=0;else if(idx==9&&val>=0&&val<=5)robin.railStoryRoomLevel=val;else if(idx==0&&val>=0&&val<=18)robin.railStory=val;else if(idx>=1&&idx<=8&&val>=0&&val<=255)robin.railStoryGear|=(unsigned long long)val<<((idx-1)*8);break;
			case 13: if(idx<(int)sizeof(robin.castleRepair)&&val>=0&&val<=255)((unsigned char*)&robin.castleRepair)[idx]=(unsigned char)val;break;
			case 12: if(idx<128&&val>=0&&val<=255)robin.progression[idx/4]|=(unsigned int)val<<(8*(idx%4));break;
			case 11: if(idx<12&&val>=0&&val<=255)robin.dailySupplyClaimDay[idx/4]|=(unsigned int)val<<(8*(idx%4));break;
			case 9:
				if(idx==(int)sizeof(robin.mergeRouletteRun)-1) {if(val>=1&&val<=3)robin.mergeRouletteHero=val-1;}
				else if(idx<(int)sizeof(robin.mergeRouletteRun)-1&&val>0&&val<=127)robin.mergeRouletteRun[idx]=(char)val;
				break;
			case 10: if(idx==0)robin.mergeStageCleared=(unsigned char)Max(0,Min((int)CastleMenuModel::VisualCount,val));break;
			case 8: if(idx>=0&&idx<5)tutorial[idx]=val;break;
			case 4: if(idx<50) robin.castleProgress.parts[idx/5][idx%5]=(unsigned char)Max(0,Min(5,val)); break;
			case 5: if(idx<50) robin.castleProgress.rooms[idx/5][idx%5]=(unsigned char)Max(0,Min(5,val)); break;
			case 6: if(idx>=0&&idx<CastleMenuModel::VisualCount&&val) robin.castleProgress.owned|=1u<<idx; break;
			case 7: if(idx==0&&val>=1&&val<=4) robin.castleProgress.version=val; break;
			case 0: if (idx < TOTALDEMO) robin.demoSeen[idx] = (val != 0); break;
			case 1: if (idx < TOTAL_MENU) robin.openedMenu[idx] = (unsigned char)val; break;
			case 2: if (idx < TOTAL_STATUE) robin.statue[idx] = (val != 0); break;
			case 3: if (idx < ITEM_GEM_START) robin.equipGet[idx] = (val != 0); break;
			}
		}
        if(journeyBytes==((1ULL<<sizeof(journey))-1)&&GrowthJourney::valid(journey))robin.growthJourney=journey;
        if(invasionBytes==~0ULL&&BossInvasion::valid(invasion))robin.bossInvasion=invasion;
        if(crewChestBytes!=3)robin.crewChestUnlock=CrewChestUnlock::State();
        if(earlyBytes==((1u<<20)-1)&&earlyValues[0]==EarlyProgression::Version&&earlyValues[1]>=0&&earlyValues[1]<=EarlyProgression::FreeSeconds&&earlyValues[2]>=0&&earlyValues[2]<=1&&earlyValues[3]>=0&&(earlyValues[4]==0||earlyValues[4]==5)){
         auto& early=robin.earlyProgression;early.version=earlyValues[0];early.seconds=earlyValues[1];early.legacy=earlyValues[2];early.regionClears=earlyValues[3];early.lastEntryCost=earlyValues[4];
        }
		CastleTutorialLoadSaved(tutorial[0], tutorial[1], (tutorial[2]&255)|((tutorial[3]&255)<<8)|((tutorial[4]&63)<<16));
		if(incomeClockBytes==255&&incomeClock<=(unsigned long long)LONG_MAX)robin.castleIncomeTs=(long)incomeClock;
		if(incomeCarryBytes==255&&incomeCarry<=(unsigned long long)GOLD_MAX)robin.castleGoldCarry=(long long)incomeCarry;
	}

	//player_consumable
	if ((it = tables.find("player_consumable")) != tables.end()) {
		NetTableIn& t = it->second;
		int cI = ColIdx(t, "waste_idx"), cC = ColIdx(t, "cnt");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cI, -1);

			if (i >= 0 && i < TOTAL_WASTE)
				robin.buffItem[i] = (int)RowNum(t.rows[r], cC, 0);
		}
	}

	//inventory. 앞에서부터 다시 채우고 남은 자리는 EMPTY로 막는다.
	if ((it = tables.find("inventory")) != tables.end()) {
		NetTableIn& t = it->second;
		int cU = ColIdx(t, "item_uid"), cT = ColIdx(t, "item_type"), cD = ColIdx(t, "detail");
		int cG = ColIdx(t, "grade"), cL = ColIdx(t, "lv"), cC = ColIdx(t, "cnt");
		int cCd = ColIdx(t, "cooldown"), cE = ColIdx(t, "exp"), cS = ColIdx(t, "seen");

		InventoryClearOverflow();
		//item_uid -> 인벤 자리번호. 옵션/소켓이 이 번호로 붙는다.
		std::map<long long, int> uidToSlot;

		for (i = 0; i < GetMaxInven(); i++) {
			memset(&robin.inven[i], 0, sizeof(ITEM));
			robin.inven[i].type = EMPTY;

			for (j = 0; j < 12; j++)
				robin.inven[i].option[j][0] = EMPTYINT;

			for (j = 0; j < MAXSOCKET; j++)
				robin.inven[i].socket[j] = EMPTYINT;
		}

		int slot = 0;

		for (r = 0; r < t.rows.size(); r++) {
			ITEM* p = &robin.inven[slot];

			p->type = (unsigned char)RowNum(t.rows[r], cT, EMPTY);
			p->detail = (unsigned char)RowNum(t.rows[r], cD, 0);
			p->grade = (unsigned char)RowNum(t.rows[r], cG, 0);
			p->lv = (unsigned char)RowNum(t.rows[r], cL, 0);
			p->count = (unsigned int)RowNum(t.rows[r], cC, 0);
			p->cooldown = (unsigned short)RowNum(t.rows[r], cCd, 0);
			p->exp = (int)RowNum(t.rows[r], cE, 0);
			p->seen = RowNum(t.rows[r], cS, 0) != 0;

			uidToSlot[RowNum(t.rows[r], cU, 0)] = slot;
			slot++;
		}

		robin.count = (unsigned short)Min(65535,slot);

		//옵션
		if ((it = tables.find("inventory_option")) != tables.end()) {
			NetTableIn& o = it->second;
			int oU = ColIdx(o, "item_uid"), oS = ColIdx(o, "slot");
			int oT = ColIdx(o, "opt_type"), oV = ColIdx(o, "opt_value");

			for (r = 0; r < o.rows.size(); r++) {
				std::map<long long, int>::iterator f = uidToSlot.find(RowNum(o.rows[r], oU, -1));

				if (f == uidToSlot.end())
					continue;

				j = (int)RowNum(o.rows[r], oS, -1);
				if(j>=128&&j<148&&RowNum(o.rows[r],oT,0)==-32760){
                    ITEM& item=robin.inven[f->second];const int value=(int)RowNum(o.rows[r],oV,0);
                    switch(j-128){
                    case 0:item.id=(long long)(((unsigned long long)item.id&0xFFFFFFFF00000000ULL)|(unsigned int)value);break;
                    case 1:item.id=(long long)(((unsigned long long)(unsigned int)value<<32)|((unsigned long long)item.id&0xFFFFFFFFULL));break;
                    case 2:item.value=value;break;case 3:item.subValueType=value;break;case 4:item.subValue=value;break;
                    case 5:item.icon=(unsigned short)value;break;case 6:item.gold=(unsigned int)value;break;case 7:item.set=value;break;
                    case 8:item.broken=value!=0;break;case 9:item.locked=value!=0;break;
                    default:memcpy(item.name+(j-138)*4,&value,4);break;
                    }
                    continue;
                }

				if (j < 0 || j >= 12)
					continue;

				robin.inven[f->second].option[j][0] = (int)RowNum(o.rows[r], oT, EMPTYINT);
				robin.inven[f->second].option[j][1] = (int)RowNum(o.rows[r], oV, 0);
			}
		}

		//소켓
		if ((it = tables.find("inventory_socket")) != tables.end()) {
			NetTableIn& o = it->second;
			int oU = ColIdx(o, "item_uid"), oS = ColIdx(o, "slot"), oG = ColIdx(o, "gem");

			for (r = 0; r < o.rows.size(); r++) {
				std::map<long long, int>::iterator f = uidToSlot.find(RowNum(o.rows[r], oU, -1));

				if (f == uidToSlot.end())
					continue;

				j = (int)RowNum(o.rows[r], oS, -1);

				if (j < 0 || j >= MAXSOCKET)
					continue;

				robin.inven[f->second].socket[j] = (int)RowNum(o.rows[r], oG, EMPTYINT);
			}
		}
	}

	//hero
	if ((it = tables.find("hero")) != tables.end()) {
		NetTableIn& t = it->second;
		int cH = ColIdx(t, "hero_idx"), cSet = ColIdx(t, "is_set"), cE = ColIdx(t, "exps");
		int cHp = ColIdx(t, "hp"), cMp = ColIdx(t, "mp"), cAp = ColIdx(t, "ap"), cSp = ColIdx(t, "sp");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cH, -1);

			if (i < 0 || i >= TOTALPLAYER)
				continue;

			robin.heroesSetting[i] = RowNum(t.rows[r], cSet, 0) != 0;
			robin.charData[i].exps = (int)RowNum(t.rows[r], cE, 0);
			robin.charData[i].hp = RowNum(t.rows[r], cHp, 0);
			robin.charData[i].mp = (int)RowNum(t.rows[r], cMp, 0);
			robin.charData[i].ap = (unsigned short)RowNum(t.rows[r], cAp, 0);
			robin.charData[i].sp = (unsigned char)RowNum(t.rows[r], cSp, 0);
		}
	}

	//hero_equip
	if ((it = tables.find("hero_equip")) != tables.end()) {
		NetTableIn& t = it->second;
		int cH = ColIdx(t, "hero_idx"), cS = ColIdx(t, "slot"), cT = ColIdx(t, "item_type");
		int cD = ColIdx(t, "detail"), cG = ColIdx(t, "grade");
		int cL = ColIdx(t, "lv"), cCd = ColIdx(t, "cooldown");

		for (i = 0; i < TOTALPLAYER; i++)
			for (j = 0; j < TOTALEQUIP; j++)
				robin.charData[i].equip[j].type = EMPTY;

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cH, -1);
			j = (int)RowNum(t.rows[r], cS, -1);

			if (i < 0 || i >= TOTALPLAYER || j < 0 || j >= TOTALEQUIP)
				continue;

			ITEM* p = &robin.charData[i].equip[j];

			p->type = (unsigned char)RowNum(t.rows[r], cT, EMPTY);
			p->detail = (unsigned char)RowNum(t.rows[r], cD, 0);
			p->grade = (unsigned char)RowNum(t.rows[r], cG, 0);
			p->lv = (unsigned char)RowNum(t.rows[r], cL, 0);
			p->cooldown = (unsigned short)RowNum(t.rows[r], cCd, 0);
		}
	}

	//hero_hotkey
	if ((it = tables.find("hero_hotkey")) != tables.end()) {
		NetTableIn& t = it->second;
		int cH = ColIdx(t, "hero_idx"), cS = ColIdx(t, "slot");
		int cT = ColIdx(t, "hk_type"), cI = ColIdx(t, "hk_idx");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cH, -1);
			j = (int)RowNum(t.rows[r], cS, -1);

			if (i < 0 || i >= TOTALPLAYER || j < 0 || j >= MAXHOTKEY)
				continue;

			robin.charData[i].hotKey[j].type = (signed short)RowNum(t.rows[r], cT, 0);
			robin.charData[i].hotKey[j].idx = (signed short)RowNum(t.rows[r], cI, 0);
		}
	}

	//hero_skill
	if ((it = tables.find("hero_skill")) != tables.end()) {
		NetTableIn& t = it->second;
		int cH = ColIdx(t, "hero_idx"), cS = ColIdx(t, "skill_idx"), cL = ColIdx(t, "skill_lv");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cH, -1);
			j = (int)RowNum(t.rows[r], cS, -1);

			if (i < 0 || i >= TOTALPLAYER || j < 0 || j >= CAP_SKILL)
				continue;

			robin.charData[i].skillLv[j] = (signed char)RowNum(t.rows[r], cL, 0);
		}
	}

	//hero_skill_slot
	if ((it = tables.find("hero_skill_slot")) != tables.end()) {
		NetTableIn& t = it->second;
		int cH = ColIdx(t, "hero_idx"), cS = ColIdx(t, "slot"), cI = ColIdx(t, "skill_idx");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cH, -1);
			j = (int)RowNum(t.rows[r], cS, -1);

			if (i < 0 || i >= TOTALPLAYER || j < 0 || j >= MAXCHARSKILL)
				continue;

			// NPC/확장 스킬 번호는 255를 넘을 수 있으므로 byte로 자르면 안 된다.
			robin.charData[i].getSkillList[j] = (int)RowNum(t.rows[r], cI, 0);
		}
	}

	//crew_slot. 표에 없는 자리는 빈 칸(-1)이다.
	for (i = 0; i < MAXCREW; i++)
		robin.slotCrew[i] = -1;

	if ((it = tables.find("crew_slot")) != tables.end()) {
		NetTableIn& t = it->second;
		int cS = ColIdx(t, "slot"), cT = ColIdx(t, "crew_type");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cS, -1);

			if (i >= 0 && i < MAXCREW)
				robin.slotCrew[i] = (int)RowNum(t.rows[r], cT, -1);
		}
	}

	//quest_progress
	if ((it = tables.find("quest_progress")) != tables.end()) {
		NetTableIn& t = it->second;
		int cK = ColIdx(t, "kind"), cQ = ColIdx(t, "quest"), cSq = ColIdx(t, "sub_quest");
		int cDq = ColIdx(t, "detail_quest"), cC = ColIdx(t, "cnt"), cTs = ColIdx(t, "started_ts");
		int cR = ColIdx(t, "remain_item"), cTh = ColIdx(t, "this_time_item");

		for (r = 0; r < t.rows.size(); r++) {
			if (RowNum(t.rows[r], cK, 0) == 0) {
				robin.quest = (int)RowNum(t.rows[r], cQ, 0);
				robin.subQuest = (int)RowNum(t.rows[r], cSq, 0);
				robin.questCnt = (int)RowNum(t.rows[r], cC, 0);
				robin.questTimeStamp = (long)RowNum(t.rows[r], cTs, 0);
				robin.remainQuestItem = RowNum(t.rows[r], cR, 0);
				robin.thisTimeQuestItem = RowNum(t.rows[r], cTh, 0);
			}
			else {
				robin.pvpQuest = (int)RowNum(t.rows[r], cQ, 0);
				robin.pvpSubQuest = (int)RowNum(t.rows[r], cSq, 0);
				robin.pvpDetailQuest = (int)RowNum(t.rows[r], cDq, 0);
				robin.pvpQuestCnt = (int)RowNum(t.rows[r], cC, 0);
				robin.pvpQuestTimeStamp = (long)RowNum(t.rows[r], cTs, 0);
				robin.remainPvpQuestItem = RowNum(t.rows[r], cR, 0);
				robin.thisTimePvpQuestItem = RowNum(t.rows[r], cTh, 0);
			}
		}
	}

	//game_event
	memset(&robin.gameEvent, 0, sizeof(robin.gameEvent));

	if ((it = tables.find("game_event")) != tables.end()) {
		NetTableIn& t = it->second;
		int cS = ColIdx(t, "slot"), cT = ColIdx(t, "ev_type"), cSt = ColIdx(t, "sub_type");
		int cI = ColIdx(t, "icon"), cTs = ColIdx(t, "started_ts"), cL = ColIdx(t, "limit_sec");
		int cSs = ColIdx(t, "status"), cB = ColIdx(t, "bar_status");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cS, -1);

			if (i < 0 || i >= MAXGAMEEVENT)
				continue;

			robin.gameEvent[i].type = (unsigned char)RowNum(t.rows[r], cT, 0);
			robin.gameEvent[i].subType = (unsigned char)RowNum(t.rows[r], cSt, 0);
			robin.gameEvent[i].icon = (short)RowNum(t.rows[r], cI, 0);
			robin.gameEvent[i].timeStamp = (long)RowNum(t.rows[r], cTs, 0);
			robin.gameEvent[i].limitTime = (long)RowNum(t.rows[r], cL, 0);
			robin.gameEvent[i].status = (unsigned char)RowNum(t.rows[r], cSs, 0);
			robin.gameEvent[i].barStatus = (unsigned char)RowNum(t.rows[r], cB, 0);
		}
	}

	//calendar_day
	if ((it = tables.find("calendar_day")) != tables.end()) {
		NetTableIn& t = it->second;
		int cD = ColIdx(t, "day_idx"), cS = ColIdx(t, "status");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cD, -1);

			if (i >= 0 && i < WEEK)
				robin.calendarDayStatus[i] = (int)RowNum(t.rows[r], cS, 0);
		}
	}

	//battle_session
	if ((it = tables.find("battle_session")) != tables.end() && !it->second.rows.empty()) {
		NetTableIn& t = it->second;
		std::vector<std::string>& v = t.rows[0];

		robin.waveIdx = (int)RowNum(v, ColIdx(t, "wave_idx"), 0);
		robin.curWaveIdx = (int)RowNum(v, ColIdx(t, "cur_wave_idx"), 0);
		robin.waveTimeStamp = (long)RowNum(v, ColIdx(t, "wave_ts"), 0);
		robin.enemyUserIdx = (int)RowNum(v, ColIdx(t, "enemy_user_idx"), 0);
	}

	//battle_enemy
	memset(&robin.enemyObj, 0, sizeof(robin.enemyObj));

	if ((it = tables.find("battle_enemy")) != tables.end()) {
		NetTableIn& t = it->second;
		int cS = ColIdx(t, "slot"), cM = ColIdx(t, "mom"), cT = ColIdx(t, "enemy_type");
		int cC = ColIdx(t, "cmf"), cHp = ColIdx(t, "hp"), cMh = ColIdx(t, "max_hp");
		int cSt = ColIdx(t, "status"), cE = ColIdx(t, "etc");
		int cNx = ColIdx(t, "nx"), cNy = ColIdx(t, "ny"), cDf = ColIdx(t, "dir_f");
		int cL = ColIdx(t, "lv"), cStr = ColIdx(t, "str"), cDef = ColIdx(t, "def");
		int cA = ColIdx(t, "attr"), cSk = ColIdx(t, "skill_idx"), cCs = ColIdx(t, "cur_skill");
		int cCt = ColIdx(t, "cool_time"), cTg = ColIdx(t, "target"), cDd = ColIdx(t, "dead");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cS, -1);

			if (i < 0 || i >= MAXENEMY * MAXENEMYOBJ)
				continue;

			OBJECT* p = &robin.enemyObj[i];

			p->active = true;
			p->mom = (unsigned short)RowNum(t.rows[r], cM, i);
			p->type = (int)RowNum(t.rows[r], cT, 0);
			p->cmf = (signed short)RowNum(t.rows[r], cC, 0);
			p->hp = RowNum(t.rows[r], cHp, 0);
			p->maxhp = RowNum(t.rows[r], cMh, 0);
			p->status = (signed char)RowNum(t.rows[r], cSt, 0);
			p->etc = (int)RowNum(t.rows[r], cE, 0);
			p->nx = p->x = (int)RowNum(t.rows[r], cNx, 0);
			p->ny = p->y = (int)RowNum(t.rows[r], cNy, 0);
			p->dirF = p->dirX = (signed char)RowNum(t.rows[r], cDf, 0);
			p->lv = (int)RowNum(t.rows[r], cL, 0);
			p->str = RowNum(t.rows[r], cStr, 0);
			p->def = RowNum(t.rows[r], cDef, 0);
			p->attr = (unsigned short)RowNum(t.rows[r], cA, 0);
			p->skillIdx = (unsigned char)RowNum(t.rows[r], cSk, 0);
			p->currentSkill = (int)RowNum(t.rows[r], cCs, 0);
			p->coolTime = (long)RowNum(t.rows[r], cCt, 0);
			p->target = (unsigned short)RowNum(t.rows[r], cTg, 0);
			p->dead = (signed char)RowNum(t.rows[r], cDd, 0);
		}
	}

	//battle_enemy_effect
	if ((it = tables.find("battle_enemy_effect")) != tables.end()) {
		NetTableIn& t = it->second;
		int cS = ColIdx(t, "slot"), cK = ColIdx(t, "kind"), cI = ColIdx(t, "eff_idx");
		int cR = ColIdx(t, "remain"), cO = ColIdx(t, "owner");
		int cT = ColIdx(t, "remain_turn");	//옛 저장본에는 없다

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cS, -1);
			j = (int)RowNum(t.rows[r], cI, -1);

			if (i < 0 || i >= MAXENEMY * MAXENEMYOBJ || j < 0)
				continue;

			OBJECT* p = &robin.enemyObj[i];

			if (RowNum(t.rows[r], cK, 0) == 0) {
				if (j < TOTALBUFF) {
					p->buff[j] = (signed short)RowNum(t.rows[r], cR, 0);
					p->buffOwner[j] = (unsigned char)RowNum(t.rows[r], cO, 0);
				}
			}
			else {
				if (j < TOTALDEBUF) {
					p->debuf[j] = (signed int)RowNum(t.rows[r], cR, 0);
					p->debufOwner[j] = (unsigned char)RowNum(t.rows[r], cO, 0);

					/* 옛 저장본에는 이 칸이 없다. 그러면 1 턴으로 둔다. 0 이면
					 * 다음 턴에 곧바로 풀려, 걸려 있던 것이 재접속 한 번으로
					 * 사라진다. */
					long long int rt = RowNum(t.rows[r], cT, -1);

					p->debufRemainTurn[j] = (unsigned char)((rt >= 0) ? rt : 1);
				}
			}
		}
	}

	/* hero_effect
	 *
	 * 히어로 상태이상은 ao[] 에 바로 넣지 않고 여기 담아 둔다. 이 시점에는
	 * 아직 히어로가 세워지지 않았고, 나중에 LoadHeroObj() 가 InitStat/
	 * RefreshStat 을 돌려 ao[] 를 새로 만들기 때문이다. 거기서 덮여 사라진다.
	 *
	 * 히어로가 다 선 뒤에 NetApplyHeroEffects() 를 부르면 그때 얹힌다. */
	memset(gHeroEffect, 0, sizeof(gHeroEffect));
	gHeroEffectLoaded = false;

	if ((it = tables.find("hero_effect")) != tables.end()) {
		NetTableIn& t = it->second;
		int cH = ColIdx(t, "hero_idx"), cI = ColIdx(t, "eff_idx");
		int cR = ColIdx(t, "remain"), cO = ColIdx(t, "owner");
		int cT = ColIdx(t, "remain_turn");

		for (r = 0; r < t.rows.size(); r++) {
			i = (int)RowNum(t.rows[r], cH, -1);
			j = (int)RowNum(t.rows[r], cI, -1);

			if (i < 0 || i >= TOTALPLAYER || j < 0 || j >= TOTALDEBUF)
				continue;

			gHeroEffect[i][j].frame = (int)RowNum(t.rows[r], cR, 0);
			gHeroEffect[i][j].owner = (int)RowNum(t.rows[r], cO, 0);
			gHeroEffect[i][j].turn = (int)RowNum(t.rows[r], cT, 1);
			gHeroEffectLoaded = true;
		}
	}
 MonsterJournal::normalize(robin.monsterJournal);
 CrewChestUnlock::migrate(robin.crewChestUnlock);
 // Only a complete account dump may enable subsequent background saves.
 robin.exps=(int)AccountLevel::normalizedTotal(robin.lv,robin.exps);
 if(tables.find("player")!=tables.end()&&!tables["player"].rows.empty())GameSetAccountReady(true);
}

//=============================================================================
// 4. 임시 로컬 서버
//
// ★ 진짜 서버가 붙으면 이 구역만 HttpClient 호출로 갈아끼운다.
//   위아래 구역은 그대로 둔다. 그러라고 나눠 놓은 것이다.
//
// 여기서 하는 일은 서버가 할 일과 같다.
//   - 요청을 받고
//   - revision을 검사해서 나중 것을 거절하고
//   - 파일(=DB)에 원자적으로 쓴다
//=============================================================================

bool NetInventoryProtocolSelfTest(void){
 ROBINDATA* saved=new ROBINDATA(robin);const auto overflow=InventoryOverflowSnapshot();
 bool ok=true;InventoryClearOverflow();
 for(int i=0;i<GetMaxInven();++i){memset(&robin.inven[i],0,sizeof(ITEM));robin.inven[i].type=EMPTY;}
 robin.count=0;
 for(int n=0;n<750;++n){
  ok=GetItem(ITEM_SWORD,1,0,GRADE_NORMAL,1,0)!=0&&ok;
  robin.inven[itemObj].option[0][0]=0;robin.inven[itemObj].option[0][1]=n+1;
  robin.inven[itemObj].locked=n%2!=0;
 }
 ok=ok&&InventoryUsed()==750&&GetMaxInven()>=750;
 if(!ok)CCLOG("inventory review grant slots=%d used=%d",GetMaxInven(),InventoryUsed());
 for(int i=0;i<750;++i)for(int j=i+1;j<750;++j)ok=ok&&robin.inven[i].id!=robin.inven[j].id;
 if(!ok)CCLOG("inventory review instance identity failed");
 ArrangeInven();
 const ITEM last=robin.inven[749];
 std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,revision=0;
 if(NetParseDump(dump,tables,&user,&revision)){
  ok=ok&&tables["inventory"].rows.size()==750;
  InventoryClearOverflow();
  NetApplyDump(tables);
  ok=ok&&InventoryUsed()==750&&GetMaxInven()>=750&&robin.inven[749].type==ITEM_SWORD&&robin.inven[749].count==last.count&&robin.inven[749].option[0][1]==750&&robin.inven[749].id==last.id&&robin.inven[749].value==last.value&&robin.inven[749].locked==last.locked;
 }else {ok=false;CCLOG("inventory review dump parse failed");}
 if(!ok)CCLOG("inventory review restore used=%d slots=%d option=%d identity=%d value=%d locked=%d",InventoryUsed(),GetMaxInven(),robin.inven[749].option[0][1],robin.inven[749].id==last.id,robin.inven[749].value==last.value,robin.inven[749].locked==last.locked);
 robin=*saved;delete saved;InventoryRestoreOverflow(overflow);return ok;
}

bool NetDailySupplySelfTest(void){
 ROBINDATA* saved=new ROBINDATA(robin);const auto overflow=InventoryOverflowSnapshot();
 for(int i=0;i<3;++i)robin.dailySupplyClaimDay[i]=9750+i;
 const auto expected=[](int i){return i==23?-2147483647:i==24?-1:(1<<20)-1-i;};
 for(int i=0;i<32;++i)robin.progression[i]=expected(i);
 robin.castleIncomeTs=849000123;robin.castleGoldCarry=4321;
 std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,revision=0;
 bool ok=NetParseDump(dump,tables,&user,&revision);
 if(ok){robin.castleIncomeTs=17;robin.castleGoldCarry=0;NetApplyDump(tables);ok=ok&&robin.castleIncomeTs==849000123&&robin.castleGoldCarry==4321;for(int i=0;i<3;++i)ok=ok&&robin.dailySupplyClaimDay[i]==9750+i;
  for(int i=0;i<32;++i)ok=ok&&robin.progression[i]==expected(i);
  auto& flags=tables["player_flag"];const int k=ColIdx(flags,"flag_kind");
  flags.rows.erase(std::remove_if(flags.rows.begin(),flags.rows.end(),[&](const std::vector<std::string>& row){return RowNum(row,k,0)==11||RowNum(row,k,0)==12||RowNum(row,k,0)==18;}),flags.rows.end());
  robin.castleIncomeTs=123;NetApplyDump(tables);ok=ok&&robin.castleIncomeTs==123&&robin.castleGoldCarry==0;for(int i=0;i<3;++i)ok=ok&&robin.dailySupplyClaimDay[i]==0;
  for(int i=0;i<32;++i)ok=ok&&robin.progression[i]==0;
 }
 robin=*saved;delete saved;InventoryRestoreOverflow(overflow);return ok;
}
bool NetMonsterJournalRoundtripSelfTest(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 for(int i=0;i<51;++i){robin.monsterJournal.kills[i]=123456+i;robin.monsterJournal.claims[i]=i%16;}
 const auto expected=robin.monsterJournal;std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,revision=0;
 bool ok=NetParseDump(dump,tables,&user,&revision);
 if(ok){
  robin.monsterJournal={};NetApplyDump(tables);
  for(int i=0;i<51;++i)ok=ok&&robin.monsterJournal.kills[i]==expected.kills[i]&&robin.monsterJournal.claims[i]==expected.claims[i];
  auto& flags=tables["player_flag"];const int k=ColIdx(flags,"flag_kind");
  flags.rows.erase(std::remove_if(flags.rows.begin(),flags.rows.end(),[&](const std::vector<std::string>& row){return RowNum(row,k,0)==23;}),flags.rows.end());
  NetApplyDump(tables);for(int i=0;i<51;++i)ok=ok&&robin.monsterJournal.kills[i]==0&&robin.monsterJournal.claims[i]==0;
 }
 robin=*saved;InventoryRestoreOverflow(overflow);return ok;
}
bool NetAdventureCampaignRoundtripSelfTest(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 bool ok=true;
 for(int cleared:{0,1,99,100,1499,1500}){
  robin.adventureCleared=cleared;
  std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,revision=0;
  ok=ok&&NetParseDump(dump,tables,&user,&revision);
  if(!ok)break;
  robin.adventureCleared=-1;NetApplyDump(tables);ok=ok&&robin.adventureCleared==cleared;
  auto& flags=tables["player_flag"];const int kind=ColIdx(flags,"flag_kind");
  flags.rows.erase(std::remove_if(flags.rows.begin(),flags.rows.end(),[&](const std::vector<std::string>& row){return RowNum(row,kind,0)==26;}),flags.rows.end());
  NetApplyDump(tables);ok=ok&&robin.adventureCleared==0;
 }
 robin=*saved;InventoryRestoreOverflow(overflow);return ok;
}
bool NetBossInvasionRoundtripSelfTest(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 BossInvasion::begin(robin.bossInvasion,1800000000LL,4,2);auto& state=robin.bossInvasion;
 state.value[BossInvasion::Hp]=123456789012LL;state.value[BossInvasion::MaxHp]=234567890123LL;state.value[BossInvasion::Gold]=345678901234LL;
 const auto expected=state;const auto gold=robin.gold,energy=robin.heart;
 std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,revision=0;
 bool ok=NetParseDump(dump,tables,&user,&revision);
 if(ok){
  robin.bossInvasion={};NetApplyDump(tables);
  for(int i=0;i<8;++i)ok=ok&&robin.bossInvasion.value[i]==expected.value[i];
  auto& flags=tables["player_flag"];const int kind=ColIdx(flags,"flag_kind");
  flags.rows.erase(std::remove_if(flags.rows.begin(),flags.rows.end(),[&](const std::vector<std::string>& row){return RowNum(row,kind,0)==25;}),flags.rows.end());
  NetApplyDump(tables);ok=ok&&robin.bossInvasion.value[BossInvasion::Status]==BossInvasion::Hidden&&robin.gold==gold&&robin.heart==energy;
 }
 robin=*saved;InventoryRestoreOverflow(overflow);return ok;
}
bool NetCrewChestRoundtripSelfTest(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 CrewChestUnlock::fresh(robin.crewChestUnlock);const auto gold=robin.gold,energy=robin.heart;
 std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,revision=0;
 bool ok=NetParseDump(dump,tables,&user,&revision);
 if(ok){
  robin.crewChestUnlock={};NetApplyDump(tables);
  ok=ok&&robin.crewChestUnlock.version==1&&!robin.crewChestUnlock.legacyCatalog&&robin.gold==gold&&robin.heart==energy;
  auto& flags=tables["player_flag"];const int kind=ColIdx(flags,"flag_kind");
  flags.rows.erase(std::remove_if(flags.rows.begin(),flags.rows.end(),[&](const std::vector<std::string>& row){return RowNum(row,kind,0)==24;}),flags.rows.end());
  NetApplyDump(tables);ok=ok&&robin.crewChestUnlock.version==1&&robin.crewChestUnlock.legacyCatalog==1&&robin.gold==gold&&robin.heart==energy;
  NetBuildDump(dump);ok=NetParseDump(dump,tables,&user,&revision)&&ok;
  robin.crewChestUnlock={};NetApplyDump(tables);ok=ok&&robin.crewChestUnlock.legacyCatalog==1;
 }
 robin=*saved;InventoryRestoreOverflow(overflow);return ok;
}
bool NetCastleRepairRoundtripSelfTest(){
 const auto construction=robin.castleConstruction;const auto expected=robin.castleRepair;const auto gold=robin.gold;HeroFragmentsEnsure();const int fragmentVersion=robin.heroFragmentVersion,unlockSeen=robin.heroUnlockSeen&6;int fragments[3];memcpy(fragments,robin.heroFragments,sizeof(fragments));
 std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,rev=0;
 if(!NetParseDump(dump,tables,&user,&rev))return false;
 NetApplyDump(tables);return memcmp(&construction,&robin.castleConstruction,sizeof(construction))==0&&memcmp(&expected,&robin.castleRepair,sizeof(expected))==0&&gold==robin.gold&&fragmentVersion==robin.heroFragmentVersion&&unlockSeen==robin.heroUnlockSeen&&memcmp(fragments,robin.heroFragments,sizeof(fragments))==0;
}
bool NetEarlyProgressionRoundtripSelfTest(){
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto overflow=InventoryOverflowSnapshot();
 auto restore=[&]{robin=*saved;InventoryRestoreOverflow(overflow);};
 EarlyProgression::initialize(robin.earlyProgression,false);
 robin.earlyProgression.seconds=14399;robin.earlyProgression.legacy=0;robin.earlyProgression.regionClears=Progression::day(MC_knlCurrentTimeStamp())*4+3;robin.earlyProgression.lastEntryCost=0;
 const auto expected=robin.earlyProgression;const auto gold=robin.gold,energy=robin.heart;
 std::string dump;NetBuildDump(dump);NetTableMap tables;long long user=0,rev=0;
 if(!NetParseDump(dump,tables,&user,&rev)){restore();return false;}
 robin.earlyProgression=EarlyProgression::State();NetApplyDump(tables);
 const auto& actual=robin.earlyProgression;
 bool ok=actual.version==expected.version&&actual.seconds==expected.seconds&&actual.legacy==expected.legacy&&actual.regionClears==expected.regionClears&&actual.lastEntryCost==expected.lastEntryCost&&robin.gold==gold&&robin.heart==energy;
 auto& flags=tables["player_flag"];const int k=ColIdx(flags,"flag_kind"),idx=ColIdx(flags,"flag_idx");
 // Incomplete state is ignored as a unit, never a partly decoded free timer.
 flags.rows.erase(std::remove_if(flags.rows.begin(),flags.rows.end(),[&](const std::vector<std::string>& row){return RowNum(row,k,0)==20&&RowNum(row,idx,0)==19;}),flags.rows.end());
 NetApplyDump(tables);ok=ok&&robin.earlyProgression.version==0;
 EarlyProgressionEnsure();ok=ok&&robin.earlyProgression.version==EarlyProgression::Version;
 restore();return ok;
}
bool NetCastleProtocolSelfTest(void)
{
    MergeRoulette::Run merge;
    merge.choosing=false;merge.drafted=true;
    MergeRoulette::Block block;block.family=MergeRoulette::Sword;block.level=MergeRoulette::MaxLevel;block.x=0;block.y=0;
    merge.board.push_back(block);
    MergeRoulette::Stats stats;
    merge.attack(stats);merge.step();
    const std::string expectedMerge=merge.encode();
    const auto fail=[](int selected,int step){if(const char* path=getenv("CS_CASTLE_PROTOCOL_TRACE")){FILE* f=fopen(path,"a");if(f){fprintf(f,"FAIL stage=%d step=%d actual=%d version=%d owned=%u gold=%lld\n",selected,step,robin.castle,robin.castleProgress.version,robin.castleProgress.owned,robin.gold);fclose(f);}}return false;};
    // Runs before AppDelegate in the explicit test process, without account I/O.
    for (int selected = 0; selected < CastleMenuModel::VisualCount; ++selected) {
        std::memset(robin.mergeRouletteRun,0,sizeof(robin.mergeRouletteRun));
        std::memcpy(robin.mergeRouletteRun,expectedMerge.data(),expectedMerge.size());
        robin.mergeRouletteHero=selected%3;
        robin.castle = selected;
        robin.gold = 987654321;
        robin.coin = 43210;
        auto& p = robin.castleProgress;
        p.version = 3;
        p.owned = (1u<<(selected+1))-1;
        for (int c = 0; c < CastleMenuModel::Count; ++c)
            for (int i = 0; i < CastleMenuModel::Categories; ++i) {
                p.parts[c][i] = (unsigned char)((c+i+selected)%6);
                p.rooms[c][i] = (unsigned char)((c*3+i+selected)%6);
            }
        CastleProgressEnsure();
        for(int r=0;r<CastleMenuModel::ActualRoomCount(selected);++r)CastleMenuModel::ActualRoomSlot(p,r)=(unsigned char)((r+selected)%6);
        for(int e=0;e<12;++e)CastleMenuModel::SetRoomCarry(p,e,(e*37+selected*11)%1296);
        const CastleMenuModel::Progress expected = p;
        CastleRepair::normalize(robin.castleRepair,selected);robin.castleRepair.damage[0]=25;robin.castleRepair.until[0]=2000000000LL+selected;robin.castleRepair.lastResult=123456+selected;
        robin.castleRepair.damage[CastleRepair::Turret]=0;robin.castleRepair.until[CastleRepair::Turret]=-1900000000LL-selected;
        std::string dump;
        NetBuildDump(dump);
        NetTableMap tables;
        long long user = 0, revision = 0;
        if (!NetParseDump(dump, tables, &user, &revision)) return fail(selected,1);
        robin.castleProgress = CastleMenuModel::Progress();
        robin.castle = 0;
        robin.gold = robin.coin = 0;
        NetApplyDump(tables);
        if(robin.castleRepair.damage[0]!=25||robin.castleRepair.until[0]!=2000000000LL+selected||robin.castleRepair.lastResult!=123456+selected||robin.castleRepair.until[CastleRepair::Turret]!=-1900000000LL-selected)return fail(selected,5);
        MergeRoulette::Run restored;
        if(robin.mergeRouletteHero!=selected%3 || !restored.decode(robin.mergeRouletteRun)
           || restored.encode()!=expectedMerge)return fail(selected,2);
        if (robin.castle != selected || robin.gold != 987654321 || robin.coin != 43210 ||
            p.version != expected.version || p.owned != expected.owned) return fail(selected,3);
        for (int c = 0; c < CastleMenuModel::Count; ++c)
            for (int i = 0; i < CastleMenuModel::Categories; ++i)
                if (p.parts[c][i] != expected.parts[c][i] ||
                    p.rooms[c][i] != expected.rooms[c][i]) return fail(selected,4);
    }
    return true;
}

static std::string ServerPath(const char* name)
{
	std::string path = FileUtils::getInstance()->getWritablePath();

	path.append(name);
	return path;
}

//파일 통째로 읽기
static bool ServerReadFile(const char* name, std::string& out)
{
	FILE* fp = fopen(ServerPath(name).c_str(), "rb");
	char buf[4096];
	size_t got;

	if (!fp)
		return false;

	out.clear();

	while ((got = fread(buf, 1, sizeof(buf), fp)) > 0)
		out.append(buf, got);

	fclose(fp);
	return true;
}

//원자적으로 쓰기.
//임시파일에 다 쓰고 나서 rename으로 바꿔친다. rename은 같은 파일시스템 안에서
//원자적이라(iOS/안드로이드 모두), 저장 도중에 앱이 죽어도 파일은 "이전 것 전체"
//아니면 "새 것 전체"다. 반쯤 쓰인 상태가 존재하지 않는다.
static bool ServerWriteFile(const char* name, const std::string& data)
{
	std::string tmp = ServerPath(SERVERDBTEMP);
	std::string dst = ServerPath(name);

	FILE* fp = fopen(tmp.c_str(), "wb");

	if (!fp) {
		CCLOG("ServerWriteFile: 임시파일을 못 만든다 %s", tmp.c_str());
		return false;
	}

	if (fwrite(data.c_str(), 1, data.size(), fp) != data.size()) {
		fclose(fp);
		remove(tmp.c_str());
		CCLOG("ServerWriteFile: 다 못 썼다(디스크가 찼나)");
		return false;
	}

	fflush(fp);
	fclose(fp);

	//윈도우 rename()은 대상이 있으면 실패한다. 개발용 win32에서만 쓰는 경로다.
	//iOS/안드로이드에서는 아래 remove 없이 rename 한 번으로 끝난다.
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
	if(MoveFileExA(tmp.c_str(),dst.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return true;
	remove(tmp.c_str());return false;
#endif

	if (rename(tmp.c_str(), dst.c_str()) != 0) {
		CCLOG("ServerWriteFile: rename 실패");
		remove(tmp.c_str());
		return false;
	}

	return true;
}

//서버가 들고 있는 revision을 본다. 파일이 없으면 0.
static long long ServerReadRevision(void)
{
	std::string text;
	size_t at, end;

	if (!ServerReadFile(SERVERDBFILE, text))
		return 0;

	at = text.find("#revision\t");

	if (at == std::string::npos)
		return 0;

	at += 10;
	end = text.find('\n', at);

	return atoll(text.substr(at, end - at).c_str());
}

//서버의 지금 시각.
//
//★ 진짜 서버가 붙으면 여기가 "응답에 실려 온 서버 시각" 을 돌려주게 된다.
//지금은 임시 서버가 곧 이 기기라 기기 시계를 그대로 준다. 그래서 오프셋이
//0이 나오고, 예전과 똑같이 동작한다. 얼개만 미리 깔아두는 것이다.
//
//여기서 MC_knlCurrentTimeStamp() 를 쓰면 안 된다. 그건 오프셋이 이미 더해진
//값이라, 그걸로 오프셋을 다시 구하면 값이 자기를 물고 커진다.
static long ServerNow(void)
{
	return MC_knlRawTimeStamp();
}

//---- 서버 : 로그인 ----
static int ServerLogin(void)
{
	//서버에 닿았으니 시각을 맞춘다. 답을 주는 모든 길목에서 한다.
	NetSetServerTime(ServerNow());

	std::string text;
	size_t at, end;

	if (!ServerReadFile(SERVERDBFILE, text)) {
		//처음 온 손님. 계정을 만들어 준다.
		//진짜 서버라면 AUTO_INCREMENT가 번호를 준다. 여기서는 시간과 난수를
		//섞어 만든다. 시간만 쓰면 같은 초에 만든 계정끼리 번호가 겹치고,
		//로그에서 타임스탬프와 헷갈린다.
		gNetUserId = (long long)MC_knlRawTimeStamp() * 1000 + Random(1000);
		gNetRevision = 0;
		return NETRESULT_ERR_NOTFOUND;
	}

	at = text.find("#user\t");

	if (at != std::string::npos) {
		at += 6;
		end = text.find('\n', at);
		gNetUserId = atoll(text.substr(at, end - at).c_str());
	}

	gNetRevision = ServerReadRevision();
	return NETRESULT_OK;
}

//---- 파일에 있는 것을 robin 에 올린다 ----
//
//임시 서버에게는 이것이 "세이브 내려주기"이고, 진짜 서버를 쓸 때는 서버에
//못 붙었을 때 기대는 오프라인 캐시다. 하는 일이 같아서 하나로 둔다.
//
//wantUser 가 0이 아니면 캐시의 주인이 그 계정인지 본다. 기기를 갈거나 앱을
//지웠다 깔면 열쇠가 새로 생기는데, 그때 남아 있던 지난 계정의 캐시를 올리면
//남의 세이브를 자기 것으로 들고 있게 된다. 그 상태로 저장하면 서버가 403으로
//거절한다.
//
//여기서 시각을 건드리지 않는 것은 일부러다. 캐시는 서버가 아니라서 "지금
//몇 시인지" 를 알려줄 자격이 없다. NetInit() 이 gNetTimeOffset 을 남겨두는
//것과 같은 이유다.
//캐시에 "아직 서버가 못 받은 것"이라고 표시해 남긴다.
//
//캐시는 원래 서버에 못 붙었을 때만 쓰는 사본이라, 그냥 남기면 다음에
//온라인으로 켤 때 서버의 옛 것이 이긴다. 표시가 있어야 부팅이 이쪽을
//고르고 다시 올린다.
//
//표시를 헤더에 끼우면 꼬리의 체크섬이 안 맞으므로 다시 계산한다.
//ServerSave() 가 revision 을 고칠 때 하는 것과 같은 일이다.
//캐시가 지금 "못 보낸 것"으로 표시되어 있는가.
//
//표시를 지우는 것은 저장이 받아들여진 그 순간뿐이다. 안 지우면 다음
//부팅이 또 그 캐시를 최신으로 알고 올려서, 그 사이 다른 기기가 한 것을
//덮어버린다.
static bool sCacheUnsent = false;

static bool NetSaveNonce(const NetTableMap& tables,std::array<unsigned char,16>& nonce){
 auto found=tables.find("player_flag");if(found==tables.end())return false;
 const auto& flags=found->second;const int kind=ColIdx(flags,"flag_kind"),index=ColIdx(flags,"flag_idx"),value=ColIdx(flags,"value");
 unsigned mask=0;bool nonzero=false;nonce={};
 for(const auto& row:flags.rows)if(RowNum(row,kind,-1)==19){
  const auto i=RowNum(row,index,-1),v=RowNum(row,value,-1);
  if(i<0||i>=16||v<0||v>255||(mask&(1u<<i)))return false;
  mask|=1u<<i;nonce[(size_t)i]=(unsigned char)v;nonzero=nonzero||v!=0;
 }
 return mask==65535&&nonzero;
}

static bool NetWriteUnsentCache(const std::string& body)
{
 if(!GameSaveAllowed())return false;
	char buf[64];
	std::string text = body;
	size_t at;

	at = text.find("#revision\t");

	if (at == std::string::npos)
		return false;

	text.insert(at, "#unsent\t1\n");
 if(UsingServer()&&NetSaveHasPendingRequest())text.insert(at,"#pending_save\t1\n");

	at = text.rfind("#end\t");

	if (at != std::string::npos) {
		std::string head = text.substr(0, at);

		sprintf(buf, "#end\t%08x\n", NetCrc32(head.c_str(), head.size()));
		text = head + buf;
	}

	if (!ServerWriteFile(SERVERDBFILE, text))
		return false;

	sCacheUnsent = true;
	return true;
}

static int LoadFromCache(long long wantUser)
{
	std::string text;
	NetTableMap tables;
	long long userId = 0, revision = 0;

	if (!ServerReadFile(SERVERDBFILE, text))
		return NETRESULT_ERR_NOTFOUND;

	if (!NetParseDump(text, tables, &userId, &revision))
		return NETRESULT_ERR_FORMAT;

	if (wantUser != 0 && userId != wantUser) {
		CCLOG("LoadFromCache: 캐시가 다른 계정 것이다 (%lld, 지금은 %lld). 안 쓴다",
			userId, wantUser);
		return NETRESULT_ERR_FORMAT;
	}

	gNetUserId = userId;
	gNetRevision = revision;

	NetApplyDump(tables);
	return NETRESULT_OK;
}

//캐시에 "아직 못 보낸 판"이 들어 있으면 그것을 쓴다.
//
//썼으면 true. 그때는 부르는 쪽이 서버 것을 적용하지 않는다.
//
//revision 은 서버가 준 값으로 둔다. 캐시에 적힌 revision 은 서버가 받아준
//적이 없는 값이라, 그걸로 올리면 잠금이 안 맞아 거절당한다.
static long long NetPeekMeta(const std::string& text, const char* key);

static bool NetTakeUnsentCache(long long serverUser, long long serverRev,const NetTableMap* authority=nullptr)
{
	std::string text;
	NetTableMap tables;
	long long userId = 0, revision = 0;

	if (!ServerReadFile(SERVERDBFILE, text))
		return false;

	if (NetPeekMeta(text, "#unsent") != 1)
		return false;

	if (!NetParseDump(text, tables, &userId, &revision))
		return false;

	//남의 계정 것이면 안 쓴다. 기기를 넘겨줬을 수 있다.
	if (userId != serverUser) {
		CCLOG("NetTakeUnsentCache: 캐시가 다른 계정 것이다 (%lld, 지금은 %lld)",
			userId, serverUser);
		return false;
	}
	// A lost acknowledgement may advance exactly one revision with this local
	// in-flight receipt. A grant/other device must still retain server authority.
 std::array<unsigned char,16> localNonce={},serverNonce={};
 const bool pending=NetPeekMeta(text,"#pending_save")==1&&NetSaveNonce(tables,localNonce);
 const bool ownAccepted=pending&&authority&&revision>=0&&revision<LLONG_MAX&&serverRev==revision+1&&NetSaveNonce(*authority,serverNonce)&&localNonce==serverNonce;
	if(revision!=serverRev&&!ownAccepted){CCLOG("NetTakeUnsentCache: stale revision; keep server account");return false;}
 if(pending&&!ownAccepted){sSaveAttemptNonce=localNonce;sSaveAttemptUncertain=true;}
 else {sSaveAttemptNonce={};sSaveAttemptUncertain=false;}
 if(ownAccepted)CCLOG("NetTakeUnsentCache: recovered own committed save after lost acknowledgement");

	NetApplyDump(tables);

	gNetUserId = serverUser;
	gNetRevision = serverRev;

	CCLOG("NetTakeUnsentCache: 못 보낸 판이 있다. 그것으로 시작하고 다시 올린다 "
		"(서버 revision=%lld)", serverRev);

	//다시 올려야 한다. 올라가면 캐시의 #unsent 표시도 지워진다.
	sCacheUnsent = true;
	NetMarkDirty();

	return true;
}

//---- 서버 : 세이브 내려주기 ----
static int ServerLoad(void)
{
	//서버에 닿았으니 시각을 맞춘다.
	NetSetServerTime(ServerNow());

	//임시 서버는 이 기기가 곧 서버라 주인을 따질 것이 없다.
	return LoadFromCache(0);
}

//덤프 안의 player 표에서 revision 칸만 새 값으로 갈아끼운다.
//revision은 서버가 정하는 값이라 클라이언트가 적어 보낸 것을 믿지 않는다.
//컬럼 자리번호는 #cols 줄에서 이름으로 찾는다. 컬럼 순서가 바뀌어도 견딘다.
static bool ServerSetPlayerRevision(std::string& text, long long newRev)
{
	size_t at, colsAt, colsEnd, rowsAt, rowAt, rowEnd;
	std::vector<std::string> cols;
	std::vector<std::string> row;
	std::string line;
	char buf[64];
	int idx = -1;
	size_t i;

	at = text.find("\n#table\tplayer\n");

	if (at == std::string::npos)
		return false;

	colsAt = text.find("#cols\t", at);

	if (colsAt == std::string::npos)
		return false;

	colsEnd = text.find('\n', colsAt);
	SplitTab(text.substr(colsAt, colsEnd - colsAt), cols);

	//cols[0]은 "#cols"라 한 칸 밀려 있다.
	for (i = 1; i < cols.size(); i++)
		if (cols[i] == "revision") {
			idx = (int)i - 1;
			break;
		}

	if (idx < 0)
		return false;

	rowsAt = text.find("#rows\t", colsEnd);

	if (rowsAt == std::string::npos)
		return false;

	rowAt = text.find('\n', rowsAt) + 1;
	rowEnd = text.find('\n', rowAt);

	if (rowEnd == std::string::npos)
		return false;

	SplitTab(text.substr(rowAt, rowEnd - rowAt), row);

	if (idx >= (int)row.size())
		return false;

	sprintf(buf, "%lld", newRev);
	row[idx] = buf;

	line.clear();

	for (i = 0; i < row.size(); i++) {
		if (i)
			line += '\t';

		line += row[i];
	}

	text.replace(rowAt, rowEnd - rowAt, line);
	return true;
}

//---- 서버 : 세이브 받기 ----
//body는 클라이언트가 만든 덤프다. 그 안의 #revision이 서버가 들고 있는 것과
//같아야 받아준다. 다르면 다른 기기가 먼저 저장한 것이므로 거절한다.
static int ServerSave(const std::string& body)
{
	//서버에 닿았으니 시각을 맞춘다.
	NetSetServerTime(ServerNow());

	long long serverRev = ServerReadRevision();
	long long sentRev = 0;
	size_t at, end;

	at = body.find("#revision\t");

	if (at != std::string::npos) {
		at += 10;
		end = body.find('\n', at);
		sentRev = atoll(body.substr(at, end - at).c_str());
	}

	if (sentRev != serverRev) {
		//나중에 온 저장을 버린다. 클라이언트는 다시 받아서 이어가야 한다.
		CCLOG("ServerSave: 충돌. 보낸 revision=%lld 서버=%lld", sentRev, serverRev);
		return NETRESULT_ERR_CONFLICT;
	}

	//받아들인다. revision을 올려서 다시 쓴다.
	//revision은 서버가 정하는 값이라 클라이언트가 보낸 값을 그대로 두면 안 된다.
	//헤더(#revision)와 player 표의 revision 칸 두 곳에 다 있으므로 둘 다 고친다.
	//한쪽만 고치면 이 파일을 DB에 넣었을 때 player.revision이 헤더와 어긋난다.
	long long newRev = serverRev + 1;
	std::string text = body;
 // The local backend shares its authority file with the suspend cache. An
 // older queued request must never briefly replace a newer checkpoint before
 // acknowledgement handling repairs it: termination can occur in that window.
 // Remote server authority does not use this local-only publication path.
 if(sCacheUnsent)NetBuildDump(text);
	char buf[64];

	at = text.find("#revision\t");

	if (at != std::string::npos) {
		end = text.find('\n', at);
		sprintf(buf, "#revision\t%lld", newRev);
		text.replace(at, end - at, buf);
	}

	if (!ServerSetPlayerRevision(text, newRev)) {
		CCLOG("ServerSave: player 표의 revision 칸을 못 찾았다");
		return NETRESULT_ERR_FORMAT;
	}

	//꼬리의 체크섬을 다시 계산한다.
	at = text.rfind("#end\t");

	if (at != std::string::npos) {
		std::string head = text.substr(0, at);

		sprintf(buf, "#end\t%08x\n", NetCrc32(head.c_str(), head.size()));
		text = head + buf;
	}

	if (!ServerWriteFile(SERVERDBFILE, text))
		return NETRESULT_ERR_NETWORK;

	gNetRevision = newRev;
	return NETRESULT_OK;
}

//=============================================================================
// 5. 진짜 서버
//
// 구역 4와 하는 일이 같다. 다만 파일 대신 HTTP 를 탄다.
//
// 형식은 하나도 안 바뀐다. 보내는 것도 받는 것도 구역 2·3이 다루는 그 덤프
// 텍스트 그대로다. JSON 으로 감싸지 않는 이유가 이것이다 — 감싸면 파서가
// 양쪽에 하나씩 더 생긴다.
//=============================================================================

//서버를 쓰는가. NetConfig.h 의 한 줄이 정한다.
static bool UsingServer(void)
{
	return NetServerUrl()[0] != '\0';
}
const char* NetServerUrl(){
#if defined(CS_OFFLINE_TEST) && CS_OFFLINE_TEST
 return ""; // Isolated Android test package: local authority only.
#endif
#ifdef GAMEDEBUG
 // Visual Studio's isolated starter profile must never load a remote account.
 if(getenv("CS_DEBUG_LOCAL_SAVE"))return "";
 if(const char* url=getenv("CS_SOCIAL_REVIEW_URL"))return url;
#endif
 return NET_SERVER_URL;
}

//---- 게스트 열쇠 ----
//
// 첫 실행에 UUID 를 하나 만들어 쓰기 가능 경로에 둔다. 이것이 계정의 유일한
// 열쇠다. 예전에는 임시 서버가 user_id 를 시간과 난수로 지어냈는데, 진짜
// 서버가 붙으면 번호는 AUTO_INCREMENT 가 주므로 그 자리가 통째로 사라진다.

static std::string sGuestKey;

//---- 세션 토큰 ----
//
// 로그인 답에 실려 온다. 기한이 있고, 그동안은 이것만 보낸다.
//
// 파일에 안 남긴다. 어차피 켤 때마다 로그인부터 하므로 남길 이유가 없고,
// 남기면 열쇠를 하나 더 흘리는 셈이다.
static std::string sToken;
static bool sLocalLogin=false;

//토큰이 거절당했다. 다음 요청 전에 다시 로그인해야 한다.
static bool sNeedRelogin = false;

//---- 약관 ----
//
// 동의를 이 파일에 남긴다. 서버에 남기는 것은 로그인 뒤라야 하는데
// (남길 자리 user_id 가 그때 생긴다), 동의 자체는 그보다 먼저 받는다.
// 그 사이를 이 파일이 잇는다. 앱이 죽어도 다시 안 묻는다.
//
// 담기는 꼴은 서버에 보낼 몸통과 같다. 형식을 하나 더 만들지 않으려는 것이고,
// 덕분에 보낼 때 그대로 실어 보낸다.
#define NET_TERMSFILE "terms.txt"

static long long sTermsNow = 0;			//CDN 이 알려준 지금 판
static long long sTermsAgreed = 0;		//이 기기가 동의한 판
static std::string sTermsBody;			//서버로 보낼 동의 내용
static std::string sTermsService;		//이용약관 전문 주소
static std::string sTermsPrivacy;		//개인정보 처리방침 주소
static std::string sTermsRates;			//확률 정보 주소
static std::string sPurchaseBody;	//보낼 결제 요청
static std::string sPurchaseState;	//서버가 답한 결과
static bool sTermsSent = false;			//서버에 증빙을 남겼는가
static bool sTermsWaiting = false;		//사람의 동의를 기다리는 중인가
static bool sLoginChoiceWaiting = false;	//첫 동의 뒤 로그인 선택을 기다리는가

//RFC 4122 v4. 난수 128비트에서 버전과 변형 비트만 정해준다.
static std::string NetMakeUuid(void)
{
	static const char* hex = "0123456789abcdef";
	char buf[37];
	int i;

	for (i = 0; i < 36; i++)
		buf[i] = hex[Random(16)];

	buf[8] = buf[13] = buf[18] = buf[23] = '-';
	buf[14] = '4';					//버전 4
	buf[19] = hex[8 + Random(4)];	//변형 10xx
	buf[36] = 0;

	return std::string(buf);
}

static const std::string& NetGuestKey(void)
{
	std::string text;

	if (!sGuestKey.empty())
		return sGuestKey;

	if (ServerReadFile(NET_GUESTKEYFILE, text)) {
		//앞뒤 공백을 턴다. 손으로 넣어보는 일이 있다.
		size_t b = text.find_first_not_of(" \t\r\n");
		size_t e = text.find_last_not_of(" \t\r\n");

		if (b != std::string::npos)
			sGuestKey = text.substr(b, e - b + 1);
	}

	if (sGuestKey.size() != 36) {
		sGuestKey = NetMakeUuid();

		//못 적으면 다음 실행에 계정이 새로 생긴다. 조용히 넘기면 안 된다.
		if (ServerWriteFile(NET_GUESTKEYFILE, sGuestKey))
			CCLOG("NetGuestKey: 새 열쇠를 만들었다");
		else
			CCLOG("NetGuestKey: 열쇠를 못 적었다. 다음 실행에 계정이 새로 생긴다");
	}

	return sGuestKey;
}

//---- 도는 요청 하나 ----
//
// 한 번에 하나만 돈다(구역 6이 그렇게 막는다). 그래서 상태를 하나만 둔다.

enum {
	NETHTTP_IDLE = 0,
	NETHTTP_WAIT,
	NETHTTP_DONE,
};

static int sHttpState = NETHTTP_IDLE;
static long sHttpCode = 0;
static bool sHttpReached = false;	//서버에 닿기는 했는가
static std::string sHttpBody;

//요청마다 번호를 매긴다. 늦게 도착한 지난 요청의 답을 지금 것으로 착각하면
//안 된다. NetInit() 이 번호를 올려서 도는 것을 통째로 버리기도 한다.
static int sHttpGen = 0;

//요청 객체는 하나를 만들어 계속 쓴다.
//
//매번 new 하면 안 된다. 그 객체를 지우는 것은 libcocos2d.dll 안의
//Ref::release() 인데, 만드는 것은 이쪽(cs.exe)이다. 모듈이 다르면 힙이
//어긋나서, 지우는 순간 힙이 깨지거나 잠긴다. 실제로 그 증상으로 게임 루프가
//통째로 멈췄다.
//
//한 번에 한 요청만 도는 것은 구역 6이 막아주므로(sReq), 하나면 충분하다.
//덤으로 요청마다 할당이 없어진다.
static network::HttpRequest* sHttpReq = NULL;

static void HttpBegin(int reqType, const std::string& body)
{
	std::vector<std::string> headers;

	if (sHttpReq == NULL) {
		sHttpReq = new (std::nothrow) network::HttpRequest();

		if (sHttpReq == NULL)
			return;

		//놓지 않는다. 계수가 0이 되면 위에 적은 그 delete 가 일어난다.
		sHttpReq->retain();
	}

	network::HttpRequest* req = sHttpReq;
	std::string url = NetServerUrl();
	int gen = ++sHttpGen;

	sHttpState = NETHTTP_WAIT;
	sHttpCode = 0;
	sHttpReached = false;
	sHttpBody.clear();

	switch (reqType) {
	case NETREQ_LOGIN:
		url += "/v1/login";
		req->setRequestType(network::HttpRequest::Type::POST);
		req->setRequestData(NetGuestKey().c_str(), NetGuestKey().size());
		break;

	case NETREQ_LOAD:
		url += "/v1/save";
		req->setRequestType(network::HttpRequest::Type::GET);
		break;

	case NETREQ_TERMS:
		//약관만은 게임 서버가 아니라 CDN 에서 받는다.
		//
		//계정을 만들기 전에 봐야 하는 것이라 자격증명이 없고, 부팅마다
		//보는 것이라 사람이 늘면 그 횟수가 그대로 는다. 엣지에서 끝나는
		//편이 맞다.
		url = CONTENT_CDN_URL[0]?std::string(CONTENT_CDN_URL)+"terms.tsv":std::string(NetServerUrl())+"/v1/terms";
		req->setRequestType(network::HttpRequest::Type::GET);
		break;

	case NETREQ_CONSENT:
		url += "/v1/consent";
		req->setRequestType(network::HttpRequest::Type::POST);
		req->setRequestData(sTermsBody.c_str(), sTermsBody.size());
		break;

	case NETREQ_PURCHASE:
		url += "/v1/purchase";
		req->setRequestType(network::HttpRequest::Type::POST);
		req->setRequestData(sPurchaseBody.c_str(), sPurchaseBody.size());
		break;

	default:
		url += "/v1/save";
		req->setRequestType(network::HttpRequest::Type::POST);
		req->setRequestData(body.c_str(), body.size());
		break;
	}

	req->setUrl(url);

	//---- 자격증명 ----
	//
	// 로그인은 게스트 열쇠로 한다. 그 답에 세션 토큰이 실려 오고, 그 뒤로는
	// 토큰만 보낸다.
	//
	// 열쇠를 매 요청에 실어 보내지 않는 것이 요점이다. 그 열쇠는 계정 자체라
	// 한 번 새면 계정을 통째로 잃는다. 토큰은 기한이 있어서 새도 그때뿐이다.
	headers.push_back("Content-Type: text/plain; charset=utf-8");

	if (reqType!=NETREQ_TERMS&&!sToken.empty())
		headers.push_back(std::string("Authorization: Bearer ") + sToken);
	else if(reqType!=NETREQ_TERMS&&!SocialAuth::session)
		headers.push_back(std::string("X-Guest-Key: ") + NetGuestKey());

	req->setHeaders(headers);

	req->setResponseCallback([gen](network::HttpClient* /*c*/,
		network::HttpResponse* res) {

		//여기는 메인 실이다. HttpClient 가 게임 루프로 넘겨준다.
		//그래서 잠금이 필요 없다. Content.cpp 도 같은 얼개다.
		if (gen != sHttpGen)
			return;		//지나간 요청의 답이다. 버린다.

		if (res && res->getResponseCode()>=100 && res->getResponseCode()<=599) {
			std::vector<char>* d = res->getResponseData();

			sHttpReached = true;
			sHttpCode = res->getResponseCode();

			if (d && !d->empty())
				sHttpBody.assign(d->begin(), d->end());
		}
		else if (res) {
			CCLOG("Net: 못 붙었다 (%s)", res->getErrorBuffer());
		}

		sHttpState = NETHTTP_DONE;
	});

	network::HttpClient::getInstance()->send(req);
}

//메타행 하나를 꺼낸다. 없으면 0.
//메타행 하나를 글자 그대로 꺼낸다. 없으면 빈 문자열.
static std::string NetPeekMetaStr(const std::string& text, const char* key)
{
	std::string tag = std::string(key) + "	";
	size_t at = text.find(tag);
	size_t end;

	if (at == std::string::npos)
		return std::string();

	if (at != 0 && text[at - 1] != '\n')
		return std::string();

	at += tag.size();
	end = text.find('\n', at);

	if (end == std::string::npos)
		end = text.size();

	return text.substr(at, end - at);
}

static long long NetPeekMeta(const std::string& text, const char* key)
{
	std::string tag = std::string(key) + "\t";
	size_t at = text.find(tag);
	size_t end;

	//머리에 있어야 한다. 값 안에 우연히 같은 글자가 있을 수 있다.
	if (at == std::string::npos)
		return 0;

	if (at != 0 && text[at - 1] != '\n')
		return 0;

	at += tag.size();
	end = text.find('\n', at);

	return atoll(text.substr(at, end - at).c_str());
}

//---- 약관 ----

//이 기기가 남겨둔 동의를 읽는다.
static void NetLoadTerms(void)
{
	std::string text;
	long long v;

	sTermsAgreed = 0;
	sTermsBody.clear();

	if (!ServerReadFile(NET_TERMSFILE, text))
		return;

	v = NetPeekMeta(text, "#terms");

	if (v <= 0)
		return;

	sTermsAgreed = v;
	sTermsBody = text;
}

bool NetTermsPending(void)
{
	return sTermsWaiting;
}

const char* NetTermsUrl(bool privacy)
{
	const std::string& got = privacy ? sTermsPrivacy : sTermsService;

	//CDN 에서 받은 것이 있으면 그것을 쓴다. 못 받았으면 박아둔 주소로 간다 —
	//설정의 약관 버튼은 오프라인에서도 눌리고, 그때 아무 일도 안 일어나면
	//고장으로 보인다.
	if (!got.empty())
		return got.c_str();

	return privacy ? NET_PRIVACY_URL : NET_TERMS_URL;
}

//확률 정보 주소. 약관과 같은 자리(CDN 의 terms.tsv)에서 덮인다.
//
//확률은 밸런스를 고칠 때마다 바뀌는데, 그때마다 클라이언트를 다시 내보낼
//수는 없다. 표는 CDN 에 올리고 주소만 들고 있는다.
const char* NetRatesUrl(void)
{
	if (!sTermsRates.empty())
		return sTermsRates.c_str();

	return NET_RATES_URL;
}

//확률 정보를 바깥 브라우저로 연다.
void NetOpenRates(void)
{
	const char* url = NetRatesUrl();

	if (url == NULL || url[0] == 0)
		return;

	Application::getInstance()->openURL(url);
}

//---- 결제 ----

//이 기기가 어느 스토어를 쓰는가.
//
//서버는 이 값과 스토어가 준 거래 ID 를 짝지어 "같은 결제인가" 를 판단한다.
//두 스토어의 거래 ID 가 우연히 같을 수 있으므로 플랫폼이 함께 있어야 한다.
const char* NetPlatformName(void)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	return "ios";
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	return "android";
#else
	//win32 개발 빌드. 진짜 스토어가 없다.
	return "test";
#endif
}

//값 안의 탭과 줄바꿈을 죽인다.
//
//영수증에는 무엇이든 들어올 수 있다. 탭이 하나 섞이면 서버가 칸을 잘못
//끊어 읽고, 줄바꿈이 섞이면 아예 다른 줄이 된다. 덤프 형식과 같은 규칙이다.
static std::string NetEscapeMeta(const char* s)
{
	std::string out;

	if (s == NULL)
		return out;

	for (const char* p = s; *p; p++) {
		switch (*p) {
		case '\\': out += "\\\\"; break;
		case '\t': out += "\\t"; break;
		case '\n': out += "\\n"; break;
		case '\r': out += "\\r"; break;
		default:   out += *p; break;
		}
	}

	return out;
}

bool NetPurchaseBegin(const char* platform, const char* productId,
	const char* orderId, const char* receipt)
{
	if(Mailbox::claimPending()||Mailbox::maintenance())return false;
	if (!UsingServer())
		return false;

	sPurchaseBody = "#platform\t" + NetEscapeMeta(platform) + "\n"
		+ "#product_id\t" + NetEscapeMeta(productId) + "\n"
		+ "#order_id\t" + NetEscapeMeta(orderId) + "\n"
		+ "#receipt\t" + NetEscapeMeta(receipt) + "\n";

	sPurchaseState.clear();

	return NetRequest(NETREQ_PURCHASE);
}

const char* NetTakePurchaseState(void)
{
	static std::string got;

	got = sPurchaseState;
	sPurchaseState.clear();

	return got.c_str();
}

//약관을 바깥 브라우저로 연다. 설정 메뉴가 부른다.
void NetOpenTerms(bool privacy)
{
	const char* url = NetTermsUrl(privacy);

	if (url == NULL || url[0] == 0)
		return;

#ifdef GAMEDEBUG
 if(const char* directory=getenv("CS_TITLE_BRAND_REVIEW_PATH")){
  const char* account=getenv("CS_QA_ACCOUNT_PATH");
  if(getenv("CS_DEBUG_LOCAL_SAVE")&&account&&std::string(account).find("/output/title-brand-20261221/")!=std::string::npos){
   FILE* audit=fopen((std::string(directory)+"policy-links.tsv").c_str(),"a");
   if(audit){fprintf(audit,"%s\t%s\n",privacy?"privacy":"terms",url);fclose(audit);}return;
  }
 }
#endif
	Application::getInstance()->openURL(url);
}

//답 하나를 해석한다. 상태 코드와 NETRESULT_* 의 대응은 계획서의 표 그대로다.
static int NetTakeResponse(int reqType)
{
	NetTableMap tables;
	long long userId = 0, revision = 0;
	long long now;

	if (!sHttpReached)
		return NETRESULT_ERR_NETWORK;

	//어떤 답이든 #now 가 실려 온다. 무엇보다 먼저 시각을 맞춘다.
	//거절당한 답에도 실려 있고, 그것도 맞는 시각이다.
	now = NetPeekMeta(sHttpBody, "#now");

	if (now > 0)
		NetSetServerTime((long)now);

	switch (sHttpCode) {
	case 200:
		break;

	case 404:
		//이 계정에 세이브가 없다. 클라이언트는 새 게임을 시작한다.
		return NETRESULT_ERR_NOTFOUND;

	case 409:
		if(reqType==NETREQ_SAVE&&sSaveAttemptUncertain&&NetParseDump(sHttpBody,tables,&userId,&revision)){
   std::array<unsigned char,16> acceptedNonce={};const auto sent=NetPeekMeta(sNetBody,"#revision");
   if(userId==gNetUserId&&sent>=0&&sent<LLONG_MAX&&revision==sent+1&&NetSaveNonce(tables,acceptedNonce)&&acceptedNonce==sSaveAttemptNonce){
    gNetRevision=revision;sSaveAttemptUncertain=false;NetMarkDirty();
    CCLOG("Net: own save was committed; recover lost acknowledgement and retain newer local progress");return NETRESULT_OK;
   }
  }
		//다른 기기가 먼저 저장했다. 몸통에 서버가 들고 있는 덤프가 실려
		//오지만, 지금은 구역 6의 재로드 경로를 그대로 쓴다. 왕복 한 번을
		//아끼는 것은 나중에 정리할 일이고, 지금 고치면 검증할 것이 는다.
		return NETRESULT_ERR_CONFLICT;

	case 400:
		CCLOG("Net: 서버가 규격 위반이라고 한다");
		return NETRESULT_ERR_FORMAT;
	case 503:
		Mailbox::acceptStatus(sHttpBody);
		return NETRESULT_ERR_NETWORK;

	case 401:
	case 403:
		//토큰이 만료됐거나 서버가 서명 열쇠를 바꿨다. 다시 로그인하면 된다.
		//구역 6이 이 결과를 받아 로그인부터 다시 건다.
		CCLOG("Net: 인증이 거절됐다 (HTTP %ld)", sHttpCode);
		return NETRESULT_ERR_AUTH;

	default:
		CCLOG("Net: HTTP %ld", sHttpCode);
		return NETRESULT_ERR_NETWORK;
	}

	switch (reqType) {
	case NETREQ_TERMS:
		//CDN 이 준 것이라 덤프가 아니다. 판번호와 전문 주소만 들어 있다.
		sTermsNow = NetPeekMeta(sHttpBody, "#terms");
		sTermsService = NetPeekMetaStr(sHttpBody, "url_service");
		sTermsPrivacy = NetPeekMetaStr(sHttpBody, "url_privacy");
		sTermsRates = NetPeekMetaStr(sHttpBody, "url_rates");

		if (sTermsNow <= 0) {
			CCLOG("Net: 약관 판번호가 없다");
			return NETRESULT_ERR_FORMAT;
		}

		return NETRESULT_OK;

	case NETREQ_CONSENT:
		//남겼다. 다시 보낼 이유가 없다.
		sTermsSent = true;
		return NETRESULT_OK;

	case NETREQ_PURCHASE:
		//답은 갱신된 판 전부다. 지급이 됐든 거절이 됐든 지금 판이 실려 온다.
		//클라이언트가 더하지 않는다 — 서버가 더한 것을 그대로 덮는다.
		if (!NetParseDump(sHttpBody, tables, &userId, &revision))
			return NETRESULT_ERR_FORMAT;

		gNetUserId = userId;
		gNetRevision = revision;

		NetApplyDump(tables);

		sPurchaseState = NetPeekMetaStr(sHttpBody, "#purchase");

		CCLOG("Net: 결제 답 %s (revision=%lld)", sPurchaseState.c_str(), gNetRevision);

		return NETRESULT_OK;

	case NETREQ_LOGIN:
		//메타행만 온다. 표는 없다.
		gNetUserId = NetPeekMeta(sHttpBody, "#user");
		gNetRevision = NetPeekMeta(sHttpBody, "#revision");

		if (gNetUserId == 0) {
			CCLOG("Net: 로그인 답에 #user 가 없다");
			return NETRESULT_ERR_FORMAT;
		}

		//토큰이 실려 오면 그 뒤로는 이것만 보낸다. 없으면 예전처럼
		//게스트 열쇠로 간다 — 서버가 옛 판일 수 있다.
		sToken = NetPeekMetaStr(sHttpBody, "#token");
		sNeedRelogin = false;
		sLocalLogin = false;

		if (sToken.empty())
			CCLOG("Net: 로그인 답에 토큰이 없다. 게스트 열쇠로 계속한다");

		return NETRESULT_OK;

	case NETREQ_LOAD:
		if (!NetParseDump(sHttpBody, tables, &userId, &revision))
			return NETRESULT_ERR_FORMAT;
		sLocalLogin = false;

		gNetUserId = userId;
		gNetRevision = revision;

		//---- 못 보낸 것이 남아 있으면 그쪽이 최신이다 ----
		//
		//앱이 백그라운드에서 정리됐거나 저장을 못 보낸 채 꺼졌으면, 캐시에
		//서버가 모르는 판이 들어 있다. 그냥 서버 것을 덮으면 그 판이 사라진다.
		//
		//revision 은 서버 것을 쓴다. 그 값은 서버가 정하는 것이고, 다시 올릴
		//때 이 값으로 잠금을 맞춰야 받아들여진다. 그 사이 다른 기기가 저장
		//했다면 충돌로 거절당하고, 그건 이미 다루고 있다.
		if (NetTakeUnsentCache(userId, revision,&tables))
			return NETRESULT_OK;

		NetApplyDump(tables);

		//받은 것을 오프라인 캐시로 남긴다. 서버가 정답이고 이 파일은 사본이다.
		//다음에 서버에 못 붙으면 이것으로 계속 논다.
		if (!ServerWriteFile(SERVERDBFILE, sHttpBody))
			CCLOG("Net: 오프라인 캐시를 못 남겼다");
		else
			sCacheUnsent = false;

		return NETRESULT_OK;

	case NETREQ_SAVE:
  revision=NetPeekMeta(sHttpBody,"#revision");
  {const auto sent=NetPeekMeta(sNetBody,"#revision");if(sent<0||sent==LLONG_MAX||revision!=sent+1)return NETRESULT_ERR_FORMAT;}
  gNetRevision=revision;sSaveAttemptUncertain=false;sLocalLogin=false;return NETRESULT_OK;
	default:
		//저장이 받아들여졌다. revision 은 서버가 정한다.
		gNetRevision = NetPeekMeta(sHttpBody, "#revision");
		return NETRESULT_OK;
	}
}

//---- 두 갈래를 하나로 ----
//
// 구역 6은 어느 길로 가는지 몰라도 되게 한다.

static void ServerBegin(int reqType, const std::string& body)
{
	if (UsingServer())
		HttpBegin(reqType, body);
}

//답이 왔는지 본다. 아직이면 false 를 주고, 구역 6은 다음 프레임에 또 묻는다.
static bool ServerPoll(int reqType, int* out)
{
	if (!UsingServer()) {
		//임시 서버는 파일이라 그 자리에서 끝난다.
		switch (reqType) {
		case NETREQ_LOGIN:
			*out = ServerLogin();
			break;

		case NETREQ_LOAD:
			*out = ServerLoad();
			break;

		case NETREQ_SAVE:
			*out = ServerSave(sNetBody);
			break;

		default:
			*out = NETRESULT_ERR_NETWORK;
			break;
		}

		return true;
	}

	if (sHttpState != NETHTTP_DONE)
		return false;

	sHttpState = NETHTTP_IDLE;
	*out = NetTakeResponse(reqType);

	return true;
}

//=============================================================================
// 6. 클라이언트 API
//=============================================================================

static int sReq = NETREQ_NONE;		//지금 도는 요청
static bool NetSaveHasPendingRequest(){return sReq==NETREQ_SAVE||sSaveAttemptUncertain;}
static int sDelay = 0;				//남은 지연 프레임
static bool sSent = false;			//그 요청을 이미 띄웠는가
static int sLastReq = NETREQ_NONE;
static int sLastResult = NETRESULT_NONE;

//---- 부팅 ----
//로그인 다음에 로드를 해야 하는데, 진짜 서버에서는 둘 다 답을 기다린다.
//그 두 걸음을 여기서 센다.
enum {
	NETBOOT_NONE = 0,
	NETBOOT_TERMS,	//약관 판을 받아오고, 필요하면 사람의 동의를 기다린다
	NETBOOT_LOGIN,
	NETBOOT_LOAD,
	NETBOOT_DONE,
};

static int sBootStep = NETBOOT_NONE;
static int sBootResult = NETRESULT_NONE;
static int sLocalBootPending=0;

//---- 저장 재시도 ----
//보내려다 못 보낸 것을 얼마나 기다렸다 또 해볼지. 바로 다시 하면 서버가
//죽어 있을 때 매 프레임 두드린다.
static int sSaveWait = 0;

//서버에 세이브가 없다. 이 기기에 있던 것을 올린다.
//
//처음 서버에 붙는 기기가 여기로 온다. 그동안은 임시 서버가 serverdb.dat 으로
//처리하고 있었고, SaveGame() 은 옛 save.dat 을 더 이상 쓰지 않는다. 그래서
//지금까지 논 것은 그 파일에만 있다. 여기서 안 올리면 통째로 사라진다.
//
//형식이 같으므로 변환할 것이 없다. 그대로 올리면 된다.
static int NetBootMigrate(void)
{
	long long serverUser = gNetUserId;

	//주인을 안 따진다. 이 파일은 임시 서버가 쓴 것이라 그 안의 user_id 는
	//서버가 준 번호가 아니다. 그것을 견주면 자기 세이브를 자기가 버린다.
	if (LoadFromCache(0) != NETRESULT_OK)
		return NETRESULT_ERR_NOTFOUND;

	//번호는 이제 서버가 준다. 임시 서버가 시간과 난수로 지어낸 번호는 버린다.
	//이것을 안 고치면 저장할 때 서버가 "남의 세이브다"로 거절한다.
	gNetUserId = serverUser;

	//서버에는 아직 아무것도 없으므로 0에서 시작한다.
	gNetRevision = 0;

	CCLOG("NetBootstrap: 서버에 없다. 이 기기의 세이브를 올린다 (user=%lld)", gNetUserId);

	NetMarkDirty();
	NetFlush();

	return NETRESULT_OK;
}

//서버에 못 붙었다. 오프라인 캐시로 시작해 본다.
static int NetBootFallback(int result)
{
	if(SocialAuth::session)return result;
	//"없다"는 못 붙은 것이 아니라 서버가 제대로 답한 것이다. 그때는 이
	//기기에 있던 것을 올리는 쪽으로 간다.
	if (result == NETRESULT_ERR_NOTFOUND)
		return NetBootMigrate();
	sLocalLogin=true;

	//로그인이 됐으면 그 계정 것인지 따진다. 로그인부터 실패했으면 따질
	//기준이 없으므로 캐시를 그대로 믿는다.
	if (LoadFromCache(gNetUserId) != NETRESULT_OK)
		return result;

	CCLOG("NetBootstrap: 서버에 못 붙었다. 오프라인 캐시로 시작한다 (revision=%lld)",
		gNetRevision);

	return NETRESULT_OK;
}

static bool sDirty = false;			//올릴 변경이 쌓여 있는지
static int sHold = 0;				//묶어 보내려고 기다리는 프레임
static int sDirtyAge = 0;			//처음 변경이 생긴 뒤 지난 프레임
static int sTurnHeld = 0;			//판이 끝나길 기다린 프레임

//---- 충돌 복구 ----
//저장이 거절되면 서버 것을 다시 받아야 한다. 그 일을 여기서 기억한다.
static bool sNeedReload = false;	//충돌 때문에 다시 받아야 한다
static int sReloadTry = 0;			//다시 받기를 몇 번 실패했나
static int sReloadWait = 0;			//다음 시도까지 남은 프레임
static bool sConflictNotice = false;	//사용자에게 아직 안 알렸다
static int sConflictShow = 0;		//구석에 문구를 띄울 남은 프레임

//다시 받기가 계속 실패할 때 얼마나 기다렸다 또 해볼지.
//바로 다시 하면 서버가 죽어 있을 때 매 프레임 두드린다.
enum {
	NETRELOAD_WAIT = 60 * 3,	//3초
	NETRELOAD_MAXTRY = 5,
	NETCONFLICT_SHOWFRAME = 60 * 6,	//문구를 6초쯤 띄운다
};

void NetPrepareWritableDirectory(void)
{
#ifdef GAMEDEBUG
	auto setAccountDirectory = [](const char* path) {
		if (!path || !*path) return;
		std::string directory(path);
		if (directory.back() != '/' && directory.back() != '\\') directory += '/';
		auto* files = FileUtils::getInstance();
		// UserDefault cannot create its XML file inside a missing directory.
		// Keep the selected account path even on failure; never fall back to
		// another account's saves just because this path is unavailable.
		if (!files->isDirectoryExist(directory) && !files->createDirectory(directory))
			CCLOG("Account writable directory is unavailable");
		files->setWritablePath(directory);
	};
	setAccountDirectory(getenv("CS_QA_ACCOUNT_PATH"));
	if(getenv("CS_SOCIAL_REVIEW"))setAccountDirectory(getenv("CS_SOCIAL_ACCOUNT_PATH"));
#endif
	// The ordinary platform directory can also be absent on a fresh install.
	auto* files = FileUtils::getInstance();
	const std::string directory = files->getWritablePath();
	if (!directory.empty() && !files->isDirectoryExist(directory))
		files->createDirectory(directory);
}

void NetInit(void)
{
	NetPrepareWritableDirectory();
	sReq = NETREQ_NONE;
	sDelay = 0;
	sSent = false;
	sLastReq = NETREQ_NONE;
	sLastResult = NETRESULT_NONE;
	sBootStep = NETBOOT_NONE;
 sLocalBootPending=0;sLocalLogin=false;
	sBootResult = NETRESULT_NONE;
	sSaveWait = 0;

	//토큰은 켤 때마다 로그인해서 새로 받는다. 남겨둘 이유가 없다.
	sToken.clear();
	sNeedRelogin = false;

	//약관은 파일에 남아 있으므로 여기서는 이번 판의 상태만 비운다.
	sTermsNow = 0;
	sTermsWaiting = false;
	sTermsSent = false;

	//도는 요청이 있으면 그 답을 버린다. 번호가 바뀌면 콜백이 스스로 물러난다.
	sHttpGen++;
	sHttpState = NETHTTP_IDLE;

	//받는 데 오래 걸리면 포기한다. HttpClient 는 하나짜리라 이 값이
	//콘텐츠 갱신에도 같이 걸린다. 기본값보다 짧지 않으므로 그쪽은 손해가 없다.
	network::HttpClient::getInstance()->setTimeoutForConnect(NET_TIMEOUT_SEC);
	network::HttpClient::getInstance()->setTimeoutForRead(NET_TIMEOUT_SEC);
	sDirty = false;
	sHold = 0;
	sDirtyAge = 0;
	sNeedReload = false;
	sReloadTry = 0;
	sReloadWait = 0;
	sConflictNotice = false;
	sConflictShow = 0;
	sNetBody.clear();
 sSaveAttemptNonce={};sSaveAttemptUncertain=false;

	//gNetTimeOffset 은 일부러 안 지운다. 한 번 서버와 맞춘 시각은 통신 상태와
	//무관하게 계속 맞다. 여기서 0으로 되돌리면 재연결 사이에 시각이 기기
	//시계로 튀었다가 다시 돌아온다. 그 사이에 일일 초기화가 걸리면 곤란하다.
}

bool NetIsBusy(void)
{
	return sReq != NETREQ_NONE;
}

int NetLastRequest(void)
{
	return sLastReq;
}

int NetLastResult(void)
{
	return sLastResult;
}

//요청 하나를 띄운다. 답은 NETDELAY_MIN~MAX 프레임 뒤에 온다.
bool NetRequest(int reqType)
{
 if(reqType==NETREQ_LOGIN)Funnel::Mark(Funnel::LoginBegin);
 if(reqType==NETREQ_SAVE&&!GameSaveAllowed())return false;
	if(Mailbox::claimInFlight()&&(reqType==NETREQ_SAVE||reqType==NETREQ_PURCHASE))return false;
	if(AsyncSiege::walletInFlight()&&(reqType==NETREQ_SAVE||reqType==NETREQ_PURCHASE))return false;
	if (sReq != NETREQ_NONE)
		return false;

	//보낼 것을 지금 만들어 둔다. 답이 올 때까지 robin이 바뀔 수 있으므로
	//전송 시점의 값을 찍어 두어야 한다. 진짜 서버도 이렇게 동작한다.
	if (reqType == NETREQ_SAVE){
  if(UsingServer()&&!sSaveAttemptUncertain){for(auto& byte:sSaveAttemptNonce)byte=(unsigned char)rd();}
		NetBuildDump(sNetBody);
 }

	sReq = reqType;
	sSent = false;
	sLastResult = NETRESULT_NONE;
 if(reqType==NETREQ_SAVE&&UsingServer()&&GameSaveAllowed()&&!NetWriteUnsentCache(sNetBody))CCLOG("NetRequest: cannot checkpoint outgoing cloud save receipt");

	//지연은 "기다림을 견디는 코드"를 미리 만들려고 넣은 흉내다. 진짜 서버가
	//붙으면 진짜로 기다리게 되므로 흉내를 얹을 이유가 없다.
	sDelay = UsingServer() ? 0
		: NETDELAY_MIN + Random(NETDELAY_MAX - NETDELAY_MIN + 1);

	return true;
}

void NetMarkDirty(void)
{
	//처음 더러워진 시점만 기록한다. 이어지는 호출로 나이를 되돌리면
	//아래 상한이 영영 안 걸린다.
	if (sDirty == false)
		sDirtyAge = 0;

	sDirty = true;
	sHold = NETSAVE_HOLDFRAME;
}

//앱이 화면 밖으로 나간다. 돌아오지 못할 수도 있다.
//
//여기서 안 남기면 마지막 몇 초가 날아간다. SaveGame() 은 파일을 안 쓰고
//"보낼 것이 생겼다"고 표시만 하며, 실제 전송은 NetUpdate() 가 한다. 그런데
//백그라운드로 가면 메인 루프가 멎어 NetUpdate() 가 안 돈다.
//
//그래서 여기서 직접 남긴다. 보내지는 못하니 "아직 못 보냈다"고 표시해
//캐시에 둔다. 다음 부팅이 그것을 보고 서버 것 대신 이쪽을 쓴 다음 올린다.
//
//돌아오는 경우도 있다. 그때를 위해 묶기를 풀어 두면 바로 나간다.
bool NetCheckpoint(void)
{
	if(!GameSaveAllowed())return false; // Presentation/review worlds cannot write account state.
	std::string body;

	if (sDirty == false)
		return true;

	NetBuildDump(body);
	const bool saved=NetWriteUnsentCache(body);
	NetFlush();
	return saved;
}

bool NetJourneyCheckpointWindowReview(const std::string& staleJournal)
{
#ifndef GAMEDEBUG
 return false;
#else
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(UsingServer()||NetIsBusy()||!account||std::string(account).find("/output/growth-journey/")==std::string::npos)return false;
 const std::string current(robin.journeyChallenge);if(current.empty()||staleJournal==current||staleJournal.size()>=sizeof(robin.journeyChallenge))return false;
 std::snprintf(robin.journeyChallenge,sizeof(robin.journeyChallenge),"%s",staleJournal.c_str());
 std::string oldRequest;NetBuildDump(oldRequest);
 std::snprintf(robin.journeyChallenge,sizeof(robin.journeyChallenge),"%s",current.c_str());
 NetMarkDirty();if(!NetCheckpoint()||ServerSave(oldRequest)!=NETRESULT_OK)return false;
 // Inspect the file before NetUpdate acknowledgement repair can run.
 std::string saved;NetTableMap tables;long long user=0,revision=0;
 if(!ServerReadFile(SERVERDBFILE,saved)||!NetParseDump(saved,tables,&user,&revision))return false;
 auto found=tables.find("player_flag");if(found==tables.end())return false;
 const auto& flags=found->second;const int kind=ColIdx(flags,"flag_kind"),index=ColIdx(flags,"flag_idx"),value=ColIdx(flags,"value");
 std::string journal(current.size(),'\0');
 for(const auto& row:flags.rows)if(RowNum(row,kind,-1)==22){const int n=(int)RowNum(row,index,-1);if(n<0||n>=(int)journal.size())return false;journal[n]=(char)RowNum(row,value,0);}
 return journal==current;
#endif
}

void NetSuspend(void)
{
 Funnel::Flush();
 EarlyProgressionFlush(); // Persist partial minutes without sending a save every second.
	if(!sDirty)return;
	if (NetCheckpoint())
		CCLOG("NetSuspend: 못 보낸 판을 캐시에 남겼다");
	else
		CCLOG("NetSuspend: 캐시를 못 남겼다");
}

void NetFlush(void)
{
	sHold = 0;

	//판 묶기도 푼다. 이 함수는 "지금 당장 보내라"는 뜻이라, 판이 도는
	//중이라는 이유로 미루면 부르는 쪽의 뜻을 어기는 것이 된다.
	sTurnHeld = NETSAVE_TURNHOLDMAX;
}

void NetUpdate(void)
{
 Funnel::Tick();
 // Allow a rendered status frame between account and local save I/O.
 if(sLocalBootPending){
  if(sLocalBootPending==1){sBootResult=ServerLogin();sLocalBootPending=2;sBootStep=NETBOOT_LOAD;}
  else {if(sBootResult==NETRESULT_OK)sBootResult=ServerLoad();sLocalBootPending=0;sBootStep=NETBOOT_DONE;}
  return;
 }


	//---- 도는 요청 진행 ----
	if (sReq != NETREQ_NONE) {
		if (sDelay > 0) {
			sDelay--;
			return;
		}

		//지연이 다 됐다. 여기가 "서버에 닿는" 순간이다.
		if (!sSent) {
			ServerBegin(sReq, sNetBody);
			sSent = true;
		}

		//진짜 서버면 답이 몇 프레임 뒤에 온다. 그동안 게임은 계속 돈다.
		if (!ServerPoll(sReq, &sLastResult))
			return;


		sSent = false;
		sLastReq = sReq;
		sReq = NETREQ_NONE;

		//---- 저장이 거절됐다 ----
		//
		//다른 기기가 먼저 저장했다는 뜻이다. 이쪽이 들고 있는 revision 이
		//낡았으므로, 그냥 두면 다음 저장도 또 거절당한다. 영영 안 맞는다.
		//
		//서버 것을 다시 받아 덮는 수밖에 없다. 먼저 저장한 쪽을 남기기로
		//정했으니, 이 기기에서 마지막 저장 뒤에 한 일은 사라진다.
		if (sLastResult == NETRESULT_ERR_CONFLICT) {
			CCLOG("NetUpdate: 저장이 거절됐다(다른 기기가 먼저 저장). 서버 것을 받는다");

			sNeedReload = true;
			sReloadTry = 0;
			sReloadWait = 0;

			//보내려고 쌓아둔 것은 버린다. 서버가 안 받은 것이므로 다시
			//보내봐야 또 거절당하고, 곧 서버 것으로 덮일 값이다.
			sDirty = false;
			sHold = 0;
			sDirtyAge = 0;
		}

		//---- 토큰이 거절당했다 ----
		//
		//기다린다고 나아지지 않는다. 로그인부터 다시 해서 새 토큰을 받아야
		//풀린다. 로그인 자체가 거절당한 것(차단된 계정 등)은 여기가 아니다.
		if (sLastResult == NETRESULT_ERR_AUTH && sLastReq != NETREQ_LOGIN) {
			CCLOG("NetUpdate: 토큰이 거절당했다. 다시 로그인한다");

			sToken.clear();
			sNeedRelogin = true;
			sSaveWait = 0;
		}

		//다시 로그인이 됐다. 밀어둔 것을 곧바로 보낸다.
		if (sLastReq == NETREQ_LOGIN && sLastResult == NETRESULT_OK)
			sSaveWait = 0;

		//---- 저장을 못 보냈다 ----
		//
		//충돌은 여기가 아니다. 그건 서버가 제대로 답한 것이고 위에서 다뤘다.
		//여기는 못 붙었거나 서버가 잘못된 경우다.
		//
		//SaveGame() 은 더 이상 파일을 쓰지 않는다(Func_System.cpp). 그래서
		//여기서 남기지 않으면 오프라인에서 논 판이 통째로 사라진다.
		if (sLastReq == NETREQ_SAVE) {
			if (sLastResult == NETRESULT_OK) {
				sSaveWait = 0;

				//서버가 받아줬다. 캐시의 "못 보냈다" 표시를 지운다.
				//
				//안 지우면 다음 부팅이 이 캐시를 최신으로 알고 또 올린다.
				//그 사이 다른 기기가 논 것이 있으면 그것을 덮는다.
				//
				//표시가 붙어 있을 때만 쓴다. 저장이 잘 되는 동안에는 캐시를
				//건드릴 이유가 없다 — 매번 쓰면 판마다 파일을 쓰게 된다.
				if (sCacheUnsent) {
					// The acknowledgement owns a newer revision than sNetBody.
					// A suspend may also have cached rewards earned after that request.
					// Never replace either with the old request snapshot.
					std::string current;NetBuildDump(current);
					if(sDirty){NetWriteUnsentCache(current);NetFlush();}
					else if(ServerWriteFile(SERVERDBFILE,current)){
						sCacheUnsent=false;
						CCLOG("NetUpdate: saved current acknowledged revision in cache");
					}
				}
			}
			else if (sLastResult != NETRESULT_ERR_CONFLICT) {
    if(UsingServer())sSaveAttemptUncertain=true;
				std::string current;NetBuildDump(current);
				if (NetWriteUnsentCache(current))
					CCLOG("NetUpdate: 저장을 못 보냈다. 캐시에 남긴다");
				else
					CCLOG("NetUpdate: 저장도 캐시도 못 했다");

				//다시 보낸다. 보낼 것은 그때 새로 만든다(NetRequest 가 한다).
				//지금 몸통을 그대로 아껴두는 것보다 그 시점의 robin 이 맞다.
				sDirty = true;
				sDirtyAge = 0;
				sSaveWait = NETSAVE_RETRYWAIT;
			}
		}

		//---- 충돌 뒤 다시 받기가 끝났다 ----
		if (sNeedReload && sLastReq == NETREQ_LOAD) {
			if (sLastResult == NETRESULT_OK ||
				sLastResult == NETRESULT_ERR_NOTFOUND) {
				//받아서 덮었다. robin 이 서버 것으로 바뀌었다.
				sNeedReload = false;
				sConflictNotice = true;
				sConflictShow = NETCONFLICT_SHOWFRAME;

				//방금 덮은 것을 도로 올리면 안 된다. 서버와 같은 값이다.
				sDirty = false;
				sHold = 0;
				sDirtyAge = 0;

				CCLOG("NetUpdate: 서버 것으로 되돌렸다 (revision=%lld)", gNetRevision);
			}
			else {
				//못 받았다. 잠시 뒤 다시 해본다. 바로 또 하면 서버가 죽어
				//있을 때 매 프레임 두드린다.
				sReloadTry++;
				sReloadWait = NETRELOAD_WAIT;

				if (sReloadTry >= NETRELOAD_MAXTRY) {
					//그만 둔다. 다음에 저장할 일이 생기면 또 거절당하고
					//여기로 돌아온다. 그때 다시 해보면 된다.
					sNeedReload = false;
					CCLOG("NetUpdate: 서버 것을 %d번 못 받았다. 나중에 다시 한다",
						sReloadTry);
				}
			}
		}

		//---- 부팅 한 걸음 ----
		//약관 -> 로그인 -> 로드. 셋이 다 끝나야 게임이 뜬다.
		if (sBootStep == NETBOOT_TERMS && sLastReq == NETREQ_TERMS) {
			if (sLastResult == NETRESULT_OK && sTermsAgreed < sTermsNow) {
				//새 약관이다. 사람이 동의할 때까지 여기서 멈춘다.
				//NetAgreeTerms() 가 불리면 이어진다.
				CCLOG("NetUpdate: 약관 %lld 판 동의가 필요하다 (가진 것 %lld)",
					sTermsNow, sTermsAgreed);

				sTermsWaiting = true;
				return;
			}

			//못 받았거나, 이미 동의한 판이다.
			//
			//못 받았는데 예전 동의가 있으면 그냥 간다. 지하철에서 신호가
			//끊겼다고 게임을 못 하게 할 이유가 없다. 그런데 동의가 아예
			//없으면 계정을 만들 수 없으므로 여기서 멈춘다.
			if (sLastResult != NETRESULT_OK && sTermsAgreed <= 0) {
				CCLOG("NetUpdate: 약관을 못 받았고 동의한 적도 없다. 계정을 못 만든다");

				sBootResult = sLastResult;
				sBootStep = NETBOOT_DONE;
				return;
			}

			#if NET_FORCE_LOGIN_CHOICE_TEST
			//로그인 선택 UI 테스트 중에는 저장된 동의가 있어도 여기서 멈춘다.
			sLoginChoiceWaiting = true;
			#else
			sBootStep = NETBOOT_LOGIN;
			NetRequest(NETREQ_LOGIN);
			#endif
			return;
		}

		if (sBootStep == NETBOOT_LOGIN && sLastReq == NETREQ_LOGIN) {
			if (sLastResult == NETRESULT_OK) {
				sBootStep = NETBOOT_LOAD;
				NetRequest(NETREQ_LOAD);
			}
			else {
				sBootResult = NetBootFallback(sLastResult);
				sBootStep = NETBOOT_DONE;
			}
		}
		else if (sBootStep == NETBOOT_LOAD && sLastReq == NETREQ_LOAD) {
			if(SocialAuth::session&&sLastResult!=NETRESULT_OK&&sLastResult!=NETRESULT_ERR_NOTFOUND){SocialAuth::message=u8"계정 데이터를 받지 못했습니다. 다시 로그인해 주세요.";sLoginChoiceWaiting=true;sBootStep=NETBOOT_NONE;sBootResult=NETRESULT_NONE;return;}
			sBootResult = (sLastResult == NETRESULT_OK)
				? NETRESULT_OK : NetBootFallback(sLastResult);
			sBootStep = NETBOOT_DONE;
		}

		return;
	}

	//---- 받아둔 동의를 아직 안 남겼다 ----
	//
	//부팅이 끝나고 한가할 때 보낸다. 게임 시작을 여기서 늦출 이유가 없다.
	//토큰이 있어야 보낼 수 있으므로 로그인 뒤다.
	if (!sTermsSent && !sTermsBody.empty() && !sToken.empty() &&
		sBootStep == NETBOOT_DONE) {
		NetRequest(NETREQ_CONSENT);
		return;
	}

	//---- 새 토큰을 받아야 한다 ----
	//
	//저장이든 재로드든, 자격증명이 없으면 어차피 거절당한다. 로그인이
	//먼저다. 실패하면 잠시 쉬었다 또 해본다 — 서버가 죽어 있을 때
	//매 프레임 두드리지 않으려는 것이다.
	if (sNeedRelogin) {
		if(SocialAuth::session)return;
		if (sSaveWait > 0) {
			sSaveWait--;
			return;
		}

		sSaveWait = NETSAVE_RETRYWAIT;
		NetRequest(NETREQ_LOGIN);
		return;
	}

	//---- 충돌 때문에 다시 받아야 한다 ----
	//저장보다 먼저 한다. 낡은 revision 으로 또 보내봐야 거절만 당한다.
	if (sNeedReload) {
		if (sReloadWait > 0) {
			sReloadWait--;
			return;
		}

		NetRequest(NETREQ_LOAD);
		return;
	}

	//---- 쌓인 저장 내보내기 ----
	if (sDirty == false)
		return;

	//못 보내서 다시 해보는 중이면 기다린다.
	if (sSaveWait > 0) {
		sSaveWait--;
		return;
	}

	sDirtyAge++;

	//---- 판이 도는 중이면 기다린다 ----
	//
	//공격은 하트를 내고 시작해서 여러 프레임에 걸쳐 결과가 쌓인다. 그
	//중간을 서버에 남기면 "값은 치렀는데 결과는 없는" 상태가 저장된다.
	//거기서 앱이 죽으면 그게 그대로 정답이 된다.
	//
	//판이 끝날 때까지 안 보내면, 죽더라도 마지막으로 저장된 것은 판이
	//시작하기 전이다. 하트도 안 나갔고 결과도 없다. 앞뒤가 맞는다.
	//
	//상한을 두는 이유. 판이 어딘가에서 멎으면 영영 못 보낸다. 그때는
	//묶기를 포기한다 — 앞뒤가 안 맞더라도 안 보내는 것보다 낫다.
	if (NetTurnHolding()) {
		sTurnHeld++;

		if (sTurnHeld < NETSAVE_TURNHOLDMAX)
			return;
	}
	else {
		sTurnHeld = 0;
	}

	//잠잠해지길 기다린다. 다만 계속 시끄러우면(전투 중 SaveGame()이 연달아
	//불리는 경우) 영영 못 보내므로 상한을 둔다.
	if (sHold > 0 && sDirtyAge < NETSAVE_MAXHOLDFRAME) {
		sHold--;
		return;
	}

	if (NetRequest(NETREQ_SAVE)) {
		sDirty = false;
		sDirtyAge = 0;
		sTurnHeld = 0;
	}
}

//판이 도는 중인가.
//
//attackSequence 가 ATTACKSEQUENCE_READY 면 아무 판도 안 돌고 있다는 뜻이다.
//부르는 쪽들이 이미 이 값으로 "시작됐는가"를 판단한다(Func_Map.cpp,
//Func_Input.cpp 의 AVK_ATTACK). 같은 값을 여기서도 본다.
bool NetTurnHolding(void)
{
	return attackSequence != ATTACKSEQUENCE_READY;
}

//부팅을 띄운다. 곧바로 돌아온다.
//
//임시 서버(NET_SERVER_URL 이 비었을 때)는 파일이라 그 자리에서 끝난다.
//예전과 똑같이 동작한다. 진짜 서버면 로그인과 로드가 각각 답을 기다리므로
//NetBootstrapPoll() 이 NETRESULT_NONE 을 주는 동안 부르는 쪽이 기다려야 한다.
void NetBootstrapBegin(void)
{
	NetInit();
	sLoginChoiceWaiting = false;

	//---- 로그인을 통째로 건너뛴다 ----
	//
	//약관도 로그인 선택도 안 거치고 곧장 게임으로 간다. 서버를 안 쓸
	//때(NET_SERVER_URL 이 빈 문자열) 가는 길과 같은 길이므로, 여기서
	//따로 만드는 것은 없다. 아래 블록을 그대로 타게만 한다.
	//
	//NetLoadTerms() 는 그대로 부른다. 이미 받아둔 동의를 잊으면 나중에
	//이 줄을 0 으로 되돌렸을 때 사람에게 또 묻게 된다.
	#if NET_SKIP_LOGIN || (defined(CS_OFFLINE_TEST) && CS_OFFLINE_TEST)
	if(!UsingServer()){
	NetLoadTerms();

	sBootResult = ServerLogin();

	if (sBootResult == NETRESULT_OK)
		sBootResult = ServerLoad();

	//못 읽었어도 멈추지 않는다. Core::Run() 이 이 값을 보고 예전
	//save.dat 을 옮기거나 새 판을 만든다.
	sBootStep = NETBOOT_DONE;
	CCLOG("NetBootstrapBegin: 로그인을 건너뛰고 바로 시작한다 (result=%d)",
		sBootResult);
	return;
	}
	#endif

	if (!UsingServer()) {
		sBootResult = ServerLogin();

		if (sBootResult == NETRESULT_OK)
			sBootResult = ServerLoad();

		sBootStep = NETBOOT_DONE;
		return;
	}

	sBootResult = NETRESULT_NONE;

	//이 기기가 예전에 동의한 것이 있으면 읽어둔다. 건너뛰는 중이라도
	//받아둔 동의는 서버에 남겨야 한다.
	NetLoadTerms();

#if NET_SKIP_TERMS
	//약관 화면이 아직 없다. 그대로 두면 여기서 멈춰 검은 화면이 된다.
	//NetConfig.h 의 그 줄을 0 으로 되돌리면 아래 원래 길로 간다.
	sBootStep = NETBOOT_LOGIN;
	NetRequest(NETREQ_LOGIN);
#else
	//약관부터다. 계정을 만들기 전에 동의를 받아야 한다 — 게스트 계정도
	//기기가 만든 UUID 를 서버에 남기는 것이라 개인정보 처리에 해당한다.
	sBootStep = NETBOOT_TERMS;
	NetRequest(NETREQ_TERMS);
#endif
}

//동의를 받았다. 남기고 부팅을 잇는다.
void NetAgreeTerms(bool ageOk, bool marketing, bool marketingNight)
{
	char buf[128];

	if (sTermsNow <= 0)
		return;

	sprintf(buf, "#terms\t%lld\n#age_ok\t%d\n#marketing\t%d\n#marketing_night\t%d\n",
		sTermsNow, ageOk ? 1 : 0, marketing ? 1 : 0, marketingNight ? 1 : 0);

	sTermsBody = buf;
	sTermsAgreed = sTermsNow;
	sTermsSent = false;

	//파일에 먼저 남긴다. 여기서 앱이 죽어도 다시 묻지 않기 위해서다.
	//서버에 남기는 것은 로그인 뒤라야 하므로(user_id 가 그때 생긴다)
	//그때까지 이 파일이 유일한 기록이다.
	if (!ServerWriteFile(NET_TERMSFILE, sTermsBody))
		CCLOG("NetAgreeTerms: 동의를 못 남겼다. 다음에 다시 묻게 된다");

	sTermsWaiting = false;
 Funnel::Mark(Funnel::TermsAccepted);

	if (sBootStep == NETBOOT_TERMS) {
		//계정을 만들기 전에 어떤 로그인 방식을 쓸지 타이틀 화면에서 고른다.
		//선택 전에는 게스트 키도 서버로 보내지 않는다.
		sLoginChoiceWaiting = true;
	}
}

bool NetLoginChoicePending(void)
{
	return sLoginChoiceWaiting;
}
namespace {
int rememberedGuestLogin=-1;
std::string LoginResumePath(){
 if(const char* review=getenv("CS_CASTLE_REVIEW_PATH"))return std::string(review)+"title-login-resume.dat";
 return ServerPath("login-resume.dat");
}
}
bool NetHasRememberedGuestLogin(){
 if(rememberedGuestLogin<0){
  rememberedGuestLogin=0;FILE* f=fopen(LoginResumePath().c_str(),"rb");
  if(f){char data[32]={};const size_t n=fread(data,1,sizeof(data),f);fclose(f);
   rememberedGuestLogin=n==8 && !memcmp(data,"guest-v1",8);}
 }
 return rememberedGuestLogin==1;
}
bool NetRememberGuestLogin(){
 bool ok=false;
 if(getenv("CS_CASTLE_REVIEW_PATH")){
  FILE* f=fopen(LoginResumePath().c_str(),"wb");if(f){ok=fwrite("guest-v1",1,8,f)==8;fclose(f);}
 }else ok=ServerWriteFile("login-resume.dat","guest-v1");
 if(ok)rememberedGuestLogin=1;
 return ok;
}
bool NetLoginProviderAvailable(int provider){
 return provider==LOGIN_GUEST||SocialAuth::available(provider);
}

bool NetChooseLogin(int provider)
{
 if(!NetLoginProviderAvailable(provider))return false;
 if(provider!=LOGIN_GUEST)return SocialAuth::start(provider);
 SocialAuth::message.clear();
 SocialAuth::session=false;SocialAuth::profileName.clear();SocialAuth::profileProvider.clear();SocialAuth::profilePicture.clear();
 if(!UsingServer()){
  profileImg[0]=Random(16);sLoginChoiceWaiting=false;sTermsWaiting=false;
  sLocalLogin=true;sLocalBootPending=1;sBootResult=NETRESULT_NONE;sBootStep=NETBOOT_LOGIN;return true;
 }
 if(!sLoginChoiceWaiting||sTermsWaiting)return false;
 if(!NetRequest(NETREQ_LOGIN))return false;
 sLocalLogin=false;sLoginChoiceWaiting=false;sBootStep=NETBOOT_LOGIN;return true;
}

int NetBootstrapPoll(void)
{
	return sBootStep == NETBOOT_DONE ? sBootResult : NETRESULT_NONE;
}
bool NetLoginUsesLocalData(void){return sLocalLogin||!UsingServer();}
NetLoginDisplayStage NetLoginDisplayState(void)
{
 if(sBootStep==NETBOOT_DONE)return NET_LOGIN_FINISHED;
 if(sBootStep==NETBOOT_LOAD)return NET_LOGIN_DATA;
 if(sBootStep==NETBOOT_LOGIN)return NET_LOGIN_ACCOUNT;
 return NET_LOGIN_CONNECT;
}

//통신 중이라는 표시. 지연이 눈에 보여야 "기다리는 화면"을 만들 생각을 한다.
void NetIndicatorDraw(void)
{
	float w = 56 * _2X;
	float h = 14 * _2X;
	float x = DX - w - 4 * _2X;
	float y = DY - 4 * _2X;
	int dot;

	//---- 충돌로 되돌렸다는 알림 ----
	//진행이 사라진 것이라 조용히 넘기면 안 된다. 잠시 띄운다.
	//게임 쪽에서 제대로 된 팝업을 붙이면 NetTakeConflictNotice()로 가져가고
	//여기는 안 뜬다.
	if (sConflictShow > 0) {
		float bw = 200 * _2X;
		float bh = 16 * _2X;
		float bx = DX / 2 - bw / 2;
		float by = DY - 24 * _2X;

		sConflictShow--;

		SetAlpha(26);
		MemRect(bx, by, bw, bh, COLOR_BLACK);
		SetAlpha(32);

		SetFontColor(COLOR_WHITE);
		CenterText(TEXT_NET_CONFLICT, DX / 2, by - 3 * _2X, 1.0f);
		SetFontColor(COLOR_WHITE);
	}

	if (drawHandle==MD_TITLE && !getenv("CS_DEBUG_CONTROLS"))return;
	if (sReq == NETREQ_NONE)
		return;

	SetAlpha(24);
	MemRect(x, y, w, h, COLOR_BLACK);
	SetAlpha(32);

	//점 세 개가 도는 것으로 "가는 중"을 보여준다.
	dot = (frame / 10) % 4;

	SetFontColor(COLOR_WHITE);

	memset(&tempStr, 0, sizeof(tempStr));
	sprintf(tempStr, "%s%.*s", sReq == NETREQ_SAVE ? "SAVE" : "NET", dot, "...");

	DrawTextStrSystem(tempStr, x + 4 * _2X, y - 2 * _2X, 1.0f, LEFT, false);
	SetFontColor(COLOR_WHITE);
}

/* 받아 둔 히어로 상태이상을 지금 ao[] 에 얹는다.
 *
 * 히어로를 다 세운 뒤(LoadHeroObj) 한 번만 부른다. 두 번 얹으면 안 되므로
 * 얹고 나서 표시를 내린다. */
void NetApplyHeroEffects(void)
{
	int i, j;

	if (!gHeroEffectLoaded)
		return;

	for (i = 0; i < TOTALPLAYER; i++) {
		for (j = 0; j < TOTALDEBUF; j++) {
			if (gHeroEffect[i][j].frame == 0)
				continue;

			ao[PLAYER + i].debuf[j] = gHeroEffect[i][j].frame;
			ao[PLAYER + i].debufOwner[j] = (unsigned char)gHeroEffect[i][j].owner;
			ao[PLAYER + i].debufRemainTurn[j] = (unsigned char)gHeroEffect[i][j].turn;
		}
	}

	gHeroEffectLoaded = false;
}
#include "MailboxProtocol.inc"
#include "SocialAuthProtocol.inc"
#include "NicknameProtocol.inc"
#include "FunnelProtocol.inc"

#include "AsyncSiegeProtocol.inc"
#include "SocialHubProtocol.inc"
