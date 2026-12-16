// One audible turret at a time, driven by the actual simulation timeline.
// Loops share the twelve-voice SFX budget and never use a music channel.
namespace TurretSfx {
TurretAttack::Sequence sequence;
bool live=false;
int audio=-1,loop=TurretAudio::Silent,lastAge=-1;
double seen=-1.e9;
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
bool trace(){return std::getenv("CS_TURRET_SFX_TRACE")||std::getenv("CS_SFX_TRACE");}
void stopLoop(){
 if(audio>=0){AudioEngine::stop(audio);NewSfx::voices.erase(std::remove_if(NewSfx::voices.begin(),NewSfx::voices.end(),[](const NewSfx::Voice& v){return v.audio==audio;}),NewSfx::voices.end());
  if(trace()){std::printf("TURRET SFX stop loop=%d age=%d\n",loop,lastAge);std::fflush(stdout);}}
 audio=-1;loop=TurretAudio::Silent;
}
void syncBed(){
 const auto bed=TurretAudio::bed(sequence);
 if(!option.se||bed.loop==TurretAudio::Silent){stopLoop();return;}
 if(audio>=0&&AudioEngine::getState(audio)==AudioEngine::AudioState::ERROR){audio=-1;loop=TurretAudio::Silent;}
 if(loop!=bed.loop)stopLoop();
 if(audio<0){
  NewSfx::prune();
  if(NewSfx::voices.size()>=12){auto old=std::min_element(NewSfx::voices.begin(),NewSfx::voices.end(),[](const NewSfx::Voice& a,const NewSfx::Voice& b){return a.priority<b.priority;});AudioEngine::stop(old->audio);NewSfx::voices.erase(old);}
  audio=AudioEngine::play2d(PlatformAudioPath(TurretAudio::path(bed.loop)),true,0,nullptr);
  if(audio>=0){loop=bed.loop;NewSfx::voices.push_back({audio,-100-loop,6});
   if(trace()){std::printf("TURRET SFX loop castle=%d kind=%d loop=%d age=%d gain=%.3f path=%s\n",sequence.castle,(int)sequence.type,loop,sequence.age,bed.gain,TurretAudio::path(bed.loop));std::fflush(stdout);}}
 }
 if(audio>=0)AudioEngine::setVolume(audio,VOLUME_SE*bed.gain);
}
void expire(){if(!option.se||now()-seen>.25){stopLoop();live=false;}}
}
void StopTurretSfx(){TurretSfx::stopLoop();TurretSfx::live=false;}
void BeginTurretSfx(const TurretAttack::Sequence& q){
 StopTurretSfx();using namespace TurretSfx;
 ++NewSfx::requests;sequence=q;live=true;lastAge=q.age;seen=now();
 if(q.age>=0&&q.age<q.release&&q.type!=TurretAttack::Stone)DispatchGameSfxGain(TurretAudio::energy(q)?M_LASER2:M_RELOAD,.40f);
 if(trace()){std::printf("TURRET SFX begin castle=%d kind=%d age=%d release=%d end=%d\n",q.castle,(int)q.type,q.age,q.release,q.end());std::fflush(stdout);}
 syncBed();
}
void AdvanceTurretSfx(const TurretAttack::Sequence& q){
 using namespace TurretSfx;
 if(!q.running()){StopTurretSfx();return;}
 if(!live){sequence=q;lastAge=q.age;seen=now();live=true;syncBed();return;} // Resume a bed without replaying past launches.
 if(q.castle!=sequence.castle||q.release!=sequence.release||q.type!=sequence.type||q.age<lastAge){BeginTurretSfx(q);return;}
 const unsigned launches=TurretAudio::crossed(q,lastAge);
 sequence=q;lastAge=q.age;seen=now();syncBed();
 for(int i=0;i<q.count;++i)if(launches&(1u<<i)){
  const auto kind=q.projectile(i);
  const int cue=kind==TurretAttack::Stone?M_SWORDSTRONG:kind==TurretAttack::Laser||kind==TurretAttack::Magnetic?M_LASER:kind==TurretAttack::Rapid?M_GUN:M_GUNSTRONG;
  const float gain=kind==TurretAttack::Rapid?.65f:.85f;
  DispatchGameSfxGain(cue,gain);
  if(trace()){std::printf("TURRET SFX launch castle=%d age=%d expected=%d shot=%d cue=%d gain=%.3f\n",q.castle,q.age,q.launch(i),i,cue,gain);std::fflush(stdout);}
 }
}
int TurretSfxLoopCount(){return TurretSfx::audio>=0?1:0;}
