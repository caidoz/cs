#pragma once
#include "Core.h"
#include "Func.h"
#include "Text.h"
#include "Data.h"
#include "Config/ShopConfig.h"
#include "EncounterLoot.h"
#include "RewardRevealLayout.h"
#include "Data/MergeTreeData.h"
#include <algorithm>
#include <vector>

#include <memory>
bool CrewChestAvailable(int crew){
 CrewChestUnlock::migrate(robin.crewChestUnlock);
 return CrewChestUnlock::castleAllows(robin.crewChestUnlock,crew,robin.castle)&&MergeCrewAvailable(crew);
}
int GetRewardBoxIndex(int boxDetail)
{
	switch (boxDetail)
	{
	case BOX_REWARD0:		return 0;
	case BOX_REWARD1:		return 1;
	case BOX_REWARD2:		return 2;
	case BOX_REWARD3:		return 3;
	case BOX_REWARD4:		return 4;
	case BOX_REWARD5:		return 5;
	case BOX_REWARD6:		return 6;
	case BOX_REWARD7:		return 7;
	case BOX_PAID0:			return 2;
	case BOX_PAID1:			return 3;
	case BOX_PAID2:			return 4;
	case BOX_PAID3:			return 5;
	case BOX_PAID4:			return 6;
	case BOX_PAID5:			return 7;
	}

	return -1;
}

int BoxRandomRange(int minValue, int maxValue)
{
	if (maxValue <= minValue)
		return minValue;

	return minValue +
		Random(maxValue - minValue + 1);
}

int RollBoxGrade(
	const int gradeRate[BOX_GRADE_COUNT],
	int* highGradeMissCount)
{
	int weight[BOX_GRADE_COUNT];

	for (int i = 0;
		i < BOX_GRADE_COUNT;
		i++)
	{
		weight[i] =
			gradeRate[i];
	}

	//----------------------------------------------------
	// 30번 연속으로 5성 이상이 나오지 않은 경우
	//----------------------------------------------------
	if (*highGradeMissCount >= 30)
	{
		int pityBonus =
			*highGradeMissCount - 29;

		//------------------------------------------------
		// 5성 가중치만 증가
		//------------------------------------------------
		weight[4] += pityBonus;
	}

	int totalWeight = 0;

	for (int i = 0;
		i < BOX_GRADE_COUNT;
		i++)
	{
		totalWeight +=
			weight[i];
	}

	if (totalWeight <= 0)
		return GRADE_NORMAL;

	int randomValue =
		Random(totalWeight);

	int selectedGrade =
		0;

	for (int i = 0;
		i < BOX_GRADE_COUNT;
		i++)
	{
		if (randomValue <
			weight[i])
		{
			selectedGrade =
				i;

			break;
		}

		randomValue -=
			weight[i];
	}

	//----------------------------------------------------
	// 5성 이상이면 천장 초기화
	//----------------------------------------------------
	if (selectedGrade >= 4)
	{
		*highGradeMissCount =
			0;
	}
	else
	{
		(*highGradeMissCount)++;
	}

	//----------------------------------------------------
	// GRADE_NORMAL이 0이고 등급이 연속이라는 전제
	//----------------------------------------------------
	return GRADE_NORMAL +
		selectedGrade;
}

bool IsDuplicateBoxCard(
	int cardCount,
	int type,
	int detail)
{
	for (int i = 0; i < cardCount; i++)
	{
		if (boxCardItem[0][i].type == type &&
			boxCardItem[0][i].detail == detail)
		{
			return true;
		}
	}

	return false;
}

static int BoxEquipmentHero(){
 int owned[3],count=0;for(int h=0;h<3;++h)if(IsGetHero(h))owned[count++]=h;
 return count>1?owned[Random(count)]:ROBIN;
}
int MakeBoxEquipType()
{
	static const int equipType[6] =
	{
		ITEM_SWORD,
		ITEM_HELM,
		ITEM_ARMOR,
		ITEM_GUNTLET,
		ITEM_KILT,
		ITEM_GREAVES
	};

	return equipType[Random(6)]+BoxEquipmentHero();
}
//--------------------------------------------------------
// 지정한 별 개수에 해당하는 detail 중 무작위 선택
//
// detailCount는 해당 itemType의 전체 종류 개수
//--------------------------------------------------------
static int GetRandomBoxDetailByStar(
	int itemType,
	int itemGrade,
	int targetStar,
	int detailCount)
{
	if (detailCount <= 0)
	{
		return -1;
	}

	//----------------------------------------------------
	// detail 개수가 지나치게 커질 가능성이 없다면
	// 프로젝트 최대 종류 수에 맞춰 고정 배열 사용
	//----------------------------------------------------
	int candidate[256];

	int candidateCount =
		0;

	for (int detailType = 0;
		detailType < detailCount;
		detailType++)
	{
		int star =
			GetItemStar(
				itemType,
				detailType,
				itemGrade);

		if (star != targetStar)
		{
			continue;
		}

		//고유 동료: 주인 히어로를 아직 못 얻었으면 뽑히지 않는다.
		if (itemType == ITEM_CREW &&
			!CrewChestAvailable(detailType))
		{
			continue;
		}

		if (candidateCount >= 256)
		{
			break;
		}

		candidate[
			candidateCount] =
			detailType;

			candidateCount++;
	}

	if (candidateCount <= 0)
	{
		CCLOG(
			"GetRandomBoxDetailByStar FAILED: "
			"type=%d grade=%d star=%d count=%d",
			itemType,
			itemGrade,
			targetStar,
			detailCount);

		return -1;
	}

	return candidate[
		Random(candidateCount)];
}

//--------------------------------------------------------
// 상자에서 나올 수 있는 detail 개수
//
// "그 종류가 몇 개인가" 가 아니라 "상자가 어디까지 낼 수
// 있는가" 다. 둘이 다른 것이 검이다.
//
// 검은 35 자루인데 상자에서는 24 자루(0~23, 홀리소드와
// 다크소드까지)만 나온다. 그 위 열한 자루는 나중에 특별한
// 방법으로 얻게 할 것들이라, 상자에서 미리 나오면 그 방법이
// 생겼을 때 줄 것이 없다.
//
// 경계를 별과 겹쳐 두었다. 레오소드의 별을 5 에서 6 으로
// 올렸으므로(Data/ItemData.cpp) 상자 풀은 정확히 1~5 성이고
// 6 성 검은 하나도 없다. 그래서 규칙이 "상자는 5 성까지" 한
// 줄로 끝난다 - 자루 번호를 외울 필요가 없다.
//
// 6 성 장비를 뽑았는데 부위가 검으로 걸리면 낼 것이 없다.
// 그 처리는 MakeBoxEquipReward 가 한다.
//--------------------------------------------------------
static int GetBoxDetailCount(
	int itemType)
{
	switch (itemType)
	{
	case ITEM_CREW:
		return gTotalCrew;

	case ITEM_SWORD:
		return Min(TOTAL_SWORD, EQUIP_BOX_SWORD_MAX);

	case ITEM_HELM:
		return TOTAL_HELM;

	case ITEM_ARMOR:
		return TOTAL_ARMOR;

	case ITEM_GUNTLET:
		return TOTAL_GUNTLET;

	case ITEM_KILT:
		return TOTAL_KILT;

	case ITEM_GREAVES:
		return TOTAL_GREAVES;
	}

	if(itemType>=ITEM_GUN&&itemType<=ITEM_BOOTS)return itemStartCnt[itemType+1]-itemStartCnt[itemType];
	return 0;
}

