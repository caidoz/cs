#include "SocialHub.h"
namespace SocialHubUi {
static bool opened=false,refreshView=false;static int tab=0,mode=0,rankScope=0,guildMode=0,page=0,pointer=-1,pressed=-1;
static float downX=0,downY=0;static long long cursor=0;struct PageCursor{long long cursor;int page;};static std::vector<PageCursor> history;static int returnPage=-1;
static cocos2d::ui::EditBox* editor=nullptr;static std::string search,confirmAction,confirmText,confirmValue;static long long confirmTarget=0;
static SocialHub::Person selected;
struct Target{int command,x,top,w,h;bool has(float px,float py)const{return px>=x&&px<=x+w&&py<=top&&py>=top-h;}};
static std::vector<Target> targets;
static float scale(){return DX/640.f;}
static void dispose(){if(editor){editor->removeFromParent();editor=nullptr;}}
static int y(int offset){return RetroUi::Dialog(DX,DY).top-(int)(offset*scale());}
static void text(const std::string& value,int x,int top,int w,int h,PixelTextStyle::Size role=PixelTextStyle::Small,bool raw=false){
 const float s=scale();if(raw){GameLocalization::RawScope scope;DrawUiTextBox(value.c_str(),x*s,top,w*s,h*s,0xFFFFFF,UiTextSizeZoom(role));}else DrawUiTextBox(value.c_str(),x*s,top,w*s,h*s,0xFFFFFF,UiTextSizeZoom(role));
}
static bool enabled(){return !SocialHub::busy&&!SocialHub::holding();}
static void button(int command,const std::string& label,int x,int top,int w,int h,bool active=true,int kind=0,bool chosen=false){
 UiAction::Button b;b.text=label.c_str();b.surface=kind==3?UiAction::SelectionTab:kind?UiAction::Raised:UiAction::Secondary;b.selected=chosen;b.fill=kind==2?0xD35B50:kind==1?0x6DBD3C:0x19323F;b.enabled=active&&enabled();
 const float s=scale();DrawUiActionButton(x*s,top,w*s,h*s,b);if(b.enabled)targets.push_back({command,(int)(x*s),top,(int)(w*s),(int)(h*s)});
}
static void input(int top,const char* placeholder){
 const float s=scale();DrawRenewalPanel(32*s,top,400*s,48*s,0xDFE5DC,0x6D7D7A);
 if(!editor){editor=cocos2d::ui::EditBox::create(cocos2d::Size(380*s,44*s),cocos2d::ui::Scale9Sprite::create());if(editor){editor->setInputMode(cocos2d::ui::EditBox::InputMode::SINGLE_LINE);editor->setInputFlag(cocos2d::ui::EditBox::InputFlag::SENSITIVE);editor->setReturnType(cocos2d::ui::EditBox::KeyboardReturnType::DONE);editor->setMaxLength(24);editor->setFont("fonts/Pretendard-Medium.otf",24*s);editor->setFontColor(cocos2d::Color3B(51,51,51));editor->setPlaceHolder(placeholder);editor->setPlaceholderFont("fonts/Pretendard-Medium.otf",22*s);editor->setPlaceholderFontColor(cocos2d::Color3B(90,100,95));curScene->addChild(editor,10000);editor->setText(search.c_str());}}
 if(editor){editor->setPlaceHolder(GameLocalization::render(placeholder).c_str());editor->setPosition(cocos2d::Vec2(232*s+AdaptiveUi::state().layout.controlsX,top-24*s));editor->setEnabled(enabled());}
}
static void load(){
 if(!SocialHub::online())return;
 if(tab==0){const char* scopes[]={"","incoming","outgoing","",""};SocialHub::request(mode==3?"search":mode==4?"blocked":"friends",0,0,search,scopes[std::min(4,mode)],cursor);}
 else if(tab==1)SocialHub::request("leaderboard",0,0,"",rankScope==0?"global":rankScope==1?"friends":"guilds");
 else if(tab==2){if(!SocialHub::guild.id)SocialHub::request("guild_search",0,0,search);}
 else if(cursor||returnPage>=0)SocialHub::request("friends",0,0,"","gifts",cursor);
}
static bool readAction(const std::string& a){return a=="summary"||a=="status"||a=="friends"||a=="search"||a=="leaderboard"||a=="guild_search"||a=="guild_status"||a=="blocked";}
static void resetPage(){page=0;cursor=0;history.clear();returnPage=-1;selected=SocialHub::Person();}
static std::vector<SocialHub::Person>& roster(){return tab==2&&SocialHub::guild.id&&guildMode==0?SocialHub::members:SocialHub::people;}
static void confirm(const std::string& action,long long who,const std::string& prompt,const std::string& value=""){confirmAction=action;confirmTarget=who;confirmText=prompt;confirmValue=value;dispose();}
static void act(int command){
 using namespace SocialHub;
 if(command==1){if(holding()){notice=u8"수령 결과를 확인한 뒤 닫을 수 있습니다.";return;}dispose();opened=false;cancel();selected=Person();return;}
 if(!enabled())return;
 if(command>=10&&command<14){tab=command-10;mode=0;guildMode=0;search.clear();dispose();resetPage();refreshView=true;refresh();return;}
 if(command>=20&&command<25){mode=command-20;search.clear();dispose();resetPage();load();return;}
 if(command>=60&&command<63){rankScope=command-60;resetPage();load();return;}
 if(command==65||command==66){guildMode=command-65;resetPage();return;}
 if(command==30){resetPage();refreshView=true;refresh();return;}
 if(command==31){const int count=tab==3?2:3;const int size=tab==3?(int)gifts.size():tab==2?(guild.id?(guildMode?(int)help.size():(int)members.size()):(int)guilds.size()):tab==1&&rankScope==2?(int)guilds.size():(int)people.size();if((page+1)*count<size){++page;return;}const long long more=tab==3?giftsNext:SocialHub::next;if(more>0&&(tab==0||tab==3)){history.push_back({cursor,page});cursor=more;page=0;load();}return;}
 if(command==32){if(page){--page;return;}if(!history.empty()){cursor=history.back().cursor;returnPage=history.back().page;history.pop_back();load();}return;}
 if(command==40||command==44){search=editor?editor->getText():"";resetPage();if(command==44)request("guild_search",0,0,search);else load();return;}
 if(command==41){search=editor?editor->getText():"";confirm("guild_create",0,u8"이 이름으로 성단을 만듭니다. 생성은 무료이며 내가 성단장이 됩니다.",search);return;}
 if(command==42){request("help_request");return;}
 if(command==43){confirm("guild_leave",0,u8"성단에서 나갑니다. 성단장은 남은 단원에게 자동으로 승계되고, 마지막 단원이면 성단이 해산됩니다.");return;}
 if(command==50){Nickname::openRequested=true;return;}
 if(command>=100&&command<103){const int i=page*3+command-100;auto& list=roster();if(i<(int)list.size()&&list[i].id!=gNetUserId){selected=list[i];dispose();}return;}
 if(command>=200&&command<202){const int i=page*2+command-200;if(i<(int)gifts.size())claim(gifts[i].id);return;}
 if(command>=300&&command<303){const int i=page*3+command-300;if(i<(int)guilds.size()){confirm("guild_join",guilds[i].id,u8"선택한 성단에 가입합니다.");}return;}
 if(command>=400&&command<403){const int i=page*3+command-400;if(i<(int)help.size())request("help_give",0,help[i].id);return;}
 if(command==510){selected=Person();return;}
 if(command==500)request("friend_request",selected.id);
 if(command==501)request("friend_accept",selected.id);
 if(command==502)confirm("friend_remove",selected.id,u8"친구 목록에서 삭제합니다. 다시 친구가 되려면 요청을 보내야 합니다.");
 if(command==503)request("gift_send",selected.id);
 if(command==504)confirm(mode==4?"unblock":"block",selected.id,mode==4?u8"이 성주의 차단을 해제합니다.":u8"이 성주를 차단하고 친구 목록에서 삭제합니다. 친구 요청과 도움 교류도 차단됩니다.");
 if(command==505)request("report",selected.id);
 if(command==506)confirm("guild_leader",selected.id,u8"선택한 단원에게 성단장 권한을 넘깁니다.");
 if(command==507)confirm("guild_kick",selected.id,u8"선택한 단원을 성단에서 내보냅니다.");
 if(command==508)request("friend_cancel",selected.id);
 if(command==509)request("friend_decline",selected.id);
 if(command==600){const auto action=confirmAction;const auto target=confirmTarget;const auto value=confirmValue;confirmAction.clear();if(action=="guild_join")request(action,0,target);else request(action,target,0,value);}
 if(command==601){confirmAction.clear();confirmValue.clear();}
}
static void personRows(){
 auto& list=roster();const float s=scale();
 if(list.empty())text(tab==0&&mode==3?u8"닉네임이나 친구 코드를 입력해 찾아보세요.":u8"아직 표시할 성주가 없습니다.",40,y(278),560,88);
 for(int row=0;row<3;++row){const int i=page*3+row;if(i>=(int)list.size())break;const auto& p=list[i];const int top=y(236+row*94);
  DrawRenewalPanel(28*s,top,584*s,86*s,0x172C37,0x526875);DrawUserProfile(p.picture,p.name,36*s,top-4*s,76*s,148*s,top-4*s,302*s,32*s,UiTextSizeZoom(PixelTextStyle::Medium));MergeRouletteOriginalPreview(p.castle,112*s,top-44*s,24*s,28*s);
  char line[120];std::snprintf(line,sizeof(line),u8"성 %d단계 · Lv.%d%s",p.castle+1,p.level,p.leader?u8" · 성단장":"");text(line,148,top-42*s,302,36);
  button(100+row,tab==1?std::to_string(p.rank)+u8"위":p.id==gNetUserId?u8"나":p.status=="incoming"?u8"요청 확인":u8"보기",460,top-22*s,136,44,p.id!=gNetUserId);
 }
}
static void guildRows(bool ranked){
 using namespace SocialHub;const float s=scale();if(guilds.empty())text(u8"성단을 찾거나 새로 만들어 보세요.",40,y(280),560,88);
 for(int row=0;row<3;++row){const int i=page*3+row;if(i>=(int)guilds.size())break;const auto& g=guilds[i];const int top=y(236+row*94);DrawRenewalPanel(28*s,top,584*s,86*s,0x172C37,0x526875);
  text((ranked?std::to_string(i+1)+". ":"")+g.name,44,top-6*s,396,34,PixelTextStyle::Medium,true);
  const std::string line=std::to_string(g.members)+u8" / 50명 · 성장 "+std::to_string(g.score);text(line,44,top-44*s,396,32);
  button(300+row,guild.id==g.id?u8"내 성단":u8"가입",460,top-22*s,136,44,guild.id==0&&g.members<50,1);
 }
}
static void profile(){
 using namespace SocialHub;const float s=scale();dispose();DrawUserProfile(selected.picture,selected.name,40*s,y(192),112*s,40*s,y(132),560*s,42*s,UiTextSizeZoom(PixelTextStyle::Large));MergeRouletteOriginalPreview(selected.castle,156*s,y(260),40*s,40*s);
 text(selected.code,208,y(194),380,36,PixelTextStyle::Medium,true);text(u8"성 "+std::to_string(selected.castle+1)+u8"단계 · Lv."+std::to_string(selected.level),208,y(240),380,36);
 if(selected.status=="friend"){button(503,selected.sent?u8"오늘 보냄":u8"도움 보내기",32,y(326),280,52,!selected.sent&&sent<10,1);button(502,u8"친구 삭제",328,y(326),280,52,true,2);}
 else if(selected.status=="incoming"){button(501,u8"친구 수락",32,y(326),280,52,true,1);button(509,u8"요청 거절",328,y(326),280,52);}
 else if(selected.status=="outgoing")button(508,u8"친구 요청 취소",32,y(326),576,52);
 else if(mode!=4)button(500,u8"친구 요청",32,y(326),576,52,true,1);
 text(u8"친구 도움: 골드 50 + 번개 1 · 무료",32,y(390),576,42);
 bool member=false;for(const auto& p:members)member|=p.id==selected.id;
 if(guild.leader==gNetUserId&&member){button(506,u8"성단장 위임",32,y(444),280,48);button(507,u8"단원 추방",328,y(444),280,48,true,2);}
 button(504,mode==4?u8"차단 해제":u8"차단",32,y(510),280,44,true,mode==4?0:2);button(505,u8"이름 신고",328,y(510),280,44);
 button(510,u8"목록으로",32,y(566),576,44);
}
}
bool SocialHubIsOpen(){return SocialHubUi::opened;}
void SocialHubOpen(){
 if(!FeatureAvailability::social())return;
 using namespace SocialHubUi;if(robin.railStory<18)return;opened=true;tab=0;mode=0;rankScope=0;guildMode=0;SocialHubUi::search.clear();confirmAction.clear();dispose();resetPage();pointer=pressed=-1;refreshView=true;SocialHub::refresh();mustRefresh=true;
}
bool SocialHubBack(){if(!SocialHubIsOpen())return false;using namespace SocialHubUi;if(!confirmAction.empty()){confirmAction.clear();return true;}if(selected.id){selected=SocialHub::Person();return true;}act(1);return true;}
bool SocialHubDraw(){
 if(!FeatureAvailability::social()&&!SocialHub::holding()){SocialHubUi::opened=false;SocialHubUi::dispose();return false;}
 using namespace SocialHubUi;using namespace SocialHub;if(!opened){dispose();return false;}
 static long long shownOwner=-1;if(shownOwner!=gNetUserId){shownOwner=gNetUserId;selected=Person();confirmAction.clear();dispose();resetPage();refreshView=true;refresh();}
 if(result==1){result=0;if(!readAction(lastAction)){selected=Person();confirmAction.clear();resetPage();refreshView=true;refresh();}else if(lastAction=="status"&&refreshView){refreshView=false;load();}else if(lastAction=="friends"&&returnPage>=0){const int count=tab==3?2:3;const int total=tab==3?(int)gifts.size():(int)people.size();page=std::min(returnPage,std::max(0,(total-1)/count));returnPage=-1;}}
 if(result<0){result=0;returnPage=-1;}
 targets.clear();ResetRectPoint();SetAlpha(32);SetColor(0);MemRect(0,DY,DX,DY,0x101820);const float s=scale();const auto r=RetroUi::Dialog(DX,DY);DrawUiPopupFrame(r.x,r.top,r.w,r.h);mustRefresh=true;
 text(u8"소셜",r.x+80*s,y(14),r.w-160*s,42*s,PixelTextStyle::Large);const auto close=RetroUi::Close(r,DX);DrawUiPopupClose(close.x,close.top,close.w);if(!holding())targets.push_back({1,close.x,close.top,close.w,close.h});
 static const char* tabs[]={u8"친구",u8"리더보드",u8"성단",u8"도움함"};for(int i=0;i<4;++i)button(10+i,tabs[i],32+i*146,y(66),138,46,confirmAction.empty(),3,tab==i);
 const int bottom=r.top-r.h;
 if(!confirmAction.empty()){
  dispose();text(u8"확인",40,y(160),560,48,PixelTextStyle::Large);if(!confirmValue.empty())text(confirmValue,40,y(224),560,48,PixelTextStyle::Medium,true);text(confirmText,40,y(298),560,144,PixelTextStyle::Medium);
  button(600,u8"확인",32,y(492),280,56,true,1);button(601,u8"취소",328,y(492),280,56);return true;
 }
 if(!online()){
  dispose();text(u8"온라인 연결이 필요합니다.",40,y(206),560,64,PixelTextStyle::Medium);text(u8"친구와 성단은 서버에서 함께 관리됩니다. 연결 후 다시 확인해 주세요.",40,y(294),560,120);button(30,u8"다시 연결 확인",32,y(482),576,52);return true;
 }
 if(robin.nickname.empty()){
  dispose();text(u8"친구에게 보여줄 성주의 이름을 먼저 등록해 주세요.",40,y(220),560,116,PixelTextStyle::Medium);button(50,u8"이름 등록",32,y(408),576,56,true,1);return true;
 }
 if(selected.id){profile();text(busy?u8"서버에 연결 중입니다.":notice,32,bottom+66*s,576,56);return true;}
 if(tab==0){
  static const char* filters[]={u8"친구",u8"받은요청",u8"보낸요청",u8"찾기",u8"차단"};for(int i=0;i<5;++i)button(20+i,filters[i],32+i*116,y(124),108,40,true,3,mode==i);
  if(mode==3){input(y(176),u8"닉네임 / 친구 코드");button(40,u8"찾기",448,y(176),160,48);}else{dispose();text(u8"친구 "+std::to_string(friendCount)+u8"명 · 내 코드 "+code,32,y(180),576,40);}
  personRows();
 }else if(tab==1){
  dispose();const char* filters[]={u8"전체",u8"친구",u8"성단 순위"};for(int i=0;i<3;++i)button(60+i,filters[i],32+i*194,y(128),186,44,true,3,rankScope==i);
  text(rankScope==2?u8"단원들의 성 단계·레벨을 합친 성장 점수":u8"성 단계 → 레벨 → 경험치 순위 · 보상 없음",32,y(184),576,40);if(rankScope==2)guildRows(true);else personRows();
 }else if(tab==2){
  if(!guild.id){input(y(128),u8"성단 이름 · 2~12자");button(44,u8"찾기",448,y(128),160,48);button(41,u8"무료로 성단 만들기",32,y(184),576,44,true,1);guildRows(false);}
  else{dispose();text(guild.name,32,y(122),416,34,PixelTextStyle::Medium,true);button(43,u8"탈퇴",480,y(120),128,40,true,2);text(std::to_string(guild.members)+u8" / 50명 · 성단장: "+(guild.leader==gNetUserId?u8"나":u8"단원 목록 표시"),32,y(162),576,26);
   const auto currentTime=currentServerTime();button(65,u8"단원",32,y(192),176,40,true,3,guildMode==0);button(66,u8"도움 요청",218,y(192),176,40,true,3,guildMode==1);button(42,nextHelp>currentTime?u8"요청 대기":u8"도움 요청하기",404,y(192),204,40,nextHelp<=currentTime,1);
   if(!guildMode)personRows();else{
    if(help.empty())text(u8"도움 요청이 없습니다. 8시간마다 번개 도움을 요청할 수 있습니다.",40,y(280),560,100);
    for(int row=0;row<3;++row){const int i=page*3+row;if(i>=(int)help.size())break;const auto& h=help[i];const int top=y(236+row*94);DrawRenewalPanel(28*s,top,584*s,86*s,0x172C37,0x526875);text(h.name,44,top-6*s,370,34,PixelTextStyle::Medium,true);text(u8"번개 도움 "+std::to_string(h.given)+u8" / 5",44,top-44*s,370,32);button(400+row,h.helped?u8"도움 완료":h.user==gNetUserId?u8"내 요청":u8"도와주기",432,top-22*s,164,44,!h.helped&&h.user!=gNetUserId&&h.given<5&&sent<10&&h.expires>currentTime,1);}
   }
  }
 }else{
  dispose();text(u8"친구·성단 도움은 하루 총 10회까지 받습니다.",32,y(128),576,44);text(u8"매일 0시 초기화 · 보낸 사람의 재화는 줄지 않습니다.",32,y(174),576,44);
  if(gifts.empty())text(u8"아직 받은 도움이 없습니다.",40,y(292),560,72);
  for(int row=0;row<2;++row){const int i=page*2+row;if(i>=(int)gifts.size())break;const auto& g=gifts[i];const int top=y(230+row*126);DrawRenewalPanel(28*s,top,584*s,118*s,0x172C37,0x526875);text(g.name,40,top-12*s,144,72,PixelTextStyle::Medium,true);
   if(g.gold)DrawRewardIconCard(ITEM_GOLD,0,0,g.gold,194*s,top-4*s,94*s,110*s,false,UiAction::GoldResource);
   DrawRewardIconCard(ITEM_GOLD,0,0,g.energy,(g.gold?296:194)*s,top-4*s,94*s,110*s,false,UiAction::EnergyResource);
   button(200+row,u8"받기",422,top-36*s,174,52,received<10,1);
  }
 }
 const int total=tab==3?(int)gifts.size():tab==2?(guild.id?(guildMode?(int)help.size():(int)members.size()):(int)guilds.size()):tab==1&&rankScope==2?(int)guilds.size():(int)people.size();
 button(32,u8"이전",32,bottom+148*s,176,44,page>0||!history.empty());button(30,u8"새로고침",218,bottom+148*s,204,44);button(31,u8"다음",432,bottom+148*s,176,44,(page+1)*(tab==3?2:3)<total||(tab==3?giftsNext:SocialHub::next)>0);
 const std::string counters=u8"오늘 보냄 "+std::to_string(sent)+u8"/10 · 받음 "+std::to_string(received)+u8"/10";
 text(counters,32,bottom+98*s,576,30);text(busy||holding()?u8"서버와 확인 중입니다.":notice,32,bottom+62*s,576,48);return true;
}
bool SocialHubTouch(int phase,int id,float x,float y){
 using namespace SocialHubUi;if(!opened)return false;
 if(phase==0){pointer=id;pressed=-1;downX=x;downY=y;for(const auto& t:targets)if(t.has(x,y))pressed=t.command;}
 else if(id==pointer){if(std::abs(x-downX)>12*scale()||std::abs(y-downY)>12*scale())pressed=-1;if(phase==2||phase==3){int command=pressed;bool hit=false;for(const auto& t:targets)if(t.command==command&&t.has(x,y))hit=true;pointer=pressed=-1;if(phase==2&&hit)act(command);}}
 return true;
}
