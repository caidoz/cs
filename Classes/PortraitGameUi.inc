// Native UI primitives keep all text, hit boxes and equipment live at any ratio.
void portraitShortAmount(char* out,size_t size,long long value){
 if(value<1000){std::snprintf(out,size,"%lld",value);return;}
 static const char units[4]={'K','M','B','T'};double n=value/1000.;int unit=0;
 while(n>=999.5&&unit<3){n/=1000.;++unit;}
 std::snprintf(out,size,n<10?"%.1f%c":"%.0f%c",n,units[unit]);
}
void portraitCommaAmount(char* out,size_t size,long long value){
 char digits[24];const int n=std::snprintf(digits,sizeof(digits),"%lld",std::max(0LL,value));size_t at=0;
 for(int i=0;i<n&&at+2<size;++i){if(i&&(n-i)%3==0)out[at++]=',';out[at++]=digits[i];}
 out[at]=0;
}
struct StatDeltaText{int x,top;long long delta;float age;int glyph;};
std::vector<StatDeltaText> pendingStatDeltas;
void portraitStat(const Box& b,int kind,long long value,long long maximum,bool enemy=false){
 int& count=enemy?hostileStatCount:friendlyStatCount;
 //kind: 0 공격, 1 방어, 2 체력, 3 성문. 성문 칸은 체력 칸과 같고 아이콘만 성이다.
 const bool pool=kind==2||kind==3;
 if(kind<3){if(count<3){(enemy?hostileStatBounds:friendlyStatBounds)[count]=b;(enemy?hostileStatKind:friendlyStatKind)[count]=kind;(enemy?hostileStatValue:friendlyStatValue)[count]=value;}++count;}
 const float s=DX/640.f;const bool compact=b.w<150*s;
 //---- 값이 바뀌면 칸 전체가 반응한다 ----
 MergeCombat::StatPulse& pulse=statPulses[enemy?1:0][kind];
 const int owner=siegeActive?(Siege::swapped?2:1):0;
 //새로 나온 적은 체력이 "회복"한 것이 아니다.
 pulse.observe(value,maximum,owner,ticks,enemy&&kind==2&&!siegeActive&&(enemyArrivalFill()<1.f||maximum!=pulse.maximum||(pulse.target==0&&value>0)));
 const float flash=pulse.flash(ticks),pop=pulse.pop(ticks);
 const int tone=pulse.delta<0?0xFF5A48:0x6CFFA6;
 Box d=b;d.x+=(int)(pulse.shake(ticks)*7*s);d.y+=(int)(pulse.hop(ticks)*6*s);
 {float x=d.x,y=d.y-d.h;AdaptiveUi::point(x,y);bossGaugeLowest=std::min(bossGaugeLowest,y);++bossGaugeCount;}
 portraitSkin(enemy?3:4,d);
 if(flash>0){const int alpha=m_lgrpAlpha,edge=std::max(2,(int)(3*s));
  SetAlpha((int)(11*flash));mergeRect(d.x+edge,d.y-edge,d.w-2*edge,d.h-2*edge,tone);
  SetAlpha((int)(32*flash));MemRectFrameThick(d.x,d.y,d.w,d.h,tone,edge);SetAlpha(alpha);}
 const int originalSize=(int)((AdaptiveUi::enabled()?(compact?32:48):(compact?24:39))*s),y=d.y-(int)(6*s);
 // User-selected 20% reduction of player/castle symbols; keep demon heart unchanged.
 const bool demonHeart=enemy&&kind==2&&!siegeActive;
 const int size=(int)((demonHeart?(AdaptiveUi::enabled()?48:39):(AdaptiveUi::enabled()?48:38.4f))*s);
 const int iconExpansion=(size-originalSize)/2;
 const int grow=(int)(size*(pop-1.f));
 //공성전의 상대 칸은 아군 칸을 거울로 뒤집은 모양이다. 아이콘이 바깥쪽(오른쪽)에 선다.
 const bool mirrored=siegeActive&&enemy;
 const Box icon={(mirrored?d.x+d.w+(int)(6*s)-size+iconExpansion:d.x-(int)(6*s)-iconExpansion)-grow/2-(kind==3?(int)(4*s):0),d.y+(int)(4*s)+iconExpansion+grow/2,size+grow,size+grow};
 const int inset=originalSize-(int)(6*s);
 char a[32],z[32],number[80];
 //적 체력은 K/M 으로 줄이지 않고 콤마 숫자 그대로 보인다.
 void(*amount)(char*,size_t,long long)=(enemy||siegeActive)&&kind==2?portraitCommaAmount:portraitShortAmount;   //공성전은 두 편의 체력을 같은 모양으로
 const long long counting=std::max(0LL,(long long)std::llround(pulse.shown(ticks)));
 amount(a,sizeof(a),counting);amount(z,sizeof(z),maximum);
 if(pool)std::snprintf(number,sizeof(number),"%s/%s",a,z);else std::snprintf(number,sizeof(number),"%s",a);
 if(compact&&StringWidth(number,UiMinimumTextZoom())>b.w-inset-14*s)std::snprintf(number,sizeof(number),"%s",a);
 const float zoom=std::max(.28f,std::min(compact?.48f:(AdaptiveUi::enabled()?.80f:.66f),(b.w-inset-16*s)/std::max(1.f,StringWidth(number,s))));
 const int base=enemy?0xFFE4D4:0xF1EFE3;
 label(number,d.x+(mirrored?0:inset)+(d.w-inset)/2,y+(int)((pop-1.f)*16*s),zoom*pop,blend(base,tone,std::min(1.f,flash*1.5f)));
 const int gap=std::max(1,(int)(2*s)),width=d.w-(int)(16*s),height=std::max(3,(int)(6*s));
 const int n=std::max(1,(width+gap)/(height+gap));
 const int left=d.x+(d.w-(n*height+(n-1)*gap))/2;
 const auto share=[&](double v){return pool?std::max(0.f,std::min(1.f,(float)(v/std::max(1LL,maximum)))):v>0?1.f:0.f;};
 const float fill=share(pulse.shown(ticks)),behind=share(pulse.trail(ticks)),before=share(pulse.from);
 const int ally[4]={0xCFA75A,0x77B8D8,0x58CC98,0x58CC98},hostile[4]={0xF293A8,0xECAE72,0xED6D81,0xED6D81};
 //공격·방어의 줄은 늘 차 있으므로, 바뀐 순간 빛줄기가 훑고 지나간다(늘면 오른쪽으로, 줄면 왼쪽으로).
 const float head=(pulse.delta<0?1.f-pulse.sweep(ticks):pulse.sweep(ticks))*(n+3)-1.5f;
 for(int i=0;i<n;++i){const int x0=left+i*(height+gap);const float at=(i+.5f)/n;
  int color=at<=fill?(enemy?hostile[kind]:ally[kind]):0x2B303E;int lift=0;
  if(pool){
   if(at>fill&&at<=behind){color=(ticks/4)&1?0xFFF6D8:0xFFC75A;lift=(int)(4*s*std::max(.35f,flash));}        //깎인 몫
   else if(pulse.delta>0&&flash>0&&at<=fill&&at>before){color=blend(color,0xFFFFFF,flash);lift=(int)(5*s*flash);}  //찬 몫
  }else if(pulse.delta&&pulse.sweep(ticks)<1.f){const float sweepLight=std::max(0.f,1.f-std::abs(i-head)/2.2f);
   if(sweepLight>0){color=blend(color,0xFFFFFF,sweepLight);lift=(int)(7*s*sweepLight);}}
  bevel({x0,d.y-d.h+(int)(12*s)+lift/2,height,height+lift},color,std::max(1,(int)s));}
 // Status symbols overlap the frame in front, rather than shrinking inside it.
 //공성전의 상대는 사람이다. 아군과 같은 하트를 쓰고, 칸의 붉은 테두리로 적임을 알린다(붉은 판과 같은 표시).
 if(siegeActive&&enemy){const int alpha=m_lgrpAlpha;SetAlpha(32);MemRectFrameThick(d.x,d.y,d.w,d.h,0xE8453C,std::max(2,(int)(3*s)));SetAlpha(alpha);}
 if(enemy&&kind==2&&!siegeActive){
  portraitDemonHeartIcon(icon);drawnEnemyHeartIcon=icon;
  const int badge=std::max(10,(int)(14*s));
  DrawIcon(CombatElement::icon(CombatElement::affinity(combatEnemyNpc())),icon.x,icon.y-icon.h+badge,badge/(float)ITEMICONSIZE,false,false,false,true);
 }
 else portraitGlyph(kind==0?1:kind==1?4:kind==2?5:9,icon);
 //눈금 전투는 아군 칸 위에 성문 칸이 있어 바뀐 몫을 그 위에서 띄운다. 성문의 피해는 성 앞의 피해 숫자가 알린다.
 const int above=siegeActive||(!enemy&&fieldBattleView())?b.h+(int)(8*s):0;
 if((kind<3||pulse.delta>0)&&pulse.active(ticks))pendingStatDeltas.push_back({d.x+d.w/2,d.y+above,pulse.delta,pulse.seconds(ticks),kind==0?1:kind==1?4:kind==3?9:enemy?-1:5});
}
//바뀐 몫은 칸 위로 떠오른다. 다른 칸에 가리지 않게 네 칸을 다 그린 뒤에 그린다.
void drawStatDeltas(){
 const float s=DX/640.f;const int alpha=m_lgrpAlpha;
 for(const auto& f:pendingStatDeltas){
  char amount[24],text[32];portraitCommaAmount(amount,sizeof(amount),std::llabs(f.delta));   //적 체력처럼 줄이지 않는다
  std::snprintf(text,sizeof(text),"%c%s",f.delta<0?'-':'+',amount);
  const float rise=1.f-(1.f-f.age)*(1.f-f.age),swell=f.age<.18f?1.5f-f.age/.18f*.5f:1.f;
  SetAlpha(f.age<.7f?32:std::max(0,(int)(32*(1.f-f.age)/.3f)));
  if(f.delta>0)drawCombatStatAmount(f.glyph,f.delta,f.x,f.top+(int)((24+22*rise)*s),s);
  else label(text,f.x,f.top+(int)((24+22*rise)*s),.66f*swell,0xFF6A55);
 }
 SetAlpha(alpha);pendingStatDeltas.clear();
}
void portraitStatTrio(const Box& b,long long attack,long long defense,long long hp,long long maximum,bool enemy){
 const int gap=std::max(2,(int)(4*DX/640.f)),usable=b.w-2*gap;
 const int narrow=usable*2/7;const int widths[3]={narrow,narrow,usable-2*narrow};
 const long long values[3]={attack,defense,hp};int x=b.x;
 for(int slot=0;slot<3;++slot){const int kind=enemy?2-slot:slot;portraitStat({x,b.y,widths[kind],b.h},kind,values[kind],kind==2?maximum:values[kind],enemy);x+=widths[kind]+gap;}
}
void drawPortraitStats(const Box& b,long long attack,long long defense,long long hp,long long maximum){
 //공성전의 방어 칸은 두 편 모두 "맞을 때 먼저 깎이는 값"이다(맞는 쪽 enemyGuard, 치는 쪽 guardOf).
 //공성전의 체력 칸은 영웅 몫이다. 성 몫은 그 위의 성 칸(Siege::drawCastleGauges).
 if(siegeActive){if(Siege::swapped){attack=Siege::foe.preview(Siege::foeStats);defense=run.enemyGuard;}else defense=Siege::guardOf(run,stats);hp=Siege::heroHp(true);maximum=Siege::heroMax;}
 portraitStatTrio(b,attack,defense,hp,maximum,false);
}
void drawPortraitEnemyHealth(const Layout& l){
 const float s=l.scale;const Box right={DX/2+(int)(8*s),l.arenaBottom,DX/2-(int)(32*s),l.plateH};
 if(siegeActive){
  const auto& foe=Siege::swapped?run:Siege::foe;const auto& power=Siege::swapped?stats:Siege::foeStats;
  portraitStatTrio(right,foe.preview(power),Siege::swapped?Siege::guardOf(run,stats):run.enemyGuard,Siege::heroHp(false),Siege::foeHeroMax,true);
 }else if(!fieldBattleView()&&run.castleHealthMax>0){
  // Castle health is visible from entry, beside enemy health instead of above actors.
  const int gap=std::max(2,(int)(4*s)),castleWidth=(right.w-gap)/3;
  portraitStat({right.x,right.y,castleWidth,right.h},3,run.castleHealth,run.castleHealthMax,false);
  portraitStat({right.x+castleWidth+gap,right.y,right.w-castleWidth-gap,right.h},2,displayedEnemyHealth(),run.monsterMaxHealth(),true);
 }else portraitStat(right,2,displayedEnemyHealth(),run.monsterMaxHealth(),true);
}
void drawPortraitEnergy(const Layout& l){
 if(siegeActive){drawnBattleEnergyBounds={0,0,0,0};return;}
 const float s=l.scale;const Box b=l.heart;
 const bool critical=!run.unlimitedActions&&!defenseOn()&&!run.lost&&run.battleEnergy==1&&heartDisplay==1&&combatHudEntry<0&&!refillPending&&refillElapsed<0;
 drawnBattleEnergyBounds={b.x,b.y,b.w-(int)(68*s),b.h};
 portraitGlyph(3,{b.x-(int)(32*s),b.y,(int)(26*s),(int)(26*s)});
 const int w=b.w-(int)(68*s);portraitSkin(0,{b.x,b.y,w,b.h});
 for(int i=0;i<Run::BattleEnergyMax;++i){const int x=b.x+(int)(8*s)+i*(w-(int)(16*s))/5;
  bool filled=i<heartDisplay;if(i==spentHeart&&heartBlink>0)filled=((int)(heartBlink/.09f)%2)==0;
  const Box segment={x,b.y-(int)(6*s),(w-(int)(24*s))/5,(int)(14*s)};
  if(combatHudEntry>=0){
   bevel(segment,0x2D3B46,(int)(2*s));
   const float fill=std::max(0.f,std::min(1.f,std::min((float)run.battleEnergy,(combatHudEntry-.25f)/.14f)-i));
   if(fill>0){Box charging=segment;charging.w=std::max(1,(int)(charging.w*fill));bevel(charging,0xFFD447,(int)(2*s));}
  }else bevel(segment,filled?(critical?0xF05E58:0xFFD447):0x2D3B46,(int)(2*s));}
 char n[20];std::snprintf(n,sizeof(n),"%d / %d",heartDisplay,Run::BattleEnergyMax);label(n,b.x+b.w-(int)(24*s),b.y-(int)(3*s),.66f,critical?0xFF9188:0xFFFFFF);
 if(critical){
  MemRectFrameThick(b.x,b.y,w,b.h,0xF05E58,std::max(1,(int)(2*s)));
  if(!run.attacking&&animation==0&&!entering()&&!introActive()&&!startEventActive()&&!waveTransition.active()&&!bossArrivalVisible()&&!combatTurnText.visible()){
   const Box warning={(int)(24*s),DY-(int)(118*s),DX-(int)(48*s),(int)(42*s)};
   DrawUiPanel(warning.x,warning.y,warning.w,warning.h,0x421E26,0xF05E58);
   DrawUiTextBox(u8"마지막 에너지! 처치 못 하면 게임오버",warning.x+(int)(10*s),warning.y,warning.w-(int)(20*s),warning.h,0xFFF1DD,UiTextSizeZoom(PixelTextStyle::Small));
  }
 }
}
Box lobbySideMotionBox(Box box,const LobbyUiMotion::Pose& motion){
 box.x+=(int)(box.w*(1-motion.scale)*.5f);box.y+=(int)(motion.y-box.h*(1-motion.scale)*.5f);
 box.w=std::max(1,(int)(box.w*motion.scale));box.h=std::max(1,(int)(box.h*motion.scale));return box;
}
void drawPortraitLobby(const Layout& l){
 UnSectionClip(false);
 const float s=l.scale;const auto p=PortraitGame::lobby(DX,DY);
 const auto castleMotion=GetLobbyUiMotion(LobbyUiMotion::CastleName),regionMotion=GetLobbyUiMotion(LobbyUiMotion::Region),lowerMotion=GetLobbyUiMotion(LobbyUiMotion::Lower);
 uiSceneMotionX=uiSceneMotionY=0;
 // Keep the rail arches and fading piers visible behind the separate lobby panels.
 const int stage=std::max(0,std::min(18,run.stage));
 char line[96];
 const int nameCenter=AdaptiveUi::wideLobby()?(int)(AdaptiveUi::state().layout.width/2):DX/2;const Box castleTag={nameCenter-(int)(150*s)+(int)castleMotion.x,AdaptiveUi::wideLobby()?AdaptiveUi::lobbyActionTop()+(int)(100*AdaptiveUi::lobbyUiScale()):l.ground+(int)(4*s),(int)(300*s),(int)(28*s)};
 BarUi::View plaque;plaque.x=castleTag.x;plaque.top=castleTag.y;plaque.w=castleTag.w;plaque.h=castleTag.h;plaque.style=BarUi::Ornate;plaque.fontPixels=18;plaque.color=0xF3E4A5;plaque.text=PortraitCastleArt::Names[stage];BarDraw(plaque);
 const int regionCenter=AdaptiveUi::wideLobby()?(int)(AdaptiveUi::state().layout.width/2):DX/2;const Box destination={regionCenter-(int)(160*s)+(int)regionMotion.x,AdaptiveUi::wideLobby()?AdaptiveUi::lobbyRegionTop():DY-(int)((DY/s<1000?72:96)*s)-AdaptiveUi::portraitTopInset(DX,DY),(int)(320*s),(int)(64*s)};
 const int destinationStage=AdventureCampaign::clamp(robin.adventureCleared);
 std::snprintf(line,sizeof(line),GameLocalization::text(u8"스테이지 %d"),AdventureCampaign::local(destinationStage)+1);
 BarUi::View region;region.x=destination.x;region.top=destination.y;region.w=destination.w;region.h=destination.h;region.style=BarUi::Ornate;BarDraw(region);
 DrawUiOutlinedText(RaidRegionScenery::name(AdventureCampaign::scene(destinationStage)),destination.x+(int)(18*s),destination.y-(int)(7*s),destination.w-(int)(36*s),(int)(28*s),22,0xFFE4A3);
 DrawUiOutlinedText(line,destination.x+(int)(18*s),destination.y-(int)(36*s),destination.w-(int)(36*s),(int)(22*s),18,0xFFF7E7);
 for(int side=0;side<2;++side)for(int edge=0;edge<2;++edge){const int pixel=std::max(1,(int)s),cx=destination.x+(side?destination.w-9*pixel:6*pixel),cy=destination.y-(edge?destination.h-9*pixel:6*pixel);MemRect(cx,cy,3*pixel,3*pixel,0xF6D47C);}
 Box start=lobbyStart(l);start.y+=(int)lowerMotion.y;drawLobbyStartButton(start);
 drawLobbyBottomNav(-lowerMotion.y,true);
 // Existing expeditions/PVP remain reachable; upgrades keep their existing UI.
 const auto sideMotion=GetLobbyUiMotion(LobbyUiMotion::Side,3);
 const int sideAlpha=m_lgrpAlpha;SetAlpha((int)(sideAlpha*sideMotion.alpha));
 if(FeatureAvailability::pvp()){
 Box pvp=lobbySideMotionBox(lobbyPvp(l),sideMotion);
 UiAction::Button siege; siege.content=UiAction::IconText;siege.surface=UiAction::Shortcut;siege.text=u8"공성전";siege.textZoom=.65f*sideMotion.scale;siege.iconSize=64*sideMotion.scale;
 siege.primary.paint=[](int x,int top,int n,int){const int alpha=m_lgrpAlpha,p=std::max(1,n/32);SetAlpha(alpha*22/32);for(int k=0;k<10;++k){const float a=k*.6283185f+ticks*.018f;const int r=(int)(n*.46f);MemRect(x+n/2+(int)(std::cos(a)*r)-p,top-n/2+(int)(std::sin(a)*r)+p,2*p,2*p,k%3?0x58B7D9:0xC6F4FF);}SetAlpha(alpha);const int img=LOBBY_NAV_CASTLE_IMG;if(!sprite[img])LoadImg(img);if(sprite[img])artCut(img,{0,0,128,128},{x,top,n,n});};
 DrawUiActionButton(pvp.x,pvp.y,pvp.w,pvp.h,siege);
 }
 if(FeatureAvailability::social()){
 const Box social=lobbySideMotionBox(lobbySocial(l),sideMotion);UiAction::Button friends;friends.content=UiAction::IconText;friends.surface=UiAction::Shortcut;friends.text=u8"소셜";friends.iconSize=64*sideMotion.scale;friends.textZoom=.65f*sideMotion.scale;
 friends.primary.paint=[](int x,int top,int n,int){auto* texture=cocos2d::Director::getInstance()->getTextureCache()->addImage("res/social-friends.png");if(texture){const auto d=texture->getContentSizeInPixels();DrawMenuBackdropCrop(texture,0,0,(int)d.width,(int)d.height,x,top,n,n);}};
 DrawUiActionButton(social.x,social.y,social.w,social.h,friends);
 if(SocialHub::unread()){const int p=std::max(2,(int)(6*s));MemRect(social.x+social.w-p*2,social.y,p*2,p*2,0xED6250);}
 }
 if(defenseEventAvailableId>=0){const Box e=defenseEventBox(l);DrawUiButton(e.x,e.y,e.w,e.h,u8"\uc131 \ubc29\uc5b4",0);}
 SetAlpha(sideAlpha);
 uiSceneMotionY=uiSceneMotionX=0;
 // MergeRouletteTouch owns the PVP hit box.
}

