#include "Core.h"
#include "Data.h"
#include "Func.h"
#include "Text.h"
#include <unordered_map>

// Resource/header/name bars share their complete paint stack here.
namespace {
struct BarNumberMetrics {float width=0,height=0,topToCenter=0,centerOffset=0;};
BarNumberMetrics BarNumberInk(const char* text){
 static std::unordered_map<std::string,BarNumberMetrics> cache;
 const std::string key=std::string(GameLocalization::font(text))+":"+text;
 const auto found=cache.find(key);if(found!=cache.end())return found->second;
 auto* sample=cocos2d::Label::createWithTTF(text,GameLocalization::font(text),FONT_HEIGHT+_2X);
 const auto size=sample->getContentSize();float low=size.height,high=0,left=size.width,right=0;int index=0;
 for(const char* at=text;*at;at+=CharByteLen(at),++index)if(auto* glyph=sample->getLetter(index)){
  const auto b=glyph->getBoundingBox();low=std::min(low,b.getMinY());high=std::max(high,b.getMaxY());left=std::min(left,b.getMinX());right=std::max(right,b.getMaxX());
 }
 BarNumberMetrics result;result.width=size.width;result.height=size.height;result.topToCenter=size.height-(low+high)*.5f;result.centerOffset=(left+right-size.width)*.5f;
 if(cache.size()>256)cache.clear();cache[key]=result;return result;
}
void BarHeaderNumber(const char* text,int left,int center,int width,int pixels,int color){
 GameLocalization::RawScope raw;
 const auto ink=BarNumberInk(text);const float scale=DX/640.f;
 const float z=std::min(pixels*scale/(FONT_HEIGHT+_2X),width/std::max(1.f,ink.width));
 // An explicit bounded header exception; the ordinary UI font floor stays intact.
 const int height=std::max(1,(int)std::floor(ink.height*z));
 const float fitted=height/std::max(1.f,ink.height);
 SetFontColor(color);FittedTextStrSolid(text,(int)std::round(left+width*.5f-ink.centerOffset*fitted),(int)std::round(center+ink.topToCenter*fitted),width,height,z,CENTER,false);
}
void BarSurface(int x,int top,int w,int h,int color,int radius){
 UiSolidBatch batch;
 if(w<=0||h<=0)return;const int r=std::max(0,std::min(radius,std::min(w,h)/2));
 MemRect(x,top-r,w,h-2*r,color);
 for(int row=0;row<r;++row){const float d=r-row-.5f;const int cut=std::max(0,(int)(r-std::sqrt(std::max(0.f,r*r-d*d))));
  MemRect(x+cut,top-row,w-2*cut,1,color);MemRect(x+cut,top-h+row+1,w-2*cut,1,color);}
}
}
float BarUi::numberWidth(const char* text,int pixels){return BarNumberInk(text).width*pixels/(FONT_HEIGHT+_2X)*(DX/640.f);}
void BarDraw(const BarUi::View& v){
 if(v.w<=0||v.h<=0)return;
 const float s=DX/640.f;const int p=std::max(1,(int)s),savedColor=baseColor,savedFont=fontColor;
 const bool hasIcon=v.iconSize>0&&(v.icon>0||v.paintIcon);
 const int iconX=v.x+v.iconInset,center=v.top-v.h/2;
 const int frameX=hasIcon?iconX+v.iconSize/2:v.x,frameW=v.x+v.w-frameX;
 const int height=v.frameHeight>0?v.frameHeight:hasIcon?std::min((int)(32*s),v.iconSize-(int)(4*s)):v.h,frameTop=center+height/2;
 const int radius=std::max(2*p,std::min(14*p,(height-2*p)/2));
 const int rim=v.style==BarUi::Purple?0xA76ADC:0xC5A05B,highlight=v.style==BarUi::Purple?0xD5A2FF:0xF3D78C;
 SetColor(0);
 {
 UiSolidBatch batch;
 // 1. Frame and optional progress, behind the icon's left overhang.
 if(v.style==BarUi::Backing){BarSurface(frameX,frameTop,frameW,height,0x0A1424,radius);}
 else if(v.style==BarUi::Ornate){
  BarSurface(frameX,frameTop,frameW,height,0x060D18,radius);
  BarSurface(frameX+p,frameTop-p,frameW-2*p,height-3*p,rim,std::max(0,radius-p));
  BarSurface(frameX+2*p,frameTop-2*p,frameW-4*p,height-5*p,0x102237,std::max(0,radius-2*p));
  MemRect(frameX+radius,frameTop-p,frameW-2*radius,p,highlight);
 }else{
  // Rounded dark moulding, not a thin metallic rectangular outline.
  BarSurface(frameX,frameTop,frameW,height,0x03090F,radius);
  BarSurface(frameX+p,frameTop-p,frameW-2*p,height-3*p,0x3B5368,std::max(0,radius-p));
  BarSurface(frameX+2*p,frameTop-2*p,frameW-4*p,height-6*p,0x13283B,std::max(0,radius-2*p));
 }
 if(v.progress>=0){
  const int left=std::max(frameX+3*p,v.x+v.progressInset),width=std::max(0,v.x+v.w-3*p-left-(v.plus?(int)(25*s):0));
  const int innerTop=frameTop-3*p,innerH=std::max(1,height-7*p),r=std::min(radius-2*p,innerH/2);
  const int filled=(int)(width*std::max(0.f,std::min(1.f,v.progress)));
  const auto tint=[](int color,float light){int out=0;for(int shift:{16,8,0}){const int c=(color>>shift)&255;const int n=light>=0?c+(255-c)*light:c*(1+light);out|=std::max(0,std::min(255,n))<<shift;}return out;};
  for(int row=0;row<innerH;++row){
   const float distance=row<r?r-row-.5f:row>=innerH-r?row-(innerH-r)+.5f:0;
   const int cut=distance>0?std::max(0,(int)(r-std::sqrt(std::max(0.f,r*r-distance*distance)))):0;
   const int span=std::max(0,width-2*cut),fill=std::max(0,std::min(span,filled-cut));
   const float t=row/(float)std::max(1,innerH-1),light=row<2?.66f:t<.48f?.27f-.08f*t:-.02f-.12f*t;
   MemRect(left+cut,innerTop-row,span,1,tint(0x172C42,-.3f*t));
   if(fill>0)MemRect(left+cut,innerTop-row,fill,1,tint(v.fillColor,light));
   if(v.shine&&fill>3*p&&row>1&&row<innerH-2)MemRect(left+cut+fill-2*p,innerTop-row,p,1,tint(v.fillColor,.65f));
  }
 }
 if(v.style==BarUi::Ornate){const int n=3*p;for(int side=0;side<2;++side)MemRect(v.x+(side?v.w-9*p:6*p),center+n/2,n,n,0xFFE7A0);}
 }
 // 2. Number/caption. All resource amounts are right anchored before +.
 const int plusSize=(int)(22*s),plusX=v.x+v.w-plusSize-2*p;
 int left=hasIcon?iconX+v.iconSize+2*p:v.x+6*p,right=v.plus?plusX-3*p:v.x+v.w-6*p;
 if(v.text&&v.text[0]&&right>left){
  if(v.right){const float z=UiTextSizeZoom(PixelTextStyle::NearestSize((float)v.fontPixels));const int n=std::min(right-left,(int)std::ceil(v.headerNumbers?BarUi::numberWidth(v.text,v.fontPixels):StringWidth(v.text,z))+2*p);left=right-n;}
  if(v.headerNumbers)BarHeaderNumber(v.text,left,center,right-left,v.fontPixels,v.color);
  else DrawUiOutlinedText(v.text,left,center+(int)(15*s),right-left,(int)(30*s),v.fontPixels,v.color);
 }
 // 3. Bright add mark. Input stays on the caller's existing resource rectangle.
 if(v.plus){const int upper=center+plusSize/2;
  BarSurface(plusX,upper,plusSize,plusSize,0xFFF0AA,3*p);
  BarSurface(plusX+p,upper-p,plusSize-2*p,plusSize-2*p,0xD46719,2*p);
  DrawUiOutlinedText("+",plusX,upper,plusSize,plusSize,20,0xFFFFFF);
 }
 // 4. Native icon, in front of the frame, with its own vertical center.
 if(hasIcon){const int n=std::max(1,(int)(v.iconSize*v.iconPulse)),x=iconX+(v.iconSize-n)/2,y=center+n/2;
  if(v.paintIcon)v.paintIcon(x,y,n,v.iconTag);else DrawIcon(v.icon,x,y,n/(float)ITEMICONSIZE,v.level>=0?COLOR_WHITE:0,false,false,true);
  if(v.level>=0){char label[16];snprintf(label,sizeof(label),"%d",v.level);
   if(v.headerNumbers)BarHeaderNumber(label,iconX,center,v.iconSize,v.levelFontPixels,0x333333);
   else DrawUiOutlinedText(label,iconX,center+(int)(11*s),v.iconSize,(int)(22*s),18,0x333333);
  }
 }
 SetColor(savedColor);SetFontColor(savedFont);
}

//---- 하단 메뉴 칸 하나 ----
//
//bottomMenu.png 는 128x128 칸이 한 줄로 늘어선 그림판이다. 하단 메뉴는
//어느 칸이든 "칸 하나를 통째로, 같은 자리에, 같은 배율로" 그리면 된다.
//
//호출부마다 이 식을 따로 적고 있었다. 그러다 보니 칸마다 값이 조금씩
//어긋났고, 모험과 던전은 아예 다른 방식으로 조립돼 있었다. 한 곳에 둔다.
//
//x, y 는 바의 왼쪽 아래다(BarDraw 가 그렇게 넘긴다).
static void DrawBottomMenuCell(int cell, int x, int y, float zoom)
{
	const float z = 0.8f * zoom;
	const float left = x + (float)(MAINMENU_X / 2) * zoom - (float)BOTTOMMENU_CELL * z / 2;
	const float top = y - (float)(MAINMENU_Y / 2) * zoom + (float)BOTTOMMENU_CELL * z / 2;

	DrawImage(BOTTOMMENU_CELL, BOTTOMMENU_CELL, BOTTOMMENU_CELL * cell, 0,
		left, top, false, false, false, false, 32, z,
		sprite[BOTTOMMENU_IMG], BOTTOMMENU_IMG);

}

//날아오는 중인 골드. 지급은 누른 순간 끝났지만, 숫자는 동전이 닿을 때 오른다.
long long gLobbyGoldInFlight=0;