int GetBoxCandidateCountByStar(int itemType, int star)
{
	int count = 0;
	int grade = star - 1;
	int detailCount = GetBoxDetailCount(itemType);
	for (int detail = 0; detail < detailCount; detail++) {
		if (GetItemStar(itemType, detail, grade) == star
			&& !IsBoxLockedItem(itemType, detail, grade))
			count++;
	}
	return count;
}

int GetBoxCandidateDetailByStar(int itemType, int star, int candidateIndex)
{
	int grade = star - 1;
	int detailCount = GetBoxDetailCount(itemType);
	for (int detail = 0; detail < detailCount; detail++) {
		if (GetItemStar(itemType, detail, grade) != star
			|| IsBoxLockedItem(itemType, detail, grade))
			continue;
		if (candidateIndex-- == 0)
			return detail;
	}
	return -1;
}

// Paid loot uses one published distribution: no hidden pity, lucky promotion,
// duplicate rejection or debug/tutorial overrides can change these odds.
std::vector<SHOP_BOX_CANDIDATE> ShopBoxCandidates(int tier){
 if(tier<0||tier>=6)return {};
 static int levels[6]={-1,-1,-1,-1,-1,-1},heroMasks[6]={-1,-1,-1,-1,-1,-1};
 static int castles[6]={-1,-1,-1,-1,-1,-1},legacy[6]={-1,-1,-1,-1,-1,-1};
 CrewChestUnlock::migrate(robin.crewChestUnlock);
 int heroMask=CrewFeatureUnlocked()?256:0;for(int hero=0;hero<3;++hero)if(IsGetHero(hero))heroMask|=1<<hero;
 static std::vector<SHOP_BOX_CANDIDATE> cached[6];
 if(levels[tier]==robin.lv&&heroMasks[tier]==heroMask&&castles[tier]==robin.castle&&legacy[tier]==robin.crewChestUnlock.legacyCatalog&&!cached[tier].empty())return cached[tier];
 std::vector<SHOP_BOX_CANDIDATE> out;
 const auto& rule=ShopTreasure::LootFor(tier);
 std::vector<int> types={ITEM_CREW};
 for(int h=0;h<3;++h)if(IsGetHero(h))for(int slot=0;slot<6;++slot)types.push_back(slot?3+(slot-1)*3+h:h);
 static const int crewStars[6][6]={{70,30,0,0,0,0},{45,40,15,0,0,0},{25,40,25,10,0,0},{15,25,30,20,10,0},{8,17,25,25,18,7},{3,10,20,27,25,15}};
 for(int group=0;group<2;++group){
  if(!group&&!CrewFeatureUnlocked())continue;
  const int* weights=group?rule.stars:crewStars[tier]; // Equipment gates do not nerf companions.
  std::vector<SHOP_BOX_CANDIDATE> stars[6];int gradeTotal=0;
  for(int star=1;star<=6;++star){
   if(weights[star-1]<=0)continue;
   for(int t=group?1:0;t<(group?(int)types.size():1);++t){
    const int count=GetBoxCandidateCountByStar(types[t],star);
    for(int i=0;i<count;++i){
     const int d=GetBoxCandidateDetailByStar(types[t],star,i);
     if(types[t]==ITEM_CREW&&!CrewChestAvailable(d))continue;
     stars[star-1].push_back({types[t],d,star-1,0,0});
    }
   }
   if(!stars[star-1].empty())gradeTotal+=weights[star-1];
  }
  if(!gradeTotal)continue;
  for(int star=1;star<=6;++star){
   auto& pool=stars[star-1];if(pool.empty())continue;
   std::stable_sort(pool.begin(),pool.end(),[&](const SHOP_BOX_CANDIDATE& a,const SHOP_BOX_CANDIDATE& b){
    const long long av=group?a.detail:GetCrewPower(a.detail,1),bv=group?b.detail:GetCrewPower(b.detail,1);
    return av!=bv?av<bv:a.detail!=b.detail?a.detail<b.detail:a.type<b.type;
   });
   // Later / stronger variants have lower weights within the same star tier.
   int sum=0;for(int i=0;i<(int)pool.size();++i){pool[i].weight=std::max(1,10000/(i+2));sum+=pool[i].weight;}
   for(auto c:pool){c.chance=(group?40.:60.)*weights[star-1]/gradeTotal*c.weight/sum;out.push_back(c);}
  }
 }
 // Integer tickets are also the displayed probabilities, so rounding cannot
 // make the draw disagree with the table. Every eligible variant retains a ticket.
 int total=0;for(auto& c:out){c.weight=std::max(1,(int)(c.chance*10000+.5));total+=c.weight;}
 for(auto& c:out)c.chance=total?100.*c.weight/total:0;
 levels[tier]=robin.lv;heroMasks[tier]=heroMask;castles[tier]=robin.castle;legacy[tier]=robin.crewChestUnlock.legacyCatalog;cached[tier]=out;return out;
}
bool GenerateShopBoxReward(int tier,int cardCount){
 if(tier<0||tier>=6)return false;
 const auto& rule=ShopTreasure::LootFor(tier);const auto pool=ShopBoxCandidates(tier);
 int total=0;for(const auto& c:pool)total+=c.weight;if(!total)return false;
 memset(boxCardItem[0],0,sizeof(boxCardItem[0]));boxCardItemCnt[0]=0;gachaLuckyBox=false;
 const int cards=cardCount<0?BoxRandomRange(rule.cardsMin,rule.cardsMax):Max(1,Min(rule.cardsMax,cardCount));
 for(int i=0;i<cards;++i){
  int roll=Random(total);const SHOP_BOX_CANDIDATE* pick=&pool.back();
  for(const auto& c:pool){if(roll<c.weight){pick=&c;break;}roll-=c.weight;}
  ITEM& item=boxCardItem[0][boxCardItemCnt[0]++];
  item.type=pick->type;item.detail=pick->detail;item.grade=pick->grade;item.count=1;item.lv=1;
  item.seen=GetInvenIdx(item.type,item.detail,item.grade)>=0;
 }
 if(Random(100)<rule.goldRate&&boxCardItemCnt[0]<GACHA_MAX_REWARD_CARD){
  ITEM& gold=boxCardItem[0][boxCardItemCnt[0]++];gold.type=ITEM_GOLD;gold.count=BoxRandomRange(rule.goldMin,rule.goldMax);gold.seen=true;
 }
 return true;
}
bool ShopBoxLootReview(){
 const long long energy=robin.heart;const int crewPity=robin.crewHighGradeMissCount,equipPity=robin.equipHighGradeMissCount;
 ITEM saved[GACHA_MAX_REWARD_CARD];memcpy(saved,boxCardItem[0],sizeof(saved));
 const int savedCount=boxCardItemCnt[0];const bool lucky=gachaLuckyBox;bool ok=true;
 int previousGold=0;
 for(int tier=0;tier<6;++tier){
  const auto& row=ShopTreasure::LootFor(tier);const auto pool=ShopBoxCandidates(tier);
  double sum=0,one=0;int highest=0,lowWeight=100000,highWeight=0;
  for(const auto& c:pool){sum+=c.chance;if(c.grade==0)one+=c.chance;highest=std::max(highest,c.grade+1);lowWeight=std::min(lowWeight,c.weight);highWeight=std::max(highWeight,c.weight);
   ok=ok&&c.chance>0&&GetItemStar(c.type,c.detail,c.grade)==c.grade+1;
  }
  ok=ok&&sum>99.999&&sum<100.001&&highest>=2&&highWeight>lowWeight&&row.goldMin>=previousGold&&row.goldMax>row.goldMin;
  if(tier==0){bool crewTwo=false;for(const auto& c:pool)if(c.type==ITEM_CREW&&c.grade==1)crewTwo=true;
   const double expected=crewTwo?70.:88.;ok=ok&&highest==2&&one>expected-.02&&one<expected+.02;}
  previousGold=row.goldMax;
  for(int n=0;n<300;++n){
   ok=GenerateShopBoxReward(tier)&&ok;int cards=0,gold=0;
   for(int i=0;i<boxCardItemCnt[0];++i){const ITEM& item=boxCardItem[0][i];
    if(item.type==ITEM_GOLD){++gold;ok=ok&&item.count>=row.goldMin&&item.count<=row.goldMax;}
    else{++cards;bool found=false;for(const auto& c:pool)if(item.type==c.type&&item.detail==c.detail&&item.grade==c.grade)found=true;ok=ok&&found&&item.count==1&&item.type!=ITEM_HEART;}
   }
   ok=ok&&cards>=row.cardsMin&&cards<=row.cardsMax&&gold<=1&&boxCardItemCnt[0]<=GACHA_MAX_REWARD_CARD;
  }
 }
 ok=ok&&robin.heart==energy&&robin.crewHighGradeMissCount==crewPity&&robin.equipHighGradeMissCount==equipPity;
 memcpy(boxCardItem[0],saved,sizeof(saved));boxCardItemCnt[0]=savedCount;gachaLuckyBox=lucky;return ok;
}