void drawPortraitTopbar(){
 AdaptiveUi::HeaderScope adaptiveHeader;
 const float s=DX/640.f;const int baseTop=ResourceHeaderLayout::top(DX,DY),top=baseTop+(drawHandle==MD_LOBBY&&curMenu==MENU_PLAY?(int)GetLobbyUiMotion(LobbyUiMotion::Upper).y:0),h=(int)(ResourceHeaderLayout::Height*s);
 BarUi::View backing;backing.x=(int)(8*s);backing.top=top+(int)(4*s);backing.w=DX-(int)(16*s);backing.h=h+(int)(8*s);backing.style=BarUi::Backing;BarDraw(backing);
 char n[64];
 UiAction::Button settings;settings.content=UiAction::IconText;settings.sizeRole=UiAction::HeaderToolSize;settings.command=TOUCH_FUNC_SETTING;
 settings.primary.paint=[](int x,int top,int n,int){portraitGlyph(8,{x,top,n,n});};
 DrawUiActionButton((int)((AdaptiveUi::enabled()?AdaptiveUi::headerToolX(0):572)*s),top,(int)(56*s),h,settings);
 const int settingsX=(int)((AdaptiveUi::enabled()?AdaptiveUi::headerToolX(0):572)*s);
 const int toolDrop=(int)((AdaptiveUi::enabled()?AdaptiveUi::headerToolDrop(1):0)*s);
 // The retired shield header slot is now part of the four resource meters.

 // The second tool row shares space with menu close controls. It belongs to
 // the unobstructed lobby; never cover a construction comparison's close X.
 if(!popUpCnt&&!RewardPopup::open())Mailbox::drawHeader(settingsX,baseTop-(int)(64*s)-toolDrop,(int)(56*s));
 const int glyphs[3]={6,7,3};
 const long long values[3]={std::max(0LL,robin.gold-gLobbyGoldInFlight),robin.coin,robin.heart};
 for(int i=0;i<3;++i){
  int amountPixels=ResourceHeaderLayout::AmountPixels;
  if(i==2)std::snprintf(n,sizeof(n),"%lld/%d",values[i],GetInitHeart());
  else {
   std::snprintf(n,sizeof(n),"%s",UiAction::Sizing::amount(values[i]).c_str());
   const int width=ResourceHeaderLayout::amountWidth(i)*s;
   if(BarUi::numberWidth(n,ResourceHeaderLayout::AmountPixels)>width){
    std::snprintf(n,sizeof(n),"%lld",values[i]);
    if(BarUi::numberWidth(n,ResourceHeaderLayout::AmountPixels)>width&&BarUi::numberWidth(n,ResourceHeaderLayout::MinAmountPixels)<=width)amountPixels=ResourceHeaderLayout::MinAmountPixels;
    else if(BarUi::numberWidth(n,ResourceHeaderLayout::AmountPixels)>width){
     double amount=values[i];int unit=-1;const char suffixes[]="KMBT";
     while(amount>=1000&&unit<3){amount/=1000;++unit;}
     char digits[48];std::snprintf(digits,sizeof(digits),"%.2f",amount);
     if(char* dot=std::strchr(digits,'.')){char* end=digits+std::strlen(digits)-1;while(end>dot&&*end=='0')*end--=0;if(end==dot)*end=0;}
     if(unit>=0)std::snprintf(n,sizeof(n),"%s%c",digits,suffixes[unit]);
     if(BarUi::numberWidth(n,ResourceHeaderLayout::AmountPixels)>width)portraitShortAmount(n,sizeof(n),values[i]);
    }
   }
  }
  const bool recovering=i==2&&robin.heart<GetInitHeart();
  const auto cell=ResourceHeaderLayout::Cells[i+1];
  BarUi::View row;row.x=(int)(cell.x*s);row.top=top;row.w=(int)(cell.w*s);row.h=h;row.frameHeight=(int)(ResourceHeaderLayout::FrameHeight*s);row.text=n;row.fontPixels=amountPixels;row.headerNumbers=true;row.right=true;row.plus=true;
  row.iconSize=(int)(ResourceHeaderLayout::GlyphSize*s);row.iconInset=(int)(-4*s);row.iconTag=glyphs[i];
  row.paintIcon=[](int x,int top,int size,int tag){portraitGlyph(tag,{x,top,size,size});};
  if(i==2){row.progress=(float)std::min(1.,std::max(0.,values[i]/(double)std::max(1,GetInitHeart())));row.fillColor=0x299ECF;}
  BarDraw(row);
  if(recovering){
   const long long missing=GetInitHeart()-robin.heart;
   const int amount=std::max(1,GetHeartAmount()),interval=std::max(1,CastleEnergyRecoverySeconds());
   const long long now=MC_knlCurrentTimeStamp();
   const long long elapsed=robin.heartTimeStamp>0&&robin.heartTimeStamp<=now?now-robin.heartTimeStamp:0;
   const long long remaining=std::max(0LL,((missing+amount-1)/amount)*interval-elapsed);
   std::snprintf(n,sizeof(n),u8"완충 %02lld:%02lld:%02lld",remaining/3600,(remaining/60)%60,remaining%60);
   DrawUiOutlinedText(n,(int)(ResourceHeaderLayout::Cells[3].x*s),top-(int)(58*s),(int)(ResourceHeaderLayout::Cells[3].w*s),(int)(18*s),14,0xB7CFDE);
  }
 }
 const int actions[4]={TOUCH_FUNC_POPUP_LVUPREWARD,TOUCH_FUNC_GOTO_GOLD_IAP,TOUCH_FUNC_GOTO_GEM_IAP,TOUCH_FUNC_GOTO_ENERGY_IAP};
 for(int i=0;i<4;++i){const auto f=ResourceHeaderLayout::Cells[i];SetRectPoint(f.x*s,top,f.w*s,h,actions[i]);}
}

