#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>
#include "../../Classes/Def/SoundDef.h"
#include "../../Classes/TurretAudioPlan.h"
struct {bool se=true;} option;
const float VOLUME_SE=1;
std::string PlatformAudioPath(const std::string& s){return s;}
struct AudioEngine {
 enum class AudioState {PLAYING,ERROR};
 struct Voice{std::string path;bool loop;float gain;};
 static std::map<int,Voice> live;static int starts;
 static int play2d(const std::string& path,bool loop,float gain,void*){live[++starts]={path,loop,gain};return starts;}
 static AudioState getState(int id){return live.count(id)?AudioState::PLAYING:AudioState::ERROR;}
 static void stop(int id){live.erase(id);}
 static void setVolume(int id,float gain){assert(gain>=0&&gain<=.36f);assert(live.count(id));live[id].gain=gain;}
};
std::map<int,AudioEngine::Voice> AudioEngine::live;int AudioEngine::starts=0;
namespace NewSfx {
 struct Voice {int audio,cue,priority;};
 std::vector<Voice> voices;int requests=0;
 void prune(){voices.erase(std::remove_if(voices.begin(),voices.end(),[](const Voice& v){return AudioEngine::getState(v.audio)==AudioEngine::AudioState::ERROR;}),voices.end());}
}
std::vector<int> launches;
bool DispatchGameSfxGain(int cue,float gain){if(option.se)launches.push_back(cue);return true;}
#include "../../Classes/TurretAudioRuntime.inc"
int main(){
 for(int castle=0;castle<19;++castle){
  TurretAttack::Sequence q;q.begin(castle,0);launches.clear();BeginTurretSfx(q);
  const int prepare=launches.size(),start=AudioEngine::starts;
  for(int age=1;age<q.end();++age){
   q.age=age;const auto before=launches.size();AdvanceTurretSfx(q);const auto once=launches.size();AdvanceTurretSfx(q);assert(launches.size()==once);
   if(age<q.release)assert(once==prepare);
   assert(TurretSfxLoopCount()<=1&&NewSfx::voices.size()<=12);
   const auto bed=TurretAudio::bed(q);
   if(q.type==TurretAttack::Laser&&age>=q.release)assert(bed.loop==TurretAudio::Beam&&TurretSfxLoopCount()==1);
   (void)before;
  }
  assert((int)launches.size()==prepare+(q.type==TurretAttack::Laser?1:q.count));
  if(q.type==TurretAttack::Stone){q.age=0;assert(TurretAudio::bed(q).gain<.20f);}
  // Loop changes at most once, never once per frame or per laser channel.
  assert(AudioEngine::starts-start<=1);
  StopTurretSfx();assert(AudioEngine::live.empty()&&NewSfx::voices.empty());
 }
 TurretAttack::Sequence q;q.begin(16,0);BeginTurretSfx(q);option.se=false;TurretSfx::expire();assert(TurretSfxLoopCount()==0);
 option.se=true;q.age=q.release+4;launches.clear();AdvanceTurretSfx(q);assert(launches.empty()&&TurretSfxLoopCount()==1);
 TurretSfx::seen-=1;TurretSfx::expire();assert(TurretSfxLoopCount()==0);
 q.age=0;BeginTurretSfx(q);q.age=q.release+3;AdvanceTurretSfx(q);assert(launches.size()==2); // charge + release after a skipped frame.
 StopTurretSfx();
 q.begin(12,0);q.release=300;BeginTurretSfx(q);for(int age=1;age<300;++age){q.age=age;AdvanceTurretSfx(q);}assert(TurretSfxLoopCount()==1);
 StopTurretSfx();
 std::puts("PASS 19 turret schedules, quiet winch, continuous beam, no duplicate launches, pause/mute/expiry, long raid charge and one-loop budget");
}