//상자에서 절대 안 나오는 장비인가.
//
//지금은 6 성 검 열한 자루(레오소드~왕의 검)가 여기 걸린다. 나중에
//특별한 방법으로 얻게 할 것들이라 상자 풀에서 빼 두었다.
//
//번호가 아니라 별로 묻는다. GetBoxDetailCount 가 개수로 자르는 것과
//같은 경계를 보되(레오소드부터 6 성), 목록 쪽은 카드 하나만 들고
//있으면 되므로 별이 더 편하다. 검을 더 그려 넣어도 별만 6 으로 주면
//상자에서 빠지는 것과 자물쇠가 붙는 것이 같이 따라온다.
//
//장비 목록에서 자물쇠를 붙일지 정하는 데 쓴다(Func_Menu.cpp).
bool IsBoxLockedItem(
	int itemType,
	int itemDetail,
	int itemGrade)
{
	if (itemType == ITEM_CREW) return !CrewChestAvailable(itemDetail);
	if (itemType != ITEM_SWORD)
		return false;

	return GetItemStar(itemType, itemDetail, itemGrade) >
		EQUIP_BOX_SWORD_STAR_MAX;
}

void MakeBoxCrewReward(
	int cardIndex,
	int boxIndex)
{
	const REWARD_BOX_DATA* boxData =
		&rewardBoxData[
			boxIndex];

	//----------------------------------------------------
	// 해당 카드 슬롯 초기화
	//----------------------------------------------------
	memset(
		&boxCardItem[0][
			cardIndex],
			0,
			sizeof(ITEM));

	//----------------------------------------------------
	// 상자 확률을 이용한 카드 등급 선택
	//----------------------------------------------------
	int grade =
		RollBoxGrade(
			boxData->
			crewGradeRate,
			&robin.
			crewHighGradeMissCount);

	//----------------------------------------------------
	// [수정]
	// RollBoxGrade가 0~5를 반환한다는 전제로
	// 실제 별 개수는 1~6으로 변환
	//----------------------------------------------------
	int targetStar =
		grade + 1;

	int detail =
		-1;

	int retryCount =
		0;

	int detailCount =
		GetBoxDetailCount(
			ITEM_CREW);

	do
	{
		//------------------------------------------------
		// [수정]
		// MakeItemDetail을 사용하지 않고,
		// 해당 별의 모든 동료 중 하나를 선택
		//------------------------------------------------
		detail =
			GetRandomBoxDetailByStar(
				ITEM_CREW,
				grade,
				targetStar,
				detailCount);

		if (detail < 0)
		{
			break;
		}

		retryCount++;

	} while (
		IsDuplicateBoxCard(
			cardIndex,
			ITEM_CREW,
			detail) &&
		retryCount < 100);

	//----------------------------------------------------
	// 해당 등급 후보가 전혀 없는 경우 방어
	//----------------------------------------------------
	if (detail < 0)
	{
		CCLOG(
			"MakeBoxCrewReward FAILED: "
			"grade=%d star=%d",
			grade,
			targetStar);

		//------------------------------------------------
		// 최종 방어용 기존 선택
		//------------------------------------------------
		// A locked rarity cannot bypass the castle/hero gate via fallback.
		for(int lower=targetStar-1;lower>=1&&detail<0;--lower){
		 detail=GetRandomBoxDetailByStar(ITEM_CREW,lower-1,lower,detailCount);
		 if(detail>=0)grade=lower-1;
		}
		if(detail<0)return;
	}

	ITEM* item =
		&boxCardItem[0][
			cardIndex];

	item->type =
		ITEM_CREW;

	//----------------------------------------------------
	// 실제 캐릭터 종류
	//----------------------------------------------------
	item->detail =
		detail;

	item->grade =
		grade;

	item->count =
		1;

	item->lv =
		1;

	item->cooldown =
		0;

	//----------------------------------------------------
	// 신규 여부 저장
	//----------------------------------------------------
	item->seen =
		GetInvenIdx(
			item->type,
			item->detail,
			item->grade) >= 0;
}

