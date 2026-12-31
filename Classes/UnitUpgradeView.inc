// Shared presentation for hero and companion upgrades. Costs and grants stay in their native handlers.
extern float uiSceneMotionX,uiSceneMotionY;
namespace UnitUpgrade {
struct Stat {int icon;const char* name;long long current,next;bool percent=false;};
struct View {
 std::string name;int identity=0,level=1,maximumLevel=1,have=0,need=0,upgrade=0,close=0;
 long long gold=0;bool hero=false,enabled=false;std::vector<Stat> stats;
};
static bool completed=false;
static int completedLevel=0;
static std::vector<Stat> completedStats;
static void gainText(int row,const std::string& value,int x,int top,int w,int h,int pixels){
 static cocos2d::Label* labels[3]={};if(row<0||row>=3)return;
 auto*& label=labels[row];const char* font=GameLocalization::font(value.c_str());
 if(!label){label=cocos2d::Label::createWithTTF(value,font,pixels);label->retain();}
 auto config=label->getTTFConfig();if(config.fontSize!=pixels||config.fontFilePath!=font){config.fontSize=pixels;config.fontFilePath=font;label->setTTFConfig(config);}
 if(label->getTTFConfig().outlineSize)label->disableEffect(cocos2d::LabelEffect::OUTLINE);
 if(!label->isShadowEnabled())label->enableShadow(cocos2d::Color4B(0,0,0,145),cocos2d::Size(0,-1),0);
 label->setString(value);label->setColor(cocos2d::Color3B(114,189,50));label->setOpacity(255*m_lgrpAlpha/32);
 label->setAnchorPoint(cocos2d::Vec2(.5f,.5f));label->setPosition(cocos2d::Vec2(x+w*.5f,top-h*.5f));
 const auto size=label->getContentSize();label->setScale(Min(1.f,Min(w/Max(1.f,size.width),h/Max(1.f,size.height))));
 if(gRenderTarget){cocos2d::Node* node=label;const auto p=node->getPosition();node->setPosition(p+cocos2d::Vec2(uiSceneMotionX,uiSceneMotionY));AdaptiveUi::visit(node);node->setPosition(p);}
 else if(label->getParent()!=curScene){label->removeFromParent();curScene->addChild(label);}
}
static void reset(){completed=false;completedStats.clear();}
static void finish(const View& before,const View& after){
 completed=true;completedLevel=after.level;completedStats=after.stats;
 for(size_t i=0;i<completedStats.size()&&i<before.stats.size();++i){completedStats[i].current=after.stats[i].current;completedStats[i].next=after.stats[i].current+after.stats[i].current-before.stats[i].current;}
}
static void portrait(const View& v,int x,int feet,float zoom){
 if(v.hero){
  OBJECT p=ao[PLAYER];p.type=p.cmf=v.identity;
  for(int e=0;e<TOTALEQUIP;++e){p.equip[e]=robin.charData[v.identity].equip[e];p.equipImg[e]=p.equip[e].type==EMPTY?0:p.equip[e].detail+1;}
  if(cmfLoaded[v.identity]!=v.identity)CmfRead(v.identity,v.identity);
  DrawPlayer(&p,0,x,feet,RIGHT,zoom,false,false,true);
 }else{
  const int npc=crewData[v.identity*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  if(cmf<0||cmf>=MAXCMF)return;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const int motion=GetNpcNeutralMotion(npc,frame);
  if(motion>=0&&motion<cmf_m_cnt[cmf])DrawCmfDetailShadow(cmf,motion,x,feet,RIGHT,zoom*.65f);
 }
}
static std::string statValue(long long value,bool percent){if(!percent)return UiAction::Sizing::amount(value);char text[48];if(value%100)snprintf(text,sizeof(text),"%.2f%%",value/100.);else snprintf(text,sizeof(text),"%lld%%",value/100);return text;}
static void draw(const View& v){
 const float s=DX/640.f;auto r=RetroUi::Dialog(DX,DY);
 r.w=Min(r.w,(int)(440*s));r.x=(DX-r.w)/2;
 const int wanted=(432+Max(0,(int)v.stats.size()-2)*46)*s,h=Min(r.h,wanted);r.top-=(r.h-h)/2;r.h=h;
 const auto close=RetroUi::Close(r,DX);const bool maximum=v.level>=v.maximumLevel;
 ResetRectPoint();ScreenDarken(SCREENDARKEN);DrawUiPopupFrame(r.x,r.top,r.w,r.h);
 DrawUiOutlinedText(v.name.c_str(),r.x+76*s,r.top-20*s,r.w-152*s,32*s,24*s);
 SetSectionClip(DX/2-80*s,r.top-68*s,160*s,126*s,false);
 portrait(v,DX/2,r.top-184*s,1.75f*s);UnSectionClip(false);
 const auto level=std::string("Lv.")+std::to_string(completed?completedLevel:v.level);
 DrawUiOutlinedText(level.c_str(),DX/2-60*s,r.top-190*s,120*s,24*s,18*s);
 if(!maximum&&!completed)DrawUnitCardProgress(DX/2-80*s,r.top-220*s,160*s,24*s,v.have,v.need);
 const auto& stats=completed?completedStats:v.stats;
 for(int i=0;i<(int)stats.size();++i){
  const auto& stat=stats[i];const int top=r.top-(264+i*46)*s;
  DrawIcon(stat.icon,r.x+28*s,top-6*s,24*s/ITEMICONSIZE,false,false,false,true);
  DrawUiOutlinedText(stat.name,r.x+60*s,top-4*s,140*s,28*s,18*s);
  DrawUiOutlinedText(statValue(stat.current,stat.percent).c_str(),r.x+216*s,top-4*s,80*s,28*s,22*s);
  const auto gain=stat.next-stat.current;
  if(gain>0&&(!maximum||completed))gainText(i,"+"+statValue(gain,stat.percent),r.x+320*s,top-4*s,88*s,28*s,22*s);
 }
 UiAction::Button action;std::string caption;
 action.command=completed?v.close:v.upgrade;action.enabled=completed||v.enabled;
 action.sizeRole=UiAction::PriceSize;action.widthRole=UiAction::MediumWidth;action.fill=completed?0x72BD32:0xFFC400;
 if(completed)action.text=u8"확인";
 else if(maximum)action.text=u8"최고 레벨";
 else{action.content=UiAction::IconText;action.primary.image=ICON_GOLD;caption=std::string(GameLocalization::text(u8"강화"))+" "+UiAction::Sizing::amount(v.gold);action.text=caption.c_str();}
 DrawUiActionButton(DX/2-88*s,r.top-r.h+64*s,176*s,48*s,action);
 UiAction::Button back;back.surface=UiAction::PopupClose;back.command=v.close;DrawUiActionButton(close.x,close.top,close.w,close.h,back);
 gTouchRectLocked=true;
}
}
