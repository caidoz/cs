// Included inside BossRaidScene after the existing raid save/shop helpers.
using BI=BossInvasion::State;
float lobbyExit(int group){return entryAge<0?0.f:-DY*BaseCamp::ease(entryAge,group*.06f,.5f+group*.06f);}
bool invasionLive(){return robin.bossInvasion.value[BossInvasion::Status]==BossInvasion::Active;}
long long invasionNow(){return (long long)MC_knlCurrentTimeStamp();}
void invasionSave(){if(saveAllowed()){SaveGame();NetCheckpoint();}}
void invasionUpdate(){
 if(!saveAllowed())return;
 auto& campaign=robin.bossInvasion;
 if(BossInvasion::expire(campaign,invasionNow())){
  clearSave();resumeAsk=false;invasionSave();
  message=u8"침공 제한시간이 끝나 임시 골드를 잃었습니다.";messageTime=4;
 }
 if(campaign.value[BossInvasion::Status]==BossInvasion::Hidden&&EarlyModeUnlocked(EarlyProgression::Raid)){
  BossRaid::State legacy;BossShop::Shop legacyShop;BossShop::Meta legacyMeta;
  if(readSave(legacy,legacyShop,legacyMeta))return; // Finish an existing paid legacy battle first.
  BossInvasion::begin(campaign,invasionNow(),std::max(0,std::min(18,run.stage)),std::max(0,std::min(18,combatRegion())));
  invasionAge=0;invasionSave();
 }
}
void invasionSnapshot(){
 if(!invasionLive()||!saveAllowed())return;
 auto& c=robin.bossInvasion;
 for(const auto& boss:state.enemies)if(boss.boss){c.value[BossInvasion::Hp]=std::max(0LL,boss.hp);c.value[BossInvasion::MaxHp]=boss.maxHp;}
 SaveGame();
}
bool invasionClaim(){
 auto& c=robin.bossInvasion;
 if(!invasionLive()||c.value[BossInvasion::Hp]!=0||c.value[BossInvasion::MaxHp]<=0)return false;
 if(BossInvasion::expire(c,invasionNow())){invasionSave();return false;}
 // All rewards and the terminal marker commit in the same whole-profile save.
 std::unique_ptr<ROBINDATA> before(new ROBINDATA(robin));
 const auto overflow=InventoryOverflowSnapshot();
 if(!GenerateShopBoxReward(1))return false;
 std::vector<ITEM> rewards;
 const int count=boxCardItemCnt[0];bool ok=count>0&&count<=GACHA_MAX_REWARD_CARD;
 for(int i=0;i<count&&ok;++i){
  ITEM item=boxCardItem[0][i];
  if(item.type==ITEM_GOLD)item.count=ShopTreasure::GoldReward(1,(int)item.count);
  ok=GetItem(item.type,item.lv,item.detail,item.grade,item.count,false)!=0;
  if(ok){if((IsEquipItemType(item.type)||item.type==ITEM_CREW)&&itemObj>=0&&itemObj<GetMaxInven()){const auto amount=item.count;item=robin.inven[itemObj];item.count=amount;}rewards.push_back(item);}
 }
 if(!ok){robin=*before;InventoryRestoreOverflow(overflow);return false;}
 const long long gain=std::min((long long)c.value[BossInvasion::Gold],std::max(0LL,(long long)GOLD_MAX-robin.gold));
 robin.gold+=gain;c.value[BossInvasion::Gold]=0;c.value[BossInvasion::Status]=BossInvasion::Cleared;
 if(gain){ITEM gold={};gold.type=ITEM_GOLD;gold.count=gain;rewards.push_back(gold);}
 invasionSave();clearSave();
 if(!GotoGachaGranted(rewards.data(),(int)rewards.size(),BOX_PAID1))SharedRewardShow(rewards.data(),(int)rewards.size());
 return true;
}
Box invasionGoldBox(){const float s=scale();return {DX/2-(int)(158*s),DY-AdaptiveUi::portraitTopInset(DX,DY)-(int)(148*s),(int)(316*s),(int)(64*s)};}
void invasionGoldDraw(){
 if(!invasionLive())return;
 const Box b=invasionGoldBox();const float s=scale();
 panel(b,0x17232F,0xD6A53D);portraitGlyph(6,{b.x+(int)(12*s),b.y-(int)(12*s),(int)(40*s),(int)(40*s)});
 outlinedNum(std::max(0LL,(long long)robin.bossInvasion.value[BossInvasion::Gold]-(long long)std::llround(flyingValue())),b.x+(int)(62*s),b.y-(int)(16*s),LEFT,1.35f*s);
}
void invasionLobbyArt(){
 const auto& c=robin.bossInvasion;if(c.value[BossInvasion::Status]!=BossInvasion::Active)return;
 UnSectionClip(false);
 const float s=scale();const int region=(int)c.value[BossInvasion::Region];
 const int npc=kRegionRoster[std::max(0,std::min(STAGEBG_REGION_CNT-1,region))].boss[2];
 const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf>=0&&cmf<MAXCMF){
  if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const int motion=GetNpcNeutralMotion(npc,ticks);const auto* bounds=cmfMotionImgSize[cmf]+motion*4;
  const float zoom=NormalEncounterGroups::monsterZoom(enemyZoom[NativeRig::species(npc)],3)*s;
  const float progress=invasionAge>=0?std::min(1.f,invasionAge/2.2f):1.f;
  const int oldAlpha=m_lgrpAlpha,oldGray=grayScale,oldColor=baseColor;
  SetAlpha(28);grayScale=0;SetColor(0x263348);
  DrawCmfDetail(cmf,motion,(int)(DX+bounds[2]*zoom*(.65f-.45f*progress)),PortraitGame::lobby(DX,DY).ground+(int)(bounds[3]*zoom*.5f),LEFT,zoom,0,true);
  grayScale=oldGray;SetColor(oldColor);SetAlpha(oldAlpha);
 }
 if(invasionAge>=0){
  invasionAge+=std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime());
  panel({0,DY*2/3,DX,(int)(108*s)},0x15212C,0xD49E48);
  label(u8"거대 보스 침공!",DX/2,DY*2/3-(int)(18*s),1.1f*s,0xFFE3A0);
  label(u8"보스레이드 활성화 · 3일 안에 격파하세요",DX/2,DY*2/3-(int)(64*s),.65f*s,0xFFFFFF);
  if(invasionAge>3.2f)invasionAge=-1;
 }
 if(c.value[BossInvasion::Attempts]==0&&invasionAge<0){const Box b=lobbyBox();DrawHandAtTarget(b.x+b.w/2,b.y-b.h/2,ticks/MOTIONDIV,1.6f*s);}
}
void invasionEntryDraw(){
 if(!entryAsk)return;
 static const char* labels[2]={u8"취소",u8"에너지 30 · 출전"};
 static const char* resumeLabels[2]={u8"취소",u8"이어하기"};
 static const int fills[2]={0x33414C,0xD79725};
 const auto& c=robin.bossInvasion;const long long remaining=std::max(0LL,(long long)c.value[BossInvasion::Deadline]-invasionNow());
 char hpLine[100];
 if(c.value[BossInvasion::MaxHp]>0)std::snprintf(hpLine,sizeof(hpLine),u8"남은 HP %lld / %lld · 임시 골드 %lld",(long long)c.value[BossInvasion::Hp],(long long)c.value[BossInvasion::MaxHp],(long long)c.value[BossInvasion::Gold]);
 else std::snprintf(hpLine,sizeof(hpLine),u8"거대 보스 첫 도전 · 클리어 보상: 보물상자");
 char body[400];std::snprintf(body,sizeof(body),u8"제한시간 %lld일 %02lld:%02lld\n%s\n%s\n3일 안에 격파하지 못하면 임시 골드를 잃습니다.\n사용한 에너지는 반환되지 않습니다.",remaining/86400,remaining/3600%24,remaining/60%60,hpLine,enterResume?u8"중단한 전투 이어하기 · 추가 에너지 없음":u8"출전 에너지 30 / 기본 보유량 35");
 ResetRectPoint();DrawUiDialog(u8"보스레이드",body,nullptr,2,enterResume?resumeLabels:labels,nullptr,fills,nullptr);
}