void MakeBoxEquipReward(
	int cardIndex,
	int boxIndex)
{
	const REWARD_BOX_DATA* boxData =
		&rewardBoxData[
			boxIndex];

	memset(
		&boxCardItem[0][
			cardIndex],
			0,
			sizeof(ITEM));

	//----------------------------------------------------
	// 장비 카드 등급 선택
	//----------------------------------------------------
	int grade =
		RollBoxGrade(
			boxData->
			equipGradeRate,
			&robin.
			equipHighGradeMissCount);

	//----------------------------------------------------
	// [수정]
	// grade가 0~5라면 실제 별은 1~6
	//----------------------------------------------------
	int targetStar =
		Min(4,grade + 1); // Ordinary combat equipment stops before promotion-only tiers.

	int type =
		ITEM_SWORD;

	int detail =
		-1;

	int retryCount =
		0;

	do
	{
		//------------------------------------------------
		// 장비 카테고리 선택
		//------------------------------------------------
		type =
			MakeBoxEquipType();

		//------------------------------------------------
		// 6 성에는 검이 없다.
		//
		// 상자 풀이 1~5 성까지라(EQUIP_BOX_SWORD_MAX) 6 성
		// 검이 하나도 없다. 그냥 두면 아래에서 detail 이
		// -1 로 나와 백 번을 다시 뽑다가 다른 부위로 흘러
		// 간다. 결과는 같지만 왜 그런지가 코드에 안 적혀
		// 있어서, 나중에 보면 우연히 도는 것처럼 보인다.
		//
		// 여기서 미리 갈라 둔다. 검이 걸리면 다시 뽑는다.
		//------------------------------------------------
		if (type == ITEM_SWORD &&
			targetStar > EQUIP_BOX_SWORD_STAR_MAX)
		{
			retryCount++;
			continue;
		}

		int detailCount =
			GetBoxDetailCount(
				type);

		//------------------------------------------------
		// [수정]
		// 선택된 장비 타입 안에서
		// 해당 별의 detail을 무작위 선택
		//------------------------------------------------
		detail =
			GetRandomBoxDetailByStar(
				type,
				grade,
				targetStar,
				detailCount);

		retryCount++;

		//------------------------------------------------
		// 선택된 장비 타입에 해당 별 장비가 없으면
		// 다른 장비 타입을 다시 선택
		//------------------------------------------------
		if (detail < 0)
		{
			continue;
		}

		if (IsDuplicateBoxCard(
			cardIndex,
			type,
			detail) ==
			false)
		{
			break;
		}

	} while (
		retryCount < 100);

	//----------------------------------------------------
	// 선택 실패 방어
	//----------------------------------------------------
	if (detail < 0)
	{
		CCLOG(
			"MakeBoxEquipReward FAILED: "
			"grade=%d star=%d",
			grade,
			targetStar);

		type =
			MakeBoxEquipType();

        detail=-1;
        for(int star=targetStar;star>=1&&detail<0;--star)for(int t=0;t<ITEM_NECK&&detail<0;++t)
            if(GetBoxCandidateCountByStar(t,star)>0){type=t;detail=GetBoxCandidateDetailByStar(t,star,0);}
        if(detail<0){type=ITEM_SWORD;detail=0;}
    }

	ITEM* item =
		&boxCardItem[0][
			cardIndex];

	item->type =
		type;

	//----------------------------------------------------
	// 실제 무기 또는 장비 종류
	//----------------------------------------------------
	item->detail =
		detail;

	item->grade =
		grade;

	item->count =
		1;

	item->lv =
		1;

	item->cooldown =
		0;

	item->seen =
		GetInvenIdx(
			item->type,
			item->detail,
			item->grade) >= 0;
}

void MakeBoxHeartReward(
	int writeIndex,
	const REWARD_BOX_DATA* boxData,
	bool lucky)
{
	ITEM* item =
		&boxCardItem[0][
			writeIndex];

	memset(
		item,
		0,
		sizeof(ITEM));

	item->type =
		ITEM_HEART;

	item->detail =
		0;

	item->grade =
		GRADE_NORMAL;

	//----------------------------------------------------
	// 하트는 "얼마를 주는가"가 아니라 "어디까지 채우는가"다.
	//
	// 하트는 공격 횟수라서(ONEHEARTONEATTACK) 잡몹 하나를 잡는 데 한 뭉치가
	// 나간다. 상자가 딱 그만큼만 돌려주면 영원히 제자리라 아무것도 쌓이지
	// 않고, 고정 수량으로 주면 맥스치(GetInitHeart())가 레벨을 따라 오르는
	// 후반에 상자가 무의미해진다. 그래서 맥스치의 몇 % 까지 채울지로 적는다.
	//
	// 잡몹 상자는 꽉 채우고 조금 남기고(HEART_REFILL_PCT), 보스를 잡은
	// 상자는 맥스의 두 배까지 얹어준다(HEART_REFILL_BOSS_PCT). 그 넘친 몫이
	// 쌓여서 대보스(잡몹 체력 100배) 앞에서 한 번에 쓰인다.
	//
	// robin.waveIdx 는 상자를 다 열고 나서야 오르므로(Func_Gacha.cpp의
	// OutOfGacha 부근) 여기서는 방금 잡은 웨이브를 그대로 가리킨다.
	{
		int maxHeart =
			GetInitHeart();

		int targetPct =
			GetWaveKind(robin.waveIdx) >= MONSTERTYPE_BOSS ?
			HEART_REFILL_BOSS_PCT :
			HEART_REFILL_PCT;

		//럭키 상자는 한 걸음 더 채운다. 카드 추가/승급만으로는 하트가 손해다.
		if (lucky)
			targetPct += HEART_REFILL_PCT - 100;

		long long target =
			(long long)maxHeart * targetPct / 100;

		long long amount =
			target - robin.heart;

		//이미 목표보다 많이 들고 있어도 빈 카드를 낼 수는 없다.
		//상자 표가 정한 최소치는 언제나 준다.
		if (amount < boxData->heartMin)
			amount = boxData->heartMin;

		amount = Max(10LL, ((amount + 9) / 10) * 10);

		item->count =
			(int)amount;
	}

	item->seen =
		true;
}

void MakeBoxGoldReward(
	int writeIndex,
	const REWARD_BOX_DATA* boxData,
	bool lucky)
{
	ITEM* item =
		&boxCardItem[0][
			writeIndex];

	memset(
		item,
		0,
		sizeof(ITEM));

	item->type =
		ITEM_GOLD;

	item->detail =
		0;

	item->grade =
		GRADE_NORMAL;

	item->count =
		GetWeightedNormalizedReward(
			boxData->goldMin,
			boxData->goldMax);

	item->count = Max(100, ((item->count + 99) / 100) * 100);

	if (lucky)
	{
		// 현재 럭키 효과를 카드 추가와 승급으로만 쓸 경우
		// 별도 수량 보너스는 주지 않는다.
	}

	item->seen =
		true;
}

void UpgradeLuckyBoxCard(
	int cardCount)
{
	int candidate[
		GACHA_MAX_REWARD_CARD];

	int candidateCount = 0;

	for (int i = 0;
		i < cardCount;
		i++)
	{
		int type =
			boxCardItem[0][i].type;

		if (type == ITEM_CREW ||
			type == ITEM_SWORD ||
			type == ITEM_HELM ||
			type == ITEM_ARMOR ||
			type == ITEM_GUNTLET ||
			type == ITEM_KILT ||
			type == ITEM_GREAVES)
		{
			//------------------------------------------------
			// 이미 6성이면 승급 대상에서 제외
			//------------------------------------------------
			if (GetItemStar(type,boxCardItem[0][i].detail,boxCardItem[0][i].grade)<(type==ITEM_CREW?6:4))
			{
				candidate[candidateCount] =
					i;

				candidateCount++;
			}
		}
	}

	if (candidateCount <= 0)
		return;

	int selectedIndex =
		candidate[
			Random(candidateCount)];

	boxCardItem[0][selectedIndex].grade++;

	if (boxCardItem[0][selectedIndex].grade >=
		GRADE_NORMAL + 4)
	{
		if (boxCardItem[0][selectedIndex].type ==
			ITEM_CREW)
		{
			robin.crewHighGradeMissCount =
				0;
		}
		else
		{
			robin.equipHighGradeMissCount =
				0;
		}
	}
}

//카드를 깔 순서를 잡는다. 하트 -> 골드 -> 동료 -> 장비.
//
//[왜 섞지 않는가]
//전에는 무작위로 섞었다. 그러면 첫 장에 5성 장비가 나오고 마지막 장이
//하트인 상자가 나온다. 그 상자는 첫 장에서 끝나 버리고 나머지는 치우는
//작업이 된다. 순서를 고정하면 재화 -> 동료 -> 장비로 값이 올라가면서
//끝까지 간다.
//
//[같은 무리 안에서는 약한 것부터]
//동료끼리, 장비끼리는 등급이 낮은 것부터 깐다. 뒤로 갈수록 좋아지므로
//마지막 한 장을 남겨둔 순간이 그 상자에서 가장 기대되는 자리가 된다.
//같은 등급이면 원래 뽑힌 차례를 지킨다(안정 정렬).
int GetBoxRewardOrder(
	const ITEM* item)
{
	switch (item->type)
	{
	case ITEM_HEART:	return 0;
	case ITEM_GOLD:		return 1;
	case ITEM_CREW:		return 2;
	}

	return 3;
}

