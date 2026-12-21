#include "Func.h"
#include "TitleLobbyMotion.h"
#include "GameSfx.h"
#include "PlatformAudioPath.h"
#include "CelebrationAudio.h"
#include "TurretAudioPlan.h"
#include "StoreVideoCapture.h"
#include "HapticFeedbackPolicy.h"
#include "AtmosphereSample.h"
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include "platform/android/jni/JniHelper.h"
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
#include "AppleNativeBridge.h"
#endif
#include <chrono>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <cstdlib>

#include "NaturalAmbience.inc"
namespace TurretSfx {void expire();}

namespace StoreVideoCapture {
int frame=0;bool audioActive=false;
void cue(const std::string& path,float gain){
 if(!audioActive||!getenv("CS_STORE_VIDEO_REVIEW"))return;
 if(const char* folder=getenv("CS_MERGE_REVIEW_PATH")){
  FILE* file=fopen((std::string(folder)+"audio.tsv").c_str(),"a");
  if(file){fprintf(file,"%d\t%.5f\t%s\n",frame,gain,path.c_str());fclose(file);}
 }
}
}

namespace BgmPlayback {
int current=-1,outgoing=-1,scene=-1,reviewScene=-1,starts=0;
float age=.75f,outgoingVolume=0;
constexpr float Fade=.75f;
float gain(){return !std::getenv("CS_QA_BOSS_DEMO")&&(std::getenv("CS_BGM_REVIEW")||std::getenv("CS_BATTLE_MENU_REVIEW"))?0.f:VOLUME_BGM*(scene==GameBgm::MinorBoss?.70f:1.f);}
void stop(){
 if(current>=0)AudioEngine::stop(current);
 if(outgoing>=0)AudioEngine::stop(outgoing);
 current=outgoing=scene=-1;age=Fade;curID=-1;
}
void ensure(int next){
 if(std::getenv("CS_QA_BOSS_DEMO")){option.bgm=true;option.se=true;}
 if(!option.bgm){stop();return;}
 if(next==scene&&current>=0&&AudioEngine::getState(current)!=AudioEngine::AudioState::ERROR)return;
 if(std::getenv("CS_QA_SETTINGS")){std::printf("OBS settings BGM start next=%d previous=%d current=%d state=%d starts=%d\n",next,scene,current,current>=0?(int)AudioEngine::getState(current):-99,starts);std::fflush(stdout);}
 if(outgoing>=0)AudioEngine::stop(outgoing);
 outgoing=current;outgoingVolume=current>=0?AudioEngine::getVolume(current):0;
 current=AudioEngine::play2d(PlatformAudioPath(GameBgm::path(next)),true,0,nullptr);scene=next;age=0;++starts;
 curID=-1;
}
}
int GameBgmCurrentScene(){
 using namespace GameBgm;
 if(BgmPlayback::reviewScene>=0)return BgmPlayback::reviewScene;
 if(drawHandle==MD_TITLE||drawHandle==MD_LOGO)return Title;
 const int atmosphere=AtmosphereSampleMusicScene();if(atmosphere>=0)return atmosphere;
 const int combat=MergeRouletteMusicScene();if(combat>=0)return combat;
 if(drawHandle==MD_RAID||drawHandle==MD_BOSSRAID)return Raid;
 if(drawHandle==MD_PVP)return Siege;
 if(drawHandle==MD_BATTLE||drawHandle==MD_PLAY)return Stage;
 if(robin.railStory>=1&&robin.railStory<=6)return Title;
 if(popUpCnt>0){
  if(curMenu==MENU_SHOP)return ProgressionMusicEvent()?GameBgm::Event:Shop;
  if(curMenu==MENU_COLLECTIONS)return Equipment;
  if(curMenu==MENU_CREW)return Companions;
  if(curMenu==MENU_CASTLE)return Castle;
 }
 return Lobby;
}
void UpdateGameBgm(){
 NaturalAmbience::update();
 TurretSfx::expire();
 using namespace BgmPlayback;
 ensure(GameBgmCurrentScene());if(!option.bgm)return;
 age+=std::max(0.f,std::min(.1f,cocos2d::Director::getInstance()->getDeltaTime()));
 const float t=std::min(1.f,age/Fade);
 if(current>=0)AudioEngine::setVolume(current,gain()*t);
 if(outgoing>=0){AudioEngine::setVolume(outgoing,outgoingVolume*(1-t));if(t>=1){AudioEngine::stop(outgoing);outgoing=-1;}}
 if(const char* folder=std::getenv("CS_ATMOSPHERE_CAPTURE")){
  static bool sampleLogged[3]={};const int index=scene-GameBgm::SamplePeace;
  if(index>=0&&index<3&&!sampleLogged[index]&&current>=0&&AudioEngine::getState(current)==AudioEngine::AudioState::PLAYING){
   sampleLogged[index]=true;FILE* f=fopen((std::string(folder)+"checks.log").c_str(),"a");
   if(f){fprintf(f,"PASS sample BGM decoded %s\n",GameBgm::path(scene));fclose(f);}
  }
 }
 static bool logged[2]={false,false};
 if(std::getenv("CS_CAMP_AUDIO_REVIEW")&&scene<=GameBgm::Lobby&&scene>=0&&!logged[scene]&&current>=0&&AudioEngine::getState(current)==AudioEngine::AudioState::PLAYING){
  logged[scene]=true;std::printf("PASS native %s loop decoded and playing\n",scene==GameBgm::Title?"48-second original title":"40-second calm base camp");std::fflush(stdout);
 }
}
// The title reuses the lobby renderer under a temporary MD_LOBBY handle.
// Its explicit camp identity must survive that drawing scope.
void PlayCampMusic(bool lobby){BgmPlayback::ensure(BgmPlayback::reviewScene>=0?BgmPlayback::reviewScene:lobby?GameBgmCurrentScene():GameBgm::Title);}
int GameBgmVoiceCount(){return (BgmPlayback::current>=0)+(BgmPlayback::outgoing>=0);}
int GameBgmStartCount(){return BgmPlayback::starts;}

