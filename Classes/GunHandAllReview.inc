// Isolated exhaustive native attachment replay; no account grants or saves.
if(review&&std::getenv("CS_GUN_HAND_ALL_REVIEW")){
 static int page=0,hold=0,auditMotion=0;static bool audited=false;
 if(page>=70||reviewCapturePending)return;
 const int detail=page/2,dir=page%2?LEFT:RIGHT;
 OBJECT actor=hero;actor.type=actor.cmf=DIANA;
 for(int e=0;e<TOTALEQUIP;++e){actor.equip[e]={};actor.equip[e].type=EMPTY;actor.equipImg[e]=0;}
 actor.equip[EQUIP_WEAPON].type=ITEM_GUN;actor.equip[EQUIP_WEAPON].detail=detail;actor.equip[EQUIP_WEAPON].lv=1;actor.equipImg[EQUIP_WEAPON]=detail+1;
 if(cmfLoaded[DIANA]!=DIANA)CmfRead(DIANA,DIANA);
 if(!audited){
  // Every authored CMF motion, including skills/jumps and expanded interpolation.
  const int end=std::min((int)cmf_m_cnt[DIANA],auditMotion+16);
  for(;auditMotion<end;++auditMotion)DrawPlayer(&actor,auditMotion,320,DY/2,dir,.65f,0,false,false);
  if(auditMotion<cmf_m_cnt[DIANA])return;
  char line[128];snprintf(line,sizeof(line),"PASS exhaustive gun=%d dir=%d native_motions=%d",detail,dir,cmf_m_cnt[DIANA]);reviewTrace(line);audited=true;
  return;
 }
 SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
 char title[80];snprintf(title,sizeof(title),"Gun %02d / %s / idle, walk, run, fire",detail+1,dir==LEFT?"left":"right");label(title,DX/2,DY-20,.5f,0xFFFFFF);
 for(int row=0;row<4;++row)for(int col=0;col<4;++col){
  const int motion=row<3?GetHeroLoopMotion(DIANA,row==0?HEROLOOP_NEUTRAL:row==1?HEROLOOP_WALK:HEROLOOP_RUN,col*4):c1Chain[C1CHAIN_A+col*(C1CHAIN_A_CNT-1)/3];
  DrawPlayer(&actor,motion,80+160*col,DY-190-row*190,dir,1.25f,0,false,true);
 }
 if(++hold>2){char name[48];snprintf(name,sizeof(name),"gun-all-%02d-%d",detail+1,dir);reviewCapture(name);hold=0;audited=false;auditMotion=0;
  if(++page==70){reviewTrace("DONE all gun hand review");}}
 return;
}
