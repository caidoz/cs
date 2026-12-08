void MergeRouletteCastleEffectsReview(){
#if defined(_DEBUG)
 const char* dir=std::getenv("CS_CASTLE_REVIEW_PATH"),*account=std::getenv("CS_QA_ACCOUNT_PATH");
 if(!dir||!account||std::string(account).find("debug-ambient-account")==std::string::npos)return;
 cocos2d::Director::getInstance()->setDisplayStats(false);
 static int sample=0,lastSample=-1,warm=0;static bool pending=false,done=false;
 active=false;drawHandle=MD_LOBBY;titleCampOnly=false;titleLobbyClock=-1;titleEntranceClock=3;uiSceneMotionX=uiSceneMotionY=0;
 if(sample!=lastSample){lastSample=sample;warm=0;}
 const int item=std::min(37,sample/4),c=item/2,phase=sample%4;const bool interior=item%2,mirror=phase==3;
 SetAlpha(32);SetColor(0);ResetRectPoint();UnSectionClip(false);MemRect(0,DY,DX,DY,0x15202B);
 const int img=(interior?PORTRAIT_INTERIOR_FIRST_IMG:PORTRAIT_CASTLE_FIRST_IMG)+c;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const Box box={40,DY-40,DX-80,DY-180};
 CastleAmbientFx::enabled=phase!=0;CastleAmbientFx::reviewClock=phase==2?2.3f:.7f;
 portraitImage(img,box,mirror);
 CastleAmbientFx::enabled=true;CastleAmbientFx::reviewClock=-1;SetCastleAmbientEffect(0,0);
 // Same three wheel slots show material, transparency and real rotation at native scale.
 const int wheel=PORTRAIT_WHEEL_FIRST_IMG+c;if(!sprite[wheel])LoadImg(wheel);
 if(sprite[wheel]){const auto size=sprite[wheel]->getTexture()->getContentSizeInPixels();
  for(int i=0;i<3;++i)RotateImage((int)size.width,(int)size.height,0,0,DX/2+(i-1)*100,70,false,i*23.f,0,0,1.f,cocos2d::Vec2(.5f,.5f),sprite[wheel],wheel);
 }
 if(pending||done||++warm<3)return;
 pending=true;char name[128];std::snprintf(name,sizeof(name),"stage-%02d-%s-%d.png",c+1,interior?"interior":"exterior",phase);
 if(phase==0){
  const auto size=sprite[img]->getTexture()->getContentSizeInPixels();const auto fx=CastleAmbientFx::regions(c,interior,(int)size.width,(int)size.height);
  std::ofstream f(std::string(dir)+"regions.jsonl",std::ios::app);
  f<<"{\"stage\":"<<c+1<<",\"interior\":"<<(interior?"true":"false")<<",\"size\":["<<size.width<<','<<size.height<<"],\"regions\":[";
  for(size_t n=0;n<fx.size();++n){if(n)f<<',';const auto& r=fx[n];f<<'['<<r.kind<<','<<r.x<<','<<r.y<<','<<r.w<<','<<r.h<<']';}f<<"]}\n";
 }
 cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;std::ofstream f(std::string(std::getenv("CS_CASTLE_REVIEW_PATH"))+"phases.log",std::ios::app);f<<(ok?"PASS effect capture":"FAIL effect capture")<<'\n';
  if(++sample>=38*4){done=true;f<<"DONE castle effects review\n";}
 },std::string(dir)+name);
#endif
}
