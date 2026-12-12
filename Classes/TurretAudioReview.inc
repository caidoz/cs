bool GameTurretSfxNativeReview(const char* path){
 if(!std::getenv("CS_TURRET_AUDIO_REVIEW"))return false;
 static int phase=0,frame=0,profile=0,id=-1;static bool failed=false,done=false,oldSe=false;
 const auto check=[&](bool ok,const char* label){failed|=!ok;FILE* f=std::fopen((std::string(path)+"phases.log").c_str(),"a");if(f){std::fprintf(f,"%s %s\n",ok?"PASS":"FAIL",label);std::fclose(f);}};
 if(done)return true;
 static TurretAttack::Sequence q;
 if(phase==0){
  if(profile==0)oldSe=option.se;
  option.se=true;StopGameSfx();q.begin(profile==0?0:12,0);if(profile==2)q.age=q.release;
  BeginTurretSfx(q);id=TurretSfx::audio;frame=0;phase=1;
 }else if(phase==1){
  AdvanceTurretSfx(q);
  if(++frame>=12&&id>=0&&AudioEngine::getState(id)==AudioEngine::AudioState::PLAYING&&AudioEngine::getDuration(id)>.8f){
   check(AudioEngine::isLoop(id)&&TurretSfxLoopCount()==1,"turret bed decoded as exactly one native looping voice");
   const auto want=TurretAudio::bed(q);const float volume=AudioEngine::getVolume(id);
   check(std::abs(volume-VOLUME_SE*want.gain)<.001f,"turret bed uses its phase gain and shared SFX volume");
   phase=2;frame=0;
  }else if(frame>240){check(false,"turret loop decode timeout");StopGameSfx();done=true;}
 }else if(phase==2){
  AdvanceTurretSfx(q);
  if(++frame==30){
   check(id==TurretSfx::audio&&GameSfxActiveCount()<=12,"repeated phase frames never restart a loop or exceed the SFX budget");
   option.se=false;StopGameSfx();check(TurretSfxLoopCount()==0&&AudioEngine::getState(id)==AudioEngine::AudioState::ERROR,"SFX mute immediately stops turret sustain");
   option.se=true;AdvanceTurretSfx(q);check(TurretSfxLoopCount()==1,"resume restores the current bed without a new action");
   TurretSfx::seen-=1;TurretSfx::expire();check(TurretSfxLoopCount()==0,"lost battle source expires its loop");
   BeginTurretSfx(q);q.age=q.end();AdvanceTurretSfx(q);check(TurretSfxLoopCount()==0,"finished turret sequence releases its loop");
   StopGameSfx();if(++profile<3)phase=0;else{
    option.se=oldSe;check(!failed,"complete native turret audio review");done=true;
    FILE* f=std::fopen((std::string(path)+"phases.log").c_str(),"a");if(f){std::fprintf(f,"DONE turret audio review\n");std::fclose(f);}
   }
  }
 }
 return true;
}
