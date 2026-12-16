#include "Core.h"
#include "AdaptiveLayout.h"
#include "TitleLobbyMotion.h"
#include "Func.h"
#include "Data.h"
#include "Text.h"
#include <unordered_map>
#include "PixelTextStyle.h"
#include <array>
#include <sstream>
#include "GameLocalization.inc"

namespace {
std::unordered_map<std::string,int> firstFontLabel;
int indexedFontLabels=0;
bool pixelUiText=false;
static int tutorialOutlineColor=0,tutorialOutlineWidth=0;
int fittedWidth=0,fittedHeight=0;
std::vector<std::vector<int>> lastGlyphColors;
std::string framedOriginalText;
int framedWidth=0,framedLines=0;
float framedZoom=1;
char framedColor=0;
bool framedInitialized=false;
}
TutorialTextOutlineScope::TutorialTextOutlineScope(int color,int width):previousColor(tutorialOutlineColor),previousWidth(tutorialOutlineWidth){tutorialOutlineColor=color;tutorialOutlineWidth=width;}
TutorialTextOutlineScope::~TutorialTextOutlineScope(){tutorialOutlineColor=previousColor;tutorialOutlineWidth=previousWidth;}

// Text Handling

//한 글자가 차지하는 바이트 수(1~4).
//UTF-8 시퀀스를 먼저 인식하고, 아니면 CP949 2바이트로 본다.
//소스가 전부 UTF-8로 넘어가면 CP949 분기는 죽는다.
int CharByteLen(const char* s)
{
	unsigned char c0 = (unsigned char)s[0];

	if (c0 < 0x80)
		return 1;

	if ((c0 & 0xE0) == 0xC0 && ((unsigned char)s[1] & 0xC0) == 0x80)
		return 2;

	if ((c0 & 0xF0) == 0xE0 && ((unsigned char)s[1] & 0xC0) == 0x80
		&& ((unsigned char)s[2] & 0xC0) == 0x80)
		return 3;

	if ((c0 & 0xF8) == 0xF0 && ((unsigned char)s[1] & 0xC0) == 0x80
		&& ((unsigned char)s[2] & 0xC0) == 0x80 && ((unsigned char)s[3] & 0xC0) == 0x80)
		return 4;

	//CP949 2바이트
	if (c0 >= 0x81 && s[1])
		return 2;

	return 1;
}

//첫 바이트 외에 더 차지하는 바이트 수. wide 누산기에 더해 쓴다.
int CharExtraBytes(const char* s)
{
	return CharByteLen(s) - 1;
}

int StringLength(const char* str)
{
	int i, rtn = 0, byte_len = strlen(str);

	for (i = 0; i < byte_len; i += CharByteLen(str + i))
		rtn++;

	return rtn;
}

float StringWidthTTF(const char* str, float zoom)
{
	Size textSize;
	float width;

	const std::string localized=GameLocalization::render(str);str=localized.c_str();
	fontLabelWidth = Label::createWithTTF(str, GameLocalization::font(str), FONT_HEIGHT + 1 * _2X);
	textSize = fontLabelWidth->getContentSize();
	width = textSize.width;
	//fontLabelWidth->release();
	return width;
}
//문자열의 길이 리턴
float StringWidth(const char* str, float zoom)
{
	const std::string localized=GameLocalization::render(str);str=localized.c_str();
	int i, len, rtn = 0, byte_len = strlen(str);

	for (i = 0; i < byte_len; i += len) {
		len = CharByteLen(str + i);

		if (len > 1)
			rtn += NEXT_FONT_WIDTH;
		else if (str[i] == '@')
			;	//개행표시는 폭을 차지하지 않는다
		else if (str[i] == '|')
			len = 2;	//색상코드 '|' + 색상문자
		else
			rtn += NEXT_ALPHAFONT_WIDTH;
	}

	return (float)(rtn + 2 * _2X) * zoom;
}

