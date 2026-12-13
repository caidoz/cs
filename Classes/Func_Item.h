#pragma once

#ifndef _FUNC_ITEM_H_
#define _FUNC_ITEM_H_
// Item & Inventory
int * GetDetailGradeFromCollectionIdx(int arr[], int collectionIdx, int type);
ITEM *GetItemPtr(int);
int DropItem(OBJECT *, int);
void MakeBoxDropPercent(void);
void MakeItem(ITEM * it, int type, int lv, int grade, int detail, int set);
void DrawQuickIcon(OBJECT * pObj, int x, int y, float zoom);
void DrawQuick(OBJECT * pObj, int x, int y, int status, float zoom);
void InventoryDraw(OBJECT * pObj, int x, int y, float zoom);
int MakeItemType(int);
int GetDropLv(void);
int MakeItemLevel(int, int);
int MakeItemDetail(int, int);
int MakeItemGrade(int, int, int);
int MakeItemValue(int, int, int, int);
int GetItemUpgradeValue(int type, int detail, int grade, int lv);
int MakeItemId(void);
void EnsureEquipmentInstanceIds(void);
int GetItem(int, int, int, int, long long, int);
bool IsEquipItemType(int type);		//무기 ~ 반지. 한 점씩 따로 들어간다
int GetMaxInven(void);				//성이 정하는 가방 칸 수
void ItemToggleLock(int invenIdx);	//자물쇠를 걸고 푼다
int CastleBonusOf(int effectType);	//성 파츠가 주는 값(CPE_*)
//1분에 쌓이는 골드
long long CastleIncomePerHour(void);
int CastleEnergyRecoverySeconds(void);
void CastleProductionRebase(long long oldGoldPerHour,int oldEnergySeconds,long long oldGoldCap);
bool CastleProductionReview(void);
long long CastleIncomeCap(void);	//금고 상한
long long CastleIncomeNow(void);	//지금 쌓여 있는 양
long long CastleIncomeTake(void);	//걷는다. 걷은 양을 돌려준다
long long SellNormalItems(void);	//일반 등급을 한 번에 판다
bool EquipmentCanSell(int index);
long long EquipmentSaleUnitGold(const ITEM* item);
long long EquipmentSaleQuote(long long* quantity=nullptr);
int EquipmentMergeTarget(const ITEM*);
int EquipmentMergeRequired(const ITEM*);
long long EquipmentMergeGold(const ITEM*);
int EquipmentMergeMaterial(const ITEM*,int);
struct EquipmentMergeStep {
 std::vector<int> indices;
 std::vector<ITEM> inputs;
 ITEM output={};
 long long gold=0;
 int materials[3]={};
};
struct EquipmentMergePlan {
 std::vector<EquipmentMergeStep> steps;
 long long gold=0;
 int materials[3]={};
 unsigned long long fingerprint=0;
 bool ready=false;
};
EquipmentMergePlan BuildEquipmentMergePlan();
int EquipmentMergePreview(long long& gold);
int CastleEffectiveRoomBonus(const CastleMenuModel::Progress&,int,int);
int CastleEffectiveCrewBonus(const CastleMenuModel::Progress&,int,int);
void CastleRepairUpdate();
bool CastleReceiveInvasion(long long result,bool defended);
bool CastleStartRepair(int part);
bool CastleRepairBusy();
bool CastleRepairAcknowledgeCompletion(int part,long long receipt);
int MergeItems(bool doMerge);		//Execute the same funded recipe plan shown in the confirmation.
int MergeItemsBest(void);		//가장 많이 모인 같은 장비가 몇 점인가
extern bool gInvenFullNotice;		//가방이 차서 못 받은 것이 있다
int GetHeroCnt(void);
int GetHeroIdx(int type);
bool IsGetHero(int type);
void HeroFragmentsEnsure();
int HeroFragmentCount(int hero);
int HeroFragmentRequired(int hero);
int HeroFragmentRewardTarget();
int HeroGrowthLevel(int hero);
struct HeroGrowthStatsQuote {long long attack=0,health=0,nextAttack=0,nextHealth=0;};
bool QuoteHeroGrowthStats(int hero,HeroGrowthStatsQuote* quote);
int HeroGrowthAvailableFragments(int hero);
int HeroFragmentDailyAmount(int hero);
int HeroFragmentRegionAmount(int hero);
bool CanUpgradeHero(int hero);
bool UpgradeHeroFragments(int hero);
bool SetHeroFragmentTrainingTarget(int hero);
bool GrantHeroFragments(int hero,int count,bool persist=true);
int GrantRegionClearHeroFragments(int* captainFragments=nullptr); // Caller checkpoints reward and receipt together.
bool HeroFragmentsNativeReview();
bool HeroFragmentGrowthNativeReview();
int GetItemName(int, int, int);
int GetItemIcon(int, int, int);
int GetItemIronPrice(ITEM *);
long long GetUpgradeHammer(int, int, int, int);
long long EquipmentEnhanceCost(const ITEM* it);
bool EnhanceEquipmentInventory(int index);
struct UpgradeMaterial {int type,detail,count;};
long long EquipmentEnhanceGold(const ITEM* it);
UpgradeMaterial EquipmentEnhanceMaterial(const ITEM* it,int which);
bool EquipmentEnhanceReady(const ITEM* it);
UpgradeMaterial CastleUpgradeMaterial(int castle,int part,int level,int which);
bool CastleUpgradeMaterialsReady(int castle,int part,int level);
void CastleSpendUpgradeMaterials(int castle,int part,int level);
int CastleMaterialIncomeNow(ITEM* rewards,int capacity);
int MaterialFamilyType(int family);
void DrawUpgradeMaterialCost(const UpgradeMaterial& cost,int x,int top,int w,int h);
int GetStageBossObjectIdx(void);
int GetStageBossIdx(void);
int GetStageBossType();
int GetStageBossFace(void);
long long GetStageAdmissionFee(void);
long long GetStageAdmissionHeart(int stage);
int GetItemPrice(ITEM * it);
bool ItemMergeUsable(const ITEM* it);
int GetCharPrice(int);
int GetItemPow(int, int, int);
int GetItemStar(int, int, int);

