// Native visual fixtures only; rewards are not granted to inventory.
#include "RewardCenterLandingReview.inc"
#ifdef GAMEDEBUG
static bool sharedCollectibleCardReview(){
 static bool initialized=false,done=false;static int sample=0,waiting=0;
 static cocos2d::RenderTexture* targets[2]={};static std::string before;
 if(done)return true;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!getenv("CS_DEBUG_LOCAL_SAVE")||!account||std::string(account).find("card-front-account")==std::string::npos)return true;
 const int w=176,h=243;
 if(!initialized){
  initialized=true;NewGame();robin.gold=0;robin.hammer=0;
  for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type==ITEM_CREW)robin.inven[n]=ITEM{};
  for(auto& target:targets){target=cocos2d::RenderTexture::create(w,h);target->retain();}
 }
 if(sample==82){
  static cocos2d::RenderTexture* bars[7]={};static int pause=0;
  static const int have[]={1,0,2,1,3,3,1},need[]={2,2,2,4,4,2,0};
  if(!bars[0]){
   const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,alpha=m_lgrpAlpha;
   for(int n=0;n<7;++n){bars[n]=cocos2d::RenderTexture::create(200,24);bars[n]->retain();PushRenderTarget(bars[n],nullptr,true);SetSectionClip(0,24,200,24,true);SetAlpha(32);DrawUnitCardProgress(0,24,200,24,have[n],need[n]);PopRenderTarget();}
   clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(alpha);pause=3;return true;
  }
  if(--pause>0)return true;
  const char* path=getenv("CS_CASTLE_REVIEW_PATH");bool saved=true;
  for(int n=0;n<7;++n){auto* image=bars[n]->newImage(true);saved&=image!=nullptr;if(image){char file[64];snprintf(file,sizeof(file),"progress-%d-%d.png",have[n],need[n]);image->saveToFile(std::string(path)+file,false);image->release();}bars[n]->release();}
  done=true;reviewTrace(saved?"DONE shared collectible card review":"FAIL native progress images");return true;
 }
 const bool crew=sample<64;const int index=crew?100:20;
 if(waiting){
  if(--waiting)return true;
  cocos2d::Image* images[2]={targets[0]->newImage(true),targets[1]->newImage(true)};
  bool valid=images[0]&&images[1];
  if(valid){
   valid=images[0]->getDataLen()==images[1]->getDataLen()&&std::memcmp(images[0]->getData(),images[1]->getData(),images[0]->getDataLen())==0;
   bool visible=false;for(int n=3;n<images[0]->getDataLen();n+=4)visible|=images[0]->getData()[n]!=0;valid&=visible;
   const char* path=getenv("CS_CASTLE_REVIEW_PATH");
   for(int side=0;side<2;++side){char file[100];snprintf(file,sizeof(file),"%s-%02d-%s.png",crew?"crew":"gear",crew?sample:sample-64,side?"menu":"reward");images[side]->saveToFile(std::string(path)+file,false);}
  }
  for(auto* image:images)if(image)image->release();
  reviewTrace(valid?"PASS chest and menu card fronts are pixel-identical":"FAIL chest/menu card pixels differ");
  if(!valid){done=true;for(auto* target:targets)target->release();reviewTrace("FAIL shared card review stopped");}
  else if(++sample==82)for(auto* target:targets)target->release();
  return true;
 }
 ITEM item={};
 if(crew){item.type=ITEM_CREW;item.detail=sample;item.lv=1;item.count=1;item.id=874000+sample;
  const int type=crewData[sample*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[type*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 }else {const int n=sample-64,body[]={ITEM_HELM,ITEM_ARMOR,ITEM_GUNTLET,ITEM_KILT,ITEM_GREAVES};
  MakeItem(&item,n<3?ITEM_SWORD+n:body[(n-3)/3]+(n-3)%3,1,GRADE_NORMAL,n<3?34:7,0);item.count=1;item.cooldown=n%3;item.id=875000+n;}
 robin.inven[index]=item;before=QAAccountSnapshot();
 RewardPopup::Entry entry;entry.type=item.type;entry.detail=item.detail;entry.grade=item.grade;entry.lv=item.lv;entry.count=item.count;entry.enhancement=item.cooldown;
 RewardReveal::Layout layout(DX,DY,1);layout.w=w;layout.h=h;layout.zoom=w/240.f;layout.scale=layout.zoom/RewardReveal::CardZoom;
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2,alpha=m_lgrpAlpha;
 const int drawFrame=frame;frame=0;PushRenderTarget(targets[0],nullptr,true);SetSectionClip(0,h,w,h,true);SetAlpha(32);RewardPopup::frontContents(entry,0,h,layout);PopRenderTarget();frame=drawFrame;
 clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(alpha);
 // Compare synchronously around drawing, before the normal game advances a frame.
 const bool unchanged=before==QAAccountSnapshot();
 reviewTrace(unchanged?"PASS shared card drawing preserves account":"FAIL shared card drawing changed account");
 if(!unchanged){done=true;const char* path=getenv("CS_CASTLE_REVIEW_PATH");std::ofstream(std::string(path)+"account-before.txt")<<before;std::ofstream(std::string(path)+"account-after.txt")<<QAAccountSnapshot();return true;}
 before=QAAccountSnapshot();frame=0;PushRenderTarget(targets[1],nullptr,true);SetSectionClip(0,h,w,h,true);SetAlpha(32);DrawMenuCollectibleCardReview(index,0,h,w,h);PopRenderTarget();frame=drawFrame;
 clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;SetAlpha(alpha);reviewTrace(before==QAAccountSnapshot()?"PASS menu card drawing preserves account":"FAIL menu drawing changed account");
 waiting=3;return true;
}
#endif

bool rewardRevealReview(){
#ifdef GAMEDEBUG
 if(review&&getenv("CS_CARD_FRONT_REVIEW"))return sharedCollectibleCardReview();
#endif
 if(!review||!getenv("CS_REWARD_REVEAL_REVIEW"))return rewardCenterLandingReview();
 static int sample=0,phase=0,hold=0,closed=0;static std::string before;
 const bool swordReview=getenv("CS_REWARD_SWORD_REVIEW")!=nullptr;
 const int sampleCount=swordReview?1:5;const int counts[]={1,4,5,12,30};if(sample>=sampleCount)return true;
 if(reviewCapturePending)return true;
 const int n=swordReview?4:counts[sample];
 const auto check=[](bool ok,const char* label){reviewTrace((std::string(ok?"PASS ":"FAIL ")+label).c_str());};
 const auto capture=[&](const char* state){char name[100];snprintf(name,sizeof(name),"reward-%02d-%s",n,state);reviewCapture(name);};
 const auto tap=[&](int x,int y){
  Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
  if(!core){reviewTrace("FAIL missing Core");return;}
  cocos2d::Touch t;auto p=cocos2d::Director::getInstance()->convertToUI({(float)x,(float)y});t.setTouchInfo(992,p.x,p.y);core->onTouchBegan(&t,nullptr);core->onTouchEnded(&t,nullptr);
 };
 if(phase==0){
  if(entering())return true;
  cocos2d::Director::getInstance()->setDisplayStats(false);introElapsed=-1;animation=0;run.choosing=false;
  waveTransition.begin();waveTransition.age=MergeCombat::WaveTransition::DefeatFrames;
  std::vector<RewardPopup::Entry> list;
  for(int i=0;i<n;++i){RewardPopup::Entry e;e.type=i?ITEM_SWORD:ITEM_GOLD;e.detail=i?i%3:0;e.count=i?1:160;e.lv=1;list.push_back(e);}
  if(swordReview){const int details[]={1,19,25,34};for(int i=0;i<n;++i){list[i].type=ITEM_SWORD;list[i].detail=details[i];list[i].count=1;}}
  before=QAAccountSnapshot();closed=0;
  RewardPopup::drawButton=rewardButton;RewardPopup::onClose=[](){++closed;};
  RewardPopup::show(u8"\uc804\ub9ac\ud488",list,u8"\ud655\uc778",DX*.85f,layout().ground+40*DX/640.f);
  RewardReveal::Layout l(DX,DY,n);
  check(l.columns==4&&std::abs(l.w-126.f)<.01f&&std::abs(l.h-174.3f)<.01f,"four columns at 25 percent linear enlargement");
  check(l.ribbonTop<ResourceHeaderLayout::top(DX,DY)-ResourceHeaderLayout::Height*l.scale&&l.footerBottom>l.dockTop,"title below resource HUD and footer above main dock");
  phase=1;return true;
 }
 if(phase==1){if(RewardPopup::ticks()<RewardPopup::ChestReadyFrame)return true;tap(DX/2,GachaChestBaseY()+112*DX/640);check(RewardPopup::released==1,"initial touch releases only one card");phase=2;return true;}
 if(phase==2){
  if(RewardPopup::ticks()<RewardPopup::CardStart+4)return true;
  capture("first-flight");phase=3;return true;
 }
 if(phase==3){
  if(n>1){
   if(!RewardPopup::waitingForNext())return true;
   if(++hold<120)return true;
   check(RewardPopup::released==1&&RewardPopup::starts[1]==RewardPopup::AwaitTap&&RewardPopup::bw==0,"waiting never auto reveals or shows confirm");
   RewardPopup::touch(DX/2,DY/2,0,997);RewardPopup::touch(DX/2,DY/2,3,997);
   check(RewardPopup::released==1,"cancelled touch releases no card");
   capture("waiting-touch");
  }
  hold=0;phase=4;return true;
 }
 if(phase==4){
  if(RewardPopup::waitingForNext()){
   const int prior=RewardPopup::released;tap(DX/2,DY/2);check(RewardPopup::released==prior+1,"one Core tap releases one card");
   tap(DX/2,DY/2);check(RewardPopup::released==prior+1,"rapid tap cannot skip current flip");return true;
  }
  if(!RewardPopup::ready()||RewardPopup::bw==0)return true;
  const RewardReveal::Layout l(DX,DY,n);
  check(RewardPopup::by-RewardPopup::bh>=l.dockTop+15*l.scale,"final confirm clears main menu");
  check(before==QAAccountSnapshot(),"reveal preserves account and reward grants");
  capture("complete");phase=5;return true;
 }
 if(phase==5){
  tap(DX/2,DY/2);check(RewardPopup::open(),"result background touch does not dismiss");
  const RewardReveal::Layout l(DX,DY,n);
  if(l.maximum>0){RewardPopup::touch(DX/2,(l.top+l.bottom)/2,0,998);RewardPopup::touch(DX/2,(l.top+l.bottom)/2+3000,1,998);RewardPopup::touch(DX/2,(l.top+l.bottom)/2+3000,2,998);check(RewardPopup::scroll==l.maximum,"scroll reaches final row");capture("scroll-bottom");}
  phase=6;return true;
 }
 if(phase==6){
  tap(RewardPopup::bx+RewardPopup::bw/2,RewardPopup::by-RewardPopup::bh/2);
  check(!RewardPopup::open()&&closed==1,"final confirm closes exactly once");RewardPopup::closeNow();check(closed==1,"repeat close preserves callback idempotence");
  if(++sample==sampleCount)reviewTrace("DONE reward reveal review");phase=0;return true;
 }
 return true;
}