//서브문자열의 길이 리턴
float SubstringWidth(const char* str, int offset, int length, float zoom)
{
	int i, len, byte_len, rtn = 0;
	int start = 0, end;

	//offset은 글자수다. 그만큼 지나간 바이트 위치를 구한다.
	for (i = 0; i < offset && str[start]; i++)
		start += CharByteLen(str + start);

	byte_len = Min(offset + length, StringLength(str));

	for (i = offset, end = start; i < byte_len && str[end]; i++) {
		len = CharByteLen(str + end);

		if (len > 1) {
			rtn += NEXT_FONT_WIDTH;
			end += len;
		}
		else if (str[end] == '|') {
			end += 2;	//색상코드 '|' + 색상문자
			i++;
		}
		else {
			rtn += NEXT_ALPHAFONT_WIDTH;
			end++;
		}
	}

	return (float)(rtn + 2 * _2X) * zoom;
}

void ResetLabel()
{
	int i;
    firstFontLabel.clear();indexedFontLabels=0;lastGlyphColors.clear();

	curFontLabelCnt = 0;

	for (i = 0; i < totalFontLabelCnt; i++) {
		if(curScene&&fontLabel[i]->getParent()==curScene)curScene->removeChild(fontLabel[i]);
		fontLabel[i]->release();
	}
	totalFontLabelCnt = 0;


	memset(&fontLabelIndex, -1, sizeof(fontLabelIndex));
	memset(&fontLabelMotherIndex, -1, sizeof(fontLabelMotherIndex));
	memset(&sameFontLabelMax, 0, sizeof(sameFontLabelMax));
	memset(&sameFontLabelCur, 0, sizeof(sameFontLabelCur));
	memset(&sameFontLabelArr, 0, sizeof(sameFontLabelArr));
	memset(&curFontLabelArr, 0, sizeof(curFontLabelArr));

}

void BeginFontLabelFrame()
{
    // Changing health/timers must not retain every historical string until
    // fixed lookup arrays overflow. The previous frame has finished rendering;
    // never recycle labels while this frame still has queued render commands.
    if(totalFontLabelCnt>=2048)ResetLabel();
}

void EraiseColorFont(const char* str)
{
	int i;
	int length = strlen(str);
	int offset = 0;
	int cursor = 0;

	//글자마다의 색을 현재 폰트 색으로 채운다.
	//memset은 바이트 단위라 int 배열에 색을 넣을 수 없다. 0x3E3C39를 넣으면
	//낮은 바이트 0x39만 네 번 깔려 0x393939, 즉 회색이 된다. 그래서 지금까지
	//R/G/B가 같은 색(흰색, 검정)만 제대로 나오고 나머지는 전부 회색이었다.
	for (i = 0; i < (int)(sizeof(bmFontColor) / sizeof(bmFontColor[0])); i++)
		bmFontColor[i] = fontColor;
	//색상기호나 줄바꿈 기호를 짤라내고 남은 텍스트가 담길 공간
	memset(&labelStr, 0, sizeof(labelStr));

	//문자열의 길이
	for (i = 0; i < length; i++, offset++) {
		//ASCII 문자면
		if (str[offset] >= 0 && str[offset] <= 127) {

			//���� '|'�� ��������
			if (fontInfo[str[offset]] == 127) {
				//'|' ���� ������ ���ĺ��� �������� ��Ʈ���� ���ϰ�
				ParseText(str[offset + 1]);

				//'|'�� ���ĺ��� �����Ѵ�.
				offset++;
				i++;
			}
			else {
				if (cursor + 1 >= (int)sizeof(labelStr))
					break;

				//각 글자마다 폰트색상을 정해준다.
				bmFontColor[cursor] = fontColor;

				labelStr[cursor] = str[offset];
				cursor++;
			}

		}
		//한글이면 (UTF-8은 2~4바이트)
		else {
			int len = CharByteLen(str + offset), j;

			if (cursor + len >= (int)sizeof(labelStr))
				break;

			for (j = 0; j < len; j++) {
				bmFontColor[cursor + j] = fontColor;
				labelStr[cursor + j] = str[offset + j];
			}

			cursor += len;

			offset += len - 1;
			i += len - 1;
		}
	}

}

