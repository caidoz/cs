// Formation challenges share the native world, equipment art and card surfaces.
// This file only draws JC1 state; placement, combat and reward receipts live in
// JourneyChallengeModel / GrowthJourneyRuntime.
static void centered(const std::string& value,int x,int top,int width,int color=0xFFFFFF,PixelTextStyle::Size role=PixelTextStyle::Small){
 SetFontColor(color);FittedTextStrSolid(value.c_str(),x,top,width,32*DX/640.f,UiTextSizeZoom(role)*DX/640.f,CENTER);
}
static void healthBar(const char* label,int value,int maximum,int x,int top,int w,int color,float s){
 MemRect(x-6*s,top+6*s,w+12*s,54*s,0x142733);
 char copy[96];snprintf(copy,sizeof(copy),u8"%s  %d / %d",label,std::max(0,value),maximum);
 centered(copy,x+w/2,top,w);
 const int h=(int)(12*s),y=top-32*s;
 MemRect(x,y,w,h,0x14212C);MemRect(x+2*s,y-2*s,(w-4*s)*std::max(0.f,std::min(1.f,value/(float)std::max(1,maximum))),h-4*s,color);
 MemRectFrame(x,y,w,h,0x8A9CA6);
}
static std::string cardName(const JourneyChallenge::Card& card){
 const int id=card.type==ITEM_CREW?TEXT_MONSTERNAME_START+crewData[card.detail*CREWDATASIZE+CREWDATA_TYPE]:TEXT_ITEMNAME_START+GetItemName(card.type,card.detail,card.grade);
 return textId[id];
}
static void cardArt(const JourneyChallenge::Card& card,int x,int top,int side,float s){
 if(card.type==ITEM_CREW){
  const int npc=crewData[card.detail*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  if(cmf<0||cmf>=MAXCMF)return;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const int pose=crewPos[npc*5];const auto* b=cmfMotionImgSize[cmf]+pose*4;
  DrawCmfDetailShadow(cmf,pose,x+side/2,top-side+4*s,RIGHT,std::min(side/(float)std::max(1,(int)b[2]),side/(float)std::max(1,(int)b[3])));
 }else{
  const int icon=GetItemIcon(card.type,card.detail,card.grade);
  if(!DrawItemSeriesInBox(icon,x,top,side,side,32,false))DrawIcon(icon,x,top,side/(float)ITEMICONSIZE,false,false,false,true);
 }
}
static void drawFormationRun(){
 SetColor(0);grayScale=0;
 const float s=DX/640.f;const int left=24*s,width=DX-48*s;
 const int extra=(int)std::max(0.f,std::min(100*s,(DY-850*s)/5.f)),lift=extra*4;
 const int ground=584*s+lift,arenaTop=DY-96*s;
 const int oldX=clipX,oldY=clipY,oldX2=clipX2,oldY2=clipY2;
 DrawRaidRegionPreview(robin.castle,0,arenaTop,DX,std::max(1,arenaTop-ground+(int)(24*s)),12.0);
 if(!sprite[PORTRAIT_RAIL_IMG])LoadImg(PORTRAIT_RAIL_IMG);
 if(sprite[PORTRAIT_RAIL_IMG]){const auto size=sprite[PORTRAIT_RAIL_IMG]->getTexture()->getContentSizeInPixels();
  DrawImage((int)size.width,(int)size.height,0,0,0,ground+14*s,false,0,0,0,0,DX/size.width,sprite[PORTRAIT_RAIL_IMG],PORTRAIT_RAIL_IMG);}
 SetSectionClip(0,arenaTop,DX,arenaTop-ground+24*s,false);
 MergeRouletteOriginalPreview(robin.castle,8*s,ground+148*s,212*s,148*s,true);
 OBJECT captain=ao[PLAYER];captain.type=captain.cmf=ROBIN;
 std::memcpy(captain.equip,robin.charData[ROBIN].equip,sizeof(captain.equip));
 if(cmfLoaded[ROBIN]!=ROBIN)CmfRead(ROBIN,ROBIN);
 const int idle=std::max(0,GetHeroNeutralMotion(ROBIN,frame));
 DrawPlayer(&captain,idle,232*s,ground+8*s,RIGHT,1.2f*s,0,false,true);
 if(run.mode==1){bool seen[6]={};int n=0;for(int cell=0;cell<12&&n<3;++cell){const int card=run.board[cell];if(card<0||seen[card])continue;seen[card]=true;cardArt(run.cards[card],(130-n*44)*s,ground+72*s,58*s,s);++n;}}
 const int enemies[]={ENEMY_SKELETON,ENEMY_KNIGHT,ENEMY_BOAR};
 const int npc=enemies[std::max(0,std::min(2,run.wave))],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf>=0&&cmf<MAXCMF){if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);DrawCmfDetailShadow(cmf,0,488*s,ground+8*s,LEFT,1.2f*s);}
 clipX=oldX;clipY=oldY;clipX2=oldX2;clipY2=oldY2;
 MemRect(0,DY,DX,96*s,0x101C29);MemRect(0,560*s+lift,DX,560*s+lift,0x101C29);
 text(modeName(run.mode),left,DY-14*s,410*s,40*s,PixelTextStyle::Large);
 button(1,u8"일시정지",DX-156*s,DY-16*s,132*s,40*s);
 char copy[128];snprintf(copy,sizeof(copy),u8"%d단계 · 웨이브 %d / 3",run.tier+1,std::min(3,run.wave+1));text(copy,left,DY-60*s,350*s,28*s,PixelTextStyle::Small);
 snprintf(copy,sizeof(copy),u8"남은 행동 %d회",std::max(0,48-run.turn));centered(copy,DX-128*s,DY-60*s,208*s,0xD7E4E8);
 healthBar(u8"내구도",run.hp,100,left,DY-98*s,272*s,0x68C49A,s);
 healthBar(u8"적 체력",run.foeHp,90*(run.tier+1)*(run.wave+1),DX-296*s,DY-98*s,272*s,0xE87C85,s);
 text(u8"내 전투 덱",left,548*s+lift,200*s,28*s,PixelTextStyle::Medium);
 snprintf(copy,sizeof(copy),u8"총 공격력 %d",run.power());centered(copy,DX-160*s,548*s+lift,272*s,0xFFE074,PixelTextStyle::Medium);
 const int gap=8*s,cw=(width-3*gap)/4,ch=76*s+extra;
 const int chosen=run.choice(selected);
 for(int cell=0;cell<12;++cell){
  const int x=left+(cell%4)*(cw+gap),top=510*s+lift-(cell/4)*(84*s+extra);
  const bool occupied=run.board[cell]>=0,merge=occupied&&run.board[cell]==chosen&&run.levels[cell]<3;
  if(occupied){
   const auto& card=run.cards[run.board[cell]];const int star=GetItemStar(card.type,card.detail,card.grade);
   DrawIllustratedCardFrame(x,top,cw,ch,star,merge,card.type,star-1);
   if(merge)MemRectFrameThick(x,top,cw,ch,0x8DDBB4,std::max(1,(int)(2*s)));
   if(extra>=48*s){
    const int side=std::min((int)(108*s),ch-(int)(40*s));cardArt(card,x+(cw-side)/2,top-6*s,side,s);
    if(extra>=96*s)centered(cardName(card),x+cw/2,top-side-12*s,cw-8*s);
    snprintf(copy,sizeof(copy),u8"%d단계 ×%d",run.levels[cell]+1,1<<run.levels[cell]);centered(copy,x+cw/2,top-ch+28*s,cw-8*s,0xFFE074);
   }else{
    const int side=std::min((int)(84*s),(int)(72*s)+extra/2);cardArt(card,x+4*s,top-(ch-side)/2,side,s);
    snprintf(copy,sizeof(copy),u8"%d단",run.levels[cell]+1);centered(copy,x+cw-26*s,top-ch/2+28*s,48*s);
    snprintf(copy,sizeof(copy),u8"×%d",1<<run.levels[cell]);centered(copy,x+cw-26*s,top-ch/2-2*s,48*s,0xFFE074);
   }
  }else{
   MemRect(x,top,cw,ch,0x172B38);MemRectFrame(x,top,cw,ch,0x466171);
   centered("+",x+cw/2,top-ch/2+16*s,cw,0x8BA7B4,PixelTextStyle::Large);
  }
  if(chosen>=0&&(!occupied||merge))targets.push_back({100+cell,(float)x,(float)top,(float)cw,(float)ch});
 }
 text(u8"다음 카드",left,254*s+extra,200*s,28*s,PixelTextStyle::Small);
 centered(u8"같은 카드에 놓으면 합성",DX-190*s,254*s+extra,332*s,0xA8C8D2);
 const int choiceWidth=(width-2*gap)/3;
 for(int n=0;n<3;++n){
  const int x=left+n*(choiceWidth+gap),top=218*s+extra,index=run.choice(n);if(index<0)continue;
  const auto& card=run.cards[index];const bool picked=selected==n;const int star=GetItemStar(card.type,card.detail,card.grade);
  const int height=124*s+extra,side=80*s+std::min((int)(48*s),extra/2);
  DrawIllustratedCardFrame(x,top,choiceWidth,height,star,picked,card.type,star-1,picked?0x8DDBB4:0x526C7C);
  cardArt(card,x+(choiceWidth-side)/2,top-8*s,side,s);
  if(picked){MemRect(x+8*s,top-8*s,8*s,8*s,0x8DDBB4);}
  centered(cardName(card),x+choiceWidth/2,top-side-14*s,choiceWidth-12*s);
  if(extra>=48*s){snprintf(copy,sizeof(copy),u8"기본 공격 %d",card.power);centered(copy,x+choiceWidth/2,top-height+28*s,choiceWidth-12*s,0xD7E4E8);}
  targets.push_back({50+n,(float)x,(float)top,(float)choiceWidth,(float)height});
 }
 snprintf(copy,sizeof(copy),u8"전투 덱 공격 · %d",run.power());button(40,copy,left,80*s,width,64*s,run.power()>0,true);
}