//wheelTravel 가 0 이상이면 그만큼 굴러간 각도로 바퀴를 돌린다(제목 화면). 음수면 그대로 선 바퀴.
void drawPortraitCastlePreview(int castle,const Box& b,float wheelTravel,bool rollLeft,float fixedScale,bool silhouette){
 const int c=std::max(0,std::min(18,castle));const auto& size=PortraitCastleArt::Sizes[c];
 const float wheel=PortraitCastleArt::WheelSize(c);
 const float z=fixedScale>0?fixedScale:std::min(b.w/(size.w+80.f),b.h/(size.h+wheel));
 const int w=(int)(size.w*z),h=(int)(size.h*z),bottom=b.y-b.h+(int)(wheel*.58f*z);
 int x=b.x+(b.w-w)/2;
 if(fixedScale>0){
  const int gun=PORTRAIT_TURRET_FIRST_IMG+c;if(!sprite[gun])LoadImg(gun);
  const float gw=c==0?StarterCastleRig::W*z:sprite[gun]?sprite[gun]->getTexture()->getContentSizeInPixels().width*z:0;
  const float right=std::max((float)w,w*PortraitCastleArt::FrontWheelAt(c)-CastleTurrets::Of(c).foot*z+gw);
  x=b.x+(int)((b.w-right)/2);
 }
 drawPortraitFarWheels(c,{x,bottom+h,w,h},z,wheelTravel,false,rollLeft,silhouette?0x080B10:0xABB3C0);
 // Management thumbnails keep the complete exterior, independent of lobby reveal.
 portraitImage(PORTRAIT_CASTLE_FIRST_IMG+c,{x,bottom+h,w,h});
 const int diameter=(int)(wheel*z);for(int i=0;i<PortraitCastleArt::WheelCount(c);++i){const float at=PortraitCastleArt::WheelAt(c,i);
  const Box wb={x+(int)(w*at)-diameter/2,bottom+(int)(diameter*.42f),diameter,diameter};
  const int img=PORTRAIT_WHEEL_FIRST_IMG+c;if(wheelTravel<0){portraitImage(img,wb);continue;}
  if(!sprite[img])LoadImg(img);if(!sprite[img])continue;
  const auto sz=sprite[img]->getTexture()->getContentSizeInPixels();const float wz=std::min(wb.w/sz.width,wb.h/sz.height);
  const float angle=(rollLeft?-1.f:1.f)*std::fmod(wheelTravel/std::max(1.f,sz.height*wz*.5f)*57.2957795f,360.f);
  RotateImage((int)sz.width,(int)sz.height,0,0,wb.x+wb.w/2,wb.y-wb.h/2,false,angle,0,0,wz,cocos2d::Vec2(.5f,.5f),sprite[img],img);}
 const int gun=PORTRAIT_TURRET_FIRST_IMG+c;if(!sprite[gun])LoadImg(gun);
 if(sprite[gun]){const auto dim=sprite[gun]->getTexture()->getContentSizeInPixels();
  if(c==0){
   using namespace StarterCastleRig;const int axle=x+(int)(w*PortraitCastleArt::FrontWheelAt(c));
   const Box mount={axle-(int)(FootX*z),bottom+(int)((BaseFromFloor+StarterCastleRig::H)*z),(int)(StarterCastleRig::W*z),(int)(StarterCastleRig::H*z)};
   turretPart(gun,0,0,StarterCastleRig::W,StarterCastleRig::H,mount);
   turretPart(gun,RockX,RockY,RockW,RockH,{mount.x+(int)((CupX-RockDrawW*.5f)*z),mount.y-(int)((CupY-RockDrawH*.5f)*z),(int)(RockDrawW*z),(int)(RockDrawH*z)});
   turretPart(gun,StarterCastleRig::W,0,StarterCastleRig::W,StarterCastleRig::H,mount);
   return;
  }
  const int gw=(int)(dim.width*z),gh=(int)(dim.height*z);
  const int axle=x+(int)(w*PortraitCastleArt::FrontWheelAt(c));
  const Box mount={axle-(int)(CastleTurrets::Of(c).foot*z),bottom+(int)(PortraitCastleArt::CannonBaseFromFloor(c)*z)+gh,gw,gh};
  if(silhouette)portraitImage(gun,mount);
  else drawMountedPortraitGun(gun,mount,{x,bottom+h,w,h},false);}

}