//처음 같은 문자열을 가진 라벨 인덱스를 리턴
int GetSameStringIndex(const char* str)
{

	//�ϴ� �ؽ�Ʈ�� labelStr���ٰ� �ְ� ��Ʈ�����·� �ٲ� ������
	memset(&labelStr2, 0, sizeof(labelStr2));
	TextToString(labelStr, strlen(labelStr), (char*)&labelStr2);

	//�ش� �ؽ�Ʈ�� ���ؼ� ���� �ؽ�Ʈ�� �ִ��� ����
    // Index newly allocated labels once; repeated hits do not scan all past damage values.
    if(indexedFontLabels>totalFontLabelCnt){firstFontLabel.clear();indexedFontLabels=0;}
    for(;indexedFontLabels<totalFontLabelCnt;++indexedFontLabels)
        firstFontLabel.emplace(fontLabel[indexedFontLabels]->getString(),indexedFontLabels);
    const auto found=firstFontLabel.find(labelStr2);
    return found==firstFontLabel.end()?totalFontLabelCnt:found->second;
}


//���� ��ε��Ǿ� �ִ°� �����ؼ� ��� �ε����� ��� �Ǵ��� 
int GetFontLabelIndex(const char* str)
{
	int i;
	int index;
	int j = 0;

	//처음 같은 문자열을 가진 라벨 인덱스를 리턴
	index = GetSameStringIndex(str);
	if(index<0||index>=MAXFONTLABELCNT){getFontLabelIdx=-1;return -1;}
	if(sameFontLabelCur[index]<sameFontLabelMax[index] && sameFontLabelCur[index]<100){
		getFontLabelIdx=sameFontLabelArr[index][sameFontLabelCur[index]++];
		return getFontLabelIdx;
	}

	if (sameFontLabelCur[index] < sameFontLabelMax[index]) {
		for (i = 0; i < totalFontLabelCnt; i++) {
			//fontLabelIndex는 몇번 라벨의 값을 가졌는지 그 몇번을 저장한다.
			if (fontLabelMotherIndex[i] == index) {
				j++;
				if (j > sameFontLabelCur[index]) {
					if (i < totalFontLabelCnt) {
						if(sameFontLabelCur[index]<100)sameFontLabelArr[index][sameFontLabelCur[index]] = i;
						sameFontLabelCur[index]++;
						getFontLabelIdx = i;
						return i;
					}
					else {
						getFontLabelIdx = totalFontLabelCnt;
						return totalFontLabelCnt;
					}
				}
			}
		}
	}
	else {
		getFontLabelIdx = totalFontLabelCnt;
		return totalFontLabelCnt;
	}
	return false;
}

void LoadFontLabelFromText(const char* str)
{
	if(curFontLabelCnt>=MAXFONTLABELCNT){getFontLabelIdx=-1;return;}
	int length = strlen(str);
	int fontIdx;

	fontIdx = GetSameStringIndex(str);
	getFontLabelIdx = GetFontLabelIndex(str);
	if(getFontLabelIdx<0)return;


	if (getFontLabelIdx == totalFontLabelCnt) {
		if(totalFontLabelCnt>=MAXFONTLABELCNT){getFontLabelIdx=-1;return;}

		//str으로 변환할 char 배열을 labelStr2로 하고 초기화한다.
		memset(&labelStr2, 0, sizeof(labelStr2));
		//str으로 변환할 char 배열을 labelStr2로 하고 초기화한다.
		TextToString((char*)&labelStr, strlen(labelStr), (char*)&labelStr2);

		fontLabel[getFontLabelIdx] = Label::createWithTTF(labelStr2, GameLocalization::font(labelStr2), FONT_HEIGHT + 1 * _2X);
		fontLabel[getFontLabelIdx]->retain();
		fontLabelIndex[getFontLabelIdx] = getFontLabelIdx;
		fontLabelMotherIndex[getFontLabelIdx] = fontIdx;

		if(sameFontLabelCur[fontIdx]<100)sameFontLabelArr[fontIdx][sameFontLabelCur[fontIdx]] = totalFontLabelCnt;
		sameFontLabelCur[fontIdx]++;
		sameFontLabelMax[fontIdx]++;

		curFontLabelArr[curFontLabelCnt] = getFontLabelIdx;
		curFontLabelCnt++;

		totalFontLabelCnt++;
	}
	else {

		curFontLabelArr[curFontLabelCnt] = getFontLabelIdx;
		curFontLabelCnt++;
	}

	const char* wantedFont=GameLocalization::font(labelStr2);
	auto fontConfig=fontLabel[getFontLabelIdx]->getTTFConfig();
	if(fontConfig.fontFilePath!=wantedFont){fontConfig.fontFilePath=wantedFont;fontLabel[getFontLabelIdx]->setTTFConfig(fontConfig);}
	const int opacity=(int)(m_lgrpAlpha * EMPTY / 32);
	if(fontLabel[getFontLabelIdx]->getOpacity()!=opacity)fontLabel[getFontLabelIdx]->setOpacity(opacity);
	fontLabel[getFontLabelIdx]->setRotation(0);
}


