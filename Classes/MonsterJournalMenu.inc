namespace MonsterJournalMenu {
static int selected=0;
static void portrait(int npc,int x,int foot,int width,int height){
 const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf<0||cmf>=MAXCMF)return;
 if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 const int pose=crewPos[npc*5];
 if(!cmfMotionImgSize[cmf]||pose<0||pose>=cmf_m_cnt[cmf])return;
 const auto* b=cmfMotionImgSize[cmf]+pose*4;
 const float z=std::min(width/(float)Max(1,(int)b[2]),height/(float)Max(1,(int)b[3]));
 DrawCmfDetailShadow(cmf,pose,x,foot+(int)((b[1]+b[3])*z),LEFT,z);
}
static void draw(int x,int top,int w,int bottom){
 using namespace ProgressionUi;
 const int npc=selected+3;const auto& s=robin.monsterJournal;
 DrawMenuRoomBackdrop(x+16,top-12,w-32,154,1,0);
 portrait(npc,x+90,top-144,122,112);
 text(textId[TEXT_MONSTERNAME_START+npc],x+w/2+48,top-24,w-190,UiTextSizeZoom(PixelTextStyle::Medium));
 char line[160];snprintf(line,sizeof(line),u8"누적 처치 %d마리",s.kills[selected]);
 text(line,x+w/2+48,top-68,w-190,UiTextSizeZoom(PixelTextStyle::Small));
 text(u8"모험에서 처치할 때마다 기록 · 종별 달성 보상",DX/2,top-172,w-24,UiTextSizeZoom(PixelTextStyle::Small),0xAEC4B9);
 const int rewardTop=top-212,cw=(w-32)/4;
 for(int t=0;t<MonsterJournal::Tiers;++t){
  const int left=x+16+t*cw;const bool done=(s.claims[selected]&(1<<t))!=0,ready=MonsterJournal::ready(s,selected,t);
  DrawPixelPanel(left,rewardTop,cw-6,128,0x152D37,ready?0xF2C17D:0x65827F);
  snprintf(line,sizeof(line),u8"%d마리",MonsterJournal::threshold(t));text(line,left+(cw-6)/2,rewardTop-8,cw-10,UiTextSizeZoom(PixelTextStyle::Small));
  snprintf(line,sizeof(line),u8"골드 %d",MonsterJournal::gold(t));text(line,left+(cw-6)/2,rewardTop-36,cw-10,UiTextSizeZoom(PixelTextStyle::Small));
  snprintf(line,sizeof(line),u8"다이아 %d",MonsterJournal::gems(t));text(line,left+(cw-6)/2,rewardTop-62,cw-10,UiTextSizeZoom(PixelTextStyle::Small));
  DrawUiButton(left+4,rewardTop-88,cw-14,34,done?u8"수령 완료":ready?u8"받기":u8"미달성",ready?TOUCH_FUNC_MONSTER_CLAIM+t:0,false,ready);
 }
 const int listTop=rewardTop-148,listBottom=bottom+40,height=Max(1,listTop-listBottom),cols=4,pitch=(w-32)/cols,rowH=132;
 scT[MENU_SHOP]=Max(0,((MonsterJournal::Species+cols-1)/cols)*rowH-height);scY[MENU_SHOP]=Max(0,Min(scT[MENU_SHOP],scY[MENU_SHOP]));
 SetSectionClip(x+12,listTop,w-24,height,false);
 for(int i=0;i<MonsterJournal::Species;++i){
  const int left=x+16+(i%cols)*pitch,y=listTop-(i/cols)*rowH+scY[MENU_SHOP];if(y<listBottom||y-rowH>listTop)continue;
  DrawQuietCardFrame(left,y,pitch-8,rowH-8,1,i==selected,ITEM_CREW);
  portrait(i+3,left+(pitch-8)/2,y-76,pitch-24,66);
  SetFontColor(0xF2E7CB);FittedTextStrSolid(textId[TEXT_MONSTERNAME_START+i+3],left+(pitch-8)/2,y-80,pitch-16,24,UiTextSizeZoom(PixelTextStyle::Small),CENTER,false);
  snprintf(line,sizeof(line),u8"%d마리%s",s.kills[i],s.claims[i]==15?u8" ✓":"");
  FittedTextStrSolid(line,left+(pitch-8)/2,y-106,pitch-16,22,UiTextSizeZoom(PixelTextStyle::Small),CENTER,false);
  if(y<=listTop&&y-rowH+8>=listBottom)SetRectPoint(left,y,pitch-8,rowH-8,TOUCH_FUNC_MONSTER_PICK+i);
 }
 UnSectionClip(false);DrawScroll(x+w-8,listTop,height,MENU_SHOP);
 if(!notice.empty())text(notice.c_str(),DX/2,bottom+14,w-24,UiTextSizeZoom(PixelTextStyle::Small),0xFFD183);
}
}
void MonsterJournalOpen(){
 touchFunc(TOUCH_FUNC_SHOP);PlayKey(PLAYER);systemKey=0;ProgressionOpen(12);
}
bool MonsterJournalCommand(int cmd){
 if(cmd==TOUCH_FUNC_MONSTER_JOURNAL){MonsterJournalOpen();return true;}
 if(ProgressionUi::view!=12||curMenu!=MENU_SHOP)return false;
 if(cmd>=TOUCH_FUNC_MONSTER_PICK&&cmd<TOUCH_FUNC_MONSTER_PICK_END){MonsterJournalMenu::selected=cmd-TOUCH_FUNC_MONSTER_PICK;ProgressionUi::notice.clear();return true;}
 if(cmd<TOUCH_FUNC_MONSTER_CLAIM||cmd>=TOUCH_FUNC_MONSTER_CLAIM_END)return false;
 const int i=MonsterJournalMenu::selected,t=cmd-TOUCH_FUNC_MONSTER_CLAIM;
 if(!MonsterJournal::ready(robin.monsterJournal,i,t))return true;
 const long long gold=robin.gold,gems=robin.coin;
 const Progression::Reward reward{MonsterJournal::gold(t),MonsterJournal::gems(t),0};
 if(!Progression::fits(reward,gold,gems,robin.heart,GOLD_MAX)){ProgressionUi::notice=u8"재화 보유 한도를 확인하세요";return true;}
 robin.monsterJournal.claims[i]|=1<<t;robin.gold+=reward.gold;robin.coin+=reward.gems;
 SaveGame();
 if(!NetCheckpoint()){ProgressionUi::notice=u8"보상을 보관했습니다. 저장을 재시도합니다";return true;}
 UiAttentionInvalidate();ProgressionUi::notice=u8"도감 보상을 받았습니다";PlayMusic(M_COIN);return true;
}
