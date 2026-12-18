bool castleSortieFlowReview(){
 if(!std::getenv("CS_SORTIE_FLOW_REVIEW"))return false;
 static int phase=0,mask=0,duplicate=-1;static long long energy=0;
 if(reviewCapturePending||phase==4)return true;
 const auto tap=[](const Box& b){const float x=b.x+b.w*.5f,y=b.y-b.h*.5f;MergeRouletteTouch(0,917,x,y);MergeRouletteTouch(2,917,x,y);};
 if(phase==0){
  active=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;campReviewScenario=2;robin.heart=20;
  starterInteriorReveal=0;resumePromptOpen=entryChoiceOpen=false;robin.castleProgress.owned=1;robin.castle=gMobileCastleVisual=0;
  // This explicit deployment fixture needs an owned preset now that ordinary
  // new games correctly start with weapons only. Never grant it in gameplay.
  GetItem(ITEM_CREW,1,3,GRADE_NORMAL,1,false);
  robin.progression[CrewPreset::StateIndex]=CrewPreset::set(0,0,3);
  MergeRouletteLobbySceneDraw();tap(lobbyStart(layout()));tap(entryChoiceBox(1));energy=robin.heart;
  reviewTrace(lobbyDepartureAge==0&&energy==20?"PASS sortie starts through actual lobby confirmation without early charge":"FAIL sortie confirmation");
  phase=1;active=true;drawHandle=MD_PLAY;return true;
 }
 if(phase==1){
  active=false;drawHandle=MD_LOBBY;MergeRouletteLobbySceneDraw();
  if(active){phase=2;char state[160];snprintf(state,sizeof(state),"SORTIE_CASTLE stage=%d selected=%d debug=%d",run.stage,robin.castle,LobbyCastleDebugCastle());reviewTrace(state);reviewTrace(robin.heart==energy-5&&entering()&&entryElapsed<MergeCastleTransition::TileLaunch(0,portraitGridCapacity())?"PASS boarding hands off once before grid assembly":"FAIL sortie handoff");return false;}
  const float ages[3]={.20f,.65f,1.95f};
  for(int i=0;i<3;++i)if(!(mask&(1<<i))&&lobbyDepartureAge>=ages[i]){mask|=1<<i;char name[48];snprintf(name,sizeof(name),"sortie-departure-%d",i);reviewCapture(name);break;}
  if(!(mask&512)&&lobbyDepartureAge>=BaseCamp::duration(run.stage)-.1f){mask|=512;
   reviewTrace(drawnPortraitGridTiles==0?"PASS boarding never previews the completed grid":"FAIL completed grid flashes before assembly");reviewCapture("sortie-before-grid-launch");}
  active=true;drawHandle=MD_PLAY;return true;
 }
 if(phase==2){
  const int cells=portraitGridCapacity();
  if(!(mask&128)&&entering()&&entryElapsed>=MergeCastleTransition::TileLaunch(0,cells)+.12f){mask|=128;reviewTrace(introElapsed==0?"PASS grid tiles fly from roulette before opening spin":"FAIL grid setup clock");reviewCapture("sortie-grid-flying");return false;}
  if(!(mask&256)&&entering()&&entryElapsed>=MergeCastleTransition::TileLand(cells-1,cells)+.02f){mask|=256;reviewTrace(introElapsed==0?"PASS all grid cells land before opening reels advance":"FAIL grid setup ordering");reviewCapture("sortie-grid-assembled");return false;}
  if(!(mask&8)&&introElapsed>.60f){mask|=8;bool weapon=false;for(const auto& b:run.board)weapon|=b.family==Sword;
   reviewTrace(weapon&&openingWeaponPending?"PASS opening reel guarantees hero weapon while hands remain empty":"FAIL opening weapon visibility");reviewCapture("sortie-unarmed-hero");return false;}
  if(!(mask&16))for(const auto& a:castleSorties)if(a.age-a.delay>=26&&a.age-a.delay<50){mask|=16;
   reviewTrace(castleSortieDoorOpen()>0&&deckResidentCount>0?"PASS landed companion opens native castle door and exits toward formation":"FAIL initial companion exit");reviewCapture("sortie-first-companion");break;}
  if(introActive()||castleSortiesArriving()||weaponSwap.running())return false;
  if(!(mask&32)){mask|=32;reviewTrace(!openingWeaponPending&&hero.equip[EQUIP_WEAPON].type==ITEM_SWORD+hero.type?"PASS weapon appears only after its opening card lands":"FAIL opening weapon equip");reviewCapture("sortie-initial-formation");return false;}
  for(const auto& b:run.board)if(b.family<Roles&&b.crew>=0){Block next=b;duplicate=b.crew;next.x=next.y=-1;run.tray={next};break;}
  if(duplicate<0||!beginSpinLanding()){reviewTrace("FAIL duplicate companion fixture placement");phase=4;return true;}
  phase=3;return false;
 }
 if(phase==3){
  int count=0;bool exiting=false,settled=false;
  for(const auto& a:castleSorties)if(a.block.crew==duplicate){++count;const int age=a.age-a.delay;exiting|=age>=26&&age<50;settled|=age>=CastleSortieFrames;}
  if(!(mask&64)&&count>=2&&exiting){mask|=64;reviewTrace(settled&&!run.attacking?"PASS duplicate crew gets a separate doorway exit while prior resident stays deployed":"FAIL duplicate sortie identity");reviewCapture("sortie-duplicate-exit");return false;}
  if((mask&64)&&!spinFlying()&&!castleSortiesArriving()){
   reviewTrace(count>=2&&robin.heart==energy-5?"PASS both companion instances settle without another entry charge":"FAIL sortie final formation");
   reviewCapture("sortie-final-formation");reviewTrace("DONE castle sortie flow review");phase=4;return false;
  }
 }
 return false;
}