void DrawBarIcon(int type, int x, int y, float zoom)
{
	int fontColor = 0x555555;

	switch (type) {
	//---- 로비 하단 모험 / 던전 ----
	//
	//전에는 여기서 bottomMenu.png 의 테두리 조각을 네 번 잘라 붙이고
	//가운데를 MemRect 로 메운 뒤, 그림만 76x98 로 도려내 얹었다.
	//그림판에는 모험(5)과 던전(6) 칸이 이미 통째로 그려져 있는데도
	//그랬다. 그래서 이 두 칸만 테두리 두께와 안쪽 색이 나머지와 달랐다.
	//
	//다른 네 칸과 같은 규칙으로 되돌린다 - 칸 하나를 통째로 한 번 그린다.
	case BAR_LOBBY_ADVENTURE:
	case BAR_LOBBY_DUNGEON:
		DrawBottomMenuCell(type == BAR_LOBBY_ADVENTURE
			? BOTTOMMENU_CELL_ADVENTURE : BOTTOMMENU_CELL_DUNGEON, x, y, zoom);
		break;
	case BAR_CASTLE:
		//SetFontColor(fontColor);
		//SetFontColor(COLOR_WHITE);
		DrawBottomMenuCell(BOTTOMMENU_CELL_CASTLE, x, y, zoom);
		break;
	case BAR_CREW:
		//SetFontColor(fontColor);
		//SetFontColor(COLOR_WHITE);
		DrawBottomMenuCell(BOTTOMMENU_CELL_CREW, x, y, zoom);
		break;
	case BAR_EQUIP:
		DrawBottomMenuCell(BOTTOMMENU_CELL_EQUIP, x, y, zoom);
		break;
	case BAR_MAINSHOP:
		//SetFontColor(fontColor);
		//SetFontColor(COLOR_WHITE);
		DrawBottomMenuCell(BOTTOMMENU_CELL_SHOP, x, y, zoom);
		break;
	case BAR_SOCIAL:
		//bottomMenu.png에 추가한 단순화된 3인 소셜 픽토그램 셀.
		DrawBottomMenuCell(BOTTOMMENU_CELL_SOCIAL, x, y, zoom);
		break;
	}
}