namespace NewSfx {
struct Voice{int audio,cue,priority;};
static std::vector<Voice> voices;
static double last[TOTALMUSIC-M_ROULETTEUP];static bool initialized=false;
static int played=0,suppressed=0,requests=0;
static int priority(int cue){return cue==M_BUTTON||cue==M_SELECT||cue==M_ERROR||cue==M_CLOSEWINDOW||cue==M_UI_CONFIRM?8:cue==M_GUNSTRONG||cue==M_LEVELUP||cue==M_CHEER||cue==M_FIREWORKS||cue==M_CROWD_CHEER?9:5;}
static void prune(){voices.erase(std::remove_if(voices.begin(),voices.end(),[](const Voice& v){return AudioEngine::getState(v.audio)==AudioEngine::AudioState::ERROR;}),voices.end());}
}
int GameSfxPlayedCount(){return NewSfx::played;}
int GameSfxRequestCount(){return NewSfx::requests;}
GameUiSoundScope::~GameUiSoundScope(){if(enabled&&(!pending||!*pending)&&before==GameSfxRequestCount())PlayMusic(M_BUTTON);}
void PlayCelebrationAudio(float seconds,unsigned& delivered,bool large){
 const unsigned due=CelebrationAudio::due(seconds,delivered,large);delivered|=due;
 for(int i=0;i<5;++i)if(due&(1u<<i))PlayMusic(i==1?M_CROWD_CHEER:M_FIREWORKS);
}
int GameSfxSuppressedCount(){return NewSfx::suppressed;}
int GameSfxActiveCount(){NewSfx::prune();return (int)NewSfx::voices.size();}
void StopGameSfx(){for(const auto& v:NewSfx::voices)AudioEngine::stop(v.audio);NewSfx::voices.clear();StopTurretSfx();}
bool DispatchGameSfx(int cue){return DispatchGameSfxGain(cue,1.f);}
bool DispatchGameSfxGain(int cue,float multiplier){
 if(cue<M_ROULETTEUP)return false;if(cue>=TOTALMUSIC)return true;
 static_assert(TOTALMUSIC-M_ROULETTEUP==52,"Update the complete SFX bank when adding IDs");
 using namespace NewSfx;
 ++requests;
 if(!option.se){StopGameSfx();return true;}
 const std::string path=GameSfxPath(cue);if(path.empty())return true;
 if(!initialized){std::fill(last,last+TOTALMUSIC-M_ROULETTEUP,-1.e9);initialized=true;}
 const double now=std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
 const int slot=cue-M_ROULETTEUP;const double gap=cue==M_ERROR?.22:cue==M_COIN?.075:cue==M_BUTTON||cue==M_SELECT?.075:.035;
 if(now-last[slot]<gap){++suppressed;return true;}prune();
 const int rank=priority(cue);
 if(voices.size()>=12){auto old=std::min_element(voices.begin(),voices.end(),[](const Voice& a,const Voice& b){return a.priority<b.priority;});if(old->priority>rank){++suppressed;return true;}AudioEngine::stop(old->audio);voices.erase(old);}
 int same=0;for(const auto& v:voices)if(v.cue==cue)++same;
 if(same>=3){auto old=std::find_if(voices.begin(),voices.end(),[&](const Voice& v){return v.cue==cue;});AudioEngine::stop(old->audio);voices.erase(old);}
 const float gain=cue==M_COIN?.52f:cue==M_BUTTON?.58f:cue==M_CROWD_CHEER?.52f:cue==M_FIREWORKS?.60f:.76f;
 const int id=AudioEngine::play2d(PlatformAudioPath(path),false,std::getenv("CS_SFX_REVIEW")?0.f:VOLUME_SE*gain*std::max(0.f,std::min(1.f,multiplier)),nullptr);
 if(id>=0){audioID[cue]=id;voices.push_back({id,cue,rank});last[slot]=now;++played;StoreVideoCapture::cue(path,VOLUME_SE*gain*std::max(0.f,std::min(1.f,multiplier)));if(std::getenv("CS_SFX_TRACE")){std::printf("SFX PLAY %d %s\n",cue,path.c_str());std::fflush(stdout);}}
 return true;
}