float DrawTextStrSystem(const char* str, int x, int y, float zoom, int align, bool bold)
{
	// The retro font deliberately has a small symbol set. Use readable ASCII
	// equivalents instead of missing-glyph squares in navigation and comparisons.
	std::string safe=GameLocalization::render(str);
	static const char* symbols[]={u8"→",u8"←",u8"›",u8"‹",u8"★",u8"☆",u8"✓",u8"−"};
	static const char* replacements[]={">","<",">","<","*","*","+","-"};
	for(int n=0;n<8;++n){size_t at=0;while((at=safe.find(symbols[n],at))!=std::string::npos){safe.replace(at,strlen(symbols[n]),replacements[n]);at+=strlen(replacements[n]);}}
	str=safe.c_str();
	// The readable floor is the small UI role, not the popup title size.
	zoom = Max(zoom, UiMinimumTextZoom());

	int i, len;
	int length;
	int offset = 0;
	float w = StringWidth(str, zoom);
	float h = FONT_HEIGHT * zoom;
	int fontColorBack = fontColor;
	Size textSize;

	//타격 줌. 월드 안에서 찍히는 글자(데미지 숫자 등)도 같이 커져야 한다.
	//w/h는 클리핑 판정에만 쓰이므로 같이 늘려 준다.
	if (HitZoomOn()) {
		HitZoomPoint(&x, &y);
		zoom *= hitZoom;
		w *= hitZoom;
		h *= hitZoom;
	}

#ifdef CLIPPING
	if (x + w < clipX || x > clipX2 || y > clipY || y < clipY2)
		return false;
#endif

	//y += 2 * zoom * _2X;

	cocos2d::Label* src;

	EraiseColorFont(str);

	LoadFontLabelFromText(labelStr);
	if(getFontLabelIdx<0)return 0;
	src = fontLabel[getFontLabelIdx];
	const int outlineBefore=src->getTTFConfig().outlineSize;
	if(tutorialOutlineWidth>0)src->enableOutline(Color4B((tutorialOutlineColor>>16)&255,(tutorialOutlineColor>>8)&255,tutorialOutlineColor&255,255),tutorialOutlineWidth);
	else if(outlineBefore)src->disableEffect(cocos2d::LabelEffect::OUTLINE);
	length = strlen(labelStr);
	textSize = src->getContentSize();
	// A bounded caption may shrink below the general UI floor. Fit the actual
	// selected font, not the legacy fixed-width estimate, preserving both axes.
	if(fittedWidth>0)zoom=Min(zoom,fittedWidth/Max(1.f,textSize.width));
	if(fittedHeight>0)zoom=Min(zoom,fittedHeight/Max(1.f,textSize.height));

	switch (align) {
	case LEFT:
		src->setAnchorPoint(Vec2(0, 1.0f));
		break;
	case CENTER:
		src->setAnchorPoint(Vec2(0.5f, 1.0f));
		break;
	case RIGHT:
		src->setAnchorPoint(Vec2(1.0f, 1.0f));
		break;
	}
	const int ink=fontColor==PixelTextStyle::Dark?PixelTextStyle::Dark:PixelTextStyle::Light;
	for(int n=0;n<length;++n)bmFontColor[n]=ink;
	const Color3B textColor((ink >> 16) & 0xFF, (ink >> 8) & 0xFF, ink & 0xFF);
	const bool parentColorChanged=src->getColor()!=textColor;
	if(parentColorChanged)src->setColor(textColor);
	src->setScale(zoom * 1.0f, zoom * 1.0f);
	//src->setScale(zoom * 1.0f, zoom * 1.0f);
	src->setPosition(Vec2(x, y));

	//src->setVisible(true);

	//if (grayScale)
	//	src->setGLProgram(GLProgramCache::getInstance()->getGLProgram("grayscale"));



	//bmFontColor[]는 바이트 첨자, getLetter()는 글자 첨자다.
	//글자 단위로 전진하면서 둘을 맞춘다.
	// Pooled labels retain their glyph colors. Do not traverse and dirty every
	// letter of unchanged captions on every frame; inline color changes still
	// compare the exact per-byte color sequence and run the original update.
	if(lastGlyphColors.size()<=(size_t)getFontLabelIdx)lastGlyphColors.resize(getFontLabelIdx+1);
	auto& previousColors=lastGlyphColors[getFontLabelIdx];
	const bool colorsChanged=parentColorChanged||outlineBefore!=src->getTTFConfig().outlineSize||previousColors.size()!=(size_t)length
		||!std::equal(previousColors.begin(),previousColors.end(),bmFontColor);
	for (i = 0; colorsChanged && i < length; i += len) {
		cocos2d::Sprite* letter;

		len = CharByteLen(labelStr + i);

		//공백은 Label이 letter를 만들지 않는다
		if (len == 1 && labelStr[i] == 32) {
			offset++;
			continue;
		}

		letter = fontLabel[getFontLabelIdx]->getLetter(offset);

		if (letter)
			letter->setColor(Color3B((bmFontColor[i] >> 16) & 0xFF, (bmFontColor[i] >> 8) & 0xFF, bmFontColor[i] & 0xFF));

		//글자 조각은 처음 만들 때의 라벨 투명도를 제 값으로 굳힌다. 흐려지며 나타나는
		//창에서 처음 만들면 다 나타난 뒤에도 글자가 흐리게(또는 안 보이게) 남는다.
		if (letter && letter->getOpacity() != 255) {
			letter->setOpacity(255);
			letter->updateDisplayedOpacity(src->getDisplayedOpacity());
		}

		offset++;
	}
	if(colorsChanged)previousColors.assign(bmFontColor,bmFontColor+length);

	//AfterSpriting() �� ���� �Ծ�: ���� Ÿ���� ���� ������ �� Ÿ�ٿ� �ٷ� ����ϰ�,
	//������ ���� ���̴� ���Ž� ��θ� ����.
	if (gRenderTarget) {
		//Label �� 3���� visit �����ε尡 0���� Node::visit() �� �����Ƿ� Node* �� �޾� ȣ���Ѵ�.
		cocos2d::Node* node = src;
		const auto scenePosition=node->getPosition();node->setPosition(scenePosition+cocos2d::Vec2(uiSceneMotionX,uiSceneMotionY));
		AdaptiveUi::visit(node);node->setPosition(scenePosition);
	}
	else
		curScene->addChild(src);

	glBlendEquation(GL_FUNC_ADD);

	SetFontColor(fontColorBack);

	return textSize.width;
}