void BarDraw(BAR* barP, float zoom)
{
	if (drawHandle == MD_PLAY && (barP->drawFunc == BAR_HEART || barP->drawFunc == BAR_HEARTBET))
		return;
	//메뉴형 바(동료/장비/성/상점/일일퀘스트 등)는 모두 같은 크기의 터치영역을
	//쓰고, 그 영역의 한가운데가 barP->x/y다. 여기서 zoom 하나만 눌림 배율로
	//곱해두면 아래 그리기가 전부 제자리에서 줄었다 튀어오른다.
	//
	//누른 지점이 이 사각형 안일 때만 1이 아닌 값이 오므로, 크기가 다른
	//골드바나 하트바는 저절로 걸러진다. 눌린 뒤에 터치영역이 같이 줄어드는
	//것은 상관없다 - 취소 판정은 누를 때 잡아둔 사각형으로 하기 때문이다.
	if (barP->drawFunc != BAR_GOLD && barP->drawFunc != BAR_STAR)
		zoom *= GetButtonPressScale(
			xOffset + barP->x - (float)MAINMENU_X / 2 * zoom,
			barP->y + (float)MAINMENU_Y / 2 * zoom,
			(float)MAINMENU_X * zoom,
			(float)MAINMENU_Y * zoom);

	long long count = barP->count;
	int max;//퀘스트에서 맥스값 숫자 적어줄 때 쓰는 변수
	long long val;

	if (barP->add > 0) {
		count += Min(barP->add * barP->aniFrame * 3 / barP->countFrame, barP->add);
		if (count <= barP->count + barP->aniFrame)
			count = barP->count + barP->aniFrame;
		if (count > barP->count + barP->add)
			count = barP->count + barP->add;
	}
	else if (barP->add < 0) {
		count += Max(barP->add * barP->aniFrame * 3 / barP->countFrame, barP->add);
	}

	switch (barP->drawFunc) {
		//0인 경우에는 아무것도 그려주지 않는다.
	case 0:
		break;
	case BAR_GOLD:
		if (count < 0)
			count = 0;

		GoldBarDraw(count, barP->icon + (barP->iconFrame > 0 ? barP->aniFrame % barP->iconFrame : 0), xOffset + barP->x, barP->y, false, zoom, true);
		SetRectPoint(xOffset + barP->x + (float)(GOLDBARWIDTH - 48) * zoom,
			barP->y - 10.0f * zoom, 40.0f * zoom, 40.0f * zoom,
			TOUCH_FUNC_GOTO_GOLD_IAP);

		if (barP->addView)
			DrawNum2AutoSpaceing(barP->addViewSum, xOffset + barP->x + (float)(GOLDBARWIDTH - 4 * _2X) * zoom, barP->y - (float)GOLDBARHEIGHT * zoom - (float)(1 * _2X) * zoom, RIGHT, false, barP->addViewSum >= 0 ? PLUS : MINUS, GOLDBARWIDTH, true, 0.3f * zoom, false, true);
		break;
	case BAR_CROWN:
		ExpBarDraw(robin.lv, count, xOffset + barP->x, barP->y, false, zoom);
		SetRectPoint(xOffset + barP->x, barP->y, (float)CROWNBARWIDTH * zoom, (float)CROWNBARHEIGHT * zoom, TOUCH_FUNC_POPUP_LVUPREWARD);

		if (barP->addView)
			DrawNum2AutoSpaceing(barP->addViewSum, xOffset + barP->x + (float)(CROWNBARWIDTH - 4 * _2X) * zoom, barP->y - (float)CROWNBARHEIGHT * zoom - (float)(1 * _2X) * zoom, RIGHT, false, barP->addViewSum >= 0 ? PLUS : MINUS, GOLDBARWIDTH, true, 0.3f * zoom, false, true);

		break;
	case BAR_SHIELD:
		//PVP 방패 바는 상단 UI에서 제거했다. 수치는 전투 로직에만 남긴다.
		break;
	case BAR_HAMMER:
		DrawIcon(barP->icon + (barP->iconFrame > 0 ? barP->aniFrame % barP->iconFrame : 0), xOffset + barP->x + (HAMMERBARWIDTH - ITEMICONSIZE * 1.5f) / 2 * zoom, barP->y - 2 * _2X, 1.5f * zoom, COLOR_WHITE, false, false, 2);
		DrawBigNumTTF(count, xOffset + barP->x + (float)(ITEMICONSIZE * 1.5f / 2) * zoom + (HAMMERBARWIDTH - ITEMICONSIZE * 1.5f) / 2 * zoom, barP->y - (float)(2 * _2X + ITEMICONSIZE * 1.5f) * zoom, NUM_FONT_NORMAL, CENTER, false, false, (float)HAMMERBARWIDTH * zoom, false, 0.7f * zoom, true);
		break;
	case BAR_BOX:

		if (robin.heart >= betHeart[bet]) {
			if (autoPlay == false)
				barP->iconFrame = boxNeutralAnimation[((frame / (MOTIONDIV * 2 * 2)) % 4)];
			else
				barP->iconFrame = ((frame / (MOTIONDIV * 2 * 2)) % 7);
		}
		else
			barP->iconFrame = 0;

		//상자를 거두는 중이면 조이스틱도 안 나온다. 상자 상태만 보면 뚜껑이
		//닫힌 뒤 카드가 날아가는 동안이 빠진다.
		if (ao[ITEMBOX].status == BOXSTATUS_CLOSED && IsBoxRewardBusy() == false) {
			PushButtonDraw(bet, xOffset + barP->x, barP->y, barP->iconFrame, zoom + (GetRectPoint(touchX, touchY, xOffset + barP->x - (float)BOXSIZE_X * zoom / 2, barP->y + (float)BOXSIZE_Y * 2 / 3 * zoom, (float)BOXSIZE_X * zoom, (float)BOXSIZE_Y * 2 / 3 * zoom) == true && touchedFrame > 1 ? Min(0.1f, (float)touchedFrame * 0.01f) : 0), true);

			//그리는건 Bar Heart에서 책임진다.
			if (JoyStickPressPossible() && autoPlay == false) {
				if (frame % (FPS * 10) < 3 * FPS)
					DrawHand(xOffset + barP->x - (float)BOXSIZE_X * zoom / 2, barP->y + (float)(BOXSIZE_Y * 3 / 3 - 24 * _2X) * zoom, robin.playtime / MOTIONDIV, 2.0f * zoom);
				SetRectPoint(xOffset + barP->x - (float)BOXSIZE_X * zoom / 2, barP->y + (float)BOXSIZE_Y * 2 / 3 * zoom, (float)BOXSIZE_X * zoom, (float)BOXSIZE_Y * zoom, TOUCH_FUNC_USE_HEART);
			}
			else if (autoPlay == true)
				SetRectPoint(xOffset + barP->x - (float)BOXSIZE_X * zoom / 2, barP->y + (float)BOXSIZE_Y * 2 / 3 * zoom, (float)BOXSIZE_X * zoom, (float)BOXSIZE_Y * zoom, TOUCH_FUNC_INGAME_AUTOOFF);
		}

		//조이스틱을 일정시간 누르고 있으면
		if (curtainFrame == 0 && infoFrame == 0 && areaFrame == 0 && autoPlay == false && arenaStatus == STATUS_PLAY && touchedFrame >= AUTOPLAYFRAME && GetRectPoint(touchX, touchY, xOffset + barP->x - (float)BOXSIZE_X * zoom / 2, barP->y + (float)BOXSIZE_Y * 2 / 3 * zoom, (float)BOXSIZE_X * zoom, (float)BOXSIZE_Y * 2 / 3 * zoom)) {
			autoPlay = true;
			autoButtonText = false;
		}

		break;
	default:

		if (barP->drawFunc >= BAR_PLAYERHP && barP->drawFunc < BAR_PLAYERHP + MAXPLAYER) {
			if (barP->owner == curPlayer) {

			}
		}
		else {
			if (barP->owner == curEnemy) {

			}
		}
		break;

	case BAR_BOSSHP:
		BossHpBarDraw(count, barP->max, xOffset + barP->x, barP->y, zoom);
		
		if (barP->addView)
			DrawNum2AutoSpaceing(barP->addViewSum, xOffset + barP->x + (float)(BOSSHPBARWIDTH + 32 * _2X) * 0.5f * zoom, barP->y + (float)BOSSHPBARHEIGHT * zoom / 2 + (float)(20 * _2X) * 0.5f * zoom, LEFT, false, barP->addViewSum >= 0 ? PLUS : MINUS, GOLDBARWIDTH, true, 0.5f * zoom, false, true);

		break;
	case BAR_COIN:
		if (count != 0) {
			DrawRouletteNumIcon(count, barP->icon, xOffset + barP->x, barP->y, true, CENTER, zoom);
		}
		break;
	case BAR_ITEM:
		DrawRouletteNumIcon(count, barP->icon, xOffset + barP->x, barP->y, true, CENTER, barP->zoom);
		break;
	case BAR_HEART:
		//보스전의 하트는 robin.heart 에 더해 가는 것이 아니라 이 판에서
		//먹은 양이다. 분모도 보스 체력에서 나온다.
		if (bossRaidMode) {
			const float bz = barP->zoom * BOSSHEARTBARZOOM;

			BossHeartBarDraw(GetBossRaidEarnedHeart(), GetBossRaidHeartMax(),
				xOffset + barP->x - (float)HEARTBARWIDTH / 2 * bz, barP->y,
				false, bz);
			break;
		}

		HeartBarDraw(count, GetInitHeart(), xOffset + barP->x - (float)HEARTBARWIDTH / 2 * barP->zoom, barP->y, false, barP->zoom);

		SetFontColor(COLOR_WHITE);

		if (barP->addView)
			DrawNum2AutoSpaceing(barP->addViewSum, xOffset + barP->x + (float)(HEARTBARWIDTH / 2 - 16 * _2X) * zoom, barP->y - (float)HEARTBARHEIGHT * zoom - (float)(1 * _2X) * zoom, RIGHT, false, barP->addViewSum >= 0 ? PLUS : MINUS, HEARTBARWIDTH, true, 0.3f * zoom, false, true);
		else {
			
			if (count >= GetInitHeart()) {
				CenterText(TEXT_HEARTISFULL, xOffset + barP->x, barP->y - (float)(HEARTBARHEIGHT + 2 * _2X) * barP->zoom, barP->zoom);
				//SetFontColor(false);
			}
			//만약 모자라면 얼마 뒤에 스핀을 획득하는지 보여준다.
			else {
				DrawIcon(barP->icon, xOffset + barP->x - (float)(HEARTBARWIDTH / 2 - 0 * _2X) * barP->zoom, barP->y - (float)(HEARTBARHEIGHT + 0 * _2X) * barP->zoom, barP->zoom, false, false, false, true);

				memset(&tempStr, 0, sizeof(tempStr));
				sprintf(tempStr, "+%d", GetHeartAmount());
				DrawTextStr(tempStr, xOffset + barP->x - (float)(HEARTBARWIDTH / 2 - 18 * _2X) * barP->zoom, barP->y - (float)(HEARTBARHEIGHT + 1 * _2X) * barP->zoom, barP->zoom);

				DrawText(TEXT_AFTER, xOffset + barP->x - (float)(HEARTBARWIDTH / 2 - 42 * _2X) * barP->zoom, barP->y - (float)(HEARTBARHEIGHT + 1 * _2X) * barP->zoom, barP->zoom);

				DrawTime(xOffset + barP->x - (float)(HEARTBARWIDTH / 2 - 78 * _2X) * zoom, barP->y - (float)(HEARTBARHEIGHT + 1 * _2X) * zoom, CastleEnergyRecoverySeconds() - (MC_knlCurrentTimeStamp() - robin.heartTimeStamp), TIME_MINUTE_SECONDS, LEFT, zoom);

			}
		}
		break;
	case BAR_ROULETTE://룰렛
		RouletteDraw(xOffset + barP->x, barP->y, barP->zoom);

		//룰렛이 막 열렸다는 것을 알리는 반짝임. 슬롯판 위에 흰빛을 깜빡여 덮는다.
		//SetDemo(DEMO_TUTORIAL_ROULETTE)가 프레임 수를 걸어두고 여기서 소진한다.
		if (rouletteGlowFrame > 0) {
			//0 -> 최대 -> 0으로 두어 번 오갔다 사라진다.
			int glowAlpha = (int)(12 * (0.5f + 0.5f * sinf((float)rouletteGlowFrame * 0.25f))
				* (float)rouletteGlowFrame / (float)ROULETTE_GLOW_FRAME);

			if (glowAlpha > 0) {
				SetAlpha(glowAlpha);
				MemRect(xOffset + barP->x - (float)SLOTSIZE_X / 2 * barP->zoom, barP->y,
					(float)SLOTSIZE_X * barP->zoom, (float)SLOTSIZE_Y * barP->zoom, COLOR_WHITE);
				SetAlpha(32);
			}

			rouletteGlowFrame--;
		}


		//튜토리얼: 성 위에서 갈아입은 주인공을 비춘다.
		//플레이 화면에서 매 프레임 도는 자리라 여기에 붙였다(스팟라이트는 즉시모드).
		SetTutorialHeroSpotlight();
		if (touchDisable == false)
			SetRectPoint(xOffset + barP->x - (float)SLOTSIZE_X / 2 * barP->zoom, barP->y, (float)SLOTSIZE_X * barP->zoom, (float)SLOTSIZE_Y * barP->zoom, TOUCH_FUNC_POPUP_CREWLIST);
		break;
	case BAR_HEARTBET://하트베팅 버튼
	{
		//인터랙티브 전투 튜토리얼: 하트베팅을 아직 안 배운 시점(DEMO_TUTORIAL_HEARTBET 전)에는 공격
		//버튼만 눌러야 하므로 하트베팅 버튼의 터치와 DrawHand 안내를 막는다.
		//다만 그레이스케일은 걸지 않는다 - 룰렛 잠금 표시와 마찬가지로 버튼은 원색 그대로 보여준다.
		//
		//잠금은 튜토리얼이 도는 동안에만 건다. demoSeen만으로 판정하면 튜토리얼을 건너뛰었거나
		//그 데모 블록을 거치지 않은 세이브에서 일반 플레이 내내 버튼이 죽어 있게 된다.
		bool heartBetTutorialLocked = IsTutorialPlaying() && !robin.demoSeen[DEMO_TUTORIAL_HEARTBET];

		//하트베팅 버튼
		//터치영역과 같은 사각형으로 눌림을 물어보고, 한가운데를 붙잡아 배율만 준다.
		float btnPress = GetButtonPressScale(xOffset + barP->x, barP->y,
			(float)HEARTBUTTONWIDTH * barP->zoom, (float)HEARTBUTTONHEIGHT * barP->zoom);
		float btnGapX = (float)HEARTBUTTONWIDTH * barP->zoom * (btnPress - 1.0f) / 2;
		float btnGapY = (float)HEARTBUTTONHEIGHT * barP->zoom * (btnPress - 1.0f) / 2;

		DrawHeartButton(betHeart[bet], xOffset + barP->x - btnGapX, barP->y + btnGapY, barP->zoom * btnPress, (IsTouchFuncEnabled(TOUCH_FUNC_HEARTAMOUNT) && !heartBetTutorialLocked ? true : false), true);

		if (IsTouchFuncEnabled(TOUCH_FUNC_HEARTAMOUNT) && !heartBetTutorialLocked)
			SetRectPoint(xOffset + barP->x, barP->y, (float)HEARTBUTTONWIDTH * barP->zoom, (float)HEARTBUTTONHEIGHT * barP->zoom, TOUCH_FUNC_HEARTAMOUNT);
	}

		//예전에는 여기서 노란 테두리를 펄스로 그려 베팅 버튼을 강조했다. 지금은 안내 대사가
		//스팟라이트 + 손으로 같은 일을 하므로(Demo_Talk의 GetTutorialTalkTarget 경로) 뺐다.
		//테두리만 남으면 "웬 사각형이 혼자 움직이는" 것으로 보인다.
		break;
	case BAR_PLAY://플레이 버튼
	{
			//공격 버튼
			//터치영역과 같은 사각형으로 눌림을 물어보고, 한가운데를 붙잡아 배율만 준다.
			float btnPress = GetButtonPressScale(xOffset + barP->x, barP->y,
				(float)ATTACKBUTTONWIDTH * barP->zoom, (float)ATTACKBUTTONHEIGHT * barP->zoom);
			float btnGapX = (float)ATTACKBUTTONWIDTH * barP->zoom * (btnPress - 1.0f) / 2;
			float btnGapY = (float)ATTACKBUTTONHEIGHT * barP->zoom * (btnPress - 1.0f) / 2;

			DrawAttackButton(count, xOffset + barP->x - btnGapX, barP->y + btnGapY, barP->zoom * btnPress, IsTouchFuncEnabled(TOUCH_FUNC_ATTACK), false, rectContainsTouchPoint(barP->x + (float)(HEARTBARWIDTH + 8 * _2X) * barP->zoom, barP->y + (float)6 * _2X * barP->zoom, (float)ATTACKBUTTONWIDTH * 2.0f * zoom, (float)ATTACKBUTTONHEIGHT * 2.0f * barP->zoom) * touchFrame);
		if (touchDisable == false)
			SetRectPoint(xOffset + barP->x, barP->y, (float)ATTACKBUTTONWIDTH * barP->zoom, (float)ATTACKBUTTONHEIGHT * barP->zoom, TOUCH_FUNC_ATTACK);

		break;
	}
	case BAR_JOYSTICK:
		if (joyReturning) {
			joyDx += (0.0f - joyDx) * joyReturnSpeed;
			joyDy += (0.0f - joyDy) * joyReturnSpeed;

			if (Abs(joyDx) < 0.5f && Abs(joyDy) < 0.5f) {
				joyDx = 0;
				joyDy = 0;
				joyReturning = false;
			}
		}

		JoyStickDraw(count, xOffset + barP->x, barP->y, joyDx, joyDy, joyPower, barP->zoom, IsTouchFuncEnabled(TOUCH_FUNC_MOVE), false, rectContainsTouchPoint(barP->x + (float)(HEARTBARWIDTH + 8 * _2X) * barP->zoom, barP->y + (float)6 * _2X * barP->zoom, (float)ATTACKBUTTONWIDTH * 2.0f * zoom, (float)ATTACKBUTTONHEIGHT * 2.0f * barP->zoom) * touchFrame);
		if (touchDisable == false)
			SetRectPoint(xOffset + barP->x - (float)(108 / 2) * barP->zoom, barP->y + (float)(93 / 2) * barP->zoom, (float)108 * barP->zoom, (float)93 * barP->zoom, TOUCH_FUNC_MOVE);
		break;
	case BAR_JUMP:
	{
			//점프 버튼
			//터치영역과 같은 사각형으로 눌림을 물어보고, 한가운데를 붙잡아 배율만 준다.
			float btnPress = GetButtonPressScale(xOffset + barP->x, barP->y,
				(float)ATTACKBUTTONWIDTH * barP->zoom, (float)ATTACKBUTTONHEIGHT * barP->zoom);
			float btnGapX = (float)ATTACKBUTTONWIDTH * barP->zoom * (btnPress - 1.0f) / 2;
			float btnGapY = (float)ATTACKBUTTONHEIGHT * barP->zoom * (btnPress - 1.0f) / 2;

			DrawJumpButton(count, xOffset + barP->x - btnGapX, barP->y + btnGapY, barP->zoom * btnPress, IsTouchFuncEnabled(TOUCH_FUNC_JUMP), false, rectContainsTouchPoint(barP->x + (float)(HEARTBARWIDTH + 8 * _2X) * barP->zoom, barP->y + (float)6 * _2X * barP->zoom, (float)ATTACKBUTTONWIDTH * 2.0f * zoom, (float)ATTACKBUTTONHEIGHT * 2.0f * barP->zoom) * touchFrame);
		if (touchDisable == false)
			SetRectPoint(xOffset + barP->x, barP->y, (float)ATTACKBUTTONWIDTH * barP->zoom, (float)ATTACKBUTTONHEIGHT * barP->zoom, TOUCH_FUNC_JUMP);
		break;
	}
	case BAR_BATTLECOIN:
		if (count < 0)
			count = 0;
		if (count > 0) {
			BattleCoinBarDraw(count, barP->icon + (barP->iconFrame > 0 ? barP->aniFrame % barP->iconFrame : 0), xOffset + barP->x, barP->y, false, zoom);
		}
//		if (barP->addView)

		break;
	case BAR_CASTLE:
		//---- 성 구매유도 배지 ----
		//
		//하단 네 칸에서 빠져 오른쪽 보스 배지 아래로 왔다. 성은 이제 상점
		//안의 한 갈래라, 여기서는 "가 보라"고만 한다.
		//
		//보스 배지와 같은 차림을 한다. 소용돌이를 깔고 그 위에 그림을 얹고
		//아래에 금색 글자를 놓는다. 같은 차림이어야 눌러서 들어가는 곳으로
		//읽힌다.
		CastlePromoDraw(xOffset + barP->x, barP->y, zoom);
		break;
	case BAR_CREW:
		DrawBarIcon(barP->drawFunc, xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2) * zoom, zoom);
		SetRectPoint(xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2 + 12 * _2X) * zoom, (float)(MAINMENU_X)*zoom, (float)(MAINMENU_Y + 16 * _2X) * zoom, TOUCH_FUNC_POPUP_CREWLIST);
		break;
	case BAR_LOBBY_ADVENTURE:
	case BAR_LOBBY_DUNGEON:
		//나머지 하단 칸과 같은 자리 계산, 같은 터치영역을 쓴다. 전에는
		//그리기만 하고 터치영역을 안 잡아서 눌러도 아무 일이 없었다.
		DrawBarIcon(barP->drawFunc, xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom,
			barP->y + (float)(MAINMENU_Y / 2) * zoom, zoom);
		SetRectPoint(xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom,
			barP->y + (float)(MAINMENU_Y / 2 + 12 * _2X) * zoom,
			(float)(MAINMENU_X)*zoom, (float)(MAINMENU_Y + 16 * _2X) * zoom,
			barP->drawFunc == BAR_LOBBY_ADVENTURE
				? TOUCH_FUNC_LOBBY_ADVENTURE : TOUCH_FUNC_LOBBY_DUNGEON);
		break;
	case BAR_MEDAL:
		DrawRouletteNumIcon(count, barP->icon, xOffset + barP->x, barP->y, true, zoom * 2, CENTER);
		break;
	case BAR_ENEMYUSER:
		EnemyUserProfileDraw(&enemyHouse, xOffset + barP->x, barP->y + (float)RAIDGOLDBARHEIGHT / 2 * zoom, zoom);
		SetRectPoint(xOffset + barP->x - (float)160 * _2X / 2 * zoom, barP->y + (float)32 * _2X * zoom, (float)160 * _2X * zoom, (float)48 * _2X * zoom, TOUCH_FUNC_GOTOHOUSE);
		break;
	case BAR_ENEMYUSER_BOX:
		EnemyUserProfileDraw_Box(&enemyHouse, xOffset + barP->x - (float)RAIDGOLDBARWIDTH / 2 * zoom, barP->y + (float)RAIDGOLDBARHEIGHT / 2 * zoom, zoom);
		break;
	case BAR_DAILYQUEST:
		MemRectRound(xOffset + barP->x - (float)MAINMENU_X / 2 * zoom, barP->y + (float)(MAINMENU_Y / 2 - MAINMENU_Y + TSIZE) * zoom, (float)MAINMENU_X * zoom, (float)14 * _2X * zoom, COLOR_NAVY, 1 * _2X);
		CenterText(TEXT_DAILYQUEST, xOffset + barP->x, barP->y + (float)(MAINMENU_Y / 2 - MAINMENU_Y + TSIZE - 2 * _2X) * zoom, 0.8f * zoom);
		SetRectPoint(xOffset + barP->x - (float)MAINMENU_X / 2 * zoom, barP->y + (float)MAINMENU_Y / 2 * zoom, (float)MAINMENU_X * zoom, (float)MAINMENU_Y * zoom, TOUCH_FUNC_DAILYQUEST);
		break;
	case BAR_CREWUPGRADE:
		MemRectRound(xOffset + barP->x - (float)MAINMENU_X / 2 * zoom, barP->y + (float)(MAINMENU_Y / 2 - MAINMENU_Y + TSIZE) * zoom, (float)MAINMENU_X * zoom, (float)14 * _2X * zoom, COLOR_NAVY, 1 * _2X);
		CenterText(TEXT_BORDERGUARD, xOffset + barP->x, barP->y + (float)(MAINMENU_Y / 2 - MAINMENU_Y + TSIZE - 2 * _2X) * zoom, 0.8f * zoom);
		SetRectPoint(xOffset + barP->x - (float)MAINMENU_X / 2 * zoom, barP->y + (float)MAINMENU_Y / 2 * zoom, (float)MAINMENU_X * zoom, (float)MAINMENU_Y * zoom, TOUCH_FUNC_POPUP_CREWUPGRADE);
		break;
	case BAR_EQUIP:
		DrawBarIcon(barP->drawFunc, xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2) * zoom, zoom);
		SetRectPoint(xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2 + 12 * _2X) * zoom, (float)(MAINMENU_X)*zoom, (float)(MAINMENU_Y + 16 * _2X) * zoom, TOUCH_FUNC_COLLECTIONS);
		break;
	case BAR_MAINSHOP:
		DrawBarIcon(barP->drawFunc, xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2) * zoom, zoom);
		SetRectPoint(xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2 + 12 * _2X) * zoom, (float)(MAINMENU_X)*zoom, (float)(MAINMENU_Y + 16 * _2X) * zoom, TOUCH_FUNC_SHOP);
		break;
	case BAR_SOCIAL:
		DrawBarIcon(barP->drawFunc, xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2) * zoom, zoom);
		SetRectPoint(xOffset + barP->x - (float)(MAINMENU_X / 2) * zoom, barP->y + (float)(MAINMENU_Y / 2 + 12 * _2X) * zoom, (float)(MAINMENU_X)*zoom, (float)(MAINMENU_Y + 16 * _2X) * zoom, TOUCH_FUNC_FRIENDS);
		break;
	case BAR_FRIENDS:
		MemRectRound(xOffset + barP->x - (float)MAINMENU_X / 2 * zoom, barP->y + (float)(MAINMENU_Y / 2 - MAINMENU_Y + TSIZE) * zoom, (float)MAINMENU_X * zoom, (float)14 * _2X * zoom, COLOR_NAVY, 1 * _2X);
		CenterText(TEXT_MENU_FRIENDS, xOffset + barP->x, barP->y + (float)(MAINMENU_Y / 2 - MAINMENU_Y + TSIZE - 2 * _2X) * zoom, 0.8f * zoom);
		SetRectPoint(xOffset + barP->x - (float)MAINMENU_X / 2 * zoom, barP->y + (float)MAINMENU_Y / 2 * zoom, (float)MAINMENU_X * zoom, (float)MAINMENU_Y * zoom, TOUCH_FUNC_FRIENDS);
		break;
	case BAR_NPC:
		//성이 달리는 판에서는 이 바를 안 쓴다.
		//
		//초상화와 심장 아이콘이 달려 화면 위쪽을 넓게 차지한다. 그 자리는
		//지금 배경과 성이 쓰고, 체력은 몬스터 밑 · 성 밑의 가는 두 줄로
		//보여 준다(BattleMobileCastle::DrawDuelHpBars).
		if (drawHandle == MD_PLAY)
			break;

		DrawImage(207, 33, 0, 953, xOffset + barP->x + shakePosX[effect.hpShake], barP->y - 12 * _2X + shakePosY[effect.hpShake], false, false, false, false, false, 2.0f, sprite[BOTTOMMENU_IMG], BOTTOMMENU_IMG);
		EnemyProfileDraw(xOffset + barP->x + (float)(4 * _2X) * zoom, barP->y - (float)(14 * _2X) * zoom, ao[ENEMY].type, zoom, false, false);

		//채워지는 폭. HpBarDraw()와 같은 식이다. 예전에는 val을 대입하는 줄이 아예
		//없어서 초기화도 안 된 값이 그대로 폭으로 들어갔다.
		val = barP->max > 0
			? (long long)((float)(HPBARWIDTH)*zoom * count / barP->max)
			: 0;

		MemRect(xOffset + barP->x + (float)(40 * _2X + shakePosX[effect.hpShake]) * zoom, barP->y + (float)(-20 * _2X + shakePosY[effect.hpShake]) * zoom, val, (float)(HPBARHEIGHT)*zoom, ENEMYHPBARCOLOR);

		DrawImageNum(count, xOffset + barP->x + (float)(30 * _2X + HPBARWIDTH + shakePosX[effect.hpShake]) * zoom, barP->y + (float)(-20 * _2X + shakePosY[effect.hpShake] - 2 * _2X) * zoom, NUM_FONT_NORMAL, RIGHT, 0, count >= 0 ? false : MINUS, true, zoom, true);

		DrawIcon(barP->icon + frame % GOLDICONFRAME, xOffset + barP->x + (float)(30 * _2X + HPBARWIDTH - GetNumDx(count, 0, NUM_FONT_NORMAL, 0, true, zoom, true) - 20 * _2X + shakePosX[effect.hpShake]) * zoom, barP->y + (float)(-20 * _2X + shakePosY[effect.hpShake]) * zoom, zoom, false, false, false, true);

		if (attackSequence != ATTACKSEQUENCE_REWARD) {

			DrawRewardCard(ITEM_BOX, goldQuestBox[robin.gameEvent[GetEventMenuIdx(EVENTTYPE_BOSSRAID)].barStatus * BOSSRAIDSIZE + robin.gameEvent[GetEventMenuIdx(EVENTTYPE_BOSSRAID)].barFrame], false, 1, 1, xOffset + barP->x + (float)(HPBARWIDTH + 32 * _2X) * zoom, barP->y - (float)(8 * _2X) * zoom, false, zoom, false, false, true, false, false, true, 0);
			//type이 상자면 상세값을 확인할 수 있는 세부창을 띄워줄 수 있도록 한다.
			if (JoyStickPressPossible() == true)
				SetRectPoint(xOffset + barP->x + (float)(HPBARWIDTH + 32 * _2X) * zoom, barP->y - 8 * _2X, REWARDCARDSIZE_X * zoom, REWARDCARDSIZE_Y * zoom, TOUCH_FUNC_POPUP_STAGEREWARD);
		}

		if (effect.hpShake) {
			effect.hpShake++;

			if (effect.hpShake == 5) {
				effect.hpShake = 0;
			}
		}
		break;
	case BAR_QUEST:
		QuestDraw(xOffset + barP->x, barP->y, barP->icon, robin.questCnt - (robin.subQuest == 0 ? 0 : questRequestItemCnt[robin.quest * TOTALSUBQUEST + robin.subQuest - 1]), questRequestItemCnt[robin.quest * TOTALSUBQUEST + robin.subQuest] - (robin.subQuest == 0 ? 0 : questRequestItemCnt[robin.quest * TOTALSUBQUEST + robin.subQuest - 1]), false, false, barP->enemyIcon, barP->rewardIcon, false, zoom);
		break;
	case BAR_RAIDGOLD:
		DrawRouletteNumIcon(count, barP->icon, xOffset + barP->x, barP->y, true, CENTER, zoom * 1.5f);
		break;
	case BAR_RAIDCOIN:
		DrawRouletteNumIcon(count, barP->icon, xOffset + barP->x, barP->y, true, CENTER, zoom * 1.5f);
		break;
	case BAR_COMBATPOWER:
	case BAR_COMBATPOWERALL:
		DrawCombatPower(count, barP->icon, xOffset + barP->x, barP->y, false, zoom);
		break;
	case BAR_STAR:
		if (count < 0)
			count = 0;

		StarBarDraw(count, barP->icon + (barP->iconFrame > 0 ? barP->aniFrame % barP->iconFrame : 0), xOffset + barP->x, barP->y, false, zoom, true);
		SetRectPoint(xOffset + barP->x + (float)(GOLDBARWIDTH - 10 * _2X - 48) * zoom,
			barP->y - 10.0f * zoom, 40.0f * zoom, 40.0f * zoom,
			TOUCH_FUNC_GOTO_GEM_IAP);

		if (barP->addView)
			DrawNum2AutoSpaceing(barP->addViewSum, xOffset + barP->x + (float)(GOLDBARWIDTH - 4 * _2X) * zoom, barP->y - (float)GOLDBARHEIGHT * zoom - (float)(1 * _2X) * zoom, RIGHT, false, barP->addViewSum >= 0 ? PLUS : MINUS, GOLDBARWIDTH, true, 0.3f * zoom, false, true);
		break;
	case BAR_STAGEPROGRESS:
		StageProgressDraw(xOffset + barP->x, barP->y, count, barP->countFrame, zoom);
		break;
	case BAR_REMAINEDTURN:
		RemainedTurnDraw(xOffset + barP->x, barP->y, count, barP->countFrame, zoom);
		break;
		
	// 새로운 룰렛 시스템 UI
	case BAR_DAY:
		//날짜는 판으로 센다. 예전에는 남은 밀리초를 넘겨 시계로 그렸다
		//(DAYS3 - 흐른 시간). 그러면 손을 놓고 있는 동안에도 날이 가서,
		//남은 날이 실력이 아니라 접속 간격으로 정해진다.
		DayBarDraw(GetStageDay(), xOffset + barP->x, barP->y, zoom);

		//---- 눌러서 들어가는 길은 없앴다 ----
		//
		//전에는 이 배지가 멸망전 입장창(POPUPTYPE_BOSSRAID)을 띄웠고,
		//거기서 확인을 누르면 조이스틱으로 직접 움직여 싸우는 실시간
		//모드(MD_BOSSRAID)로 들어갔다. 그 모드는 쓰지 않기로 했다.
		//
		//이제 이것은 며칠째인지 알리는 표지일 뿐이다. 날은 판을 깨야
		//가고, 마지막 날도 앞의 네 판과 같은 턴제 전투다.
		break;
	case BAR_WAVE:
		WaveBarDraw(count, barP->max, xOffset + barP->x, barP->y, zoom);
		break;
		
	case BAR_INVENTORY:
	case BAR_INVENTORY + 1:
	case BAR_INVENTORY + 2:
		InventoryDraw(&ao[barP->owner], xOffset + barP->x, barP->y, zoom);
		break;
	case BAR_SKILL:
	case BAR_SKILL + 1:
	case BAR_SKILL + 2:
		DrawQuick(&ao[barP->owner], xOffset + barP->x, barP->y, true, zoom);
		break;
	}


	if (barP->aniFrame > 0) {
		if (barP->aniFrame == barP->countFrame) {
			BarAddStop(barP);
		}
		else
			barP->aniFrame++;
	}
}