bool portraitCameraTouch(int phase,int id,float x,float y){
 if(siegeActive||RewardPopup::open()||entryChoiceOpen||resumePromptOpen||quitPromptOpen||popUpCnt>0||LoadoutOpen())return false;
 if(active&&(run.attacking||introActive()||entering()||startEventActive()))return false;
 const Layout l=layout();const float s=l.scale;
 const int fixedGround=l.ground-(int)portraitCameraY;
 const Box hull=portraitCastleBox(l);
 const Box body=!active&&starterInteriorReveal>=.999f?portraitInteriorBox(std::max(0,std::min(18,run.stage)),hull):hull;const float ceiling=DY-78*s;
 const float maximum=std::max(0.f,body.y-portraitCameraY-ceiling);
 const int floor=active?l.arenaBottom:PortraitGame::lobby(DX,DY).statsTop;
 //성 디버그가 켜진 로비에서는 누르기(phase 0)를 디버그 터치(방·포탑·몸체 순환)에 넘기고, 끌기만 카메라가 받는다.
 const bool debugLobby=!active&&DebugControlsOpen()&&LobbyCastleDebugActive();
 if(phase==0&&y>floor+12*s&&y<ceiling&&maximum>0){portraitCameraFinger=id;portraitCameraDown=y;portraitCameraStart=portraitCameraY;return !debugLobby;}
 if(id!=portraitCameraFinger)return false;
 if(phase==1)portraitCameraY=std::max(-maximum,std::min(0.f,portraitCameraStart+y-portraitCameraDown));
 if(phase==2||phase==3)portraitCameraFinger=-1;
 (void)fixedGround;(void)x;return true;
}

