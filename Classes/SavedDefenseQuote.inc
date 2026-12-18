// Included in AsyncSiegeBattle's helper namespace. Quotes the frozen public
// loadout with native tables, borrowing one actor and restoring every value.
bool asyncQuoteSavedDefense(const rapidjson::Value& d,std::string& json,Stats& result){
 const int castle=(int)asyncRead(d,"castle"),grid=(int)asyncRead(d,"grid"),mask=(int)asyncRead(d,"heroes");
 if(castle<0||castle>18||grid<0||grid>4||mask<1||mask>7||!(mask&1))return false;
 for(const char* key:{"equipment","experience","skills","presets","flags"})if(!d.HasMember(key)||!d[key].IsArray())return false;
 if(d["equipment"].Size()!=3||d["experience"].Size()!=3||d["skills"].Size()!=3||d["presets"].Size()!=3)return false;
 SavedDefenseContext context;context.castle=castle;
 for(const auto& row:d["flags"].GetArray()){
  if(!row.IsArray()||row.Size()!=3||!row[0].IsInt()||!row[1].IsInt()||!row[2].IsInt())return false;
  const int kind=row[0].GetInt(),i=row[1].GetInt(),v=row[2].GetInt();if(i<0)continue;
  if(kind==2&&i<256)context.statues[i]=v!=0;
  if(kind==4&&i<50)context.progress.parts[i/5][i%5]=(unsigned char)std::max(0,std::min(5,v));
  if(kind==5&&i<50)context.progress.rooms[i/5][i%5]=(unsigned char)std::max(0,std::min(5,v));
  if(kind==6&&i<19&&v)context.progress.owned|=1u<<i;
  if(kind==7&&i==0&&v>=1&&v<=4)context.progress.version=v;
  if(kind==13&&i<(int)sizeof(context.repair)&&v>=0&&v<=255)((unsigned char*)&context.repair)[i]=(unsigned char)v;
 }
 int legacy[5]={};CastleMenuModel::Migrate(context.progress,castle,legacy);CastleRepair::normalize(context.repair,castle);CastleRepair::settle(context.repair,MC_knlCurrentTimeStamp());
 ITEM equipment[3][TOTALEQUIP];
 for(int h=0;h<3;++h){const auto& row=d["equipment"][h];if(!row.IsArray()||row.Size()!=TOTALEQUIP)return false;for(int slot=0;slot<TOTALEQUIP;++slot)if(!asyncItem(row[slot],equipment[h][slot],h,slot))return false;}
 int crewLevel[64]={};
 if(d.HasMember("crew")&&d["crew"].IsArray())for(const auto& row:d["crew"].GetArray()){
  if(!row.IsArray()||row.Size()!=2||!row[0].IsInt()||!row[1].IsInt())return false;const int c=row[0].GetInt(),lv=row[1].GetInt();
  if(c<0||c>=64||lv<1||lv>255)return false;crewLevel[c]=lv;
 }
 static OBJECT savedActor;savedActor=ao[PLAYER];
 struct Restore{OBJECT& actor;int armor;Stats prior;const SavedDefenseContext* context;~Restore(){ao[PLAYER]=actor;extraArmor=armor;stats=prior;gSavedDefenseContext=context;}} restore{savedActor,extraArmor,stats,gSavedDefenseContext};
 gSavedDefenseContext=&context;
 Stats remote;remote.realVitals=true;int levels[3]={};
 for(int h=0;h<3;++h){
  if(!d["experience"][h].IsInt64())return false;
  levels[h]=HeroLevel::advance(1,std::max(0LL,std::min(2147483647LL,(long long)d["experience"][h].GetInt64())),NextExp);
  remote.heroWeaponElement[h]=CombatElement::equipment(equipment[h][EQUIP_WEAPON].type,equipment[h][EQUIP_WEAPON].detail);
  if(h>0&&(mask&(1<<h))){ITEM w=equipment[h][EQUIP_WEAPON];const long long base=w.type==EMPTY?20:std::max(1LL,std::min(100000000LL,GetEquipPower(&w,std::max(1,(int)w.lv))));remote.partyAttack[h-1]=HeroFragmentGrowth::scale(base,levels[h]);remote.partyWeaponDetail[h-1]=w.type==EMPTY?-1:w.detail;}
 }
 ao[PLAYER]=OBJECT();auto& actor=ao[PLAYER];actor.type=actor.cmf=ROBIN;InitStat(&actor);actor.lv=levels[0];actor.exps=(int)d["experience"][0].GetInt64();
 std::memcpy(actor.equip,equipment[0],sizeof(actor.equip));
 if(d["skills"][0].IsArray())for(const auto& row:d["skills"][0].GetArray())if(row.IsArray()&&row.Size()==2&&row[0].IsInt()&&row[1].IsInt()){
  const int i=row[0].GetInt(),v=row[1].GetInt();if(i>=0&&i<TOTAL_SKILL&&v>=-128&&v<=127)actor.skillLv[i]=(signed char)v;
 }
 RefreshStat(&actor);
 remote.weapon=std::max(20LL,std::min(100000000LL,GetEquipPower(&equipment[0][EQUIP_WEAPON],std::max(1,(int)equipment[0][EQUIP_WEAPON].lv))));
 remote.heroHealth=std::max(1LL,actor.ps[PS_HP]);
 for(int slot:{EQUIP_HELM,EQUIP_ARMOR,EQUIP_PANTS,EQUIP_BOOTS})if(equipment[0][slot].type!=EMPTY)remote.heroArmor+=std::max(0LL,GetEquipPower(&equipment[0][slot],std::max(1,(int)equipment[0][slot].lv)));
 remote.heroArmor=std::min(remote.heroArmor*(100+context.team(2))/100,1000000000000000LL);
 remote.heroElement=CombatElement::equipment(equipment[0][EQUIP_ARMOR].type,equipment[0][EQUIP_ARMOR].detail);remote.equippedWeaponElement=remote.heroWeaponElement[0];remote.weaponHero=ROBIN;
 remote.weaponPiercing=actor.ps[PS_IGNORE]>=100;remote.weaponPiercePct=(int)std::max(0LL,std::min(100LL,actor.ps[PS_IGNORE]));remote.weaponStunPct=(int)std::max(0LL,std::min(100LL,actor.ps[PS_STUN]));
 for(int k=0;k<5;++k)remote.weaponProc[k]=(int)std::max(0LL,std::min(100LL,actor.ps[PS_FIREATTACK+k]));
 for(int g=0;g<GearCount;++g)for(int lv=0;lv<MaxLevel;++lv){
  ITEM base=equipment[0][costumeSlots[g]],virtualGear={};const int type=ownedGearTypes[g];const bool same=base.type==type;
  virtualGear.type=type;virtualGear.lv=same?std::max(1,(int)base.lv):1;virtualGear.grade=GRADE_NORMAL;virtualGear.detail=MergeTrees::GearDetail(Sword+g,same?base.detail:0,lv+1);virtualGear.count=1;
  for(auto& pair:virtualGear.option)pair[0]=EMPTYINT;for(auto& socket:virtualGear.socket)socket=EMPTYINT;
  virtualGear.value=MakeItemValue(virtualGear.type,virtualGear.detail,virtualGear.grade,virtualGear.lv);
  if(g==0)remote.weaponDetail[lv]=virtualGear.detail;
  if(DefensiveGear(Sword+g))remote.armor[g][lv]=std::max(0LL,std::min(1000000000000000LL,GetEquipPower(&virtualGear,virtualGear.lv)));
 }
 stats=remote;for(int c=0;c<64;++c)remote.crew[c]=detailCrewStats(c,crewLevel[c],remote.weapon,ROBIN);
 Roster roster;for(int c=0;c<64;++c)if(crewLevel[c]>0&&(mask&(1<<MergeTrees::OwnerHero(c))))roster.add(MergeTrees::Role(c),MergeTrees::Star(c),c);
 MergeCrewGrowth::complete(roster,(unsigned)mask);
 std::vector<int> pool;for(int role=0;role<Roles;++role)if(roster.has(role,1))pool.push_back(role);for(int family=Sword;family<FamilyCount;++family)pool.push_back(family);
 Run formation;formation.setBattleShape(castle,grid);formation.board.clear();
 const auto place=[&](Block b){for(int rotation=0;rotation<(b.family<Roles?1:2);++rotation){b.rot=rotation!=0;for(int y=0;y<formation.shape.height;++y)for(int x=0;x<formation.shape.width;++x){b.x=x;b.y=y;if(formation.fits(b)){formation.board.push_back(b);return true;}}}return false;};
 for(int g=0;g<GearCount;++g){ITEM& item=equipment[0][costumeSlots[g]];if(item.type==EMPTY)continue;Block b;b.family=Sword+g;b.level=1;b.ownedId=SavedSiege::VirtualItem+b.family;b.ownedDetail=item.detail;b.ownedGrade=item.grade;b.ownedPower=std::max(1LL,std::min(100000000LL,GetEquipPower(&item,std::max(1,(int)item.lv))));MergeBoardGearShape(&item,&b.ownedW,&b.ownedH);if(!place(b))return false;}
 bool chosen[64]={};for(const auto& v:d["presets"].GetArray()){if(!v.IsInt())return false;const int c=v.GetInt();if(c<0)continue;if(c>=64||chosen[c]||crewLevel[c]<=0||!(mask&(1<<MergeTrees::OwnerHero(c))))return false;chosen[c]=true;Block b;b.family=MergeTrees::Role(c);b.level=MergeTrees::Star(c);b.crew=c;if(!place(b))return false;}
 const int turret=CastleMenuModel::TurretLevel(context.progress,castle);
 const long long cannon=std::max(1LL,remote.weapon*100/(100+context.team(0))*CastleMenuModel::CannonTurnPercent(castle,turret)/100*(100+context.room(CastleRoomGrowth::TurretDamage))/100*CastleRepair::effect(context.repair,CastleRepair::Turret,100)/100);
 rapidjson::StringBuffer b;AsyncWriter w(b);w.StartObject();asyncNumber(w,"version",1);asyncNumber(w,"castle",castle);asyncNumber(w,"grid",grid);asyncNumber(w,"heroes",mask);asyncNumber(w,"cannon",cannon);asyncNumber(w,"bonus",context.team(2));asyncNumber(w,"weapon",remote.weapon);asyncNumber(w,"health",remote.heroHealth);asyncNumber(w,"guard",remote.heroArmor);
 w.Key("equipment");d["equipment"].Accept(w);
 w.Key("party");w.StartArray();for(auto n:remote.partyAttack)w.Int64(n);w.EndArray();w.Key("armor");w.StartArray();for(const auto& row:remote.armor){w.StartArray();for(auto n:row)w.Int64(n);w.EndArray();}w.EndArray();
 w.Key("crews");w.StartArray();for(const auto& c:remote.crew){w.StartObject();asyncNumber(w,"power",c.power);asyncNumber(w,"trait",c.trait);w.Key("summon");w.Bool(c.summon);w.EndObject();}w.EndArray();
 w.Key("roster");w.StartArray();for(int role=0;role<Roles;++role)for(int star=1;star<=MaxLevel;++star)for(int n=0;n<roster.count[role][star];++n)w.Int(roster.crew[role][star][n]);w.EndArray();
 w.Key("pool");w.StartArray();for(auto n:pool)w.Int(n);w.EndArray();w.Key("board");w.StartArray();for(const auto& card:formation.board){w.StartObject();asyncNumber(w,"family",card.family);asyncNumber(w,"level",card.level);asyncNumber(w,"crew",card.crew);asyncNumber(w,"x",card.x);asyncNumber(w,"y",card.y);w.Key("rot");w.Bool(card.rot);asyncNumber(w,"w",Wide(card));asyncNumber(w,"h",Tall(card));asyncNumber(w,"detail",card.ownedDetail);asyncNumber(w,"grade",card.ownedGrade);asyncNumber(w,"power",card.ownedPower);w.EndObject();}w.EndArray();w.EndObject();
 json=b.GetString();result=remote;return true;
}