void BarAddStop(BAR * barP)
{
	barP->aniFrame = barP->countFrame = 0;
	barP->count += barP->add;
	ClampBarCount(barP);
	barP->add = 0;
	barP->addView = false;
	barP->addViewSum = 0;

	if (drawHandle == MD_PLAY || drawHandle == MD_BATTLE) {
		switch (barP->type) {
		case BAR_COIN:
			//case BAR_BOSSHP:
			barP->count = 0;
			barP->front = false;
			break;
		case BAR_MEDAL:
		case BAR_ITEM:
			barP->active = false;
			barP->count = 0;
			barP->front = false;
			break;
		case BAR_BOX:
		case BAR_GOLD:
		case BAR_BOSSHP:
			barP->front = false;
			break;

		}
	}

	ao[NEUTRAL].status = BOXSTATUS_CLOSED;
}


static bool drawingWaveBadgePrepass = false;

static void DrawBossHpBarBody(long long count, long long max, int x, int y,
	int color, float zoom)
{
	float hpRatio = max > 0 ? (float)count / (float)max : 0.0f;
	hpRatio = Max(0.0f, Min(hpRatio, 1.0f));
	DrawRoundBar(x - (float)BOSSHPBARWIDTH / 2 * zoom,
		y + (float)BOSSHPBARHEIGHT * zoom, hpRatio,
		ROUNDBAR_BIG, color, false, zoom);

	if (count > 0)
		DrawNum2AutoSpaceing(count,
			x + (float)(BOSSHPBARWIDTH / 2 - 12 * _2X) * zoom,
			y + (float)(BOSSHPBARHEIGHT / 2 + 12 * _2X) * zoom,
			RIGHT, false, false,
			(float)(BOSSHPBARWIDTH - 16 * _2X) * zoom,
			true, 0.6f * zoom, false, 2 * _2X);
}

