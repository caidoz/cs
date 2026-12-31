#pragma once
void MergeRouletteFeatureNotice(const char* text);
bool MergeRouletteActive();
void MergeRouletteContinueAdRewarded();
void MergeRouletteContinueAdClosed(bool rewarded,bool failed);
bool MergeRoulettePreparationOpen();
bool MergeRouletteLiveOpsReviewRect(int column,int index,float* x,float* y);
bool MergeRouletteLiveOpsPreviewOpen();
bool MergeRouletteEntryChoiceReviewReady();
int MergeRouletteMusicScene();
bool MergeRouletteMusicRoutingReview();
void MergeRouletteCloseCastleInterior();
long long MergeRouletteDetailCrewPower(int crew,int level);
long long MergeRouletteDetailCrewPercentBps(int crew,int level);
long long MergeRouletteDetailCrewDamage(int crew,int level,bool normalEnemy);
//디버그의 "동료 전원"(로비 성 실내에 64명을 모두 세워 본다).
void MergeRouletteDebugToggleAllCrew();
bool MergeRouletteDebugAllCrew();
void MergeRouletteUiFrame(int x,int top,int width,int height,int style=4);
void MergeRouletteLobbyTimedEntry();
void MergeRouletteUiGlyph(int icon,int x,int top,int width,int height);
//CS_TUTORIAL_REVIEW 운전(MergeTutorialRuntime.inc). stop 단계의 화면이 서거나 끝에 닿으면 true.
bool MergeTutorialReviewDrive(void (*trace)(const char*),void (*capture)(const char*),int stop);
int MergeTutorialReviewHint();            //보이는 로비 힌트(없으면 0 이하). 운전 상태도 처음으로 돌린다
void MergeTutorialReviewSkip();           //그려진 「건너뛰기」 를 누른다
bool MergeTutorialReviewMonsterReal();    //지금 몬스터 체력이 실제 값인가
bool MergeRouletteTitleCastlesDraw();
bool MergeRouletteTitleCastlesLayoutReview();
void SharedRewardShow(const ITEM* items,int count,int fragmentHero=-1,int fragments=0,long long gems=0);
void SharedCollectionShow(const char* title,const ITEM* items,int count);
void SharedChestShow(const ITEM* items,int count,int detail,void(*closed)()=nullptr);
void SharedRewardAdvance();
int SharedRewardPhase();
bool RewardReadyReview(const char* path);
bool SharedRewardOpen();
void SharedRewardDraw();
void SharedRewardClose();
//합성 전투의 방어막 통. 장비 창의 "방어" 는 옛 PS_ARMOR(힘×3+민첩, 체력 60 에 880)가 아니라 이것을 보여 준다.
long long MergeRouletteHeroShield(const OBJECT* hero);         // 통 최대치 = 체력 × ShieldPct(100%)
long long MergeRouletteHeroShieldRecovery(const OBJECT* hero); // 턴마다 채우는 양 = 낀 투구·갑옷·하체·발 값
// 0 로빈 · 1 디아나 · 2 맥스, 범위 밖이면 -1
bool MergeCrewAvailable(int crew);         // 주인 히어로를 이미 얻었는가(IsGetHero) - 뽑기·창고 지급이 거른다
void MergeRouletteSetHeartCapacity(int capacity); // Compatibility entry point; displays five local lightning slots.
void MergeRouletteBegin(bool resume=false);
bool MergeRouletteBeginMode(int gameMode,bool resume=false);
void MergeRouletteSetDefenseEventAvailable(int eventId,bool available);
bool MergeRouletteBeginDefenseEvent(int eventId);
bool MergeRouletteIsDefenseMode();
int MergeRouletteDefenseEventId();
void MergeRouletteBeginSiege();   // PVP debug: castle vs castle (MergeSiege.inc)
void MergeRouletteLobbyDraw();
void MergeRouletteCampArrive();
bool MergeRouletteLobbySceneDraw(bool backdropOnly=false);
bool MergeRouletteLobbyDeparting();
bool MergeRouletteLobbyDockVisible();
void MergeRouletteBottomNavDraw();
int MergeRouletteBottomNavHeight();
bool MergeRouletteOriginalPreview(int castle,int x,int top,int width,int height);
bool MergeRouletteOriginalPreview(int castle,int x,int top,int width,int height,bool moving);
void MergeRouletteCastleMenuBackdrop(int castle,int x,int top,int width,int height);
bool MergeRouletteHousePreview(int house,int x,int top,int width,int height);
void MergeRouletteDraw();
// 보스 습격이 열려 있으면 뒤로 가기를 받아 간다.
bool MergeRouletteRaidBack();
void MergeRouletteSuspend();   //일반전/보스 습격의 실제 현재 상태 저장
bool MergeRouletteAutomaticCombatRunning();
void MergeRouletteEarlyProgressionReview();
bool MergeRouletteJourneyEntryRect(bool nextPage,float* x,float* y);
bool MergeRouletteSocialEntryRect(float* x,float* y);
// phase: 0 begin, 1 drag, 2 release, 3 cancel. Consumes only its own mode.
bool MergeRouletteTouch(int phase,int id,float x,float y);
bool MergeRouletteEntryChoiceReview(int step);
bool MergeRouletteVaultReview(int step);          // 로비 금고 수거 단추·날아가기 검증(CS_VAULT_COLLECT_REVIEW)
bool MergeRouletteDebugTouchReview();

void MergeRouletteLobbyTopbarDraw();

int MergeRouletteCastleUpgradeHeight(int castle);
void MergeRouletteCastleUpgradePreview(int castle,int x,int top,int width,int height);
void MergeRouletteCastleTurretPreview(int castle,int x,int top,int width,int height);
void MergeRouletteManagementGlyph(int glyph,int x,int top,int size);
void MergeRouletteManagementTurret(int castle,int x,int top,int width,int height);

bool MergeRouletteFinalRewardReview(int step);

bool MergeRouletteCurrentTour(int step);
void MergeRouletteCastleEffectsReview();
