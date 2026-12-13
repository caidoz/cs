// Marketing fixtures: native pointer merges/actions and staged progression cuts.
bool storeVideoDrawing=false;
void storeVideoReview(const Layout& l){
 static int scene=-1,warm=0,movie=getenv("CS_STORE_VIDEO_START")?std::atoi(getenv("CS_STORE_VIDEO_START")):0,dragAge=-1,mergeWait=0,merges=movie>=240?MaxLevel-1:0;
 static float fromX=0,fromY=0,toX=0,toY=0;
 static bool primed=false,acted=false,spun=movie>=240,siegeShot=movie>=2040;
 static unsigned mergeBefore=0;
 const int end=getenv("CS_STORE_VIDEO_END")?std::atoi(getenv("CS_STORE_VIDEO_END")):2700;
 if(reviewCapturePending||movie>=end)return;
 const int next=movie<240?0:movie<840?1+(movie-240)/60:movie<1740?11+(movie-840)/50:movie<2040?30:(getenv("CS_STORE_RAID_OVERVIEW")&&movie>=2460?32:31);
 if(scene!=next){
  cocos2d::Director::getInstance()->setAnimationInterval(1.f/10.f);
  StoreVideoCapture::audioActive=false;scene=next;warm=0;primed=false;acted=false;
  const std::string mode=next==0?"video-puzzle":next<=10?"battle-"+std::to_string((next-1)*2):next<=29?"hull-"+std::to_string(next-11):next==30?"siege":"raid";
  setupStoreCaptureScene(mode);option.bgm=true;option.se=true;
  if(next>=31)storeRaidPresentation(true,next==32?17:-1);
  char row[140];snprintf(row,sizeof(row),"VIDEO_SCENE frame=%d mode=%s staged progression cut",movie,mode.c_str());reviewTrace(row);return;
 }
 if(scene>=11&&scene<=28)storeLobbyGrowthPresentation(scene-11,(movie-840)%50);
 else if(scene>=31)storeRaidPresentation(false);
 else{storeVideoDrawing=true;MergeRouletteDraw();storeVideoDrawing=false;}
 if(!primed){++warm;if(warm<(scene==0?30:4)||((scene<=10||scene==30)&&(deckArriving()||!enemyBodyKnown||!allyBodyKnown)))return;primed=true;}
 StoreVideoCapture::frame=movie;StoreVideoCapture::audioActive=true;
 if(movie==0){StoreVideoCapture::cue(GameBgm::path(GameBgmCurrentScene()),VOLUME_BGM);reviewTrace(!DebugControlsOpen()&&getenv("CS_HIDE_DEBUG")?"PASS clean video with no debug controls or FPS":"FAIL debug visible");}
 if(scene==0){
  if(movie>=8&&dragAge<0&&merges<MaxLevel-1&&movie>=mergeWait&&!automaticMerge.active()&&!deckArriving()){
   int a=-1,b=-1;for(int i=0;i<(int)run.board.size();++i)if(run.board[i].family==Sword){if(a<0)a=i;else b=i;}
   if(a>=0&&b<0){Block duplicate=run.board[a];bool found=false;
    for(int y=0;y<run.shape.height&&!found;++y)for(int x=0;x<run.shape.width&&!found;++x){duplicate.x=x;duplicate.y=y;if(run.fits(duplicate)){run.board.push_back(duplicate);b=(int)run.board.size()-1;found=true;}}
   }
   if(a>=0&&b>=0){const Box x=blockBox(run.board[a],l),y=blockBox(run.board[b],l);fromX=x.x+x.w*.5f;fromY=x.y-x.h*.5f;toX=y.x+y.w*.5f;toY=y.y-y.h*.5f;mergeBefore=run.mergeSeq;MergeRouletteTouch(0,778,fromX,fromY);dragAge=0;}
  }
  if(dragAge>=0){const float t=std::min(1.f,dragAge/8.f);MergeRouletteTouch(1,778,fromX+(toX-fromX)*t,fromY+(toY-fromY)*t);
   if(++dragAge>8){MergeRouletteTouch(2,778,toX,toY);dragAge=-1;mergeWait=movie+26;++merges;reviewTrace(run.mergeSeq>mergeBefore?"PASS VIDEO_ACTION native pointer sword upgrade":"FAIL native movie merge");}}
  if(merges==MaxLevel-1&&!spun&&movie>190&&!automaticMerge.active()){const int before=run.battleEnergy;reviewTap(l.spin);if(run.battleEnergy<before){spun=true;reviewTrace("PASS VIDEO_ACTION native roulette spin");}}
 }
 if(scene>=1&&scene<=10&&!acted&&movie>=240+(scene-1)*60+10&&!deckArriving()&&!run.attacking){reviewTap(scene%2?l.attack:l.cannon);if(run.attacking){acted=true;reviewTrace("PASS VIDEO_ACTION progressive battle");}}
 if(scene==30&&!acted&&movie>=1756&&!deckArriving()&&!run.attacking&&!Siege::swapped){reviewTap(l.attack);if(run.attacking){acted=siegeShot=true;reviewTrace("PASS VIDEO_ACTION practice siege attack, not remote player footage");}}
 char name[48];snprintf(name,sizeof(name),"frame-%06d",movie);reviewCapture(name);++movie;
 if(movie==end){StoreVideoCapture::audioActive=false;reviewTrace(merges==MaxLevel-1&&spun&&(end<=1740||siegeShot)?"DONE store gameplay video":"FAIL incomplete native movie actions");}
}