void BossHpBarDraw(long long count, long long max, int x, int y, float zoom)
{
	float width = StringWidth(textId[TEXT_STAGE], zoom) + (float)(4 * _2X) * zoom + GetNumDx(robin.stage + 1, false, NUM_FONT_NORMAL, false, false, zoom, false) + GetNumDx(robin.room + 1, MINUS, NUM_FONT_NORMAL, false, false, zoom, false);
	long long betCnt = bossGold[robin.stage] * GetBetHeart(ao[PLAYER].equip[EQUIP_WEAPON].detail, ao[PLAYER].equip[EQUIP_WEAPON].grade, bet);
	int obj = ENEMY + GetEnemyBarIdx(ENEMY);

	//count = 100;
	//max = 200;
	if (!drawingWaveBadgePrepass) {
		DrawBossHpBarBody(count, max, x, y, BARCOLOR_RED, zoom);
		DevilHeartDraw(x - (float)(BOSSHPBARWIDTH / 2) * zoom, y + (float)0 * _2X * zoom, 2.5f * zoom);
	}

	//큰 웨이브 타이틀이 퇴장한 뒤에는 같은 문구 전체를 HP바 바로 위 중앙에 남긴다.
	if (drawingWaveBadgePrepass && waveAnnounceNumber > 0 && waveAnnounceFrame == 0) {
		char suffix[3] = "th";
		int mod100 = waveAnnounceNumber % 100;
		if (mod100 < 11 || mod100 > 13) {
			switch (waveAnnounceNumber % 10) {
			case 1: strcpy(suffix, "st"); break;
			case 2: strcpy(suffix, "nd"); break;
			case 3: strcpy(suffix, "rd"); break;
			}
		}

		char title[32];
		sprintf(title, "%d%s WAVE", waveAnnounceNumber, suffix);
		int length = (int)strlen(title);
		int digitCount = GetNumFigure(waveAnnounceNumber);
		float glyphWidth[32] = { 0 };
		float glyphOffset[32] = { 0 };
		float titleWidth = 0.0f;

		for (int i = 0; i < length; i++) {
			//축소된 리본 안쪽 높이에 여백을 두고 들어가는 배율.
			float glyphZoom = (i < digitCount ? 2.1f : 1.2f) * zoom;
			if (title[i] == ' ')
				glyphWidth[i] = 7.0f * _2X * glyphZoom;
			else if (title[i] >= '0' && title[i] <= '9')
				glyphWidth[i] = GetGoldNumDx(title[i] - '0', false, false, false, glyphZoom);
			else {
				char glyph[2] = { title[i], 0 };
				glyphWidth[i] = GetGoldAlphaTextWidth(glyph, FONT_GOLD_LARGE, glyphZoom);
			}
			glyphOffset[i] = titleWidth;
			titleWidth += glyphWidth[i];
		}

		//10만 단위 이상의 긴 웨이브도 화면 절반 안에 들어오게 문구 전체를 비례 축소한다.
		const float maxFrameW = DX * 3.0f / 4.0f;
		const float framePadX = 10.0f * _2X * zoom;
		float badgeScale = titleWidth > maxFrameW - framePadX * 2.0f
			? (maxFrameW - framePadX * 2.0f) / titleWidth : 1.0f;
		if (badgeScale < 1.0f) {
			for (int i = 0; i < length; i++) {
				glyphWidth[i] *= badgeScale;
				glyphOffset[i] *= badgeScale;
			}
			titleWidth *= badgeScale;
		}

		float badgeCenterX = xOffset + DX / 2.0f;
		float frameW = Min(maxFrameW, Max(180.0f * _2X * zoom,
			titleWidth + framePadX * 2.0f));
		//판 전투에서는 리본을 화면 맨 위(DY)에 붙인다. GNB 를 그리지
		//않으므로 그만큼 내려 둘 까닭이 없다.
		float frameTop = IsStageRealtime() ? (float)DY : DY - GNBHEIGHT + 4.0f * _2X;
		float startX = badgeCenterX - titleWidth / 2.0f;
		//win.png 우측 상단 리본 원본 영역(512, 0, 512, 112)을 폭에 맞춰 축소한다.
		const float ribbonSourceW = 512.0f;
		const float ribbonSourceH = 112.0f;
		//문구 배치 폭은 그대로 두고 실제 리본 이미지만 1.5배 크게 그린다.
		float ribbonW = frameW * 1.5f;
		float ribbonZoom = ribbonW / ribbonSourceW;
		float ribbonH = ribbonSourceH * ribbonZoom;
		if(IsStageRealtime()) badgeCenterX=8.0f+ribbonW/2;
		startX=badgeCenterX-titleWidth/2;
		float titleY = frameTop - ribbonH * 0.25f;
		const int glyphDelay = Max(2, FPS / 10);
		const int sparkleFrames = Max(6, FPS / 4);

		DrawImage(512, 112, 512, 0,
			badgeCenterX - ribbonW / 2.0f, frameTop,
			false, false, false, false, false, ribbonZoom,
			sprite[WIN_IMG], WIN_IMG);

		for (int i = 0; i < length; i++) {
			if (title[i] == ' ')
				continue;

			int age = IsStageRealtime()?sparkleFrames:waveBadgeFrame - i * glyphDelay;
			if (age < 0)
				continue;

			float finalZoom = (i < digitCount ? 2.1f : 1.2f) * zoom * badgeScale;
			float drawZoom = finalZoom;
			float drawX = startX + glyphOffset[i];
			float drawY = titleY;

			//처음 나타날 때 크게 번쩍였다가 제자리 크기로 가라앉는다.
			if (age < sparkleFrames) {
				float t = (float)age / sparkleFrames;
				float flash = sinf(t * 3.14159265f);
				drawZoom *= 1.0f + flash * 0.65f;
				drawX -= glyphWidth[i] * flash * 0.325f;
				drawY += 4.0f * _2X * flash;
				SetAlpha(Min(TRANSPARENCY_MAX, 8 + age * 4));
			}

			if (title[i] >= '0' && title[i] <= '9')
				DrawGoldNum(title[i] - '0', drawX - 4.0f * _2X,
					drawY + 4.0f * _2X * drawZoom,
					LEFT, false, false, false, drawZoom);
			else {
				char glyph[2] = { title[i], 0 };
				DrawGoldAlphaText(drawX, drawY, glyph,
					FONT_GOLD_LARGE, drawZoom, LEFT, false, false);
			}
			SetAlpha(TRANSPARENCY_MAX);
		}

		if (waveBadgeFrame > 0 && waveBadgeFrame < FPS * 10)
			waveBadgeFrame++;
	}



}

