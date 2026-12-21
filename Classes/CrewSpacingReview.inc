// Same grid/actors in the legacy and corrected presentation, isolated QA only.
void crewSpacingReview(const Layout& l){
 static int sample=0,frames=0;static std::string model,account;
 if(reviewCapturePending||sample>=3)return;
 if(frames==0){
  SetPlayerHero(ROBIN);HeroFragmentsEnsure();robin.heroFragments[DIANA]=robin.heroFragments[MAXX]=0;configure();
  run=Run();run.roster=&roster;run.choosing=false;run.stage=0;run.wave=3;run.shape={5,4};for(int y=0;y<Height;++y)run.shape.rows[y]=y<4?31:0;
  run.setVitals(10000,0);run.enemyHp=run.enemyMax=100000;run.configureGroup(ENEMY_TREE,2);
  const auto put=[&](int c,int x,int y){Block b;b.family=MergeTrees::Role(c);b.crew=c;b.level=MergeTrees::Star(c);b.x=x;b.y=y;run.board.push_back(b);};
  if(sample==0){put(10,1,0);put(2,4,0);put(13,2,2);}
  else if(sample==1){put(10,1,0);put(10,1,2);put(2,4,0);}
  else for(int i=0;i<8;++i)put(i,i%4,(i/4)*2);
  entryElapsed=introElapsed=startEventElapsed=-1;animation=0;spinFlightFrame=-1;partySortieAge=heroSortieAge=-1;
  resetCastleSorties(true);residentSpawns.clear();for(auto& r:deckReveal)r.age=MergeCombat::ResidentReveal::Duration;
  waveTransition=MergeCombat::WaveTransition();action=CombatAction();enemyTurn=EnemyTurn();deckMerge.time.age=-1;holdVitals=true;
  cocos2d::Director::getInstance()->setDisplayStats(false);frames=1;return;
 }
 if(++frames==10){model=run.encode();account=QAAccountSnapshot();}
 if(frames<60)return;
 std::vector<float> xs(deckSeatX,deckSeatX+deckResidentCount);std::sort(xs.begin(),xs.end());
 float gap=10000;for(int i=1;i<(int)xs.size();++i)gap=std::min(gap,xs[i]-xs[i-1]);
 const bool before=getenv("CS_CREW_SPACING_BEFORE")!=nullptr;
 char detail[160];snprintf(detail,sizeof(detail),"SPACING sample=%d count=%d gap=%.3f zoom=%.6f",sample,deckResidentCount,gap,drawnBattleCompanionZoom);reviewTrace(detail);
 reviewTrace(deckResidentCount==(sample==2?8:3)?"PASS every occupied companion block is drawn":"FAIL missing crew instance");
 reviewTrace(before||gap>=(sample==2?33.f:51.f)*l.scale?"PASS occupied companions retain visible spacing":"FAIL companion seats overlap");
 bool grounded=true;for(int i=0;i<deckResidentCount;++i)grounded=grounded&&std::abs(deckSeatY[i]-(l.ground+20*l.scale))<1;
 reviewTrace(grounded?"PASS companions retain shared rail baseline":"FAIL crew lifted off rail");
 reviewTrace(model==run.encode()&&account==QAAccountSnapshot()?"PASS spacing preserves model and account":"FAIL spacing changed account");
 char name[64];snprintf(name,sizeof(name),"crew-spacing-%d",sample);reviewCapture(name);
 frames=0;if(++sample==3)reviewTrace("DONE crew spacing review");
}
