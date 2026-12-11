// Read only an explicitly named balance QA process. No debug attachment,
// writes, injected calls, account credentials, inventory changes or suspension.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <type_traits>
#include <vector>
#include <cwchar>
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/CastleRoomGrowth.h"
#include "../../Classes/CastleRepairModel.h"
#pragma comment(lib,"dbghelp.lib")
using namespace MergeRoulette;
static HANDLE process=nullptr;
static DWORD64 symbol(const char* name,size_t size){
 char storage[sizeof(SYMBOL_INFO)+MAX_SYM_NAME]={};auto s=(SYMBOL_INFO*)storage;s->SizeOfStruct=sizeof(SYMBOL_INFO);s->MaxNameLen=MAX_SYM_NAME;
 if(!SymFromName(process,name,s))return 0;
 ULONG64 length=s->Size;if(!length&&!SymGetTypeInfo(process,s->ModBase,s->TypeIndex,TI_GET_LENGTH,&length))return 0;
 return length==size?s->Address:0;
}
static bool memory(DWORD64 at,void* value,size_t bytes){SIZE_T got=0;return at&&ReadProcessMemory(process,(void*)(ULONG_PTR)at,value,bytes,&got)&&got==bytes;}
template<class T>static bool member(DWORD64 run,size_t offset,T& value){return memory(run+offset,&value,sizeof(value));}
static DWORD64 playerMember(const wchar_t* name,size_t bytes){
 char storage[sizeof(SYMBOL_INFO)+MAX_SYM_NAME]={};auto s=(SYMBOL_INFO*)storage;s->SizeOfStruct=sizeof(SYMBOL_INFO);s->MaxNameLen=MAX_SYM_NAME;if(!SymFromName(process,"robin",s))return 0;
 DWORD count=0;if(!SymGetTypeInfo(process,s->ModBase,s->TypeIndex,TI_GET_CHILDRENCOUNT,&count)||count>2048)return 0;
 std::vector<unsigned char> buffer(sizeof(TI_FINDCHILDREN_PARAMS)+sizeof(ULONG)*count);auto children=(TI_FINDCHILDREN_PARAMS*)buffer.data();children->Count=count;children->Start=0;
 if(!SymGetTypeInfo(process,s->ModBase,s->TypeIndex,TI_FINDCHILDREN,children))return 0;
 for(DWORD i=0;i<count;++i){WCHAR* found=nullptr;if(!SymGetTypeInfo(process,s->ModBase,children->ChildId[i],TI_GET_SYMNAME,&found))continue;bool matches=found&&!wcscmp(found,name);LocalFree(found);if(!matches)continue;
  DWORD offset=0,type=0;ULONG64 length=0;if(!SymGetTypeInfo(process,s->ModBase,children->ChildId[i],TI_GET_OFFSET,&offset)||!SymGetTypeInfo(process,s->ModBase,children->ChildId[i],TI_GET_TYPEID,&type)||!SymGetTypeInfo(process,s->ModBase,type,TI_GET_LENGTH,&length)||length!=bytes)return 0;return s->Address+offset;
 }return 0;
}
static int roomBonus(const CastleMenuModel::Progress& p,const CastleRepair::State& repair,int castle,int effect){
 if(repair.version!=1||repair.castle!=castle)return CastleRoomGrowth::Bonus(p,castle,effect);
 if(p.version<4||!CastleMenuModel::Owned(p,castle))return 0;
 int total=CastleMenuModel::RoomCarry(p,effect);for(int r=0;r<CastleRoomGrowth::Count(castle);++r)if(CastleRoomGrowth::Room(castle,r).effect==effect)total+=CastleRepair::effect(repair,r,CastleRoomGrowth::Value(castle,r,CastleMenuModel::ActualRoomLevel(p,castle,r)));return total;
}
static DWORD64 shapes=0;static bool ambiguousShapes=false;
static BOOL CALLBACK enumShape(PSYMBOL_INFO info,ULONG,void*){
 const size_t length=strlen(info->Name);
 if(!(info->Flags&SYMF_FUNCTION)&&(info->Size==sizeof(MergeBoard::GearShapeTable)||info->Size==0)&&strstr(info->Name,"GearShapes")&&length>=3&&!strcmp(info->Name+length-3,"::t")){
  if(shapes&&shapes!=info->Address)ambiguousShapes=true;shapes=info->Address;
 }return TRUE;
}
static BOOL CALLBACK list(PSYMBOL_INFO info,ULONG,void*){std::printf("%s bytes=%lu tag=%lu\n",info->Name,info->Size,info->Tag);return TRUE;}
static void roster(const Roster& r){bool comma=false;std::printf("[");for(int f=0;f<Roles;++f)for(int l=1;l<=MaxLevel;++l){if(r.count[f][l]<0||r.count[f][l]>RosterCell)std::exit(12);for(int n=0;n<r.count[f][l];++n){std::printf("%s[%d,%d,%d]",comma?",":"",f,l,r.crew[f][l][n]);comma=true;}}std::printf("]");}
int main(int argc,char** argv){
 static_assert(std::is_trivially_copyable<Stats>::value&&std::is_trivially_copyable<Roster>::value,"POD snapshots only");
 if(argc<3)return 2;const char* expected="C:\\Users\\polyp\\Desktop\\CP\\cs\\proj.win32\\Debug.win32\\";
 if(strncmp(argv[2],"cs.balance11.",13)||!strstr(argv[2],".frozen.exe"))return 2;
 process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ,FALSE,strtoul(argv[1],nullptr,10));
 char path[MAX_PATH]={};DWORD length=MAX_PATH;if(!process||!QueryFullProcessImageNameA(process,0,path,&length))return 3;
 const char* leaf=strrchr(path,'\\');if(_strnicmp(path,expected,strlen(expected))||!leaf||_stricmp(leaf+1,argv[2]))return 4;
 char directory[MAX_PATH];strcpy_s(directory,path);*strrchr(directory,'\\')=0;
 SymSetOptions(SYMOPT_UNDNAME|SYMOPT_DEFERRED_LOADS|SYMOPT_FAIL_CRITICAL_ERRORS|SYMOPT_NO_PROMPTS);
 if(!SymInitialize(process,directory,TRUE))return 5;
 if(argc>3&&!strcmp(argv[3],"--list")){SymEnumSymbols(process,0,"*!*stats*",list,nullptr);SymEnumSymbols(process,0,"*!*Roster*",list,nullptr);SymEnumSymbols(process,0,"*!*GearShapes*",list,nullptr);SymCleanup(process);CloseHandle(process);return 0;}
 const auto statAddress=symbol("stats",sizeof(Stats)),ownedAddress=symbol("ownedDifficultyRoster",sizeof(Roster)),eligibleAddress=symbol("roster",sizeof(Roster)),runAddress=symbol("run",sizeof(Run));
 if(!statAddress||!ownedAddress||!eligibleAddress||!runAddress){std::fprintf(stderr,"Exact QA symbol/ABI unavailable: stats=%d owned=%d eligible=%d run=%d local_run_bytes=%zu\n",!!statAddress,!!ownedAddress,!!eligibleAddress,!!runAddress,sizeof(Run));return 6;}
 SymEnumSymbols(process,0,"*!*GearShapes*",enumShape,nullptr);if(!shapes||ambiguousShapes)return 7;
 const auto progressAddress=playerMember(L"castleProgress",sizeof(CastleMenuModel::Progress)),repairAddress=playerMember(L"castleRepair",sizeof(CastleRepair::State)),castleAddress=playerMember(L"castle",sizeof(int));
 if(!progressAddress||!repairAddress||!castleAddress){std::fprintf(stderr,"Exact owned QA castle field metadata unavailable\n");return 10;}
 Stats st,check;Roster owned,eligible,ownedCheck,eligibleCheck;MergeBoard::GearShapeTable geometry,geometryCheck;
 CastleMenuModel::Progress progress,progressCheck;CastleRepair::State repair,repairCheck;int castle=0,castleCheck=0;Shape boardShape;
 int stage=0,wave=0,nextStage=0,nextWave=0,npc=-1;long long enemy=0,lives=0;bool ready=false,choosing=true,lost=true;
 for(int attempt=0;attempt<20;++attempt){
  bool okay=member(runAddress,offsetof(Run,stage),stage)&&member(runAddress,offsetof(Run,wave),wave)&&member(runAddress,offsetof(Run,enemyHp),enemy)&&member(runAddress,offsetof(Run,lives),lives)&&member(runAddress,offsetof(Run,monsterNpc),npc)&&member(runAddress,offsetof(Run,choosing),choosing)&&member(runAddress,offsetof(Run,lost),lost)
   &&memory(statAddress,&st,sizeof(st))&&memory(ownedAddress,&owned,sizeof(owned))&&memory(eligibleAddress,&eligible,sizeof(eligible))&&memory(shapes,&geometry,sizeof(geometry))&&memory(progressAddress,&progress,sizeof(progress))&&memory(repairAddress,&repair,sizeof(repair))&&memory(castleAddress,&castle,sizeof(castle))&&member(runAddress,offsetof(Run,shape),boardShape);
  Sleep(15);
  okay=okay&&memory(statAddress,&check,sizeof(check))&&memory(ownedAddress,&ownedCheck,sizeof(ownedCheck))&&memory(eligibleAddress,&eligibleCheck,sizeof(eligibleCheck))&&memory(shapes,&geometryCheck,sizeof(geometryCheck))&&member(runAddress,offsetof(Run,stage),nextStage)&&member(runAddress,offsetof(Run,wave),nextWave)&&memory(progressAddress,&progressCheck,sizeof(progressCheck))&&memory(repairAddress,&repairCheck,sizeof(repairCheck))&&memory(castleAddress,&castleCheck,sizeof(castleCheck));
  if(okay&&castle==castleCheck&&castle==stage&&stage>=0&&stage<19&&wave>=0&&wave<15&&!choosing&&!lost&&MonsterParts::enemy(npc)&&stage==nextStage&&wave==nextWave&&!memcmp(&st,&check,sizeof(st))&&!memcmp(&owned,&ownedCheck,sizeof(owned))&&!memcmp(&eligible,&eligibleCheck,sizeof(eligible))&&!memcmp(&geometry,&geometryCheck,sizeof(geometry))&&!memcmp(&progress,&progressCheck,sizeof(progress))&&!memcmp(&repair,&repairCheck,sizeof(repair))&&st.heroHealth>0&&st.weapon>0&&enemy>0&&lives>0){ready=true;break;}Sleep(50);
 }
 if(!ready)return 8;
 for(int g=0;g<GearCount;++g)for(int l=1;l<=MaxLevel;++l)if(geometry.w[g][l]<1||geometry.w[g][l]>8||geometry.h[g][l]<1||geometry.h[g][l]>8)return 9;
 const int clamped=CastleMenuModel::Clamp(castle),attackBonus=roomBonus(progress,repair,castle,CastleRoomGrowth::HeroAttack)+CastleMenuModel::Attack(progress,clamped)+CastleMenuModel::All(progress,clamped),gunRoom=roomBonus(progress,repair,castle,CastleRoomGrowth::TurretDamage),intact=repair.castle==castle?CastleRepair::effect(repair,CastleRepair::Turret,100):100,gunLevel=CastleMenuModel::TurretLevel(progress,castle);
 const long long baseCannon=std::max(1LL,st.weapon*100/(100+attackBonus)*CastleMenuModel::CannonTurnPercent(castle,gunLevel)/100*(100+gunRoom)/100*intact/100);int capacity=0;for(unsigned row:boardShape.rows)for(;row;row&=row-1)++capacity;
 std::printf("{\"read_only\":true,\"pid\":%lu,\"stage\":%d,\"wave\":%d,\"stats_bytes\":%zu,\"run_bytes\":%zu,\"stats\":{\"weapon\":%lld,\"heroHealth\":%lld,\"heroArmor\":%lld,\"realVitals\":%s,\"partyAttack\":[%lld,%lld],\"armor\":[",strtoul(argv[1],nullptr,10),stage,wave,sizeof(Stats),sizeof(Run),st.weapon,st.heroHealth,st.heroArmor,st.realVitals?"true":"false",st.partyAttack[0],st.partyAttack[1]);
 for(int g=0;g<GearCount;++g){std::printf("%s[",g?",":"");for(int l=0;l<MaxLevel;++l)std::printf("%s%lld",l?",":"",st.armor[g][l]);std::printf("]");}
 std::printf("],\"crew\":[");for(int c=0;c<64;++c)std::printf("%s{\"power\":%lld,\"trait\":%d,\"cannonSupportPct\":%d,\"summon\":%s}",c?",":"",st.crew[c].power,st.crew[c].trait,st.crew[c].cannonSupportPct,st.crew[c].summon?"true":"false");
 std::printf("]},\"owned\":");roster(owned);std::printf(",\"eligible\":");roster(eligible);std::printf(",\"gear_shapes\":[");
 for(int g=0;g<GearCount;++g){std::printf("%s[",g?",":"");for(int l=1;l<=MaxLevel;++l)std::printf("%s[%d,%d]",l>1?",":"",geometry.w[g][l],geometry.h[g][l]);std::printf("]");}
 std::printf("],\"actual_capacity\":%d,\"cannon_base\":%lld,\"cannon_inputs\":{\"attack_bonus\":%d,\"turret_level\":%d,\"room_bonus\":%d,\"intact_pct\":%d}}\n",capacity,baseCannon,attackBonus,gunLevel,gunRoom,intact);SymCleanup(process);CloseHandle(process);return 0;
}