void DrawText(int index, int x, int y, float zoom)
{
#ifdef TTFFONT
	DrawTextStrSystem(textId[index], x, y, zoom, LEFT, true);
#else
	DrawTextStr(TEXTPTR(index), x, y, zoom);
#endif
}

void DrawTextSolid(int index, int x, int y, float zoom)
{
#ifdef TTFFONT
	DrawTextStrSystem(textId[index], x, y, zoom, LEFT, false);
#else

#endif
}

void DrawTextStr(const char* str, int x, int y, float zoom)
{
	DrawTextStrSystem(str, x, y, zoom, LEFT, true);

}

void DrawSubText(const char* src, int offset, int length, int x, int y, float zoom)
{
	int i, byte_len;
	int start = 0, end;
	char subtext[200];

	memset(subtext, 0, 200);

	//offset, length는 글자수다. 해당하는 바이트 구간을 구한다.
	for (i = 0; i < offset && src[start]; i++)
		start += CharByteLen(src + start);

	byte_len = Min(offset + length, StringLength(src));

	for (i = offset, end = start; i < byte_len && src[end]; i++)
		end += CharByteLen(src + end);

	strncpy(subtext, src + start, Min(end - start, (int)sizeof(subtext) - 1));
#ifdef TTFFONT
	DrawTextStrSystem(subtext, x, y, zoom, LEFT, true);
#else
	DrawCharsZoom(subtext, 0, strlen(subtext), x, y, zoom);
#endif
}

