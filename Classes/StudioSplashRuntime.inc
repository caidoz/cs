StudioSplash::Clock studioSplashClock;
bool studioSplashStats=false;
bool studioSplashSoundPlayed=false;

namespace StudioWordmark {
// Studio-only 5x7 arcade lettering. The same width-based group calibration
// scales its square pixels, mark and gap; no UI font adapter or glyph fitting.
static const unsigned char Letters[8][7]={
 {30,17,17,30,17,17,30}, // B
 {31,4,4,4,4,4,31},    // I
 {14,17,16,23,17,17,15}, // G
 {30,17,17,30,16,16,16}, // P
 {31,4,4,4,4,4,31},    // I
 {17,17,10,4,10,17,17}, // X
 {31,16,16,30,16,16,31}, // E
 {16,16,16,16,16,16,31} // L
};
void draw(int center,int top,int pixel,int width){
 const int left=center-width/2;
 for(int pass=0;pass<2;++pass)for(int letter=0;letter<8;++letter){
  const int x=left+StudioSplash::wordOffset(letter,pixel,width);
  for(int row=0;row<7;++row)for(int col=0;col<5;++col){
   if(!(Letters[letter][row]&(1<<(4-col))))continue;
   const int px=x+col*pixel,py=top-row*pixel;
   if(pass==0){const int shadowWidth=std::min(pixel,left+width-px-pixel);if(shadowWidth>0)MemRect(px+pixel,py-pixel,shadowWidth,pixel,0xBEC5CC);}
   else {
    MemRect(px,py,pixel,pixel,0x1B2433);
    if(row==0||!(Letters[letter][row-1]&(1<<(4-col))))MemRect(px,py,pixel,1,0x4F6074);
   }
  }
 }
}
}
void drawStudioSplash(float age,int width){
 // One cue per launch, alongside the first visible blocks. Consume the cue
 // even when muted so enabling sound later cannot replay the studio logo.
 if(!studioSplashSoundPlayed&&frame>=3&&age>=.06f){
  studioSplashSoundPlayed=true;
  if(option.se){
   const int voice=AudioEngine::play2d("res/sfx-studio-logo.wav",false,VOLUME_SE*.65f);
   if(getenv("CS_SFX_TRACE")){std::printf("SFX STUDIO LOGO voice=%d\n",voice);std::fflush(stdout);}
  }
 }
 const int alpha=m_lgrpAlpha,color=baseColor,font=fontColor;
 SetAlpha(32);SetColor(0);MemRect(0,DY,width,DY,COLOR_WHITE);
 const int sx=imgArray[IMG_LOGO*4],sy=imgArray[IMG_LOGO*4+1];
 const int w=imgArray[IMG_LOGO*4+2],h=imgArray[IMG_LOGO*4+3];
 const auto placement=StudioSplash::layout(width,DY,w,h);
 const float center=width*.5f,top=placement.top,z=placement.zoom;
 const int cw=w/3,ch=h/4;
 if(age<StudioSplash::AssembleEnd){
  for(int i=0;i<8;++i){
   const auto cell=StudioSplash::Cells[i];const auto p=StudioSplash::tile(i,age);
   const float cx=center-placement.w*.5f+((cell.col+.5f)*cw+p.x)*z;
   const float cy=top-((cell.row+.5f)*ch-p.y)*z;
   if(p.alpha<=0)continue;
   // The legacy SetAlpha adapter floors opacity at 4/32. This local effect
   // needs the full 0..32 range during assembly, without changing that API.
   m_lgrpAlpha=(int)std::round(32*p.alpha);
   DrawImage(cw,ch,sx+cell.col*cw,sy+cell.row*ch,
       (int)std::round(cx-cw*p.zoom*z*.5f),(int)std::round(cy+ch*p.zoom*z*.5f),
       false,0,0,0,0,p.zoom*z,sprite[LOGO_IMG],LOGO_IMG);
  }
 }else{
  m_lgrpAlpha=(int)std::round(32*StudioSplash::opacity(age));
  DrawArray(IMG_LOGO,(int)(center-placement.w*.5f),(int)top,z);
 }
 // A single diagonal glint, clipped to each native colored block.
 if(age>=.92f&&age<1.42f){
  const float sweep=(age-.92f)/.50f*(w+100)-50;
  SetColor(0xFFFFFF);
  for(const auto cell:StudioSplash::Cells)for(int yy=0;yy<ch;yy+=4){
   const int local=(int)(sweep-(cell.row*ch+yy)*.20f)-cell.col*cw;
   const int left=std::max(0,local-9),right=std::min(cw,local+9);
   if(right<=left)continue;
   SetAlpha((int)(9*StudioSplash::opacity(age)));
   DrawImage(right-left,std::min(4,ch-yy),sx+cell.col*cw+left,sy+cell.row*ch+yy,
       (int)(center-placement.w*.5f+(cell.col*cw+left)*z),(int)(top-(cell.row*ch+yy)*z),
       false,0,0,0,m_lgrpAlpha,z,sprite[LOGO_IMG],LOGO_IMG);
  }
 }
 SetColor(0);m_lgrpAlpha=(int)std::round(32*StudioSplash::wordOpacity(age));SetFontColor(PixelTextStyle::Dark);
 StudioWordmark::draw((int)center,(int)(placement.wordTop-StudioSplash::wordLift(age)),placement.wordPixel,(int)std::round(placement.w));
 SetAlpha(alpha);SetColor(color);SetFontColor(font);
}

#ifdef GAMEDEBUG
namespace StudioSplashReview {
int sample=0;bool pending=false;
const float Times[]={0.f,.12f,.24f,.36f,.48f,.60f,.72f,.84f,.96f,1.08f,1.20f,1.32f,1.44f,1.56f,1.68f,1.80f,1.92f,2.04f,2.16f,2.20f,3.20f,5.20f};
constexpr int Count=sizeof(Times)/sizeof(Times[0]);
const char* path(){return getenv("CS_STUDIO_SPLASH_REVIEW_PATH");}
void log(const char* text){if(const char* dir=path()){FILE* f=fopen((std::string(dir)+"checks.log").c_str(),"a");if(f){fprintf(f,"%s\n",text);fclose(f);}}}
float age(){return Times[std::min(sample,Count-1)];}
void capture(){
 if(!path()||frame<40||pending||sample>=Count)return;
 char name[64];snprintf(name,sizeof(name),"studio-%02d.png",sample);
 pending=true;const std::string file=std::string(path())+name;
 cocos2d::utils::captureScreen([file](bool ok,const std::string&){
  log((std::string(ok?"PASS capture ":"FAIL capture ")+file).c_str());pending=false;++sample;
 },file);
}
bool complete(){return sample>=Count&&!pending;}
void captureHandoff(){
 const std::string file=std::string(path())+"handoff.png";
 cocos2d::utils::captureScreen([file](bool ok,const std::string&){
  log((std::string(ok?"PASS handoff capture ":"FAIL handoff capture ")+file).c_str());
 },file);
}
}
void StudioSplashTitleCapture(){
 static bool captured=false;
 if(captured||!StudioSplashReview::path()||!StudioSplashReview::complete())return;
 captured=true;const std::string file=std::string(StudioSplashReview::path())+"title.png";
 cocos2d::utils::captureScreen([file](bool ok,const std::string&){
  StudioSplashReview::log((std::string(ok?"PASS title capture ":"FAIL title capture ")+file).c_str());
  StudioSplashReview::log("DONE studio splash review");
 },file);
}
#endif