void WaveBadgeDrawBeforeBars(void)
{
	if(IsStageRealtime()) {
		// Fifteen connected stops; leave the map/settings controls accessible.
		const int left=12,right=DX-120,top=DY-6,height=44;
		const int current=Max(1,Min(15,robin.waveIdx+1));
		MemRect(left-6,top,right-left+12,height,0x102538);
		const int cy=top-17,step=(right-left)/14;
		MemRect(left,cy+2,step*14,4,0x43566B);
		if(current>1) MemRect(left,cy+2,step*(current-1),4,0x42DCC0);
		for(int stop=1;stop<=15;++stop) {
			const int x=left+(stop-1)*step;
			const bool selected=stop==current;
			const int size=selected?14:10;
			MemRect(x-size/2-2,cy+size/2+2,size+4,size+4,selected?0xFFE080:0x60768B);
			MemRect(x-size/2,cy+size/2,size,size,stop<=current?0x35C8AB:0x182E42);
			if(stop%5==0) DrawCmfDetail(CMF_NPC_HEART,PO_C122_HEART,x,cy-10,RIGHT,.35f,false,false);
			DrawImageNum(stop,x,top-30,NUM_FONT_NORMAL,CENTER,false,false,true,.35f,true);
		}
		return;
	}
	// 보스 난입이 시작되면 기존 일반전투의 nTH WAVE 리본은 더 이상 그리지 않는다.
	if (bossRaidMode || attackSequence == ATTACKSEQUENCE_BOSSRAID)
		return;
	if (!bar[BAR_BOSSHP].active)
		return;

	float zoom = bar[BAR_BOSSHP].frame2 > 0
		? bar[BAR_BOSSHP].zoom2 : bar[BAR_BOSSHP].zoom;
	if(IsStageRealtime()) zoom*=.5f;
	drawingWaveBadgePrepass = true;
	BossHpBarDraw(0, 1, xOffset + bar[BAR_BOSSHP].x,
		bar[BAR_BOSSHP].y, zoom);
	drawingWaveBadgePrepass = false;
}

void MedalBarDraw(int x, int y, long long amount, bool ani, float zoom)
{
	if (ani) {
		MemRect(x - (float)(2 * _2X) * zoom, y + (float)(2 * _2X) * zoom, (float)(MEDALBARWIDTH + 4 * _2X) * zoom, (float)(MEDALBARHEIGHT + 4 * _2X) * zoom, itemColor[frame % 6]);
	}

	if (medalFrame > 0 && medalFrame % 2 == 0 && ani == true)
		DrawIcon(ICON_MEDAL, x, y + (float)(1 * _2X) * zoom, (float)2 * zoom, false, false, false, true);
	else
		DrawIcon(ICON_MEDAL, x + (float)(8 * _2X) * zoom, y - (float)(9 * _2X) * zoom, zoom, false, false, false, true);

	DrawImageNum(amount, x + (float)(TSIZE * 5 + 8 * _2X) * zoom, y - (float)(5 * _2X * 2) * zoom, NUM_FONT_NORMAL, RIGHT, false, false, true, zoom, true);
	if (medalFrame > 0 && ani == true)
		medalFrame--;
}

void PvpEventBarDraw(GAMEEVENT* gEvent, int x, int y, int icon, int count, int max, bool animation, bool questAni, float zoom)
{
	int i, j;

	float w = (float)PVPQUESTBARWIDTH * zoom;
	float h = (float)PVPQUESTBARHEIGHT * zoom;
	float iconZoom = EQUIPZOOM;

	float xPos;
	int moveSpeed = 4 * _2X * 2 / MOTIONDIV;
	long long start, end;

	if (robin.pvpSubQuest == 0) {
		start = count;
		end = max;
	}
	else {
		start = count - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2];

		//end = Max(pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2], max - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2]);
		end = max - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2];

	}

	if (robin.pvpSubQuest >= TOTALPVPSUBQUEST)
		return;

	switch (gEvent->barStatus) {
	case EVENT_BAR_NEW:
		w = 0;

		if (gEvent->barFrame > 0) {
			w = Min((float)PVPQUESTBARWIDTH * zoom, (float)gEvent->barFrame * moveSpeed * zoom);
			gEvent->barFrame++;
		}
		break;
	case EVENT_BAR_ITEMGET:
		w = (float)PVPQUESTBARWIDTH * zoom;
		break;
	case EVENT_BAR_GUAGE_FILL:
		w = (float)PVPQUESTBARWIDTH * zoom;
		gEvent->barFrame++;

		if (gEvent->barFrame > end)
			gEvent->barFrame = end;
		break;
	case EVENT_BAR_REWARDGET:
		w = (float)PVPQUESTBARWIDTH * zoom;
		break;
	case EVENT_BAR_NEXT:
		w = (float)PVPQUESTBARWIDTH * zoom;
		break;
	case EVENT_BAR_CLOSE:
		if (gEvent->barFrame > 0) {
			w = Max(0, (float)PVPQUESTBARWIDTH * zoom - (float)gEvent->barFrame * moveSpeed * zoom);
			gEvent->barFrame++;
		}
		break;
	}

	//일단 x를 이동시키고, 클립으로 오른쪽을 잘라준다.
	x = x + (float)PVPQUESTBARWIDTH * zoom - w;

	if (w <= 0)
		return;

	SetSectionClip(x - (float)(ITEMICONSIZE + 4 * _2X) * zoom * iconZoom, y + (float)(ITEMICONSIZE + 4 * _2X) * zoom, w + (float)ITEMICONSIZE * zoom * 4, h + (float)(ITEMICONSIZE * 2 + 8 * _2X) * zoom, false);

	if (animation)
		MemRect(x - (float)(2 * _2X) * zoom, y + (float)(2 * _2X) * zoom, w + (float)(4 * _2X) * zoom, h + (float)(4 * _2X) * zoom, itemColor[frame % 6]);

	//TEST
	//count = 70;
	//max = 100;
	//여기야
	if ((float)(PVPQUESTBARWIDTH - 12 * _2X) * start / end + gEvent->barFrame < (float)(PVPQUESTBARWIDTH - 12 * _2X) * (start + 1) / end)
		MemRect(x + (float)(6 * _2X) * zoom, y - (float)(7 * _2X) * zoom, (float)((PVPQUESTBARWIDTH - 12 * _2X) * start / end + gEvent->barFrame) * zoom, (float)(PVPQUESTBARHEIGHT - 14 * _2X) * zoom, COLOR_REALYELLOW);
	else
		MemRect(x + (float)(6 * _2X) * zoom, y - (float)(7 * _2X) * zoom, (float)(PVPQUESTBARWIDTH - 12 * _2X) * zoom * start / end, (float)(PVPQUESTBARHEIGHT - 14 * _2X) * zoom, COLOR_REALYELLOW);

	DrawIcon(icon, x + (float)(-ITEMICONSIZE) * zoom * iconZoom, y + (float)(2 * _2X) * zoom * iconZoom, zoom * iconZoom, COLOR_BROWN, animation, true, true);

	j = 0;
	for (i = 0; i < TOTALPVPDETAILREQUEST; i++) {
		if (count >= pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i]) {
			j++;
			break;
		}
	}
#ifdef GUIDELINE
	for (i = 0; i < TOTALPVPDETAILREQUEST; i++) {
		MemRect(x + (float)(6 * _2X) * zoom + (float)(PVPQUESTBARWIDTH - 12 * _2X) * pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i] / max, y - (float)(7 * _2X) * zoom, (float)(1 * _2X) * zoom, (float)(PVPQUESTBARHEIGHT - 14 * _2X) * zoom, COLOR_REALRED);
		DrawImageNum(pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i], x + (float)(6 * _2X) * zoom + (float)(PVPQUESTBARWIDTH - 12 * _2X) * pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i] / max, y - (float)(7 * _2X + PVPQUESTBARHEIGHT) * zoom, NUM_FONT_NORMAL, CENTER, false, false, true, zoom, true);
	}
