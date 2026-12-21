#include "AtmosphereSample.h"
#include "PlatformAudioPath.h"
namespace AtmosphereDemo {
bool opened=false,entered=false,closed=false,original=true;
float age=0;unsigned sounds=0;int birds=-1,owner=-1,pressed=-1;
std::vector<int> voices;
std::string before;
const char* capturePath(){return getenv("CS_ATMOSPHERE_CAPTURE");}
void log(const char* line){if(const auto p=capturePath()){FILE* f=fopen((std::string(p)+"checks.log").c_str(),"a");if(f){fprintf(f,"%s\n",line);fclose(f);}}}
void stopSounds(){for(int v:voices)if(v>=0)AudioEngine::stop(v);voices.clear();if(birds>=0)AudioEngine::stop(birds);birds=-1;}
void sound(const char* file){
 if(!option.se)return;
 const auto path=std::string("res/sample-swamp-")+file+".wav";
 const int v=AudioEngine::play2d(path,false,VOLUME_SE*.60f);
 if(v>=0)voices.push_back(v);
 log(v>=0?(std::string("PASS SFX ")+file).c_str():"FAIL sample SFX decode");
}
void audio(){
 if(!option.se){stopSounds();return;}
 const bool wildlife=age<22||age>=32;
 if(wildlife&&birds<0)birds=AudioEngine::play2d("res/sample-swamp-birds.wav",true,VOLUME_SE*.5f);
 if(!wildlife&&birds>=0){AudioEngine::stop(birds);birds=-1;}
 const float times[]={1.4f,8.f,20.f,22.8f,25.f,26.1f,32.f};
 const char* files[]={"snore","flutter","creak","creak","stomp","squeak","relief"};
 for(int i=0;i<7;++i)if(age>=times[i]&&!(sounds&(1u<<i))){sounds|=1u<<i;sound(files[i]);}
}
cocos2d::Texture2D* texture(const char* name){
 const auto file=std::string("res/sample-swamp-")+name+".png";
 auto* t=cocos2d::Director::getInstance()->getTextureCache()->addImage(file);
 if(t)t->setAliasTexParameters();return t;
}
void image(const char* name,int x,int top,int width,int height,int sx=0,int sy=0,int sw=0,int sh=0,bool mirror=false){
 auto* t=texture(name);if(!t)return;const auto q=t->getContentSizeInPixels();
 DrawMenuBackdropCrop(t,sx,sy,sw?sw:(int)q.width,sh?sh:(int)q.height,x,top,width,height,mirror);
}
void layer(const char* name,int ground,float distance,float factor){
 const float s=DX/640.f,z=std::max(DX/1088.f,DY/1445.f);
 const int top=ground+(int)(867.8f*z),h=(int)(1445*z);
 const int width=(int)(1088*z),index=(int)(distance*factor*s)/width,offset=(int)(distance*factor*s)%width;
 for(int n=-1;n<2;++n)image(name,(DX-width)/2+n*width-offset,top,width,h,0,0,0,0,((index+n)&1)!=0);
}
Box control(int i){const int gap=12,w=(DX-48)/3,bottom=AdaptiveUi::portraitBottomInset(DX,DY);return {12+i*(w+gap),bottom+72,w,48};}
void bubble(int type,int x,int head,float s){DrawEmoticon(type,0,4+(int)std::fmod(age*9.f,24.f),x,head,1.35f*s);}
void crew(int id,int x,int foot,int emotion,float localAge){
 const int npc=crewData[id*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 if(cmf<0||cmf>=MAXCMF)return;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
 const bool walking=age>=8&&age<22;
 int motion=walking?crewWalkMotion(id,(int)(age*20)+id*3):GetNpcNeutralMotion(npc,(int)(age*60)+id*7);
 if(motion<0)motion=crewPos[npc*5];
 if(capturePath()&&walking){
  static int first[64]={};static bool seen[64]={},verified[64]={};
  if(!seen[id]){seen[id]=true;first[id]=motion;}
  else if(!verified[id]&&motion!=first[id]){verified[id]=true;log((std::string("PASS authored walk animated crew ")+std::to_string(id)).c_str());}
 }
 const float z=OutdoorCompanionScale::zoom(DX/640.f);
 DrawCmfDetailShadow(cmf,motion,x,foot,RIGHT,z);
 const int head=foot-(int)(std::min(0.f,(float)cmfMotionImgSize[cmf][motion*4+1])*z)+12*DX/640;
 if(emotion>0&&localAge<2.1f)bubble(emotion,x,head,DX/640.f);
}
bool touch(int phase,int id,float x,float y);
void capture(){
#ifdef GAMEDEBUG
 if(!capturePath())return;
 static int next=0;static bool pending=false,done=false;
 const float times[]={1.8f,12.f,23.5f,26.4f,33.5f,37.f,37.f};
 const char* names[]={"01-peace.png","02-rush.png","03-omen.png","04-threat.png","05-relief.png","06-original-night.png","07-foggy-night.png"};
 if(pending||done)return;
 if(next<7&&age>=times[next]){
  pending=true;const auto path=std::string(capturePath())+names[next++];
  cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;log(ok?"PASS capture":"FAIL capture");},path);
 }
 if(next==6)original=false;
 if(next==7&&!pending){
  log(QAAccountSnapshot()==before?"PASS account assets unchanged":"FAIL sample mutated account assets");
  const auto replay=control(0),close=control(2);
  touch(0,975,replay.x+replay.w/2,replay.y-replay.h/2);touch(2,975,replay.x+replay.w/2,replay.y-replay.h/2);
  log(age==0&&sounds==0?"PASS replay resets presentation only":"FAIL sample replay");
  touch(0,976,close.x+close.w/2,close.y-close.h/2);touch(2,976,close.x+close.w/2,close.y-close.h/2);
  log(!opened&&birds<0&&voices.empty()?"PASS close releases sample sounds and overlay":"FAIL sample close");
  log("DONE atmosphere sample");done=true;
 }
#endif
}
bool draw(){
 if(!AtmosphereSample::Build||closed||getenv("CS_ATMOSPHERE_SAMPLE_OFF"))return false;
 if((review||getenv("CS_CASTLE_REVIEW_PATH"))&&!capturePath())return false;
 if(!opened){
  if(entered||drawHandle!=MD_LOBBY||active||popUpCnt||curMenu!=MENU_PLAY)return false;
  opened=entered=true;before=QAAccountSnapshot();age=0;sounds=0;
 }
 age=std::min(AtmosphereSample::Duration,age+std::max(0.f,std::min(.05f,cocos2d::Director::getInstance()->getDeltaTime())));
 if(capturePath()&&age>37)age=37; // Exact same clock/actors for the background A/B frames.
 audio();ResetRectPoint();UnSectionClip(true);SetAlpha(32);SetColor(0);grayScale=0;
 const float s=DX/640.f,travel=AtmosphereSample::travel(age);
 const int ground=PortraitGame::lobby(DX,DY).ground;
 const auto& castleSize=PortraitCastleArt::Sizes[0];
 const float castleZoom=std::min(380*s/(castleSize.w+80.f),294*s/(castleSize.h+PortraitCastleArt::WheelSize(0)));
 // Keep the familiar night world. Color detail must not compete with the party.
 const float savedScroll=castleScrollSeconds,savedCamera=portraitCameraY;
 castleScrollSeconds=travel/110.f;portraitCameraY=0;
 portraitNight(ground,castleZoom,0);
 castleScrollSeconds=savedScroll;portraitCameraY=savedCamera;
 if(!original){SetAlpha(6);MemRect(0,DY,DX,DY,0x243A49);SetAlpha(32);}
 if(age>=22){
  const float reveal=AtmosphereSample::ease((age-22)/4);
  const int fx=(int)(DX*.46f),fy=ground+(int)(420*s),fw=(int)(330*s),fh=(int)(220*s);
  SetColor(0x101A29);SetAlpha((int)(13*reveal));
  const bool blink=std::fmod(age,6.7f)>6.40f;
  image(blink?"frog-blink":"frog",fx,fy,fw,fh);SetColor(0);SetAlpha(32);
  if(age>=25&&!blink){
   SetAlpha((int)(18*reveal));
   MemRect(fx+(int)(242*fw/1536.f),fy-(int)(505*fh/1024.f),3*s,3*s,0xB9B67A);
   MemRect(fx+(int)(686*fw/1536.f),fy-(int)(450*fh/1024.f),3*s,3*s,0xB9B67A);SetAlpha(32);
  }
 }
 const float fear=age>=22&&age<31?AtmosphereSample::ease((age-22)/3):age>=31?1-AtmosphereSample::ease((age-31)/2):0;
 if(fear>0){SetAlpha((int)(10*fear));MemRect(0,DY,DX,DY,0x10212E);SetAlpha(32);}
 // Preview boxes register their bottom at wheel contact, not at the hull floor.
 // Use the same rail elevation as the native world; never bob wheels off track.
 const int railGround=ground+PortraitGame::battleRailOffset(DX,portraitRailGauge(castleZoom));
 drawPortraitCastlePreview(0,{(int)(18*s),railGround+(int)(294*s),(int)(380*s),(int)(294*s)},travel,false);
 const int foot=ground+12*s;
 const int savedTicks=ticks;ticks=(int)(age*60);const OBJECT savedHero=hero;
 hero=ao[PLAYER];hero.type=hero.cmf=ROBIN;
 for(int e=0;e<TOTALEQUIP;++e){hero.equip[e]=robin.charData[ROBIN].equip[e];hero.equipImg[e]=hero.equip[e].type==EMPTY?0:hero.equip[e].detail+1;}
 campHeroSprite(365*s,foot,88*s,false,RIGHT,true,age>=8&&age<22,ROBIN);ticks=savedTicks;hero=savedHero;
 const int heroEmotion=age>=25&&age<27?EMOTICON_SURPRISE:age>=22&&age<24?EMOTICON_QUESTION:age>=32&&age<34?EMOTICON_HAPPY:0;
 if(heroEmotion)bubble(heroEmotion,365*s,foot+104*s,s);
 const int tired=age<3?EMOTICON_ZZZ:age>=25&&age<27?EMOTICON_SWEAT:age>=33&&age<35?EMOTICON_ZZZ:0;
 const float hop=age>=25.6f&&age<26.2f?std::sin((age-25.6f)/.6f*3.14159f)*18*s:0;
 crew(0,280*s,foot+(int)hop,tired,age<3?age:age>=33?age-33:age-25);
 crew(2,440*s,foot,age>=23&&age<25?EMOTICON_QUESTION:age>=26&&age<28?EMOTICON_SURPRISE:age>=32&&age<34?EMOTICON_HAPPY:0,age>=32?age-32:age>=26?age-26:age-23);
 if(age>=25&&age<31){
  const int npc=ENEMY_TREE,cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const float entrance=AtmosphereSample::ease((age-25)/1.1f),leave=AtmosphereSample::ease((age-29)/2);
  const int x=DX+(int)(100*s)-(int)(entrance*180*s)+(int)(leave*220*s);
  DrawCmfDetailShadow(cmf,std::max(0,GetNpcNeutralMotion(npc,(int)(age*60))),x,foot,LEFT,enemyZoom[npc]*s);
 }
 // A few fireflies persist; they scatter at the omen rather than becoming HUD effects.
 if(age<22||age>=32)for(int i=0;i<9;++i){const int x=(int)(std::fmod(i*83.f+age*8,DX)),y=ground+(int)((70+i%3*52+std::sin(age*1.7f+i)*9)*s);SetAlpha(13+(int)(9*std::sin(age*2+i)));MemRect(x,y,3*s,3*s,0xFFF2A6);}SetAlpha(32);
 // No scene narration: mood is carried by the world, sounds and actor reactions.
 for(int i=0;i<3;++i){const auto b=control(i);UiAction::Button action;action.text=i==0?u8"다시 보기":i==1?(original?u8"원래 밤":u8"밤안개"):u8"로비로";action.fill=i==0?RaisedButton::Green:RaisedButton::Blue;DrawUiActionButton(b.x,b.y,b.w,b.h,action);}
 capture();return true;
}
bool touch(int phase,int id,float x,float y){
 if(!opened)return false;
 if(phase==0){owner=id;pressed=-1;for(int i=0;i<3;++i)if(control(i).has(x,y))pressed=i;}
 if(owner==id&&(phase==2||phase==3)){
  const int command=pressed;owner=pressed=-1;
  if(phase==2&&command>=0&&control(command).has(x,y)){
   if(command==0){stopSounds();age=0;sounds=0;original=true;}
   if(command==1)original=!original;
   if(command==2){stopSounds();opened=false;closed=true;}
  }
 }
 return true;
}
}
int AtmosphereSampleMusicScene(){return AtmosphereDemo::opened?AtmosphereSample::music(AtmosphereDemo::age):-1;}
bool AtmosphereSampleNativeReview(){
#ifdef GAMEDEBUG
 if(!AtmosphereDemo::capturePath())return false;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!account||std::string(account).find("/output/swamp-atmosphere-20261221/")==std::string::npos)return true;
 static bool prepared=false;
 if(!prepared){
  prepared=true;while(popUpCnt>0)ClosePopUp();GotoLobby();
  robin.railStory=getenv("CS_ATMOSPHERE_STORY_FIXTURE")?RailStoryModel::Equipment:18;
  CastleTutorialLoad(CastleTutorial::Done);titleLobbyClock=-1;
 }
 return true;
#else
 return false;
#endif
}
