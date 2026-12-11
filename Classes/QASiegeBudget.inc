if(getenv("CS_SIEGE_BUDGET_REVIEW")){
 static int state=0;static bool done=false;static long long ownHp=0,enemyHp=0;static std::string assets;
 if(done||reviewCapturePending)return;
 if(state==0){
  if(!siegeActive){Siege::begin();return;}
  if(Siege::phase!=0||Siege::swapped||introActive()||entering()||animation)return;
  const char* path=getenv("CS_QA_ACCOUNT_PATH");if(!path||std::string(path).find("debug-siege-account")==std::string::npos){reviewTrace("FAIL budget review requires isolated account");done=true;return;}
  assets=QAAccountSnapshot();ownHp=run.lives;enemyHp=run.enemyHp;
  reviewCapture("budget-before");
  run.battleEnergy=Siege::foe.battleEnergy=0;
  reviewTrace("FIXTURE terminal-rule boundary only: zero supplies directly, unchanged HP/gear; not natural match balance evidence");
  if(!Siege::settleBudget()){reviewTrace("FAIL exhausted budget did not settle");done=true;return;}
  state=1;return;
 }
 if(state==1&&Siege::resultShown()){
  reviewTrace(Siege::budgetDecided&&run.lost&&run.lives==ownHp&&run.enemyHp==enemyHp?"PASS exhausted tied duel is a defense without invented finishing damage":"FAIL budget verdict or surviving HP changed");
  reviewTrace(QAAccountSnapshot()==assets?"PASS budget verdict preserves wallets and owned assets":"FAIL budget verdict changes assets");
  reviewCapture("budget-result");reviewTrace("DONE siege budget boundary");done=true;
 }
 return;
}
