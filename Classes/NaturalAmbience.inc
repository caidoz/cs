// Full-band quiet world sounds. Draw requests express actual visible sources;
// steady time expires them when the world disappears, independently of BGM mute.
namespace NaturalAmbience {
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
double fireSeen=-1.e9,travelSeen=-1.e9;
struct Loop {int id=-1;float volume=0;const char* path;float gain;};
Loop fire{-1,0,"res/sfx-ambient-wood-fire.ogg",.38f};
Loop steam{-1,0,"res/sfx-ambient-castle-steam.ogg",.62f};
Loop birds{-1,0,"res/sfx-ambient-distant-birds.ogg",.42f};
void update(){
 const double clock=now();
 const bool moving=clock-travelSeen<.2, camp=clock-fireSeen<.2;
 const float dt=std::max(0.f,std::min(.1f,cocos2d::Director::getInstance()->getDeltaTime()));
 for(Loop* v:{&fire,&steam,&birds}){
  const bool active=option.se&&(v==&steam?moving:camp&&!moving);
  const float target=active?VOLUME_SE*v->gain*(popUpCnt>0?.35f:1.f):0.f;
  if(v->id>=0&&AudioEngine::getState(v->id)==AudioEngine::AudioState::ERROR)v->id=-1;
  if(active&&v->id<0)v->id=AudioEngine::play2d(PlatformAudioPath(v->path),true,0,nullptr);
  v->volume+=std::max(-dt*.7f,std::min(dt*.7f,target-v->volume));
  if(!option.se)v->volume=0;
  if(v->id>=0){AudioEngine::setVolume(v->id,v->volume);if(v->volume<=0&&!active){AudioEngine::stop(v->id);v->id=-1;}}
 }
}
}
void MarkCampfireAudio(){NaturalAmbience::fireSeen=NaturalAmbience::now();}
void MarkCastleTravelAudio(){NaturalAmbience::travelSeen=NaturalAmbience::now();}