#endif
	xPos = 0;

	if (curMenu == MENU_PLAY) {
		for (i = 0; i < TOTALPVPDETAILREQUEST; i++) {
			if (robin.pvpSubQuest == 0)
				xPos = (float)(6 * _2X + (PVPQUESTBARWIDTH - 12 * _2X) * (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i]) / (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + 2])) * zoom;
			else
				xPos = (float)(6 * _2X + (PVPQUESTBARWIDTH - 12 * _2X) * (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i] - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2]) / (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + 2] - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2])) * zoom;

			if (i >= robin.pvpDetailQuest) {
				DrawRewardCard(pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 0], pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 1], pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 2], 0, pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 3], x + xPos - (float)REWARDCARDSIZE_X / 2 * zoom * iconZoom * 0.6f, y + (float)8 * _2X * zoom, false, 0.6f * zoom * iconZoom, false, false, true, false, false, true, 0);
				pvpRewardPosition[i][0] = x + xPos + (float)(ITEMICONSIZE / 2) * 0.6f * zoom * iconZoom;
				pvpRewardPosition[i][1] = y - (float)(2 * _2X) * zoom * iconZoom - (float)(ITEMICONSIZE / 2) * zoom * iconZoom;

				//TEST
			}

		}
	}
	else {
		for (i = 0; i < TOTALPVPDETAILREQUEST; i++) {
			if (robin.pvpSubQuest == 0)
				xPos = (float)(6 * _2X + (PVPQUESTBARWIDTH - 12 * _2X) * (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i]) / (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + 2])) * zoom;
			else
				xPos = (float)(6 * _2X + (PVPQUESTBARWIDTH - 12 * _2X) * (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i] - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2]) / (pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + 2] - pvpQuestRequest[robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + (robin.pvpSubQuest - 1) * TOTALPVPDETAILREQUEST + 2])) * zoom;

			if (i >= robin.pvpDetailQuest) {
				DrawRewardCard(pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 0], pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 1], pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 2], 0, pvpQuestReward[(robin.pvpQuest * TOTALPVPSUBQUEST * TOTALPVPDETAILREQUEST + robin.pvpSubQuest * TOTALPVPDETAILREQUEST + i) * PVPQUESTDATASIZE + 3], x + xPos - (float)REWARDCARDSIZE_X / 2 * zoom * iconZoom * 0.6f, y + (float)8 * _2X * zoom, false, 0.6f * zoom * iconZoom, false, false, true, false, false, true, 0);

				pvpRewardPosition[i][0] = x + xPos + (float)(ITEMICONSIZE / 2) * 0.6f * zoom * iconZoom;
				pvpRewardPosition[i][1] = y - (float)(2 * _2X) * zoom * iconZoom - (float)(ITEMICONSIZE / 2) * zoom * iconZoom;

			}
		}
	}

	UnSectionClip(false);

	if (gEvent->barStatus == EVENT_BAR_REWARDGET && gEvent->frame == FPS) {
		//gEvent->
	}
}

void DevilHeartDraw(int x, int y, float zoom)
{

	float defaultAngle;
	float radius = (float)ROULETTERADIUS * zoom;//반경

	//보스전이 첫 터치를 기다리는 동안에는 여기서 판을 시작시키지 않는다.
	//
	//난입 연출이 끝나면 arenaStatus 를 STATUS_READY 로 두고 TAP TO START 를
	//띄운다. 그런데 이 줄이 READY 를 보자마자 PLAY 로 넘겨버려서, 손도 안
	//댔는데 몬스터와 동료가 움직이기 시작했다.
	//
	//시작시키는 것은 BossRaidNotifyControlInput() 하나여야 한다.
	if (curtainFrame == 0 && areaFrame == 0 && GetCardMarkCnt() == maxRouletteCnt
		&& arenaStatus == STATUS_READY && !IsBossRaidWaitingForControl())
		arenaStatus = STATUS_PLAY;

	//defaultAngle = 360 / maxRouletteCnt;
	defaultAngle = 360 / 6;

	switch (attackSequence) {
	default:
		DrawCmfDetail(CMF_NPC_HEART, PO_C122_HEART, x, y, RIGHT, zoom, false, false);
		break;
	}


}

void GoldBarDraw(long long count, int icon, int x, int y, int alpha, float zoom, bool shopPlus)
{
	DrawRoundBar(x + (float)0 * zoom, y, 1.0f, ROUNDBAR_BIG, BARCOLOR_YELLOW, alpha, 0.5f * zoom);
	DrawGoldAmount(count,x+8,(int)(y-10*zoom),(int)((GOLDBARWIDTH-(shopPlus?60:16))*zoom),LEFT);
	if (shopPlus) {
		float plusX = x + (float)(GOLDBARWIDTH - 48) * zoom;
		float plusY = y - 11.0f * zoom;
		float press = GetButtonScale(TOUCH_FUNC_GOTO_GOLD_IAP,
			plusX, plusY, 40.0f * zoom, 40.0f * zoom);
		float size = 40.0f * zoom * press;
		DrawImage(64, 64, 521, 640,
			plusX + (40.0f * zoom - size) / 2,
			plusY - (40.0f * zoom - size) / 2,
			false, false, false, false, false, size / 64.0f,
			sprite[UI_NEW_IMG], UI_NEW_IMG);
	}
}

void BattleCoinBarDraw(long long count, int icon, int x, int y, int alpha, float zoom)
{
	if(icon>=ICON_GOLD && icon<ICON_GOLD+GOLDICONFRAME){DrawGoldAmount(count,x,y,(int)(GOLDBARWIDTH*zoom),RIGHT);return;}
#ifdef NUMTTF
	DrawBigNumTTF(count, x + (float)(GOLDBARWIDTH - 10 * _2X) * zoom, y - (float)(5 * _2X * 2) * zoom, NUM_FONT_NORMAL, RIGHT, false, false, (float)(GOLDBARWIDTH - ITEMICONSIZE - 0 * _2X) * zoom, true, zoom, true);
#else
	DrawGoldNum(count, x, y, CENTER, false, PLUS, true, zoom);
#endif
}

void ExpBarWideDraw(int lv, long long count, int x, int y, float zoom)
{
	//count = 10;
	//count = 33960000;

	MemRect(x + (float)(ITEMICONSIZE * 1.5f + 2 * _2X + 6 * _2X) * zoom, y - (float)(7 * _2X) * zoom, Min((float)(CROWNBARWIDTH - 1.5f * ITEMICONSIZE - 28 * _2X) * zoom, (float)(CROWNBARWIDTH_WIDE - 1.5f * ITEMICONSIZE - 28 * _2X) * ((float)(count - NextExp(lv - 1)) / (float)(NextExp(lv) - NextExp(lv - 1))) * zoom), (float)(CROWNBARHEIGHT - 14 * _2X) * zoom, COLOR_REALYELLOW);

	memset(&tempStr, 0, sizeof(tempStr));
	sprintf(tempStr, "%ld / %ld", (long)(count - NextExp(lv - 1)), (long)(NextExp(lv) - NextExp(lv - 1)));
	//sprintf(tempStr, "%ld / %ld", 80, 100);
	CenterTextStr(tempStr, x + (float)(CROWNBARWIDTH_WIDE / 2 + 1.5f * ITEMICONSIZE - 24 * _2X) * zoom, y - (float)(4 * _2X + 6 * _2X) * zoom, zoom);

	DrawStarNum(ICON_CROWN, lv + 1, x + (float)2 * _2X * zoom, y - (float)4 * _2X * zoom, 1.5f * zoom);
	DrawLevelUpCard(levelUpReward[lv], lv, false, x + (float)(CROWNBARWIDTH_WIDE + 1.5f * ITEMICONSIZE - 4 * _2X - 48 * _2X) * zoom, y - (float)(0 * _2X) * zoom, 0.4f * zoom);
}

void HeartBarDraw(int count, int max, int x, int y, int alpha, float zoom)
{
	DrawRoundBar(x, y, (float)Min(count, max) / max, ROUNDBAR_BIG, BARCOLOR_YELLOW, alpha, 0.5f * zoom);

	DrawIcon(ICON_HEART, x + (float)0 * _2X * zoom, y - (float)0 * _2X * zoom, 1.0f * zoom, COLOR_WHITE, false, false, 3.0f);
#ifdef NUMTTF
	DrawBigNumTTF(count, x + (float)(GOLDBARWIDTH - 10 * _2X) * zoom, y - (float)(5 * _2X * 2) * zoom, NUM_FONT_NORMAL, RIGHT, false, false, (float)(GOLDBARWIDTH - ITEMICONSIZE - 0 * _2X) * zoom, true, zoom, true);
#else
	SetFontColor(COLOR_WHITE);
	DrawSlashNum(count, max, x + (float)(HEARTBARWIDTH / 2 + 2 * _2X) * zoom, y - (float)(10 * _2X) * zoom, HEARTBARWIDTH, 1.2f * zoom);
	SetFontColor(false);
#endif
}

//보스전 하트바.
//
//일반 하트바와 같은 그림을 쓴다. 다른 것은 셋뿐이다.
//
//    - 분모가 GetInitHeart() 가 아니라 보스 체력에서 나온다
//    - 1000 을 넘을 수 있어 long long 으로 받는다
//    - 조금 크게 그린다(BOSSHEARTBARZOOM)
//
//HeartBarDraw() 를 고치면 여기도 같이 고쳐야 한다. 두 벌로 두는 것은
//일반 하트바의 자릿수와 분모 규칙을 건드리지 않기 위해서다.
void BossHeartBarDraw(long long count, long long max, int x, int y, int alpha,
	float zoom)
{
	if (max <= 0)
		max = 1;

	DrawRoundBar(x, y, (float)Min(count, max) / (float)max, ROUNDBAR_BIG,
		BARCOLOR_RED, alpha, 0.5f * zoom);

	DrawIcon(ICON_HEART, x, y, 1.0f * zoom, COLOR_WHITE, false, false, 3.0f);

	SetFontColor(COLOR_WHITE);
	DrawSlashNum((int)count, (int)max,
		x + (float)(HEARTBARWIDTH / 2 + 2 * _2X) * zoom,
		y - (float)(10 * _2X) * zoom, HEARTBARWIDTH, 1.2f * zoom);
	SetFontColor(false);
}

void ExpBarDraw(int lv, long long count, int x, int y, int alpha, float zoom)
{
	DrawRoundBar(x + (float)0 * zoom, y, ((float)(count - NextExp(lv - 1)) / (float)(NextExp(lv) - NextExp(lv - 1))), ROUNDBAR_SMALL, BARCOLOR_PURPLE, alpha, 0.5f * zoom);
#ifdef NUMTTF
	DrawBigNumTTF(count, x + (float)(GOLDBARWIDTH - 10 * _2X) * zoom, y - (float)(5 * _2X * 2) * zoom, NUM_FONT_NORMAL, RIGHT, false, false, (float)(GOLDBARWIDTH - ITEMICONSIZE - 0 * _2X) * zoom, true, zoom, true);
#else
	DrawNum2AutoSpaceing(count, x + (float)(CROWNBARWIDTH - 7 * _2X) * zoom, y - (float)(10 * _2X) * zoom, RIGHT, false, false, (float)(CROWNBARWIDTH - ITEMICONSIZE * 1.2f - 13 * _2X) * zoom, true, NUM2ZOOM * 1.2f * zoom, true, true);
#endif

	DrawStarNum(ICON_CROWN, lv + 1, x + (float)6 * _2X * zoom, y - (float)6 * _2X * zoom, 1.2f * zoom);

}

