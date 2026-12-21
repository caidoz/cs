// Public defense snapshots contain no wallet or account-save replacement.
namespace {
using AsyncWriter=rapidjson::Writer<rapidjson::StringBuffer>;
void asyncNumber(AsyncWriter& w,const char* key,long long value){w.Key(key);w.Int64(value);}
void asyncGear(AsyncWriter& w,const ITEM& item){
 w.StartObject();asyncNumber(w,"type",item.type);asyncNumber(w,"detail",item.detail);asyncNumber(w,"grade",item.grade);asyncNumber(w,"level",item.lv);asyncNumber(w,"enhance",item.cooldown);asyncNumber(w,"source",item.type==EMPTY?0:item.id);
 w.Key("options");w.StartArray();for(const auto& pair:item.option){w.StartArray();w.Int(pair[0]);w.Int(pair[1]);w.EndArray();}w.EndArray();
 w.Key("sockets");w.StartArray();for(auto n:item.socket)w.Int(n);w.EndArray();w.EndObject();
}
std::vector<Block> asyncFormation(Run& formation){
 formation.board.clear();formation.tray.clear();
 const auto place=[&](Block b){for(int turn=0;turn<(b.family<Roles?1:2);++turn){b.rot=turn!=0;for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x){b.x=x;b.y=y;Run conservative=formation;for(auto& old:conservative.board){old.cells=0;old.geometryExplicit=true;}Block rect=b;rect.cells=0;rect.geometryExplicit=true;if(conservative.fits(rect)){formation.board.push_back(b);return true;}}}return false;};
 for(int g=0;g<GearCount;++g){const ITEM& item=robin.charData[ROBIN].equip[costumeSlots[g]];if(item.type==EMPTY)continue;
  Block b;b.family=Sword+g;b.level=1;b.ownedId=item.id;b.ownedDetail=item.detail;b.ownedGrade=item.grade;b.ownedPower=std::max(1LL,std::min(100000000LL,GetEquipPower((ITEM*)&item,std::max(1,(int)item.lv))));MergeBoardGearShape((ITEM*)&item,&b.ownedW,&b.ownedH,&b.cells);b.geometryExplicit=true;place(b);
 }
 bool chosen[64]={};const int seats=CrewPreset::slots(CrewPresetCollectedCount());
 for(int seat=0;seat<seats;++seat){const int c=CrewPreset::get(robin.progression[CrewPreset::StateIndex],seat);
  if(c<0||c>=64||chosen[c]||!combatHeroAvailable(MergeTrees::OwnerHero(c)))continue;
  bool owned=false;for(int n=0;n<GetMaxInven();++n){const ITEM& item=robin.inven[n];if(item.type==ITEM_CREW&&item.detail==c&&item.count>0&&item.lv>0){owned=true;break;}}
  if(owned){chosen[c]=true;Block b;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.crew=c;place(b);}
 }
 return formation.board;
}
long long asyncRead(const rapidjson::Value& v,const char* key,long long fallback=-1){return v.IsObject()&&v.HasMember(key)&&v[key].IsInt64()?v[key].GetInt64():fallback;}
bool asyncItem(const rapidjson::Value& v,ITEM& item,int h,int slot){
 item=ITEM();const auto type=asyncRead(v,"type");if(type==EMPTY){item.type=EMPTY;return true;}
 const int expected=slot<6?slot*3+h:slot==6?ITEM_NECK:ITEM_RING;
 const auto detail=asyncRead(v,"detail"),grade=asyncRead(v,"grade"),level=asyncRead(v,"level"),enhance=asyncRead(v,"enhance");
 if(type!=expected||detail<0||detail>=itemStartCnt[expected+1]-itemStartCnt[expected]||grade<0||grade>5||level<1||level>255||enhance<0||enhance>65535||!v.HasMember("options")||!v["options"].IsArray()||v["options"].Size()!=12||!v.HasMember("sockets")||!v["sockets"].IsArray()||v["sockets"].Size()!=6)return false;
 item.type=(unsigned char)type;item.detail=(unsigned char)detail;item.grade=(unsigned char)grade;item.lv=(unsigned char)level;item.cooldown=(unsigned short)enhance;item.count=1;item.value=MakeItemValue(item.type,item.detail,item.grade,item.lv);
 if(v.HasMember("native_value")){if(!v["native_value"].IsInt())return false;item.value=v["native_value"].GetInt();}
 if(v.HasMember("sub_type")){if(!v["sub_type"].IsInt())return false;item.subValueType=v["sub_type"].GetInt();}
 if(v.HasMember("sub_value")){if(!v["sub_value"].IsInt())return false;item.subValue=v["sub_value"].GetInt();}
 if(v.HasMember("set")){if(!v["set"].IsInt())return false;item.set=v["set"].GetInt();}
 for(int n=0;n<12;++n){const auto& pair=v["options"][n];if(!pair.IsArray()||pair.Size()!=2||!pair[0].IsInt()||!pair[1].IsInt())return false;item.option[n][0]=pair[0].GetInt();item.option[n][1]=pair[1].GetInt();if(item.option[n][0]!=EMPTYINT&&(item.option[n][0]<0||item.option[n][0]>=TOTALITEMOPTION))return false;}
 for(int n=0;n<6;++n){if(!v["sockets"][n].IsInt())return false;item.socket[n]=v["sockets"][n].GetInt();if(item.socket[n]!=EMPTYINT&&(item.socket[n]<0||item.socket[n]>255))return false;}
 return true;
}
#include "SavedDefenseQuote.inc"
}
std::string MergeRouletteAsyncDefenseProfile(){
 if(active||drawHandle!=MD_LOBBY||!EarlyModeUnlocked(EarlyProgression::Siege))return "";
 const int oldHero=curHero;static OBJECT actor;actor=ao[PLAYER];const int oldArmor=extraArmor;
 SetPlayerHero(ROBIN);configure();Run formation;formation.roster=&roster;formation.stage=robin.castle;formation.setBattleShape(robin.castle,ProgressionGridLevel());asyncFormation(formation);
 rapidjson::StringBuffer b;AsyncWriter w(b);w.StartObject();asyncNumber(w,"version",1);asyncNumber(w,"revision",gNetRevision);asyncNumber(w,"castle",robin.castle);asyncNumber(w,"grid",ProgressionGridLevel());
 unsigned mask=1;for(int h=1;h<3;++h)if(IsGetHero(h))mask|=1u<<h;asyncNumber(w,"heroes",mask);asyncNumber(w,"cannon",cannonShell());asyncNumber(w,"bonus",CastleTeamBonus(2));asyncNumber(w,"weapon",stats.weapon);asyncNumber(w,"health",stats.heroHealth);asyncNumber(w,"guard",stats.heroArmor);
 w.Key("party");w.StartArray();for(auto n:stats.partyAttack)w.Int64(n);w.EndArray();w.Key("armor");w.StartArray();for(const auto& row:stats.armor){w.StartArray();for(auto n:row)w.Int64(n);w.EndArray();}w.EndArray();
 w.Key("crews");w.StartArray();for(const auto& c:stats.crew){w.StartObject();asyncNumber(w,"power",c.power);asyncNumber(w,"trait",c.trait);w.Key("summon");w.Bool(c.summon);w.EndObject();}w.EndArray();
 w.Key("equipment");w.StartArray();for(int h=0;h<3;++h){w.StartArray();for(const ITEM& item:robin.charData[h].equip)asyncGear(w,item);w.EndArray();}w.EndArray();
 w.Key("roster");w.StartArray();for(int c=0;c<64;++c){const int role=MergeTrees::Role(c),star=MergeTrees::Star(c);for(int n=0;n<roster.count[role][star];++n)if(roster.crew[role][star][n]==c){w.Int(c);break;}}w.EndArray();
 w.Key("pool");w.StartArray();for(auto f:pool)w.Int(f);w.EndArray();w.Key("board");w.StartArray();for(const auto& card:formation.board){w.StartObject();asyncNumber(w,"family",card.family);asyncNumber(w,"level",card.level);asyncNumber(w,"crew",card.crew);asyncNumber(w,"x",card.x);asyncNumber(w,"y",card.y);w.Key("rot");w.Bool(card.rot);asyncNumber(w,"w",Wide(card));asyncNumber(w,"h",Tall(card));asyncNumber(w,"detail",card.ownedDetail);asyncNumber(w,"grade",card.ownedGrade);asyncNumber(w,"power",card.ownedPower);w.EndObject();}w.EndArray();w.EndObject();
 curHero=oldHero;ao[PLAYER]=actor;extraArmor=oldArmor;configure();ao[PLAYER]=actor;extraArmor=oldArmor;return b.GetString();
}
bool MergeRouletteBeginAsyncSiege(const std::string& raw,const std::string& name,const std::string& picture){
 if(!FeatureAvailability::pvp()&&AsyncSiege::battle.empty())return false;
 if(active||raw.size()>65536||!EarlyModeUnlocked(EarlyProgression::Siege))return false;
 rapidjson::Document d;if(d.Parse(raw.c_str()).HasParseError()||!d.IsObject())return false;
 const bool automatic=asyncRead(d,"version")==2;Stats savedStats;
 if(automatic){std::string quote;
#ifdef GAMEDEBUG
  const auto before=QAAccountSnapshot();
#endif
  if(!asyncQuoteSavedDefense(d,quote,savedStats))return false;if(d.Parse(quote.c_str()).HasParseError())return false;
#ifdef GAMEDEBUG
  if(before!=QAAccountSnapshot())return false;
  if(const char* path=getenv("CS_CASTLE_REVIEW_PATH")){std::ofstream f(std::string(path)+"saved-defense-quote.json");f<<quote;}
#endif
 }
 if(asyncRead(d,"version")!=1)return false;
 const int castle=(int)asyncRead(d,"castle"),grid=(int)asyncRead(d,"grid"),mask=(int)asyncRead(d,"heroes");
 if(castle<0||castle>18||grid<0||grid>4||mask<1||mask>7||!(mask&1))return false;
 const char* arrays[]={"party","armor","crews","equipment","roster","pool","board"};for(auto key:arrays)if(!d.HasMember(key)||!d[key].IsArray())return false;
 if(d["party"].Size()!=2||d["armor"].Size()!=6||d["crews"].Size()!=64||d["equipment"].Size()!=3||d["pool"].Size()<3||d["pool"].Size()>10||d["roster"].Size()>64||(!automatic&&d["board"].Empty())||d["board"].Size()>36)return false;
 Stats remote;remote.realVitals=true;remote.weapon=asyncRead(d,"weapon");remote.heroHealth=asyncRead(d,"health");remote.heroArmor=asyncRead(d,"guard");const auto cannon=asyncRead(d,"cannon");const int bonus=(int)asyncRead(d,"bonus");
 if(remote.weapon<1||remote.weapon>100000000||remote.heroHealth<1||remote.heroHealth>1000000000000000LL||remote.heroArmor<0||remote.heroArmor>1000000000000000LL||cannon<1||cannon>1000000000000000LL||bonus<0||bonus>10000)return false;
 for(int h=0;h<2;++h){const auto& v=d["party"][h];if(!v.IsInt64()||v.GetInt64()<0||v.GetInt64()>100000000||(!(mask&(1<<(h+1)))&&v.GetInt64()))return false;remote.partyAttack[h]=v.GetInt64();}
 for(int g=0;g<6;++g){if(!d["armor"][g].IsArray()||d["armor"][g].Size()!=6)return false;for(int l=0;l<6;++l){const auto& v=d["armor"][g][l];if(!v.IsInt64()||v.GetInt64()<0||v.GetInt64()>1000000000000000LL)return false;remote.armor[g][l]=v.GetInt64();}}
 for(int c=0;c<64;++c){const auto& v=d["crews"][c];const auto power=asyncRead(v,"power"),trait=asyncRead(v,"trait");if(power<0||power>100000000000LL||trait<0||trait>5||!v.HasMember("summon")||!v["summon"].IsBool())return false;remote.crew[c].power=power;remote.crew[c].trait=(Trait)trait;remote.crew[c].summon=v["summon"].GetBool();}
 static ITEM equipment[3][TOTALEQUIP];for(int h=0;h<3;++h){const auto& row=d["equipment"][h];if(!row.IsArray()||row.Size()!=TOTALEQUIP)return false;for(int g=0;g<TOTALEQUIP;++g)if(!asyncItem(row[g],equipment[h][g],h,g))return false;}
 Roster roster;for(const auto& v:d["roster"].GetArray()){if(!v.IsInt()||v.GetInt()<0||v.GetInt()>=64)return false;const int c=v.GetInt();if(!(mask&(1<<MergeTrees::OwnerHero(c))))return false;roster.add(MergeTrees::Role(c),MergeTrees::Star(c),c);}
 std::vector<int> pool;for(const auto& v:d["pool"].GetArray()){if(!v.IsInt()||v.GetInt()<0||v.GetInt()>=FamilyCount||std::find(pool.begin(),pool.end(),v.GetInt())!=pool.end())return false;pool.push_back(v.GetInt());}
 if(std::find(pool.begin(),pool.end(),Sword)==pool.end())return false;for(auto f:pool)if(f<Roles&&!roster.has(f,1))return false;
 Run opponent;opponent.setBattleShape(castle,grid);
 for(const auto& v:d["board"].GetArray()){
  Block b;b.family=(int)asyncRead(v,"family");b.level=(int)asyncRead(v,"level");b.crew=(int)asyncRead(v,"crew");b.x=(int)asyncRead(v,"x");b.y=(int)asyncRead(v,"y");const int w=(int)asyncRead(v,"w"),h=(int)asyncRead(v,"h");if(!v.HasMember("rot")||!v["rot"].IsBool())return false;b.rot=v["rot"].GetBool();
  if(b.family<0||b.family>=FamilyCount||b.level<1||b.level>MaxLevel||w<1||w>8||h<1||h>4)return false;
  if(b.family<Roles){if(b.crew<0||b.crew>=64||MergeTrees::Role(b.crew)!=b.family||!MergeTrees::SavedStar(b.crew,b.level)||!(mask&(1<<MergeTrees::OwnerHero(b.crew)))||w!=1||h!=2||b.rot)return false;}
  else{const auto& item=equipment[0][costumeSlots[b.family-Sword]];b.ownedDetail=(int)asyncRead(v,"detail");b.ownedGrade=(int)asyncRead(v,"grade");b.ownedPower=asyncRead(v,"power");if(item.type==EMPTY||b.level!=1||b.ownedDetail!=item.detail||b.ownedGrade!=item.grade||b.ownedPower<0||b.ownedPower>100000000)return false;b.ownedId=SavedSiege::VirtualItem+b.family;b.ownedW=b.rot?h:w;b.ownedH=b.rot?w:h;const auto shape=EquipmentFootprint::of(item.type,item.detail);b.cells=shape.w==b.ownedW&&shape.h==b.ownedH?shape.cells:0;b.geometryExplicit=true;}
  if(!opponent.fits(b))return false;opponent.board.push_back(b);
 }
 const auto board=opponent.board;
 if(automatic)remote=savedStats;
 lobbySkipDeparture=true;Siege::begin();lobbySkipDeparture=false;if(!active)return false;
 SavedSiege::active=true;SavedSiege::reported=false;SavedSiege::name=name;SavedSiege::picture=picture;SavedSiege::mask=mask;SavedSiege::roster=roster;std::memcpy(SavedSiege::equipment,equipment,sizeof(equipment));
 Siege::castle=castle;siegeHullStage=castle;Siege::region=RaidRegionScenery::regionForStage(castle);Siege::foeStats=remote;Siege::foeCannonDamage=cannon;
 for(int g=0;g<GearCount;++g){ITEM base=equipment[0][costumeSlots[g]];if(base.type==EMPTY){base=ITEM();base.type=ownedGearTypes[g];base.lv=1;for(auto& pair:base.option)pair[0]=EMPTYINT;for(auto& socket:base.socket)socket=EMPTYINT;}
  for(int l=0;l<MaxLevel;++l){auto& item=Siege::foeEquipment[g][l];item=base;item.detail=MergeTrees::GearDetail(Sword+g,base.detail,l+1);item.value=MakeItemValue(item.type,item.detail,item.grade,item.lv);MergeBoardGearShape(&item,&SavedSiege::shapes[g][l][0],&SavedSiege::shapes[g][l][1],&SavedSiege::shapeMasks[g][l]);}
 }
 Siege::foe=Run();Siege::foe.roster=&SavedSiege::roster;Siege::foe.stage=castle;Siege::foe.rng=((unsigned)MC_knlCurrentTimeStamp()*2654435761u)|1;Siege::foe.setBattleShape(castle,grid);Siege::foe.visualGearShapes=&SavedSiege::shapes[0][0][0];Siege::foe.visualGearMasks=&SavedSiege::shapeMasks[0][0];Siege::foe.start(pool,treeWeights);Siege::foe.unlimitedActions=true;Siege::foe.board=board;Siege::foe.tray.clear();
 Siege::foeHero=hero;std::memcpy(Siege::foeHero.equip,equipment[0],sizeof(Siege::foeHero.equip));for(int g=0;g<TOTALEQUIP;++g)Siege::foeHero.equipImg[g]=equipment[0][g].type==EMPTY?0:equipment[0][g].detail+1;
 // Both sides begin with their actual prepared equipment/crew formation.
 // A saved defense is not a fresh three-symbol draw; its reels stay empty
 // until that side pays for a real roulette action.
 if(SupplyScene::ready){run.board=SupplyScene::formation.board;run.tray=SupplyScene::formation.tray;SupplyScene::ready=false;}
 else {asyncFormation(run);run.tray.clear();}
 introElapsed=-1;hasReelSymbols=false;
 Siege::parkedReelKnown[0]=Siege::parkedReelKnown[1]=false;
 Siege::refRows=std::max(run.shape.height,Siege::foe.shape.height);Siege::phase=0;Siege::showTurn(true);updateHeroCostume(false);
 const auto mine=SiegeVitals::profile(stats.heroHealth,stats.heroArmor,(int)robin.castle,CastleTeamBonus(2));
 const auto theirs=SiegeVitals::profile(remote.heroHealth,remote.heroArmor,castle,bonus);
 Siege::heroMax=mine.hero;Siege::castleMax=mine.castle;Siege::foeHeroMax=theirs.hero;Siege::foeCastleMax=theirs.castle;
 run.castleHealth=run.castleHealthMax=Siege::foe.castleHealth=Siege::foe.castleHealthMax=0;
 run.setVitals(mine.total(),mine.guard);run.lives=run.maxLives;run.enemyHp=run.enemyMax=theirs.total();run.enemyAttack=0;
 Siege::foe.setVitals(theirs.total(),theirs.guard);Siege::foe.lives=Siege::foe.maxLives;Siege::foe.enemyHp=Siege::foe.enemyMax=mine.total();Siege::foe.enemyAttack=0;
 run.enemyGuard=run.enemyGuardMax=Siege::guardOf(Siege::foe,Siege::foeStats);Siege::foe.enemyGuard=Siege::foe.enemyGuardMax=Siege::guardOf(run,stats);
 return true;
}