// A held touch reveals a circular window; three seconds latches the full interior.
bool portraitStarterInteriorTouch(int phase,int id,float x,float y){
 if(active||drawHandle!=MD_LOBBY||siegeActive||RewardPopup::open()||entryChoiceOpen||resumePromptOpen||quitPromptOpen||popUpCnt>0||LoadoutOpen()||DebugControlsOpen()||LobbyCastleDebugActive()){
  if(id==starterInteriorFinger){starterInteriorFinger=-1;starterInteriorHeld=0;}return false;
 }
 const Layout l=layout();
 if(phase==0){
  const Box hull=portraitCastleBox(l),inside=portraitInteriorBox(std::max(0,std::min(18,run.stage)),hull);
  if(!(hull.has(x,y)||inside.has(x,y))||y<l.arenaBottom+12*l.scale||y>DY-78*l.scale)return false;
  starterInteriorFinger=id;starterInteriorHeld=0;starterInteriorStart=starterInteriorReveal;starterInteriorAxis=0;starterInteriorDownX=x;starterInteriorDownY=y;
  starterInteriorTouchX=x;starterInteriorTouchY=y;return true;
 }
 if(id!=starterInteriorFinger)return false;
 if(phase==1){
  const float dx=x-starterInteriorDownX,dy=y-starterInteriorDownY;
  if(!starterInteriorAxis&&std::abs(dy)>12*l.scale&&std::abs(dy)>std::abs(dx)*1.2f){
   if(portraitCameraTouch(0,id,starterInteriorDownX,starterInteriorDownY)){starterInteriorAxis=2;starterInteriorHeld=0;}
  }
  if(starterInteriorAxis==2){portraitCameraTouch(1,id,x,y);return true;}
  starterInteriorTouchX=x;starterInteriorTouchY=y;
 }
 if(phase==2||phase==3){
  if(starterInteriorAxis==2)portraitCameraTouch(phase,id,x,y);
  if(phase==3)starterInteriorReveal=starterInteriorStart;
  starterInteriorFinger=-1;starterInteriorHeld=0;starterInteriorAxis=0;
 }
 return true;
}
