#pragma once
#include <string>
#include <vector>
namespace AsyncSiege {
struct Opponent {long long id=0,updated=0;int version=0,castle=0,grid=20;std::string name;};
extern bool busy,registered;
extern bool blockedList;
extern bool practiceAvailable;
bool preparing();
bool walletInFlight();
bool beginEncounterRequest(bool forced=false);
void completeEncounter();
bool settlementPending();
int damageCardCount();
bool chooseDamage(int index);
extern long long entryFee,quotedLoot;
extern int result;
extern int opponentCastle;
extern std::string notice,battle,snapshot,opponentName,opponentPicture,pendingBattle;
extern long long pendingOpponent;
extern std::vector<Opponent> opponents;
bool request(const char* action,long long opponent=0);
void publish();
void finish(const char* outcome);
void tick();
void cancelStart();
}
std::string MergeRouletteAsyncDefenseProfile();
bool MergeRouletteBeginAsyncSiege(const std::string& snapshot,const std::string& name,const std::string& picture="");
void AsyncSiegeOpen();
bool AsyncSiegeDraw();
bool AsyncSiegeTouch(int phase,int id,float x,float y);
bool AsyncSiegeBack();
bool AsyncSiegeIsOpen();
bool AsyncSiegeReviewPractice();
void AsyncSiegeEncounterOpen(bool expedition=false);
bool MergeRouletteContinueNormalExpedition();
bool MergeRouletteContinueNormalSortie();
bool MergeRoulettePracticeActive();