#include "TurretAudioRuntime.inc"

// Sound 관련
void PlayMusic(int idx){
 if(idx<0||idx>=TOTALMUSIC)return;
 if(DispatchGameSfx(idx)){effect.sound=-1;return;}
 // Music and one-shots share enum IDs, but never share mute or playback state.
 if(!option.bgm){Stop();return;}
 BgmPlayback::ensure(GameBgmCurrentScene());effect.sound=-1;
}
void Stop(){BgmPlayback::stop();}
void TimerMusic(){BgmPlayback::ensure(GameBgmCurrentScene());}

void EffectSound(int music){
 if(music>=M_ROULETTEUP){effect.sound=music;DispatchGameSfx(music);}
 else if(music>=0)PlayMusic(music);
}

bool VibrationSupported(){
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 return cocos2d::JniHelper::callStaticBooleanMethod("org/cocos2dx/cpp/AppActivity","gameHapticsSupported");
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 return CSHapticsSupported();
#else
 return false;
#endif
}
void LightHaptic(){
 if(!option.vibration)return;
 static HapticFeedback::Gate gate;
 const double now=std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
 if(!gate.accept(option.vibration,VibrationSupported(),now))return;
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
 cocos2d::JniHelper::callStaticVoidMethod("org/cocos2dx/cpp/AppActivity","gameLightHaptic");
#elif CC_TARGET_PLATFORM == CC_PLATFORM_IOS
 CSLightHaptic();
#endif
}
void Vibration(void){LightHaptic();}

#include "GameBgmReview.inc"
#include "TurretAudioReview.inc"
