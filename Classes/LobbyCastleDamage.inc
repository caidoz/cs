namespace LobbyCastleDamage {
struct Target {int part;Box bounds;};
std::vector<Target> targets;
int selected=-1,selectedCastle=-1,quotedDamage=0,quotedLevel=0,quotedPrice=0;
int finger=-1,pressed=-1;float startX=0,startY=0;bool moved=false;
std::string notice;
bool popupOpen(){return selected>=0;}
int level(int part){return part==CastleRepair::Turret?CastleMenuModel::TurretLevel(robin.castleProgress,robin.castle):CastleMenuModel::ActualRoomLevel(robin.castleProgress,robin.castle,part);}
const char* name(int part){return part==CastleRepair::Turret?CastleFacilities::TurretName(robin.castle):CastleRoomGrowth::Room(robin.castle,part).name;}
bool valid(int part){return part==CastleRepair::Turret||(part>=0&&part<CastleMenuModel::ActualRoomCount(robin.castle));}
bool visible(){return !active&&drawHandle==MD_LOBBY&&!titleCampOnly&&titleLobbyClock<0&&lobbyDepartureAge<0&&!RailStoryActive()&&!RailStoryConversationReturning()&&!CastleTutorialLive()&&popUpCnt==0&&!LoadoutOpen()&&!DebugControlsOpen()&&!CastleConstructionPresentationActive();}
void quote(){quotedDamage=robin.castleRepair.damage[selected];quotedLevel=level(selected);quotedPrice=CastleRepair::price(robin.castleRepair,selected,quotedLevel);}
void open(int part){
 CastleRepairUpdate();if(!valid(part)||!CastleRepair::damaged(robin.castleRepair,part))return;
 selected=part;selectedCastle=robin.castle;notice.clear();quote();finger=pressed=-1;
}
Box partBox(int c,int part,const Box& hull){
 if(part==CastleRepair::Turret)return castleCannonBox(layout());
 const auto& p=CastleInteriorParts::Parts[CastleInteriorParts::Begin(c)+part];
 const float k=hull.w/(2.f*std::max(1,PortraitCastleArt::Sizes[c].w));
 return {(int)(hull.x+p.x*k),(int)(hull.y-p.y*k),(int)(p.w*k),(int)(p.h*k)};
}
void drawDamage(int c,const Box& hull){
 const auto& job=robin.castleConstruction;
 if(drawHandle==MD_LOBBY&&!titleCampOnly&&job.version&&!job.committed&&job.castle==c&&job.kind!=CastleConstruction::Expansion){const Box b=partBox(c,job.part,hull);DrawCastleConstructionWork(b.x,b.y,b.w,b.h);}
 if(!visible()||c!=robin.castle||robin.castleRepair.castle!=c)return;
 static const auto born=std::chrono::steady_clock::now();
 const float clock=std::chrono::duration<float>(std::chrono::steady_clock::now()-born).count(),s=DX/640.f;
 static cocos2d::DrawNode* smoke=nullptr;if(!smoke){smoke=cocos2d::DrawNode::create();smoke->retain();}smoke->clear();
 const auto rect=[&](float x,float y,float w,float h,int rgb,float alpha){
  const float p=std::max(1.f,2*s);x=std::floor(x/p)*p;y=std::floor(y/p)*p;
  smoke->drawSolidRect({x,y-h},{x+w,y},{((rgb>>16)&255)/255.f,((rgb>>8)&255)/255.f,(rgb&255)/255.f,alpha});
 };
 for(int part=0;part<CastleRepair::Parts;++part){
  if(!valid(part)||!CastleRepair::damaged(robin.castleRepair,part))continue;
  const Box b=partBox(c,part,hull);if(b.w<=0||b.h<=0)continue;
  const float x=b.x+b.w*.67f,y=b.y-b.h*.36f;
  // Small stepped fractures mark the actual damaged room, even under the shell.
  for(int n=0;n<5;++n){const float dx=(n%2?3:-2)*s;rect(x+dx,y-n*3*s,5*s,3*s,0x27252A,.9f);}
  const bool working=robin.castleRepair.until[part]>MC_knlCurrentTimeStamp();
  CastleSmokeObject::emit(x,y,s,part,true,working?.48f:1.f);
 }
 AdaptiveUi::visit(smoke);
}
void drawButtons(){
 targets.clear();if(!visible()||RewardPopup::open()||entryChoiceOpen||resumePromptOpen)return;
 CastleRepairUpdate();const int c=robin.castle;const Box hull=portraitCastleBox(layout());const float s=DX/640.f;
 for(int part=0;part<CastleRepair::Parts;++part){
  if(!valid(part)||!CastleRepair::damaged(robin.castleRepair,part))continue;
  const Box b=partBox(c,part,hull);const int width=(int)(96*s),height=(int)(32*s);
  Box button={(int)std::max(88*s,std::min(DX-184*s,b.x+b.w*.5f-width*.5f)),(int)std::min(DY-120*s,std::max(170*s,b.y-b.h*.50f)),width,height};
  const int anchor=button.y;
  for(int tries=0;tries<8;++tries){bool overlap=false;for(const auto& t:targets)overlap|=button.x<t.bounds.x+t.bounds.w+4*s&&button.x+button.w+4*s>t.bounds.x&&button.y>t.bounds.y-t.bounds.h-4*s&&button.y-button.h<t.bounds.y+4*s;
   if(!overlap)break;const int offset=(tries/2+1)*(tries%2?-1:1)*36*s;button.y=std::max((int)(170*s),std::min((int)(DY-120*s),anchor+offset));
  }
  const auto left=std::max(0LL,(long long)robin.castleRepair.until[part]-MC_knlCurrentTimeStamp());char text[40];
  if(left)std::snprintf(text,sizeof(text),"%02lld:%02lld",left/60,left%60);else std::snprintf(text,sizeof(text),u8"수리");
  UiAction::Button action;action.content=UiAction::Text;action.text=text;action.surface=UiAction::Secondary;action.sizeRole=UiAction::CompactSize;action.command=1900000400+part;action.fill=0x43505B;action.enabled=true;
  DrawUiActionButton(button.x,button.y,button.w,button.h,action);targets.push_back({part,button});
 }
}
std::string duration(long long seconds){char text[64];if(seconds>=3600)std::snprintf(text,sizeof(text),u8"%lld시간 %lld분",seconds/3600,seconds/60%60);else std::snprintf(text,sizeof(text),u8"%lld분 %lld초",seconds/60,seconds%60);return text;}
void drawPopup(){
 if(!popupOpen())return;if(selectedCastle!=robin.castle||!valid(selected)||!visible()){selected=-1;return;}
 CastleRepairUpdate();ResetRectPoint();ScreenDarken(SCREENDARKEN);
 const auto r=RetroUi::Dialog(DX,DY);const float s=DX/640.f;const int bottom=r.top-r.h;
 DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 const auto label=[&](const char* text,int y,float size=.72f){SetFontColor(COLOR_WHITE);FittedTextStrSolid(text,DX/2,y,r.w-48*s,30*s,size*s,CENTER);};
 label(u8"시설 수리",r.top-22*s,.95f);label(name(selected),r.top-66*s,.84f);
 const auto close=RetroUi::Close(r,DX);UiAction::Button x;x.surface=UiAction::PopupClose;x.command=1900000431;DrawUiActionButton(close.x,close.top,close.w,close.h,x);
 DrawCastleRepairPart(robin.castle,selected,r.x+48*s,r.top-114*s,r.w-96*s,150*s);
 const long long now=MC_knlCurrentTimeStamp(),until=robin.castleRepair.until[selected];const bool damaged=CastleRepair::damaged(robin.castleRepair,selected),working=until>now;
 char status[120];if(!damaged)std::snprintf(status,sizeof(status),u8"수리 완료 · 시설 효과 회복");
 else std::snprintf(status,sizeof(status),u8"손상 %d%% · 시설 성능 %d%%",robin.castleRepair.damage[selected],CastleRepair::effect(robin.castleRepair,selected,100));
 label(status,r.top-288*s);
 const auto remaining=working?until-now:CastleRepair::seconds(robin.castleRepair,selected,level(selected));
 const std::string timer=duration(remaining);
 const float timerZoom=UiTextSizeZoom(PixelTextStyle::Small);const int timerWidth=(int)StringWidth(timer.c_str(),timerZoom),timerX=(DX-timerWidth-(int)(36*s))/2;
 DrawUiClockIcon(timerX,bottom+228*s,28*s);SetFontColor(COLOR_WHITE);FittedTextStrSolid(timer.c_str(),timerX+36*s,bottom+226*s,timerWidth+4*s,32*s,timerZoom,LEFT);
 if(working){const int total=std::max(1,CastleRepair::seconds(robin.castleRepair,selected,level(selected)));const float progress=1-std::min(1.f,remaining/(float)total);
  MemRect(r.x+32*s,bottom+184*s,r.w-64*s,6*s,0x34434A);MemRect(r.x+32*s,bottom+184*s,(r.w-64*s)*progress,6*s,0x82B95F);
 }else if(damaged&&CastleRepairBusy())label(u8"다른 시설을 수리 중입니다.",bottom+182*s,.62f);
 if(!notice.empty())label(notice.c_str(),bottom+138*s,.58f);
 UiAction::Button confirm;confirm.command=1900000430;confirm.fill=0x76BC2B;confirm.enabled=damaged&&!working&&!CastleRepairBusy()&&robin.gold>=quotedPrice&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT);
 if(damaged&&!working){confirm.content=UiAction::SplitIcons;confirm.primary.image=ICON_HAMMER;confirm.secondary.image=ICON_GOLD;confirm.resource=UiAction::GoldResource;confirm.amount=quotedPrice;confirm.title=u8"수리 시작";}
 else{confirm.content=UiAction::Text;confirm.text=working?u8"수리 중":u8"수리 완료";}
 DrawUiActionButton(r.x+32*s,bottom+84*s,r.w-64*s,48*s,confirm);
}
void command(int command){
 if(command>=1900000400&&command<1900000425){open(command-1900000400);return;}
 if(command==1900000431){selected=-1;return;}
 if(command!=1900000430||!popupOpen())return;
 CastleRepairUpdate();if(selectedCastle!=robin.castle||!valid(selected)){selected=-1;return;}
 if(robin.castleRepair.until[selected]>MC_knlCurrentTimeStamp()||!CastleRepair::damaged(robin.castleRepair,selected))return;
 if(quotedDamage!=robin.castleRepair.damage[selected]||quotedLevel!=level(selected)||quotedPrice!=CastleRepair::price(robin.castleRepair,selected,level(selected))){quote();notice=u8"상태가 바뀌었습니다. 비용을 다시 확인해 주세요.";return;}
 if(CastleStartRepair(selected)){notice.clear();PlayMusic(M_BUTTON);}else notice=u8"보유 골드와 다른 수리 상태를 확인해 주세요.";
}
bool touch(int phase,int id,float x,float y){
 if(!visible())return false;
 const bool modal=popupOpen();int hit=-1;
 if(modal){for(int i=0;i<touchIndex;++i)if(touchRect[i][4]>=1900000430&&touchRect[i][4]<=1900000431&&x>=touchRect[i][0]&&x<=touchRect[i][0]+touchRect[i][2]&&y<=touchRect[i][1]&&y>=touchRect[i][1]-touchRect[i][3])hit=touchRect[i][4];}
 else for(const auto& t:targets)if(t.bounds.has(x,y))hit=1900000400+t.part;
 if(phase==0){if(finger>=0)return modal;if(hit<0)return modal;finger=id;pressed=hit;startX=x;startY=y;moved=false;return true;}
 if(id!=finger)return modal;
 if(phase==1){moved|=std::abs(x-startX)>10*DX/640.f||std::abs(y-startY)>10*DX/640.f;return true;}
 if(phase==2||phase==3){const int action=pressed;const bool invoke=phase==2&&!moved&&hit==action;finger=pressed=-1;if(invoke)command(action);return true;}
 return modal;
}
}