void DrawSubTextSolid(const char* src, int offset, int length, int x, int y, float zoom)
{
	int i, byte_len;
	int start = 0, end;
	char subtext[100];

	memset(subtext, 0, 100);

	//offset, length는 글자수다. 해당하는 바이트 구간을 구한다.
	for (i = 0; i < offset && src[start]; i++)
		start += CharByteLen(src + start);

	byte_len = Min(offset + length, StringLength(src));

	for (i = offset, end = start; i < byte_len && src[end]; i++)
		end += CharByteLen(src + end);

	strncpy(subtext, src + start, Min(end - start, (int)sizeof(subtext) - 1));
#ifdef TTFFONT
	DrawTextStrSystem(subtext, x, y, zoom, LEFT, false);
#else
	DrawCharsSolid(subtext, 0, strlen(subtext), x, y);
#endif
}

float CenterText(int index, int x, int y, float zoom)
{
	float rtn;

	rtn = StringWidth(TEXTPTR(index), zoom);
#ifdef TTFFONT
	DrawTextStrSystem(TEXTPTR(index), x, y, zoom, CENTER, true);
#else
	DrawTextStr(TEXTPTR(index), x - rtn / 2, y, zoom);
#endif

	return rtn;
}

float CenterTextSolid(int index, int x, int y, float zoom)
{
	float rtn;

	rtn = StringWidth(TEXTPTR(index), zoom);

#ifdef TTFFONT
	DrawTextStrSystem(TEXTPTR(index), x, y, zoom, CENTER, false);
#else

#endif

	return rtn;
}

float CenterTextStr(const char* str, int x, int y, float zoom)
{
	float rtn = StringWidth(str, zoom);

#ifdef TTFFONT
	DrawTextStrSystem(str, x, y, zoom, CENTER, true);
#else
	DrawTextStr(str, x - rtn / 2, y, zoom);
#endif

	return rtn;
}

float CenterPixelTextStrSolid(const char* str,int x,int y,float zoom){
 const bool previous=pixelUiText;pixelUiText=true;
 const float result=CenterTextStrSolid(str,x,y,zoom);pixelUiText=previous;return result;
}
float FittedTextStrSolid(const char* str,int x,int y,int width,int height,float zoom,int align,bool pixel){
 const bool previous=pixelUiText;const int pw=fittedWidth,ph=fittedHeight;
 pixelUiText=pixel;fittedWidth=Max(1,width);fittedHeight=Max(1,height);
 const float result=DrawTextStrSystem(str,x,y,zoom,align,false);
 pixelUiText=previous;fittedWidth=pw;fittedHeight=ph;return result;
}
float CenterTextStrSolid(const char* str, int x, int y, float zoom)
{
	float rtn = StringWidth(str, zoom);

#ifdef TTFFONT
	DrawTextStrSystem(str, x, y, zoom, CENTER, false);
#else

#endif
	return rtn;
}

void FrameText(const char* str, int x, int y, int dx, int line, int page, float zoom)
{
	int len = Min(textFrame, StringLength(str)) - (page == 0 ? 0 : textStringLength[page - 1]);
	int i, cnt, ofs, wide = 0;

	if (!str)
		return;

	str += textStringOffset[page];
	ParseText(textStartColor[page]);

	for (i = 0, cnt = 0, ofs = 0; i < len; i++) {
		if (SubstringWidth(str, ofs, i - ofs, zoom) > dx - (float)(cnt % 3 == 2 ? 18 * _2X : 9 * _2X) * zoom || strcmp(str, "@") == 0) {
			if (cnt < line)
				DrawSubText(str, ofs, i - ofs, x, y - (float)cnt * 13 * _2X * zoom, zoom);

			ofs = i;
			cnt++;

			if (str[i + wide] == ' ') {
				ofs++;
				i++;
			}
			else if (str[i + wide] == '@')
				ofs++;
		}

		wide += CharExtraBytes(str + i + wide);
	}

	if (cnt < line)
		DrawSubText(str, ofs, len - ofs, x, y - (float)cnt * 13 * _2X * zoom, zoom);

	int endPage = page + line - 1;

	if (endPage >= textPage)
		endPage = textPage - 1;

	if (textFrame < textStringLength[endPage]) {
		textFrame++;
	}
}

