// Decorative residents use owned companion identities, never the battle roster.
namespace CrewRoomResidents {
struct Patrol {float position;bool walking;int direction;};
static Patrol patrol(int crew,int tick){
 const int travel=720+(crew*137)%660,rest=120+(crew*71)%180,half=travel+rest;
 const int phase=(tick+crew*293)%(half*2),step=phase%half;
 const bool returning=phase>=half;
 const float t=Max(0.f,Min(1.f,(step-rest)/(float)travel));
 return {returning?1.f-t:t,step>=rest,returning?LEFT:RIGHT};
}
static int pose(int cmf,int npc,bool walking,int tick){
 const int idle=crewPos[npc*5],count=Max(1,(int)crewPos[npc*5+1]);
 if(walking){
  // Read the authored walk script, including its in-between poses, without
  // running room AI or mutating the combat object pool.
  static std::map<int,int> walkStates;
  auto found=walkStates.find(cmf);
  if(found==walkStates.end()){
   int selected=-1;
   for(int state=0;state<MAXSTATUS;++state){
   const auto* script=cmf_status_data[cmf][state];
   if(!script||script[0]<=0||script[0]>4096)continue;
   const int frames=script[0];bool walk=false,moves=false;
   for(int n=0;n<frames;++n){walk=walk||(script[2+n]>=4&&script[2+n]<=6);moves=moves||script[2+frames+n]!=0;}
    if(walk&&moves){selected=state;break;}
   }
   found=walkStates.emplace(cmf,selected).first;
  }
  if(found->second>=0){const auto* script=cmf_status_data[cmf][found->second];const int m=script[2+tick%script[0]];if(m>=0&&m<cmf_m_cnt[cmf])return m;}
  if(cmf_m_cnt[cmf]>6)return 4+(tick/10)%3;
 }
 const int m=GetNpcNeutralMotion(npc,tick,8);
 return m>=0&&m<cmf_m_cnt[cmf]?m:0;
}
static std::vector<int> owned(){
 std::vector<int> result;
 for(int n=0;n<GetMaxInven();++n){const auto& item=robin.inven[n];
  if(item.type!=ITEM_CREW||item.lv<=0||item.detail<0||item.detail>=gTotalCrew)continue;
  if(std::find(result.begin(),result.end(),item.detail)==result.end())result.push_back(item.detail);
 }
 std::sort(result.begin(),result.end());return result;
}
}
static void DrawCrewMenuIllustration(int x,int top,int width,int height,float zoom,bool presetStage=false){
 if(presetStage&&robin.castle>0){DrawHeroCastleBackdrop(x,top,width,height,Min(9,((int)robin.castle+1)/2));return;}
 DrawMenuRoomBackdrop(x,top,width,height,robin.castle,0);
 if(presetStage)return;
 const auto residents=CrewRoomResidents::owned();
 if(getenv("CS_CREW_ROOM_REVIEW")){
  static bool checked=false;if(!checked){checked=true;bool valid=(int)residents.size()==gTotalCrew,animated=false;
   for(int c:residents){const auto a=CrewRoomResidents::patrol(c,frame),b=CrewRoomResidents::patrol(c,frame+600);valid=valid&&a.position>=0&&a.position<=1&&b.position>=0&&b.position<=1;animated=animated||a.position!=b.position;}
   DetailReviewTrace(valid&&animated?"PASS all owned companions patrol within room bounds":"FAIL room residents or patrol");
  }
 }
 const int lanes=Min(4,Max(1,((int)residents.size()+11)/12));
 const float residentZoom=Max(1.f,height-69*zoom)/NativeArtworkScale::interior().height;
 const int cx=clipX,cy=clipY,cx2=clipX2,cy2=clipY2;
 SetSectionClip(x,top,width,height,false);
 // Back rows first so nearer residents overlap naturally.
 for(int lane=lanes-1;lane>=0;--lane)for(int n=0;n<(int)residents.size();++n){
  if(n%lanes!=lane)continue;const int c=residents[n];
  const int npc=crewData[c*CREWDATASIZE+CREWDATA_TYPE],cmf=enemyData[npc*ENEMYDATASIZE+ENEMYDATA_CMF];
  if(cmf<0||cmf>=MAXCMF)continue;if(cmfLoaded[cmf]!=cmf)CmfRead(cmf,cmf);
  const auto patrol=CrewRoomResidents::patrol(c,frame);
  const int motion=CrewRoomResidents::pose(cmf,npc,patrol.walking,frame+c*19);
  const float z=residentZoom;
  const float left=x+(34+(c*17)%72)*zoom,right=x+width-(34+(c*29)%72)*zoom;
  const int center=(int)(left+(right-left)*patrol.position),feet=top-height+(int)((14+lane*17)*zoom);
  DrawCmfDetailShadow(cmf,motion,center,feet,patrol.direction,z);
 }
 UnSectionClip(false);clipX=cx;clipY=cy;clipX2=cx2;clipY2=cy2;
}
