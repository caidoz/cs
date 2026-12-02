bool GameBgmNativeReview(const char* path){
 if(!std::getenv("CS_BGM_REVIEW"))return false;
 using namespace BgmPlayback;
 static int tick=0;static bool failed=false;static bool wasBgm=false,wasSe=false;
 const auto trace=[&](bool ok,const std::string& label){failed|=!ok;FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s %s\n",ok?"PASS":"FAIL",label.c_str());fclose(f);}};
 ++tick;
 if(tick==1){wasBgm=option.bgm;wasSe=option.se;option.bgm=true;option.se=true;stop();}
 if(tick<=GameBgm::Count*80){
  const int track=(tick-1)/80,local=(tick-1)%80;
  if(local==0)reviewScene=track;
  if(local==42){
   const float duration=current>=0?AudioEngine::getDuration(current):0;
   trace(scene==track&&current>=0&&duration>30&&AudioEngine::isLoop(current)&&AudioEngine::getState(current)==AudioEngine::AudioState::PLAYING,
    std::string("native decoded looping BGM ")+GameBgm::path(track)+" duration="+std::to_string(duration));
  }
  if(local==52){const int id=current,count=starts;PlayMusic(M_BOSS);PlayCampMusic(true);TimerMusic();trace(id==current&&count==starts,"legacy music callers do not restart the selected scene");}
  if(local==76)trace(outgoing<0,"crossfade releases previous BGM voice");
  return true;
 }
 if(tick==805){option.bgm=false;UpdateGameBgm();const int played=GameSfxPlayedCount();PlayMusic(M_BUTTON);trace(current<0&&outgoing<0&&GameSfxPlayedCount()==played+1,"BGM mute stops both music voices while SFX remains enabled");}
 if(tick==810){option.bgm=true;option.se=false;reviewScene=GameBgm::Lobby;}
 if(tick==860){const int played=GameSfxPlayedCount();PlayMusic(M_BUTTON);trace(current>=0&&scene==GameBgm::Lobby&&GameSfxPlayedCount()==played,"SFX mute preserves music playback");ensure(GameBgm::Shop);ensure(GameBgm::Equipment);ensure(GameBgm::Event);reviewScene=GameBgm::Event;}
 if(tick==940){
  trace(outgoing<0&&current>=0,"rapid navigation leaves a single settled music voice");
  reviewScene=-1;
  const int oldDraw=drawHandle,oldMenu=curMenu,oldCount=popUpCnt,oldStory=robin.railStory;
  drawHandle=MD_LOBBY;robin.railStory=18;popUpCnt=1;curMenu=MENU_SHOP;ProgressionOpen(-1);
  bool ok=GameBgmCurrentScene()==GameBgm::Shop;
  ProgressionOpen(0);ok=ok&&GameBgmCurrentScene()==GameBgm::Event;
  ProgressionOpen(7);ok=ok&&GameBgmCurrentScene()==GameBgm::Event;
  curMenu=MENU_COLLECTIONS;ok=ok&&GameBgmCurrentScene()==GameBgm::Equipment;
  curMenu=MENU_CREW;ok=ok&&GameBgmCurrentScene()==GameBgm::Companions;
  curMenu=MENU_CASTLE;ok=ok&&GameBgmCurrentScene()==GameBgm::Castle;
  popUpCnt=0;ok=ok&&GameBgmCurrentScene()==GameBgm::Lobby;
  ok=ok&&MergeRouletteMusicRoutingReview();
  drawHandle=MD_TITLE;ok=ok&&GameBgmCurrentScene()==GameBgm::Title;
  drawHandle=MD_LOBBY;robin.railStory=1;ok=ok&&GameBgmCurrentScene()==GameBgm::Title;
  ProgressionOpen(-1);drawHandle=oldDraw;curMenu=oldMenu;popUpCnt=oldCount;robin.railStory=oldStory;
  trace(ok,"live title, four bottom menus, pass, calendar and three battle modes resolve distinct music");
  stop();option.bgm=wasBgm;option.se=wasSe;
  trace(!failed,"complete retro BGM review");
  FILE* f=fopen((std::string(path)+"phases.log").c_str(),"a");if(f){fprintf(f,"DONE retro BGM review\n");fclose(f);}
 }
 return true;
}