int ParseText(char str)
{
	if (str == '0')
		return 40 * _2X;

	switch (str) {
	case 'a':
		//검정색
		oldColor = fontColor;
		fontColor = 0x111111;
		break;
	case 'b':
		//흰색
		oldColor = fontColor;
		fontColor = COLOR_WHITE;
		break;
	case 'c':
		//빨간색
		oldColor = fontColor;
		fontColor = 0xFF0000;
		break;
	case 'd':
		//노란색
		oldColor = fontColor;
		fontColor = 0xFFFF00;
		break;
	case 'e':
		//초록색
		oldColor = fontColor;
		fontColor = 0x66CC66;
		break;
	case 'f':
		//파란색
		oldColor = fontColor;
		fontColor = 0x0000FF;
		break;
	case 'g':
		//보라색
		oldColor = fontColor;
		fontColor = 0xCC33FF;
		break;
	case 'h':
		//주황색
		oldColor = fontColor;
		fontColor = 0xEFA536;
		break;
	case 'i':
		//파란색
		oldColor = fontColor;
		fontColor = 0x3399FF;
		break;
	case 'j':
		//회색
		oldColor = fontColor;
		fontColor = 0x999999;
		break;
	case 'k':
		//����Ȳ
		oldColor = fontColor;
		fontColor = 0xFFCC66;
		break;
	case 'l':
		//번개속성
		oldColor = fontColor;
		fontColor = 0xAA6688;
		break;
	case 'm':
		//�ż��Ӽ�
		oldColor = fontColor;
		fontColor = 0xFFFFAA;
		break;
	case 'n':
		//������
		oldColor = fontColor;
		fontColor = 0xFF8800;
		break;
	case 'o':
		//캐릭터이름명
		oldColor = fontColor;
		fontColor = 0xFFAAFF;
		break;
	case 'p':
		//아이템명
		oldColor = fontColor;
		fontColor = 0xAAFF00;
		break;
	case 'q':
		//�׶��̼� ��Ʈ(����Ʈ��)
	{
		fontColor = fontGradiation[frame % 21];
	}
	break;
	case 'r':
		//����ȫ
		oldColor = fontColor;
		fontColor = 0xFFAACC;
		break;
	case 's':
		//이전으로 복귀
		fontColor = oldColor;
		break;
	default:
		oldColor = fontColor;
		fontColor = COLOR_WHITE;
		break;
	}

	return 0;
}

int LineText(int index, int x, int y, int width, float zoom)
{
	return LineTextStr(TEXTPTR(index), x, y, width, -1, -1, zoom);
}

int LineTextStr(const char* str, int x, int y, int dx, int lines, int lines2, float zoom)
{
	const std::string localized=GameLocalization::render(str);str=localized.c_str();

	int i, cnt, ofs, end, wide = 0;

	if (!str)
		return 0;

	end = StringLength(str);
	for (i = 0, cnt = 0, ofs = 0; i < end; i++) {
		if (SubstringWidth(str, ofs, i - ofs, zoom) > dx - (float)(NEXT_FONT_WIDTH - 1 * _2X) * zoom || str[i + wide] == '@') {
			if ((lines < 0 || cnt >= lines) && (lines2 < 0 || cnt < lines2))
				DrawSubText(str, ofs, i - ofs, x, y - (float)(cnt - (lines < 0 ? 0 : lines)) * FONT_HEIGHT_LINE * zoom, zoom);

			ofs = i;
			cnt++;

			if (str[i + wide] == ' ') {
				ofs++;
				i++;
			}
			else if (str[i + wide] == '@')
				ofs++;
		}

		wide += CharExtraBytes(str + i + wide);
	}

	if ((lines < 0 || cnt >= lines) && (lines2 < 0 || cnt < lines2))
		DrawSubText(str, ofs, end - ofs, x, y - (float)(cnt - (lines < 0 ? 0 : lines)) * FONT_HEIGHT_LINE * zoom, zoom);


	return cnt + 1;

}