//동료 레벨업(동료 상세보기)
int GetCrewMaxLevel(void);
int GetCrewMaxLevelFor(const ITEM* it);
long long GetCrewUpgradeCost(ITEM* it, int what);//what: 0=조각, 1=골드
bool CanCrewLevelUp(ITEM* it);
//---- 스킬 표를 뜻으로 읽는다 (Func_Item.cpp) ----
//같은 칸이 kind 마다 다른 것을 뜻하므로 직접 읽지 말 것.
int SkillKind(int skillIdx);
int SkillHitMax(int skillIdx);
int SkillBulletIcon(int skillIdx);
int SkillHostObj(int skillIdx);
int SkillSummonEnemy(int skillIdx);
int SkillHeroSkill(int skillIdx);
int SkillSummonX(int skillIdx);
int SkillAttackType(int skillIdx);
int SkillSummonEquip(int skillIdx, int slot);
int SkillValue(int skillIdx);
int SkillSummonHeroType(int skillIdx);
int SkillBulletObj(int skillIdx);
int SkillStar(int skillIdx);
int SkillIcon(int skillIdx);
int SkillCooldown(int skillIdx);
int SkillDamagePct(int skillIdx);

long long GetCrewPower(int detail, int lv);

//---- 장비 강화 ----
//
// 동료 쪽과 같은 얼개다. 비용표도 같은 모양이다.
//     upgradeCostEquip[별 - 1][레벨 * 2 + (0:조각, 1:골드)]
int GetEquipMaxLevel(void);

