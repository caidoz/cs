// Explicit isolated native catalogue/regression; never entered by normal play.
if(review&&getenv("CS_GEAR_TIER_REVIEW")){
 static int page=0,hold=0;static bool prepared=false,done=false;
 if(done||reviewCapturePending)return;
 if(!prepared){
  if(page>=3){done=true;reviewTrace("DONE native gear tier review");return;}
  curHero=page;hero.type=page;option.gameMode=TURNRPG;siegeActive=false;SavedSiege::active=false;
  for(int n=0;n<GetMaxInven();++n){robin.inven[n]=ITEM();robin.inven[n].type=EMPTY;}
  for(int g=0;g<GearCount;++g){
   const int type=ownedGearTypes[g]+page,detail=MergeTrees::GearDetail(Sword+g,0,6,page);
   ITEM worn=battleGearCopy(type,detail,GRADE_NORMAL,MakeItemValue(type,detail,GRADE_NORMAL,7));worn.lv=7;worn.id=920000+page*100+g;worn.count=1;
   ao[PLAYER].equip[costumeSlots[g]]=worn;
   ITEM source=battleGearCopy(type,0,GRADE_NORMAL,MakeItemValue(type,0,GRADE_NORMAL,1));source.lv=1;source.id=930000+page*100+g;source.count=1;
   robin.inven[g]=source;
  }
  configure();bool valid=true;int growths=0,crewGrowths=0;
  for(int g=0;g<GearCount;++g){
   const ITEM original=robin.inven[g];int priorIcon=-1;long long priorPower=-1;
   for(int star=1;star<=MaxLevel;++star){
    const ITEM& base=treeEquipment[g][star-1];valid=valid&&base.lv==1&&GetItemStar(base.type,base.detail,base.grade)==star;
    Block owned;owned.family=Sword+g;owned.level=star;owned.ownedId=original.id;owned.ownedDetail=original.detail;owned.ownedPower=GetEquipPower(const_cast<ITEM*>(&original),original.lv);owned.ownedW=owned.ownedH=1;
    growBattleGear(owned);ITEM shown=blockGearItem(owned);const int art=GetItemIcon(shown.type,shown.detail,shown.grade);const long long power=GetEquipPower(&shown,shown.lv);
    valid=valid&&GetItemStar(shown.type,shown.detail,shown.grade)==star&&art!=priorIcon&&power>priorPower;
    priorIcon=art;priorPower=power;
    if(star<MaxLevel){
     Run trial;trial.choosing=false;trial.roster=&roster;trial.setShape(castleShape(18));trial.growGear=growBattleGear;
     owned.x=owned.y=0;trial.board={owned,owned};const unsigned seed=trial.rng;
     valid=valid&&trial.place(false,1,0,0,false,0)&&trial.board.size()==1;
     if(trial.board.size()==1){const auto& merged=trial.board[0];ITEM result=blockGearItem(merged);int w=1,h=1;unsigned mask=0;MergeBoardGearShape(&result,&w,&h,&mask);
      valid=valid&&merged.level==star+1&&merged.ownedId==original.id&&GetItemStar(result.type,result.detail,result.grade)==star+1&&merged.ownedW==w&&merged.ownedH==h&&merged.cells==mask&&trial.rng==seed;
     }
     ++growths;
    }
   }
   valid=valid&&memcmp(&original,&robin.inven[g],sizeof(ITEM))==0;
  }
  for(int role=0;role<Roles;++role)for(int star=1;star<MaxLevel;++star)if(roster.has(role,star)&&roster.has(role,star+1)){
   Run trial;trial.choosing=false;trial.roster=&roster;trial.setShape(castleShape(18));Block b;b.family=role;b.level=star;b.crew=roster.first(role,star);b.x=b.y=0;trial.board={b,b};
   valid=valid&&trial.place(false,1,0,0,false,0)&&trial.board.size()==1&&MergeTrees::Star(trial.board[0].crew)==star+1&&MergeTrees::Role(trial.board[0].crew)==role;++crewGrowths;
  }
  // Empty ownership pools reject high rolls without replacing RNG.
  std::vector<ITEM> savedPools[GearCount][MaxLevel];for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l){savedPools[g][l]=ownedGearPool[g][l];ownedGearPool[g][l].clear();}
  unsigned roll=0;for(int star=1;star<=6;++star){for(int g=0;g<GearCount;++g){Run sample;sample.choosing=false;sample.roster=&roster;sample.setShape(castleShape(18));sample.tray={sample.starter(Sword+g)};const auto seed=sample.rng;
    rollOwnedGearResults(sample,0);const auto& result=sample.tray[0];ITEM shown=blockGearItem(result);
    valid=valid&&result.level==1&&result.ownedId>=BattleVirtualItem&&GetItemStar(shown.type,shown.detail,shown.grade)==1&&sample.rng==seed;
   }for(int role=0;role<Roles;++role)if(roster.has(role,star)){
    Run sample;sample.choosing=false;sample.roster=&roster;sample.tray={sample.starter(role)};unsigned crewTicket=0;for(int prior=1;prior<star;++prior)if(ownedDrawRoster.has(role,prior))crewTicket+=MergeCrewDraw::Weight[prior-1];rollOwnedGearResults(sample,crewTicket);
    valid=valid&&sample.tray[0].level==star&&MergeTrees::Star(sample.tray[0].crew)==star&&MergeTrees::Role(sample.tray[0].crew)==role;
   }roll+=MergeOwnedGear::Rate[star-1];}
  for(int g=0;g<GearCount;++g)for(int l=0;l<MaxLevel;++l)ownedGearPool[g][l]=savedPools[g][l];
  Stats quote;Block low;low.ownedId=99;low.level=1;Block high=low;high.level=2;Stats::WeaponTierQuote a;a.id=99;a.level=1;a.damage=10;auto b=a;b.level=2;b.damage=30;quote.ownedWeaponTiers={a,b};
  valid=valid&&quote.weaponDamageOf(low)==10&&quote.weaponDamageOf(high)==30;
  for(int h=1;h<3;++h)for(int star=1;star<=6;++star){Block party;party.family=Sword;party.weaponHero=h;party.level=star;const ITEM art=blockGearItem(party);valid=valid&&GetItemStar(art.type,art.detail,art.grade)==star;}
  int identityPairs=0;
  for(int g=0;g<GearCount;++g)for(int a=0;a<(g==0?35:8);++a)for(int b=0;b<(g==0?35:8);++b){
   const int type=ownedGearTypes[g]+page,star=GetItemStar(type,a,GRADE_NORMAL);
   if(star>=MaxLevel||GetItemStar(type,b,GRADE_NORMAL)!=star)continue;
   Block left;left.family=Sword+g;left.level=star;left.ownedId=BattleVirtualItem+80000+a;left.ownedDetail=a;left.ownedGrade=GRADE_NORMAL;
   Block right=left;right.ownedId=BattleVirtualItem+90000+b;right.ownedDetail=b;
   Run identity;identity.roster=&roster;identity.sameGear=sameBattleGear;
   valid=valid&&identity.mergeable(left,right)==(a==b);++identityPairs;
  }
  char identityReport[100];snprintf(identityReport,sizeof(identityReport),"%s hero=%d native same-star detail identity pairs=%d",valid?"PASS":"FAIL",page,identityPairs);reviewTrace(identityReport);
  char report[160];snprintf(report,sizeof(report),"%s hero=%d six families x six distinct native tiers; merges=%d crew=%d; high-roll fallback; source and tier quotes",valid?"PASS":"FAIL",page,growths,crewGrowths);reviewTrace(report);
  if(!valid){done=true;return;}prepared=true;hold=0;
 }
 MemRect(0,DY,DX,DY,0x0C1728);SetFontColor(COLOR_WHITE);
 char title[100];snprintf(title,sizeof(title),"Hero %d - gear stars 1 to 6",page+1);FittedTextStrSolid(title,DX/2,DY-20,DX-24,36,UiTextSizeZoom(PixelTextStyle::Large),CENTER);
 const int pitch=(DY-120)/6;
 for(int g=0;g<GearCount;++g)for(int star=1;star<=6;++star){
  const ITEM& source=robin.inven[g];Block block;block.family=Sword+g;block.level=star;block.ownedId=source.id;block.ownedDetail=0;block.ownedW=block.ownedH=1;growBattleGear(block);
  const Box box={12+g*104,DY-64-(star-1)*pitch,96,std::min(88,pitch-24)};
  MemRectFrame(box.x,box.y,box.w,box.h,0x526678);icon(block.family,box,1.f,true,star,-1,0,&block);
  char value[20];snprintf(value,sizeof(value),"%d",star);FittedTextStrSolid(value,box.x+box.w/2,box.y-box.h-1,box.w,24,UiTextSizeZoom(PixelTextStyle::Small),CENTER);
 }
 if(++hold>=12){char name[64];snprintf(name,sizeof(name),"gear-tiers-hero-%d",page+1);reviewCapture(name);++page;prepared=false;}
 return;
}