int LineTextStrSolid(const char* str, int x, int y, int dx, int lines, int lines2, float zoom)
{
	const std::string localized=GameLocalization::render(str);str=localized.c_str();

	int i, cnt, ofs, end, wide = 0;

	if (!str)
		return 0;

	end = StringLength(str);
	for (i = 0, cnt = 0, ofs = 0; i < end; i++) {
		if (SubstringWidth(str, ofs, i - ofs, zoom) > dx - (float)(NEXT_FONT_WIDTH - 1 * _2X) * zoom || str[i + wide] == '@') {
			if ((lines < 0 || cnt >= lines) && (lines2 < 0 || cnt < lines2))
				DrawSubTextSolid(str, ofs, i - ofs, x, y - (float)(cnt - (lines < 0 ? 0 : lines)) * (FONT_HEIGHT_LINE - 1 * _2X) * zoom, zoom);

			ofs = i;
			cnt++;

			if (str[i + wide] == ' ') {
				ofs++;
				i++;
			}
			else if (str[i + wide] == '@')
				ofs++;
		}

		wide += CharExtraBytes(str + i + wide);
	}

	if ((lines < 0 || cnt >= lines) && (lines2 < 0 || cnt < lines2))
		DrawSubTextSolid(str, ofs, end - ofs, x, y - (float)(cnt - (lines < 0 ? 0 : lines)) * (FONT_HEIGHT_LINE - 1 * _2X) * zoom, zoom);

	return cnt + 1;

}

void SetFrameText(int index, int dx, int line, float zoom)
{
	SetFrameTextStr(textId[index], dx, line, zoom, BLACK);
}

void SetFrameTextStr(const char* str, int dx, int line, float zoom, char startCol)
{
	const std::string original=str?str:"";framedOriginalText=original;framedWidth=dx;framedLines=line;framedZoom=zoom;framedColor=startCol;framedInitialized=true;
	int i, cnt, ofs, end, wide = 0;
	char color;

	static std::string framedLocalizedText;framedLocalizedText=GameLocalization::render(original.c_str());textString=framedLocalizedText.c_str();
	end = StringLength(textString);
	textPage = 0;
	color = startCol;
	textStartColor[0] = startCol;
	textStringOffset[0] = 0;

	for (i = 0, cnt = 1, ofs = 0; i < end; i++) {
		if (SubstringWidth(textString, ofs, i - ofs, zoom) > dx - (float)(cnt % 3 == 0 ? 18 : 9) * _2X * zoom || textString[i + wide] == '@') {
			ofs = i;
			cnt++;

			if (textString[i + wide] == ' ') {
				ofs++;
				i++;

				textStringLength[textPage] = i;
			}
			else if (textString[i + wide] == '@') {
				i++;
				ofs++;

				textStringLength[textPage] = i - 1;
			}

			textPage++;
			textStringOffset[textPage] = i + wide;
			textStartColor[textPage] = color;

		}

		if (CharByteLen(textString + i + wide) > 1)
			wide += CharExtraBytes(textString + i + wide);
		else if (textString[i + wide] == '|')
			color = textString[i + wide + 1];
	}

	textStringLength[textPage] = StringLength(textString);
	textPage++;
	textCurPage = 0;
	textFrame = 0;	//텍스트 프레임초기화
	textLines = line;
}

void RefreshLocalizedTextLayout(){
 if(!framedInitialized)return;
 const std::string source=framedOriginalText;
 SetFrameTextStr(source.c_str(),framedWidth,framedLines,framedZoom,framedColor);
}

//������ �б�� ���Ⱑ ������ ���·� ������ ����.
bool GameWriteFile(char* filename, char* buf, int size)
{
	std::string path = FileUtils::sharedFileUtils()->getWritablePath();
	path.append(filename);

	FILE* fp = fopen(path.c_str(), "wb");

	if (!fp) {
		//log("can not create file %s", path.c_str());
		return false;
	}

	fwrite(buf, sizeof(char), size, fp);
	fclose(fp);
	return true;
}

//������ �б��������� ������ �� ������ �о�´�.
bool LoadFile(char* filename, char* buf, int size)
{
	std::string path = FileUtils::sharedFileUtils()->getWritablePath();
	path.append(filename);

	FILE* fp = fopen(path.c_str(), "rb");

	if (!fp) {
		//log("can not create file %s", path.c_str());
		return false;
	}

	fread(buf, sizeof(char), size, fp);
	fclose(fp);
	return true;
}