void OrderBoxReward(
	int cardCount)
{
	//카드는 GACHA_MAX_REWARD_CARD 장뿐이라 삽입 정렬이면 충분하고,
	//삽입 정렬은 그 자체로 안정 정렬이다.
	for (int i = 1;
		i < cardCount;
		i++)
	{
		ITEM key;

		memcpy(
			&key,
			&boxCardItem[0][i],
			sizeof(ITEM));

		int keyOrder =
			GetBoxRewardOrder(
				&key);

		int j = i - 1;

		while (j >= 0)
		{
			int order =
				GetBoxRewardOrder(
					&boxCardItem[0][j]);

			//무리가 앞서면 그대로 두고, 같은 무리면 등급으로 가른다.
			if (order < keyOrder)
				break;

			if (order == keyOrder &&
				boxCardItem[0][j].grade <=
				key.grade)
			{
				break;
			}

			memcpy(
				&boxCardItem[0][j + 1],
				&boxCardItem[0][j],
				sizeof(ITEM));

			j--;
		}

		memcpy(
			&boxCardItem[0][j + 1],
			&key,
			sizeof(ITEM));
	}
}

void CheckNewBoxReward(
	int cardCount)
{
	for (int i = 0;
		i < cardCount;
		i++)
	{
		int type =
			boxCardItem[0][i].type;

		//------------------------------------------------
		// 재화는 신규 아이템이 아님
		//------------------------------------------------
		if (type == ITEM_HEART ||
			type == ITEM_GOLD)
		{
			boxCardItem[0][i].seen =
				true;

			continue;
		}

		if (GetInvenIdx(
			boxCardItem[0][i].type,
			boxCardItem[0][i].detail,
			boxCardItem[0][i].grade) == -1)
		{
			boxCardItem[0][i].seen =
				false;

			newItemCnt++;
		}
		else
		{
			boxCardItem[0][i].seen =
				true;
		}
	}
}


//상자 표(castleRewardBoxRate)의 몇 번째 줄을 쓸 것인가.
//
//원래는 robin.castle 만 봤다. 그런데 robin.castle 은 지금 아무 데서도
//오르지 않는다(디버그 메뉴에서 0 이나 18 로 찍을 뿐이다). 그래서 표가
//영원히 0번 줄에 머물렀고, 나무상자만 나오니 동료도 장비도 좋아지지
//않았다 - "뒤로 갈수록 좋은 게 나온다"가 성립하지 않았다.
//
//웨이브 진행을 같이 본다. 10000 웨이브를 표의 줄 수에 고르게 나눠서,
//끝까지 가면 마지막 줄에 닿는다. 성이 실제로 오르기 시작하면 둘 중
//높은 쪽을 쓰므로 이 함수를 다시 고칠 필요가 없다.
int GetWaveRewardBoxTier(int waveIdx)
{
	const int rows = wave_COUNT / (MAXWAVEENEMY * WAVEDATASIZE);

	if (waveIdx <= 0 || rows <= 0)
		return 0;

	int tier =
		(int)((long long)waveIdx * gTotalCastle / rows);

	if (tier < 0)
		tier = 0;

	if (tier >= gTotalCastle)
		tier = gTotalCastle - 1;

	return tier;
}

int SelectCastleRewardBox(
	int castleIndex)
{
	int waveTier =
		GetWaveRewardBoxTier(
			robin.waveIdx);

	if (castleIndex < waveTier)
		castleIndex = waveTier;

	if (castleIndex < 0)
		castleIndex = 0;

	if (castleIndex >= gTotalCastle)
		castleIndex = gTotalCastle - 1;

	int totalRate = 0;

	for (int i = 0;
		i < REWARD_BOX_COUNT;
		i++)
	{
		totalRate +=
			castleRewardBoxRate
			[castleIndex][i];
	}

	if (totalRate <= 0)
	{
		return BOX_REWARD0;
	}

	int roll =
		Random(totalRate);

	int sum = 0;

	for (int i = 0;
		i < REWARD_BOX_COUNT;
		i++)
	{
		sum +=
			castleRewardBoxRate
			[castleIndex][i];

		if (roll < sum)
		{
			return BOX_REWARD0 + i;
		}
	}

	return BOX_REWARD0;
}

//인터랙티브 전투 튜토리얼: 이번에 여는 상자가 시나리오상 몇 번째 상자인지.
//0=첫 처치, 1=두번째 처치, 2=하트베팅 처치. 튜토리얼이 아니거나 지정 상자가 아니면 -1.
//robin.waveIdx는 첫 상자와 두번째 상자가 둘 다 0(SNAIL)이라 구분이 안 되므로,
//진행 플래그(robin.demoSeen[])로 판별한다. 이 순서는 Func_Combat.cpp의 사망 훅이
//nextTutorialDemo를 고르는 순서와 1:1로 같다.
int GetTutorialGachaBoxIndex(void)
{
	if (robinmap != MAP_DIORAMA_TOLEM || robin.demoSeen[DEMO_TUTORIAL_END])
		return -1;

	if (!robin.demoSeen[DEMO_TUTORIAL_FIRSTKILL])
		return 0;

	//두번째 상자(하트+동료+갑옷)는 그 갑옷을 가르치는 DEMO_TUTORIAL_EQUIP을 기준으로 본다.
	//DEMO_TUTORIAL_SECONDKILL("다시 공격해보자")은 이제 동료 편성을 마친 자리에서 걸려
	//두번째 처치보다 먼저 seen이 되므로 여기에 쓸 수 없다.
	if (!robin.demoSeen[DEMO_TUTORIAL_EQUIP])
		return 1;

	if (!robin.demoSeen[DEMO_TUTORIAL_ROULETTE])
		return 2;

	//마지막 보스를 잡고 여는 상자. 5성 동료 한 명이 들어 있다.
	if (!robin.demoSeen[DEMO_TUTORIAL_BOSS])
		return 3;

	return -1;
}

