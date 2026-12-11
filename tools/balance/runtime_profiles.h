#pragma once
#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/Data/MergeTreeData.h"
#include "../../Classes/GridItemCatalog.h"
#include "../../cocos2d/external/json/document.h"
#include <cassert>
#include <fstream>
#include <sstream>
namespace BalanceQA {
// Same catalog and detail progression as native GridGearPart/configure.
// A representative detail is a declared model input, never physical ownership.
inline void configureCaptainShapes(int swordDetail=0){
 for(int g=0;g<MergeRoulette::GearCount;++g)for(int l=1;l<=MergeRoulette::MaxLevel;++l){
  int detail=MergeTrees::GearDetail(MergeRoulette::Sword,swordDetail,l);
  MergeBoard::SetGearShape(g,l,g==0?GridItems::WeaponColumns(0,detail):1,g==0?GridItems::WeaponRows(0,detail):1);
 }
}
struct NativeProfile {
 MergeRoulette::Stats stats;MergeRoulette::Roster owned,eligible;int stage=0;
 long long baseCannon=0;std::vector<MergeRoulette::Block> opening;int shapes[MergeRoulette::GearCount][MergeRoulette::MaxLevel][2]={};
 void applyShapes()const{for(int g=0;g<MergeRoulette::GearCount;++g)for(int l=1;l<=MergeRoulette::MaxLevel;++l)MergeBoard::SetGearShape(g,l,shapes[g][l-1][0],shapes[g][l-1][1]);}
};
inline NativeProfile loadNativeProfile(const char* path){
 std::ifstream file(path,std::ios::binary);assert(file);std::ostringstream buffer;buffer<<file.rdbuf();std::string text=buffer.str();rapidjson::Document doc;doc.Parse(text.c_str());assert(!doc.HasParseError()&&doc.IsObject()&&doc["read_only"].GetBool());
 NativeProfile p;p.stage=doc["stage"].GetInt();assert(p.stage>=0&&p.stage<19);
 // Cannon quotes must be supplied with their provenance, never guessed from
 // a funded reference progression or a potentially different current board.
 assert(doc.HasMember("cannon_base")&&doc["cannon_base"].IsInt64());p.baseCannon=doc["cannon_base"].GetInt64();assert(p.baseCannon>0);
 const auto& s=doc["stats"];p.stats.realVitals=s["realVitals"].GetBool();p.stats.weapon=s["weapon"].GetInt64();p.stats.heroHealth=s["heroHealth"].GetInt64();p.stats.heroArmor=s["heroArmor"].GetInt64();assert(p.stats.realVitals&&p.stats.weapon>0&&p.stats.heroHealth>0&&p.stats.heroArmor>=0);
 for(int h=0;h<2;++h)p.stats.partyAttack[h]=s["partyAttack"][h].GetInt64();
 for(int g=0;g<MergeRoulette::GearCount;++g)for(int l=0;l<MergeRoulette::MaxLevel;++l){p.stats.armor[g][l]=s["armor"][g][l].GetInt64();assert(p.stats.armor[g][l]>=0);for(int n=0;n<2;++n){p.shapes[g][l][n]=doc["gear_shapes"][g][l][n].GetInt();assert(p.shapes[g][l][n]>=1&&p.shapes[g][l][n]<=8);}}
 for(int c=0;c<64;++c){auto& to=p.stats.crew[c];const auto& from=s["crew"][c];to.power=from["power"].GetInt64();to.trait=(MergeRoulette::Trait)from["trait"].GetInt();to.cannonSupportPct=from["cannonSupportPct"].GetInt();to.summon=from["summon"].GetBool();assert(to.power>=0&&to.trait>=0&&to.trait<=MergeRoulette::Burn&&to.cannonSupportPct>=0);}
 for(int source=0;source<2;++source){auto& r=source?p.eligible:p.owned;const auto& list=doc[source?"eligible":"owned"];assert(list.IsArray());for(auto it=list.Begin();it!=list.End();++it){int role=(*it)[0].GetInt(),star=(*it)[1].GetInt(),id=(*it)[2].GetInt();assert(role==MergeTrees::Role(id)&&star==MergeTrees::Star(id)&&r.add(role,star,id));}}
 p.applyShapes();assert(doc.HasMember("opening_run")&&doc["opening_run"].IsString());
 MergeRoulette::Run initial;assert(initial.decode(doc["opening_run"].GetString())&&initial.board.size()==3);
 const int heroes=1+(p.stats.partyAttack[0]>0?1:0)+(p.stats.partyAttack[1]>0?1:0);
 for(int i=0;i<heroes;++i){auto b=initial.board[i];assert(b.family==MergeRoulette::Sword&&b.level==1);b.x=b.y=0;p.opening.push_back(b);}
 return p;
}
}
