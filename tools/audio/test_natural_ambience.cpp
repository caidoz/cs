#include <algorithm>
#include <cassert>
#include <chrono>
#include <map>
#include <string>
struct {bool se=true;} option;
int popUpCnt=0;
const float VOLUME_SE=1;
std::string PlatformAudioPath(const std::string& s){return s;}
namespace cocos2d {struct Director {
 static Director* getInstance(){static Director d;return &d;}
 float getDeltaTime(){return .1f;}
};}
struct AudioEngine {
 enum class AudioState {PLAYING,ERROR};
 static std::map<int,float> live;static int starts;
 static int play2d(const std::string&,bool,float v,void*){live[++starts]=v;return starts;}
 static AudioState getState(int id){return live.count(id)?AudioState::PLAYING:AudioState::ERROR;}
 static void stop(int id){live.erase(id);}
 static void setVolume(int id,float v){assert(v>=0&&v<=.62f);live[id]=v;}
};
std::map<int,float> AudioEngine::live;int AudioEngine::starts=0;
#include "../../Classes/NaturalAmbience.inc"
int main(){
 using namespace NaturalAmbience;
 MarkCampfireAudio();for(int i=0;i<20;++i)update();
 assert(AudioEngine::live.size()==2&&AudioEngine::starts==2);
 assert(fire.volume==.38f&&birds.volume==.42f);
 MarkCastleTravelAudio();for(int i=0;i<20;++i)update();
 assert(AudioEngine::live.size()==1&&steam.volume==.62f);
 option.se=false;update();assert(AudioEngine::live.empty());
 option.se=true;fireSeen=travelSeen=-1.e9;update();assert(AudioEngine::live.empty());
 MarkCampfireAudio();update();const int before=AudioEngine::starts;
 popUpCnt=1;for(int i=0;i<20;++i)update();
 assert(AudioEngine::starts==before&&fire.volume<.14f);
 fireSeen=-1.e9;for(int i=0;i<20;++i)update();assert(AudioEngine::live.empty());
}
