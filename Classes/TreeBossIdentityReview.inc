// Explicit isolated native review; never entered by ordinary play.
void treeBossIdentityReview(const Layout& l){
 static int sample=0,hold=0;static std::string account,model;
 if(reviewCapturePending||sample>=3)return;
 if(hold==0){
  entryElapsed=MergeCastleTransition::Duration;introElapsed=startEventElapsed=-1;waveTransition=MergeCombat::WaveTransition();
  action=CombatAction();enemyTurn=EnemyTurn();animation=0;refillPending=false;refillElapsed=-1;
  run=Run();run.roster=&roster;run.stage=1;run.campaignStage=1;run.wave=sample==2?4:sample==1?6:1;
  run.choosing=run.attacking=run.lost=false;run.setVitals(10000,0);run.enemyHp=run.enemyMax=10000;holdVitals=true;
  run.setShape(castleShape(0));Block sword;sword.family=Sword;sword.level=1;run.board={sword};run.tray={sword};
  run.configureMonster(sample==2?ENEMY_TREE_RED:ENEMY_TREE);reviewEnemyNpc=run.monsterNpc;
  cuteImpactPower=1;cuteRecoilAge=2;bossArrivalAge=BossArrivalDuration;combatTurnText.reset();
  account=QAAccountSnapshot();model=run.encode();
 }
 if(++hold<40)return;
 const int npc=run.monsterNpc,cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
 const float expected=l.scale*(sample==2?BOSSZOOM:MONSTERZOOM)*WorldActorScale::Multiplier;
 reviewTrace(std::abs(monsterZoom(l,npc,cmf)-expected)<.0001f&&std::abs(renderedEnemyZoom-expected)<.0001f?"PASS tree body uses only shared ordinary or boss scale, including hit feedback":"FAIL tree body scale");
 reviewTrace(run.encode()==model&&QAAccountSnapshot()==account?"PASS tree presentation preserves combat and account":"FAIL tree presentation mutated account");
 bool identities=AdventureCampaign::npc(0,2)==ENEMY_TREE_RED;
 for(int stage=0;stage<AdventureCampaign::TotalStages;++stage)for(int wave:{4,9,14})identities=identities&&AdventureCampaign::npc(stage,wave)!=ENEMY_TREE;
 reviewTrace(identities?"PASS all newly selected tree bosses use native upper colour identity":"FAIL base tree selected as boss");
 char row[200];snprintf(row,sizeof(row),"TREE_GEOMETRY sample=%d npc=%d cmf=%d zoom=%.4f ordinary=%.2f boss=%.2f",sample,npc,cmf,renderedEnemyZoom,MONSTERZOOM,BOSSZOOM);reviewTrace(row);
 const char* names[]={"tree-ordinary-a","tree-ordinary-b","tree-boss-red"};reviewCapture(names[sample]);
 hold=0;if(++sample==3)reviewTrace("DONE tree boss identity review");
}