//튜토리얼 상자의 확정 카드 구성.
//보상 내용은 demoItem[](Data/DemoData.h)을 그대로 쓴다 - 예전에는 데모의
//EFFECT_TUTORIAL_REWARD가 같은 표를 읽어 직접 GetItem()으로 지급했는데, 지금은 카드를
//뒤집어 받는 가챠 쪽으로 지급을 옮겼다(이중 지급을 막기 위해 DemoData.h의 해당 행은 제거).
//DEMOITEM_TUTORIAL_FIRSTKILL_BOX는 "떨어지는 상자" 자체라서 카드 목록에서 제외한다.
static bool MakeTutorialBoxReward(int tutorialBoxIndex)
{
	static const int cardCount[4] = { 2, 3, 4, 1 };

	static const int cardItemIdx[4][4] = {
		{ DEMOITEM_TUTORIAL_FIRSTKILL_HEART,	DEMOITEM_TUTORIAL_FIRSTKILL_CREW,	-1,									-1 },
		{ DEMOITEM_TUTORIAL_SECONDKILL_HEART,	DEMOITEM_TUTORIAL_SECONDKILL_CREW,	DEMOITEM_TUTORIAL_SECONDKILL_EQUIP,	-1 },
		{ DEMOITEM_TUTORIAL_HEARTBET_HEART,		DEMOITEM_TUTORIAL_HEARTBET_CREW1,	DEMOITEM_TUTORIAL_HEARTBET_CREW2,	DEMOITEM_TUTORIAL_HEARTBET_CREW3 },
		{ DEMOITEM_TUTORIAL_BOSS_CREW,			-1,									-1,									-1 },
	};

	int i;
	int writeIndex = 0;

	if (tutorialBoxIndex < 0 || tutorialBoxIndex > 3)
		return false;

	memset(&boxCardItem[0], 0, sizeof(boxCardItem[0]));
	boxCardItemCnt[0] = 0;

	for (i = 0; i < cardCount[tutorialBoxIndex] && writeIndex < GACHA_MAX_REWARD_CARD; i++) {
		int idx = cardItemIdx[tutorialBoxIndex][i];

		if (idx < 0)
			continue;

		ITEM* item = &boxCardItem[0][writeIndex];

		//demoItem[]의 한 행 = [0]NPC [1]type [2]detail [3]grade [4]count
		item->type = demoItem[idx * 5 + 1];
		item->detail = demoItem[idx * 5 + 2];
		item->grade = demoItem[idx * 5 + 3];
		item->count = demoItem[idx * 5 + 4];

		//하트/골드는 수량 아이템이라 lv/cooldown이 의미없다. 나머지는 MakeBoxCrewReward()/
		//MakeBoxEquipReward()와 같은 값으로 맞춰준다.
		switch (item->type) {
		case ITEM_HEART:
		case ITEM_GOLD:
			item->seen = true;
			break;
		default:
			item->lv = 1;
			item->cooldown = 0;
			item->seen = GetInvenIdx(item->type, item->detail, item->grade) >= 0;
			break;
		}

		writeIndex++;
	}

	boxCardItemCnt[0] = writeIndex;

	//순서는 시나리오대로 고정이므로 OrderBoxReward()를 부르지 않는다.
	CheckNewBoxReward(boxCardItemCnt[0]);

	return boxCardItemCnt[0] > 0;
}

//아직 안 가진 것 중에서 그 별에 해당하는 놈을 하나 고른다.
//
//시험용이다. 없으면 소유 여부를 포기하고 아무거나 그 별로 고른다 -
//연출을 보려는 것이지 미보유 판정을 시험하려는 게 아니기 때문이다.
static int FindUnownedBoxDetailByStar(
	int itemType,
	int itemGrade,
	int targetStar)
{
	int detailCount =
		GetBoxDetailCount(
			itemType);

	int fallback = -1;

	for (int detail = 0;
		detail < detailCount;
		detail++)
	{
		if (GetItemStar(
			itemType,
			detail,
			itemGrade) != targetStar)
		{
			continue;
		}

		if (itemType == ITEM_CREW &&
			!CrewChestAvailable(detail))
		{
			continue;
		}

		if (fallback < 0)
			fallback = detail;

		if (GetInvenIdx(
			itemType,
			detail,
			itemGrade) < 0)
		{
			return detail;
		}
	}

	return fallback;
}

//시험용 상자. 하트 / 골드 / 미보유 5성 동료 / 미보유 5성 장비 네 장을 낸다.
//
//BalanceConfig.h 의 GACHA_TEST_FORCE_REWARD 로 켠다. 순서 규칙(하트 ->
//골드 -> 동료 -> 장비)과 카드 문구(ALPHA_NEWCREW / ALPHA_NEWITEM / ALPHA_LEGENDARY)를
//한 번에 확인하려는 것이다.
static bool MakeTestForceBoxReward(
	const REWARD_BOX_DATA* boxData)
{
	memset(
		&boxCardItem[0],
		0,
		sizeof(boxCardItem[0]));

	boxCardItemCnt[0] = 0;

	int writeIndex = 0;

	MakeBoxHeartReward(
		writeIndex++,
		boxData,
		false);

	MakeBoxGoldReward(
		writeIndex++,
		boxData,
		false);

	//5성은 등급 4다(GetItemStar 가 1~6을 돌려주고 별 = 등급 + 1).
	const int testGrade = 4;
	const int testStar = testGrade + 1;

	//------------------------------------------------------------
	// 미보유 5성 동료
	//------------------------------------------------------------
	{
		int detail =
			FindUnownedBoxDetailByStar(
				ITEM_CREW,
				testGrade,
				testStar);

		if (detail >= 0)
		{
			ITEM* item =
				&boxCardItem[0][
					writeIndex];

			item->type = ITEM_CREW;
			item->detail = detail;
			item->grade = testGrade;
			item->count = 1;
			item->lv = 1;
			item->cooldown = 0;

			item->seen =
				GetInvenIdx(
					item->type,
					item->detail,
					item->grade) >= 0;

			writeIndex++;
		}
		else
		{
			CCLOG(
				"MakeTestForceBoxReward: no crew at star=%d",
				testStar);
		}
	}

	//------------------------------------------------------------
	// 미보유 5성 장비
	//------------------------------------------------------------
	{
		int equipType =
			MakeBoxEquipType();

		int detail =
			FindUnownedBoxDetailByStar(
				equipType,
				testGrade,
				testStar);

		if (detail >= 0)
		{
			ITEM* item =
				&boxCardItem[0][
					writeIndex];

			item->type = equipType;
			item->detail = detail;
			item->grade = testGrade;
			item->count = 1;
			item->lv = 1;
			item->cooldown = 0;

			item->seen =
				GetInvenIdx(
					item->type,
					item->detail,
					item->grade) >= 0;

			writeIndex++;
		}
		else
		{
			CCLOG(
				"MakeTestForceBoxReward: no equip at star=%d type=%d",
				testStar,
				equipType);
		}
	}

	boxCardItemCnt[0] = writeIndex;

	OrderBoxReward(
		boxCardItemCnt[0]);

	CheckNewBoxReward(
		boxCardItemCnt[0]);

	return boxCardItemCnt[0] > 0;
}

bool GenerateCastleBoxReward(
	int boxDetail)
{
	if(boxDetail>=BOX_PAID0&&boxDetail<=BOX_PAID5)return GenerateShopBoxReward(boxDetail-BOX_PAID0);
	int boxIndex =
		GetRewardBoxIndex(
			boxDetail);

	if (boxIndex < 0 ||
		boxIndex >=
		REWARD_BOX_COUNT)
	{
		CCLOG(
			"GenerateCastleBoxReward FAILED: boxDetail=%d boxIndex=%d",
			boxDetail,
			boxIndex);

		return false;
	}

	const REWARD_BOX_DATA*
		boxData =
		&rewardBoxData[boxIndex];

	//----------------------------------------------------
	// 인터랙티브 전투 튜토리얼: 확률을 전혀 쓰지 않고 시나리오가 정한 카드만 낸다.
	// 몇 번째 상자인지는 GetTutorialGachaBoxIndex()가 진행 플래그로 판별한다.
	//----------------------------------------------------
	{
		const int tutorialBoxIndex =
			GetTutorialGachaBoxIndex();

		if (tutorialBoxIndex >= 0)
		{
			gachaLuckyBox =
				false;

			return MakeTutorialBoxReward(
				tutorialBoxIndex);
		}
	}

	//----------------------------------------------------
	// 시험용 강제 보상 (BalanceConfig.h)
	//----------------------------------------------------
#if GACHA_TEST_FORCE_REWARD
	gachaLuckyBox =
		false;

	return MakeTestForceBoxReward(
		boxData);
#endif

	//----------------------------------------------------
	// 럭키 상자 판정
 // Legacy gameplay chest entry uses the same one-card rule. Gold is separate.
 memset(boxCardItem[0],0,sizeof(boxCardItem[0]));boxCardItemCnt[0]=0;
 gachaLuckyBox=Random(100)<boxData->luckyRate;
 const int total=boxData->crewRate+boxData->equipRate;if(total<=0)return false;
 if(Random(total)<boxData->crewRate)MakeBoxCrewReward(0,boxIndex);
 else MakeBoxEquipReward(0,boxIndex);
 boxCardItemCnt[0]=1;
 if(gachaLuckyBox)UpgradeLuckyBoxCard(1);
 MakeBoxGoldReward(1,boxData,gachaLuckyBox);boxCardItemCnt[0]=2;
 OrderBoxReward(boxCardItemCnt[0]);CheckNewBoxReward(boxCardItemCnt[0]);
 return true;
}