void ShieldBarDraw(long long count, long long max, int x, int y, float zoom, int hpColor)
{
	long long val;
	val = (float)(SIMPLEHPBARWIDTH)*zoom * count / max;

	MemRect(xOffset + x + (float)shakePosX[effect.hpShake] * zoom, y + (float)shakePosY[effect.hpShake] * zoom, (float)(SIMPLEHPBARWIDTH + 2 * _2X) * zoom, (float)(SIMPLEHPBARHEIGHT + 2 * _2X) * zoom, COLOR_NAVY);
	MemRect(xOffset + x + (float)(1 * _2X + shakePosX[effect.hpShake]) * zoom, y + (float)(-1 * _2X + shakePosY[effect.hpShake]) * zoom, val, (float)(SIMPLEHPBARHEIGHT)*zoom, hpColor);
	CenterText(TEXT_SHIELD, xOffset + x + (float)(SIMPLEHPBARWIDTH / 2 + shakePosX[effect.hpShake]) * zoom, y + (float)(shakePosY[effect.hpShake] + 12 * _2X) * zoom, zoom);

	//상태이상이 걸려
	if (effect.hpShake) {
		effect.hpShake++;

		if (effect.hpShake == 5) {
			effect.hpShake = 0;
		}
	}
}

void SimpleHpBarDraw(long long count, long long max, int x, int y, float zoom, int hpColor)
{
	long long val;
	val = (float)(SIMPLEHPBARWIDTH)*zoom * count / max;

	MemRect(x + (float)shakePosX[effect.hpShake] * zoom, y + (float)shakePosY[effect.hpShake] * zoom, (float)(SIMPLEHPBARWIDTH + 2 * _2X) * zoom, (float)(SIMPLEHPBARHEIGHT + 2 * _2X) * zoom, COLOR_NAVY);
	MemRect(x + (float)(1 * _2X + shakePosX[effect.hpShake]) * zoom, y + (float)(-1 * _2X + shakePosY[effect.hpShake]) * zoom, val, (float)(SIMPLEHPBARHEIGHT)*zoom, hpColor);
	DrawNum2AutoSpaceing(count, x + (float)SIMPLEHPBARWIDTH * zoom / 2, y + (float)shakePosY[effect.hpShake] * zoom + (float)-(SIMPLEHPBARHEIGHT + 3 * _2X) * zoom, CENTER, 0, false, (float)HPBARWIDTH * zoom, true, NUM2ZOOM * 0.9f * zoom, false, true);

	//상태이상이 걸려
	if (effect.hpShake) {
		effect.hpShake++;

		if (effect.hpShake == 5) {
			effect.hpShake = 0;
		}
	}
}

void HpBarDraw(int type, long long count, long long max, int x, int y, float zoom)
{
	long long val;
	int obj = ENEMY + GetEnemyBarIdx(ENEMY);

	val = (float)(HPBARWIDTH - 4 * _2X) * zoom * count / max;

	if (type <= MAXX) {
		DrawFrame(xOffset + x + (float)26 * _2X * zoom + (float)shakePosX[effect.hpShake] * zoom, y - (float)(1 * _2X + shakePosY[effect.hpShake]) * zoom, (float)HPBARWIDTH * zoom, (float)(HPBARHEIGHT)*zoom, FRAME_SHOPBALLOON);
		MemRect(xOffset + x + (float)26 * _2X * zoom + (float)(1 * _2X + shakePosX[effect.hpShake]) * zoom, y + (float)(-3 * _2X + shakePosY[effect.hpShake]) * zoom, val, (float)(HPBARHEIGHT - 4 * _2X) * zoom, 0x33FF00);

		DrawBigNum(count, xOffset + x + (float)26 * _2X * zoom + (float)(HPBARWIDTH + shakePosX[effect.hpShake] - 4 * _2X) * zoom, y + (float)(-3 * _2X + shakePosY[effect.hpShake]) * zoom, NUM_FONT_NORMAL, RIGHT, 0, count >= 0 ? false : MINUS, (float)(HPBARWIDTH - ITEMICONSIZE) * zoom, true, zoom, false);

		EnemyProfileDraw(xOffset + x, y + (float)0 * _2X * zoom, type, false, false, 0.8f * zoom);
	}
	else {
		DrawFrame(xOffset + x + (float)shakePosX[effect.hpShake] * zoom, y - (float)(1 * _2X + shakePosY[effect.hpShake]) * zoom, (float)HPBARWIDTH * zoom, (float)(HPBARHEIGHT)*zoom, FRAME_SHOPBALLOON);
		MemRect(xOffset + x + (float)(2 * _2X + shakePosX[effect.hpShake]) * zoom, y + (float)(-3 * _2X + shakePosY[effect.hpShake]) * zoom, val, (float)(HPBARHEIGHT - 4 * _2X) * zoom, COLOR_VERYRED);

		DrawBigNum(count, xOffset + x + (float)4 * _2X * zoom + (float)(shakePosX[effect.hpShake]) * zoom, y + (float)(-3 * _2X + shakePosY[effect.hpShake]) * zoom, NUM_FONT_NORMAL, LEFT, 0, count >= 0 ? false : MINUS, (float)(HPBARWIDTH - ITEMICONSIZE) * zoom, true, zoom, false);

		EnemyProfileDraw(xOffset + x + (float)(HPBARWIDTH - 4 * _2X) * zoom, y + (float)0 * _2X * zoom, type, false, false, 0.8f * zoom);
	}

	if (effect.hpShake) {
		effect.hpShake++;

		if (effect.hpShake == 5) {
			effect.hpShake = 0;
		}
	}
}

// ============================================================================
// Day 표시 함수 - 강조된 Day 카운터
// ============================================================================
//성 구매유도 배지. DayBarDraw() 의 보스 배지와 같은 차림이다.
void CastlePromoDraw(int x, int y, float zoom)
{
	//숨쉬듯 커졌다 작아진다. 보스 배지와 같은 숨결이다.
	const float emphasisScale = (1.0f + sinf(frame * CASTLEPROMO_SPEED)
		* CASTLEPROMO_PULSE) * zoom;

	//뒤에 도는 금빛 소용돌이. 배지가 배경에 묻히지 않게 한다.
	DrawNeutral(OBJ_CYCLON0 + frame / 4 % 10, x, y + (float)20 * zoom, 0,
		emphasisScale * 2.0f);

	//성 그림은 하단 메뉴에서 쓰던 그 칸이다. 자리만 옮겼지 그림은 같아야
	//사용자가 같은 것으로 알아본다.
	DrawBarIcon(BAR_CASTLE, x - (float)(MAINMENU_X / 2) * emphasisScale * 2.0f,
		y + (float)(MAINMENU_Y / 2) * emphasisScale * 2.0f,
		emphasisScale * 2.0f);

	DrawGoldAlpha(x, y + (float)132 * zoom, ALPHA_CASTLE, FONT_GOLD_LARGE,
		zoom, CENTER, false, false);

	//터치영역은 보스 배지와 같은 크기로 잡는다.
	SetRectPoint(x - (float)(32 * _2X) * zoom / 0.5f,
		y + (float)(40 * _2X) * zoom / 0.5f,
		(float)(64 * _2X) * zoom / 0.5f,
		(float)(64 * _2X) * zoom / 0.5f,
		TOUCH_FUNC_CASTLE_PROMO);
}

void DayBarDraw(int day, int x, int y, float zoom)
{
	float emphasisScale = (1.0f + sinf(frame * 0.05f) * 0.05f) * zoom;
	//emphasisScale = 1.3f * zoom;

	DrawNeutral(OBJ_BLACKHOLE0 + Abs(15 - frame) % 15, x, y + (float)20 * zoom, 0, emphasisScale * 2.0f);

	//입장창과 같은 값을 봐야 한다. 세 번 부르지 않도록 한 번만 받아둔다.
	const int bossType = GetStageBossFace();

	DrawCmfDetailShadow(enemyData[bossType * ENEMYDATASIZE + ENEMYDATA_CMF], crewPos[bossType * 5 + 0] + (frame / 4 % crewPos[bossType * 5 + 1]), x, y, LEFT, emphasisScale);

	//---- Day 2 처럼 적는다 ----
	//
	//day 는 이제 남은 밀리초가 아니라 며칠째인가(1 ~ 3)다. 시계를
	//지운 것은 판을 깨는 것 말고는 날이 가지 않기 때문이다 - 볼 시간이
	//없는데 시계를 두면 멈춘 시계로 보인다.
	//
	//글자와 수를 쌓는 자리는 WaveBarDraw 와 똑같이 잡았다. 두 배지가
	//나란히 서므로 글줄이 어긋나면 눈에 띈다.
	DrawGoldAlpha(x, y + (float)132 * zoom, ALPHA_DAY, FONT_GOLD_LARGE, zoom, CENTER, false, false);
	DrawGoldNum(day, x, y + (float)108 * zoom, CENTER, false, false, false, 0.5f * zoom);
}

// ============================================================================
// Life(수명) 표시 함수 - 하트 아이콘
// ============================================================================
void WaveBarDraw(int life, int maxLife, int x, int y, float zoom)
{
	float emphasisScale = (1.0f + sinf(frame * 0.05f) * 0.05f) * zoom;
	//emphasisScale = 1.3f * zoom;

	//y = STATUSWIN_Y + (rh - 4) * TSIZE - ao[ROBIN].ny - ry;

	DrawNeutral(OBJ_WORMHOLE0 + Abs(3 - frame) % 3, x, y + (float)20 * zoom, 0, emphasisScale * 2.0f);

	DrawCmfDetailShadow(enemyData[wave[robin.waveIdx * WAVEDATASIZE * MAXWAVEENEMY + robin.curWaveIdx * WAVEDATASIZE + 0] * ENEMYDATASIZE + ENEMYDATA_CMF], crewPos[wave[robin.waveIdx * WAVEDATASIZE * MAXWAVEENEMY + robin.curWaveIdx * WAVEDATASIZE + 0] * 5 + 0] + (frame / 4 % crewPos[wave[robin.waveIdx * WAVEDATASIZE * MAXWAVEENEMY + robin.curWaveIdx * WAVEDATASIZE + 0] * 5 + 1]), x, y, LEFT, emphasisScale);
	
	DrawGoldAlpha(x, y + (float)132 * zoom, ALPHA_STAGE, FONT_GOLD_LARGE, zoom, CENTER, false, false);
	DrawGoldNum(robin.curWaveIdx + 1, x, y + (float)108 * zoom, CENTER, false, false, false, 0.5f * zoom);

}