//강화 배율. 기본 수치에 이것을 곱하면 그 레벨의 값이다. 100 이 등가다.
//
//무기와 방어구가 같은 표를 본다. 예전에는 무기는 등차(+1/레벨), 방어구는
//등비(+10%/레벨)로 서로 다르게 굴어서, 같은 "레벨 5" 가 부위마다 다른 뜻
//이었다. 표는 Config/BalanceConfig.h 에 있다.
int EquipLevelMul(int star, int lv);

//동료 강화 배율. 장비와 같은 표를 본다.
int CrewLevelMul(int star, int lv);

//강화까지 반영한 장비 한 점의 값.
//
//부르는 쪽이 배율을 직접 곱하지 않게 한다. 곱하는 자리가 여럿이면 한 곳을
//고치고 다른 곳을 잊는다 - 실제로 무기와 방어구가 그렇게 갈라져 있었다.
long long GetEquipValue(ITEM* it);
//what: 0=조각, 1=골드

//이 장비를 그 레벨에서 썼을 때의 공격력.
long long GetEquipPower(ITEM* it, int lv);

//가지고 있는 장비인가. 안 가진 것은 상세보기로 안 들어간다.
bool IsEquipOwned(ITEM* it);
int GetHighestCollections(int);
int GetItemCount(int, int, int);
int GetItemLv(int, int, int);
int SetStrongestEquip(int, int, int);
int GetEquipSlot(int, int, int);
void BackUpEnemyObj(void);
void CopyEnemyObj(void);
int GetAttackEnemy(void);
int GetEnemyBarIdx(int idx);
bool IsBossObjActive(void);
void CopyBossObj(void);
int GetBossMomObj(void);
int GetInvenIdx(int type, int detail, int grade);
int CollectionCheck(void);
int GetMaxCollectionIdxFromStage(int stage);
int GetCollectionIdx(int type, int detail, int grade);
int GetCollectionActionCardIdx(int collectionIdx);
int GetRouletteIdx(int collectionIdx, int rouletteType);
bool IsCollectionFull(int collectionIdx);
bool IsCollectionFullEquiped(int collectionIdx);
int GetFullEquipedCollectionIdx(void);
int EraseCopyItem(void);
void EraseItem(ITEM * it);
void ArrangeInven(void);
//void ArrangeNetInven(void);
int EquipCheck(OBJECT *, ITEM * it);
void EquipNewItem(OBJECT* pObj, ITEM * it);
void EquipItem(OBJECT *, ITEM * it);
void UnEquipItem(OBJECT *, ITEM * it);
constexpr int EquipmentUnequipCommand=1900001000;
constexpr int EquipmentSalvageOpenCommand=1900001010;
constexpr int EquipmentSalvageConfirmCommand=1900001011;
constexpr int EquipmentSalvageCloseCommand=1900001012;
int EquipmentSalvageHammers(const ITEM*);
bool CanSalvageEquipment(int);
unsigned long long EquipmentSalvageFingerprint(const ITEM*);
bool SalvageEquipmentInventory(int,unsigned long long);
bool EquipmentSalvageCommand(int);
bool EquipmentSalvageTouch(int,int,float,float);
bool EquipmentSalvageOpen();
void EquipmentSalvageDraw();
void EquipmentSalvageRewardsDraw();
bool UnequipEquipmentInventory(int index);
void UnEquipEffect(OBJECT *, ITEM * it);
void UseRing(OBJECT *, int);
void SetHotKey(OBJECT* pObj, int type, int idx, int where);
void FreeHotKey(OBJECT *, int);
int GetItemValue(ITEM * it);
void SetItemString(ITEM * it, int addDetail, int addCool);
void SetItemString_Gem(ITEM * it);
void SetNetString(ITEM * it);
void SetActiveSkillBodyString(int);
void SetNpcEquip(ITEM * it);
void SetNpcEquipDetail(int npc, int slot, int itemType, int itemDetail, int itemGrade);
void ResurrectionEffect(OBJECT *);
#endif