int GetWeightedNormalizedReward(
	int minValue,
	int maxValue)
{
	if (minValue <= 0)
	{
		return 0;
	}

	if (maxValue <= minValue)
	{
		return minValue;
	}

	//----------------------------------------------------
	// 시작값의 1/10 단위
	//----------------------------------------------------
	int unit =
		minValue / 10;

	if (unit <= 0)
	{
		unit =
			1;
	}

	//----------------------------------------------------
	// 최대값을 지급 단위에 맞춰 내림
	//----------------------------------------------------
	int normalizedMax =
		(maxValue / unit) *
		unit;

	if (normalizedMax <
		minValue)
	{
		normalizedMax =
			minValue;
	}

	int levelCount =
		(normalizedMax -
			minValue) /
		unit +
		1;

	if (levelCount <= 1)
	{
		return minValue;
	}

	//----------------------------------------------------
	// 낮은 금액일수록 높은 가중치
	//----------------------------------------------------
	int totalWeight =
		levelCount *
		(levelCount + 1) /
		2;

	int roll =
		Random(
			totalWeight);

	int accumulatedWeight =
		0;

	for (int i = 0;
		i < levelCount;
		i++)
	{
		int weight =
			levelCount -
			i;

		accumulatedWeight +=
			weight;

		if (roll <
			accumulatedWeight)
		{
			return minValue +
				i *
				unit;
		}
	}

	return minValue;
}


// All chest openings use the shared ribbon and reward-card grid.
bool gachaGrantedPresentation=false;
float GachaChestZoom(){return Min(224.f*DX/640.f,DY*.34f)/512.f;}
float GachaChestBaseY(){return RewardReveal::Layout(DX,DY,0).footerTop+8.f*DX/640.f;}

