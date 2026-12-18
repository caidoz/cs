// Isolated renderer audit: no ownership, rewards or campaign changes.
if(review&&std::getenv("CS_NEUTRAL_MOTION_REVIEW")){
 static int page=0;static bool checked=false;
 if(reviewCapturePending||page>=16)return;
 if(!checked){
  checked=true;bool heroes=true,npcs=true;int expanded=0;
  const int savedTicks=ticks;
  for(int h=0;h<3;++h){
   if(cmfLoaded[h]!=h)CmfRead(h,h);
   OBJECT actor=hero;actor.type=actor.cmf=h;std::vector<int> poses;
   for(int f=0;f<32;++f){ticks=f*2;const int motion=heroNeutralMotion(actor);
    heroes=heroes&&motion==GetHeroLoopMotion(h,HEROLOOP_NEUTRAL,f%16);
    if(std::find(poses.begin(),poses.end(),motion)==poses.end())poses.push_back(motion);
   }
   heroes=heroes&&poses.size()>4;
  }
  ticks=savedTicks;
  for(int npc=3;npc<enemyData_COUNT/ENEMYDATASIZE;++npc){
   const int cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmf<0||cmf>=MAXCMF)continue;
   if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
   const int status=enemyAttackPattern[npc*ATTACKPATTERNTOTALDATASIZE];
   if(status<0||status>=MAXSTATUS)continue;
   const auto* clip=cmf_status_data[cmf][status];if(clip[0]<=0||clip[0]*3+2>1024)continue;
   bool tween=false;
   for(int f=0;f<clip[0];++f){const int expected=clip[2+f];
    if(expected<0||expected>=cmf_m_cnt[cmf])continue;
    npcs=npcs&&GetNpcNeutralMotion(npc,f)==expected&&GetNpcNeutralMotion(npc,f+clip[0])==expected;
    tween=tween||expected<crewPos[npc*5]||expected>=crewPos[npc*5]+std::max(1,(int)crewPos[npc*5+1]);
   }
   if(tween)++expanded;
  }
  reviewTrace(heroes?"PASS three heroes retain intermediate poses at 30 fps and repeat seamlessly":"FAIL hero idle cadence");
  reviewTrace(npcs&&expanded>0?"PASS native NPC idle scripts include expanded poses and wrap correctly":"FAIL native NPC idle sequence");
  char line[96];snprintf(line,sizeof(line),"Native expanded idle catalogs: %d",expanded);reviewTrace(line);
 }
 cocos2d::Director::getInstance()->setDisplayStats(false);
 SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x17252F);
 label("NATIVE IDLE / ALL THREE HEROES",DX/2,DY-25,.6f,0xFFE071);
 for(int h=0;h<3;++h){
  OBJECT actor=hero;actor.type=actor.cmf=h;
  std::memcpy(actor.equip,robin.charData[h].equip,sizeof(actor.equip));
  for(int e=0;e<TOTALEQUIP;++e)actor.equipImg[e]=actor.equip[e].type==EMPTY?0:actor.equip[e].detail+1;
  if(cmfLoaded[h]!=h)CmfRead(h,h);
  const int motion=GetHeroNeutralMotion(h,page*2);
  for(int side=0;side<2;++side)DrawPlayer(&actor,motion,(int)((side?470:170)*DX/640.f),DY-(int)((220+h*245)*DX/640.f),side?LEFT:RIGHT,1.5f*DX/640.f,0,false,true);
 }
 char name[48];snprintf(name,sizeof(name),"neutral-pose-%02d",page);reviewCapture(name);
 if(++page==16)reviewTrace("DONE neutral motion review");
 return;
}
