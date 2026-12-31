bool reviewOriginalTopbar(){
 if(review&&std::getenv("CS_CASTLE_PROPORTIONS_REVIEW")){
  static int sample=0,hold=0;static bool done=false;
  if(done||reviewCapturePending)return true;
  robin.castle=sample;gMobileCastleVisual=sample;run.stage=sample;
  const int handle=drawHandle;const bool savedActive=active;drawHandle=MD_LOBBY;active=false;
  const Layout l=layout();drawWorld(l,false);drawLobbyControls(l,0,true);
  drawPortraitTopbar();
  cocos2d::Director::getInstance()->setDisplayStats(false);
  if(++hold<12){drawHandle=handle;active=savedActive;return true;}
  bool valid=std::abs(OriginalCastle::zoom()-castleDisplayScale(sample))<.00001f;
  for(int c=0;c<10;++c)valid=valid&&std::abs(CastleArtGeometry::width(c)*castleDisplayScale(c)-CastleArtGeometry::width(sample)*OriginalCastle::zoom())<.01f;
  const Box roof=OriginalCastle::box(380,0,CastleArtGeometry::DeckRight[sample]-380,0);
  const Box support=OriginalCastle::box(CastleArtGeometry::DeckRight[sample],0,0,0);
  valid=valid&&roof.x+roof.w==support.x;
  const int img=MistCastle::image(sample,0);
  for(int i=0;i<curRenderCnt;++i){auto* sp=renderSprite[curRenderSpriteArr[i]];
   for(int artwork:{img,(int)CANNON_UPGRADE_ATLAS_IMG,CASTLE_MIST_TURRET_FIRST_IMG+sample})
    if(sp&&sprite[artwork]&&sp->getTexture()==sprite[artwork]->getTexture()){
     const bool uniform=std::abs(std::abs(sp->getScaleX())-std::abs(sp->getScaleY()))<.00001f;
     if(!uniform){char detail[128];snprintf(detail,sizeof(detail),"DETAIL aspect image=%d sx=%.5f sy=%.5f",artwork,sp->getScaleX(),sp->getScaleY());reviewTrace(detail);}
     valid=valid&&uniform;
    }
  }
  reviewTrace(valid?"PASS castle equal visible width and uniform hull scale":"FAIL castle dimensions");
  char name[64];snprintf(name,sizeof(name),"castle-proportions-%02d",sample+1);reviewCapture(name);
  if(++sample==10){done=true;reviewTrace("DONE castle proportions review");}
  hold=0;drawHandle=handle;active=savedActive;return true;
 }
 if(!review||!std::getenv("CS_ORIGINAL_TOPBAR_REVIEW"))return false;
 static int sample=0,hold=0;static bool captured=false,done=false;
 if(done||reviewCapturePending)return true;
 const bool headerNumbers=std::getenv("CS_HEADER_NUMBER_REVIEW")!=nullptr;
 const long long values[6]={140,headerNumbers?12345:1000000,headerNumbers?123456:9990000,headerNumbers?1000000:GOLD_MAX,9990000,GOLD_MAX};
 const int levels[6]={0,50,98,99,99,99};robin.lv=levels[sample];robin.exps=AccountLevel::floor(robin.lv)+(sample==1?104:0);
 if(std::getenv("CS_STAR_METER_REVIEW")){
  AccountUpgradeReset();robin.lv=sample==3?AccountLevel::Max:0;
  robin.exps=sample==3?AccountLevel::floor(robin.lv):sample==2?150:sample==1?20:0;
  char detail[100];snprintf(detail,sizeof(detail),"STAR_SAMPLE index=%d level=%d progress=%lld need=%lld",sample,robin.lv+1,AccountLevel::progress(robin.lv,robin.exps),AccountLevel::next(robin.lv)-AccountLevel::floor(robin.lv));
  if(hold==0)reviewTrace(detail);
 }
 const bool goldRoom=std::getenv("CS_HEADER_GOLD_ROOM_REVIEW")!=nullptr;
 if(goldRoom&&sample>0&&sample<3){const long long need=AccountLevel::next(robin.lv)-AccountLevel::floor(robin.lv);robin.exps=AccountLevel::floor(robin.lv)+need*(sample==1?1:3)/4;}
 robin.gold=values[sample];robin.coin=sample==0?0:2500;robin.heart=sample==0?99:48;
 const int handle=drawHandle;drawHandle=MD_LOBBY;
 MergeRouletteLobbySceneDraw();AccountUpgradeDraw(0);drawHandle=handle;
 cocos2d::Director::getInstance()->setDisplayStats(false);
 if(++hold<20)return true;
 if(!captured){
  int level=0,gold=0,cash=0,energy=0,settings=0;bool collect=false;
  const int headerBottom=ResourceHeaderLayout::top(DX,DY)-(int)(ResourceHeaderLayout::Height*DX/640.f);
  for(int i=0;i<touchIndex;++i)if(touchRect[i][1]>headerBottom){const int c=touchRect[i][4];
   level|=c==TOUCH_FUNC_POPUP_LVUPREWARD;gold+=c==TOUCH_FUNC_GOTO_GOLD_IAP;
   cash+=c==TOUCH_FUNC_GOTO_GEM_IAP;energy+=c==TOUCH_FUNC_GOTO_ENERGY_IAP;settings+=c==TOUCH_FUNC_SETTING;collect|=c==TOUCH_FUNC_CASTLE_INCOME;
  }
  reviewTrace(level==1&&gold==1&&cash==1&&energy==1&&settings==1&&!collect?
   "PASS original level gold diamond energy strip with native settings and no collect button":"FAIL original topbar touch targets");
  if(goldRoom){
   const float scale=DX/640.f;const int top=ResourceHeaderLayout::top(DX,DY);
   bool geometry=true;int checked=0;const int commands[]={TOUCH_FUNC_POPUP_LVUPREWARD,TOUCH_FUNC_GOTO_GOLD_IAP,TOUCH_FUNC_GOTO_GEM_IAP,TOUCH_FUNC_GOTO_ENERGY_IAP};
   const int xs[]={4,100,264,380},widths[]={92,160,112,128};
   for(int i=0;i<touchIndex;++i)for(int cell=0;cell<4;++cell)if(touchRect[i][4]==commands[cell]){
    geometry=geometry&&touchRect[i][0]==int(xs[cell]*scale)&&touchRect[i][2]==int(widths[cell]*scale)&&touchRect[i][1]==top;++checked;
   }
   const bool movedTap=GetTouchFunc(120*scale,top-28*scale)==TOUCH_FUNC_GOTO_GOLD_IAP&&GetTouchFunc(60*scale,top-28*scale)==TOUCH_FUNC_POPUP_LVUPREWARD;
   reviewTrace(geometry&&checked>=4&&movedTap?"PASS freed level space belongs to gold with unchanged neighboring touch bounds":"FAIL redistributed header touch geometry");
   bool currentOnly=false;const auto current=AccountLevel::progress(robin.lv,robin.exps);
   for(int i=0;i<curFontLabelCnt;++i){auto* text=fontLabel[curFontLabelArr[i]];if(!text)continue;const auto at=text->getPosition();
    if(at.x>48*scale&&at.x<92*scale&&at.y>top-56*scale&&at.y<=top){long long parsed=0;const auto value=text->getString();currentOnly=(robin.lv==AccountLevel::Max?value=="MAX":UiAction::Sizing::parseAmount(value.c_str(),parsed)&&parsed==current)||currentOnly;}
   }
   reviewTrace(currentOnly&&ResourceHeaderLayout::StarCenterX==28?"PASS current-only experience and shifted star reward destination":"FAIL experience target text or star destination");
  }
  if(headerNumbers){
   int foundLevel=0,foundAmounts=0;bool bounded=true,fullAmount=sample!=1&&sample!=2;
   const float s=DX/640.f;const int headerTop=ResourceHeaderLayout::top(DX,DY);
   for(int i=0;i<curFontLabelCnt;++i){auto* label=fontLabel[curFontLabelArr[i]];if(!label)continue;
    const auto at=label->getPosition();if(at.y<headerTop-ResourceHeaderLayout::Height*s+5*s||at.y>headerTop||at.x<15*s||at.x>510*s)continue;
    const std::string text=label->getString();if(text=="+")continue; // Add controls retain their existing caption size.
    const float pixels=label->getTTFConfig().fontSize*std::abs(label->getScaleY())/s;
    if(at.x<55*s){++foundLevel;bounded=bounded&&pixels<=12.01f;}
    else {++foundAmounts;bounded=bounded&&pixels<=14.01f;long long parsed=0;if(UiAction::Sizing::parseAmount(text.c_str(),parsed)&&parsed==values[sample])fullAmount=true;}
    char trace[160];snprintf(trace,sizeof(trace),"HEADER_FONT sample=%d text=%s pixels=%.3f x=%.1f",sample,text.c_str(),pixels,at.x/s);reviewTrace(trace);
   }
   reviewTrace(foundLevel>=1&&foundAmounts>=4&&bounded?"PASS header actual font pixels shrink independently of global UI minimum":"FAIL header numeric font floor");
   reviewTrace(fullAmount?"PASS header retains fitting full amount beyond four characters":"FAIL header prematurely shortens amount");
  }
  char name[64];snprintf(name,sizeof(name),"original-topbar-%d",sample);reviewCapture(name);captured=true;return true;
 }
 if(++sample==(headerNumbers?6:4)){done=true;reviewTrace("DONE original topbar review");}
 hold=0;captured=false;return true;
}