int StageClearWeaponDetail(int type,int castleIndex){
 if(type<ITEM_SWORD||type>ITEM_BOOMERANG)return 0;
 std::vector<int> choices;const int star=BalancePacing::clearWeaponStar(castleIndex);
 for(int d=0;d<itemStartCnt[type+1]-itemStartCnt[type];++d)if(GetItemStar(type,d,0)==star)choices.push_back(d);
 return choices.empty()?0:choices[Random((int)choices.size())];
}
bool GenerateEncounterBoxReward(int detail,int castle,int wave){
 castle=EncounterLoot::stage(castle<0?robin.castle:castle);wave=wave<0?robin.curWaveIdx:wave;
 memset(boxCardItem[0],0,sizeof(boxCardItem[0]));boxCardItemCnt[0]=0;
 // The encounter table owns the tier; a mismatched chest must not silently use
 // different loot while showing the caller's unrelated chest artwork.
 if(wave<0||wave>=15||detail!=BOX_REWARD0+EncounterLoot::skin(wave))return false;
 for(int n=0;n<EncounterLoot::cards(wave);++n){
  ITEM it={};it.lv=1;it.count=1;
  const int rolledCategory=EncounterLoot::category(Random(100));
  const int category=CrewFeatureUnlocked()?rolledCategory:0;
  {
   const int slot=Random(6),equipmentHero=category==1?-1:BoxEquipmentHero();it.type=category==1?ITEM_CREW:slot==0?equipmentHero:3+(slot-1)*3+equipmentHero;
   const int star=EncounterLoot::rewardStar(castle,wave,Random(100));std::vector<int> choices;
   const int total=it.type==ITEM_CREW?gTotalCrew:itemStartCnt[it.type+1]-itemStartCnt[it.type];
   for(int d=0;d<total;++d)if(GetItemStar(it.type,d,0)==star&&(it.type!=ITEM_CREW||CrewChestAvailable(d)))choices.push_back(d);
   // A milestone chest keeps its advertised rarity when the companion at
   // that rarity is still locked. Use equipment of the same rolled star.
   if(choices.empty()&&it.type==ITEM_CREW){
    const int fallbackHero=BoxEquipmentHero();it.type=slot==0?fallbackHero:3+(slot-1)*3+fallbackHero;
    for(int d=0;d<itemStartCnt[it.type+1]-itemStartCnt[it.type];++d)if(GetItemStar(it.type,d,0)==star)choices.push_back(d);
   }
   // A class with no card at this rarity falls back down, never upgrades the roll.
   const int fallbackTotal=it.type==ITEM_CREW?gTotalCrew:itemStartCnt[it.type+1]-itemStartCnt[it.type];
   for(int lower=star-1;choices.empty()&&lower>=1;--lower)for(int d=0;d<fallbackTotal;++d)
    if(GetItemStar(it.type,d,0)==lower&&(it.type!=ITEM_CREW||CrewChestAvailable(d)))choices.push_back(d);
   if(choices.empty()){it.type=ITEM_IRON;it.detail=0;}else it.detail=choices[Random((int)choices.size())];
  }
  boxCardItem[0][boxCardItemCnt[0]++]=it;
 }
 CheckNewBoxReward(boxCardItemCnt[0]);return boxCardItemCnt[0]>0;
}
bool EncounterLootNativeReview(){
 const int oldHero=curHero;const auto gold=robin.gold,energy=robin.heart;bool ok=true;
 for(int h=0;h<3;++h){curHero=h;
  for(int c=0;c<19;++c)for(int wave=0;wave<15;++wave)for(int n=0;n<12;++n){
   ok=ok&&GenerateEncounterBoxReward(BOX_REWARD0+EncounterLoot::skin(wave),c,wave)&&boxCardItemCnt[0]==EncounterLoot::cards(wave);
   for(int k=0;k<boxCardItemCnt[0];++k){const auto& it=boxCardItem[0][k];
    const bool gear=it.type>=ITEM_SWORD&&it.type<=ITEM_BOOTS,crew=it.type==ITEM_CREW;
    const bool material=it.type==ITEM_IRON||it.type==ITEM_LEATHER||it.type==ITEM_CLOTH||it.type==ITEM_WOOD;
    ok=ok&&(gear||crew)&&it.lv==1&&it.count==1;
    if(gear||crew)ok=ok&&GetItemStar(it.type,it.detail,it.grade)>=1&&GetItemStar(it.type,it.detail,it.grade)<=4&&it.count==1;
    if(gear)ok=ok&&it.type%3==h;
    if(material)ok=ok&&it.detail==0&&it.count<=3;
   }
  }
 }
 ok=ok&&!GenerateEncounterBoxReward(BOX_REWARD1,0,0)&&boxCardItemCnt[0]==0;
 for(int tier=0;tier<8;++tier)for(int trial=0;trial<50;++trial){
  ok=GenerateCastleBoxReward(BOX_REWARD0+tier)&&ok;int cards=0,gold=0;
  for(int n=0;n<boxCardItemCnt[0];++n){const auto& it=boxCardItem[0][n];
   if(it.type==ITEM_GOLD){++gold;ok=ok&&it.count>0;}
   else {++cards;ok=ok&&(it.type==ITEM_CREW||(it.type>=ITEM_SWORD&&it.type<=ITEM_BOOTS))&&it.count==1;}
  }
  ok=ok&&cards==1&&gold==1&&boxCardItemCnt[0]==2;
 }
 curHero=oldHero;return ok&&robin.gold==gold&&robin.heart==energy;
}
bool CrewChestLootReview(){
 std::unique_ptr<ROBINDATA> original(new ROBINDATA(robin));
 ITEM reward[GACHA_MAX_REWARD_CARD];memcpy(reward,boxCardItem[0],sizeof(reward));const int rewardCount=boxCardItemCnt[0];
 const bool lucky=gachaLuckyBox;const int hero=curHero;bool ok=true;
 robin.heroFragmentVersion=1;robin.heroFragments[1]=robin.heroFragments[2]=100;
 CrewChestUnlock::fresh(robin.crewChestUnlock);
 const auto validReward=[&](){for(int n=0;n<boxCardItemCnt[0];++n)if(boxCardItem[0][n].type==ITEM_CREW&&!CrewChestAvailable(boxCardItem[0][n].detail))return false;return true;};
 int previous=0;
 for(int castle=0;castle<19;++castle){
  robin.castle=castle;int unlocked=0;
  for(int c=0;c<64;++c){ok=ok&&(CrewChestAvailable(c)==(CrewChestUnlock::RequiredCastle[c]<=castle));if(CrewChestAvailable(c))++unlocked;}
  ok=ok&&unlocked>previous;previous=unlocked;
  for(int tier=0;tier<6;++tier){
   const auto pool=ShopBoxCandidates(tier);double chance=0;bool crew=false,gear=false;
   for(const auto& c:pool){chance+=c.chance;if(c.type==ITEM_CREW){crew=true;ok=ok&&CrewChestAvailable(c.detail);}else gear=true;}
   ok=ok&&crew&&gear&&chance>99.999&&chance<100.001;
   for(int draw=0;draw<50;++draw)ok=GenerateShopBoxReward(tier)&&validReward()&&ok;
  }
  for(int h=0;h<3;++h){curHero=h;for(int wave=0;wave<15;++wave)for(int draw=0;draw<10;++draw){
   ok=GenerateEncounterBoxReward(BOX_REWARD0+EncounterLoot::skin(wave),castle,wave)&&validReward()&&ok;
   for(int n=0;n<boxCardItemCnt[0];++n){const auto& it=boxCardItem[0][n];if(it.type==ITEM_CREW||(it.type>=ITEM_SWORD&&it.type<=ITEM_BOOTS))ok=ok&&GetItemStar(it.type,it.detail,it.grade)>=1+EncounterLoot::skin(wave);}
  }}
 }
 // Revisit an earlier castle at the same player level to catch stale caches.
 robin.castle=0;for(const auto& c:ShopBoxCandidates(5))if(c.type==ITEM_CREW)ok=ok&&c.detail<8;
 robin.heroFragments[1]=robin.heroFragments[2]=0;
 for(const auto& c:ShopBoxCandidates(5))if(c.type==ITEM_CREW)ok=ok&&MergeTrees::OwnerHero(c.detail)==ROBIN;
 // Legacy fallback also observes the gate when a rolled rarity has no candidate.
 for(int n=0;n<100;++n){MakeBoxCrewReward(0,7);ok=ok&&boxCardItem[0][0].type==ITEM_CREW&&CrewChestAvailable(boxCardItem[0][0].detail);}
 robin.crewChestUnlock={};CrewChestUnlock::migrate(robin.crewChestUnlock);
 for(int c=0;c<64;++c)ok=ok&&(CrewChestAvailable(c)==(MergeTrees::OwnerHero(c)==ROBIN));
 robin.heroFragments[1]=robin.heroFragments[2]=100;
 for(int c=0;c<64;++c)ok=ok&&CrewChestAvailable(c);
 // Rolling candidates must never grant inventory, consume money or change hero ownership.
 ok=ok&&robin.gold==original->gold&&robin.coin==original->coin&&robin.heart==original->heart&&robin.count==original->count;
 robin=*original;curHero=hero;memcpy(boxCardItem[0],reward,sizeof(reward));boxCardItemCnt[0]=rewardCount;gachaLuckyBox=lucky;
 return ok;
}
bool GrantChestItems(const ITEM* items,int count){
 if(!items||count<1)return false;
 std::unique_ptr<ROBINDATA> backup(new ROBINDATA(robin));
 const auto overflow=InventoryOverflowSnapshot();
 for(int n=0;n<count;++n){const auto& it=items[n];
  if(!GetItem(it.type,it.lv,it.detail,it.grade,it.count,false)){
   robin=*backup;InventoryRestoreOverflow(overflow);SaveGame();return false;
  }
 }
 return true; // Caller commits the reward and progression in the same save.
}
void FinishChestPresentation(){
 const bool legacy=!gachaGrantedPresentation;
 gachaPrepared=false;gachaGrantedPresentation=false;
 battleRewardTransitionLock=false;touchDisable=false;
 if(!legacy||drawHandle!=MD_GACHA)return;
 OutOfGacha();
 if(drawHandle!=MD_PLAY&&drawHandle!=MD_BATTLE)return;
 attackSequenceBefore=0;turnListIdx=totalTurn=0;turn=PLAYER;turnFrame=sequenceFrame=0;
 memset(turnList,0,sizeof(turnList));
 robin.waveIdx=robin.curWaveIdx=0;arenaKill=0;memset(&robin.waveActive,0,sizeof(robin.waveActive));
 robin.waveTimeStamp=MC_knlCurrentTimeStamp();waveStatus=WAVESTATUS_PLAY;
 waveAnnounceTouchLock=true;touchDisable=true;
 attackSequence=ATTACKSEQUENCE_STAGECLEAR;
 sequenceDelay=ATTACKDELAY_STAGECLEAR_START+2*FPS/ROULETTEDIV;
 bar[BAR_BOX].front=false;stageInfoDepth=STAGEINFO_CREWGACHA;stageInfoFrame=0;
 bar[BAR_BOSSHP].max=GetTotalWaveHp(robin.waveIdx);
}
void DrawChestRewardBackdrop(int detail){
 if(detail<BOX_PAID0||detail>BOX_PAID5)return;
 if(!sprite[GACHA_PAID_BG_IMG])LoadImg(GACHA_PAID_BG_IMG);
 if(!sprite[GACHA_PAID_BG_IMG])return;
 auto* art=sprite[GACHA_PAID_BG_IMG]->getTexture();art->setAliasTexParameters();
 const auto size=art->getContentSizeInPixels();
 const float z=Max(DX/size.width,DY/size.height);
 DrawImage((int)size.width,(int)size.height,0,0,(DX-size.width*z)/2,DY+(size.height*z-DY)*.25f,false,0,0,0,0,z,sprite[GACHA_PAID_BG_IMG],GACHA_PAID_BG_IMG);
}
// Compatibility entry points have no animation, payout or destination-menu state.
void GachaDraw(){if(gachaPrepared)SharedRewardDraw();}
void GachaKey(){if(gachaPrepared)SharedRewardAdvance();}
