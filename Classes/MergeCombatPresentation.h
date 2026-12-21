#pragma once
#include <algorithm>
#include <vector>
#include <cmath>

namespace MergeCombat {
inline std::vector<int> contactFrames(const std::vector<int>& native,int wanted){
    std::vector<int> out;if(native.empty())return out;
    const int count=std::max(1,std::min(std::min(120,wanted),(int)native.size()));
    for(int i=0;i<count;++i)out.push_back(native[count==1?0:(native.size()-1)*i/(count-1)]);
    return out;
}
constexpr float HeroForwardOffset=32.f;
constexpr float BattleStartRetreat=32.f;
constexpr float HeroRearSpacing=80.f;
inline int meleeAttackX(int home,int target,int frame,int duration,int direction,float scale){
    const float approach=std::max(0.f,std::min(1.f,std::min(frame/12.f,(duration-frame)/12.f)));
    return home+(int)((target-home-32.f*scale*direction)*approach);
}
inline bool starterAttack(int attack){return attack==2||attack==4;}
inline int starterAttackX(int home,int target,int frame,int duration,int direction,float scale,int attack=2){
    return meleeAttackX(home,target+(attack==4?(int)(32.f*scale*direction):0),frame,duration,direction,scale);
}
inline float starterAttackLift(int attack,int frame,int duration,float scale){
    if(attack!=4||frame<0||duration<=0)return 0;
    const float t=frame/(float)duration;
    return t<.5f?std::max(0.f,std::sin(t*6.2831853f))*64.f*scale:0;
}
inline int partySkillX(int home,int target,int member,int frame,int start,int duration,int direction,float scale){
    const float idle=home-direction*HeroRearSpacing*member*scale;
    const float forward=direction>0?std::min(home+64.f*scale,target-72.f*scale):std::max(home-64.f*scale,target+72.f*scale);
    float approach=std::max(0.f,std::min(1.f,std::min(frame/(float)std::max(1,start),(start+duration-frame)/12.f)));
    approach=approach*approach*(3.f-2.f*approach);
    return (int)(idle+(forward-idle)*approach);
}
inline float lobbyCastleLift(float width,float height) {
    const float scale=width/640.f,baseline=850.f*scale,target=2.2f*width;
    // The authored castle spans the roof finial (y=83) to the wheel contact at 96px.
    const float center=((1445.f-83.f)*width/1089.f+40.f*scale+96.f*scale)*.5f;
    return std::max(0.f,(height-baseline)/(target-baseline))*(target*.5f-center);
}
enum { BulletSpawnFrames=30, BulletGrowthFrames=12, DamageNumberFrames=72, DamageBreathFrames=12 };
struct WeaponSwap {
    enum { OrbitFrames=36, AttachFrame=46, Duration=54 };
    int age=-1;
    void begin(){age=0;}
    void advance(){if(running())++age;}
    bool running() const {return age>=0&&age<Duration;}
    bool attachNow() const {return age==AttachFrame;}
    float orbit() const {return std::max(0.f,std::min(1.f,age/(float)OrbitFrames));}
    float snap() const {return std::max(0.f,std::min(1.f,(age-OrbitFrames)/(float)(AttachFrame-OrbitFrames)));}
};
struct DamagePause {
    enum { HoldFrames=10 };
    int remaining=0;
    void begin(){remaining=HoldFrames;}
    void advance(){if(remaining>0)--remaining;}
    bool waiting() const{return remaining>0;}
};
struct ResidentReveal {
    enum { Duration=42 };
    int age=-1;
    void update(bool landed) {age=landed?std::min((int)Duration,age<0?0:age+1):-1;}
    bool visible() const {return age>0;}
    bool arriving() const {return age>=0&&age<Duration;}
    float progress() const {return std::max(0.f,std::min(1.f,age/(float)Duration));}
};
inline float companionZoom(float heroZoom) {return heroZoom*.8f;}
struct DeckMergeTimeline {
    enum { GatherFrames=18, Duration=GatherFrames+ResidentReveal::Duration };
    int age=-1;
    void begin() {age=0;}
    void advance(int frames) {if(age>=0)age=std::min((int)Duration,age+std::max(0,frames));}
    bool running() const {return age>=0&&age<Duration;}
    bool converging() const {return age>=0&&age<GatherFrames;}
    float progress() const {
        const float t=std::max(0.f,std::min(1.f,age/(float)GatherFrames));
        return t*t*(3.f-2.f*t);
    }
    float x(float from,float destination) const {return from+(destination-from)*progress();}
};
struct AnimatedValue {
    double value=0,from=0;
    float elapsed=0,duration=.45f;
    long long target=0;
    long long set(long long next) {
        next=std::max(0LL,next);
        if(next==target)return 0;
        const long long delta=next-target;
        from=value;target=next;elapsed=0;
        return delta;
    }
    void advance(float dt) {
        elapsed=std::min(duration,elapsed+std::max(0.f,dt));
        const float t=elapsed/duration,ease=t*t*(3.f-2.f*t);
        value=from+(target-from)*ease;
    }
};
//---- 전투 수치 칸의 변화 연출 ----
//
//칸이 보여 주는 값이 바뀌는 순간을 붙잡아 숫자 굴림 · 튀어 오름 · 번쩍임 · 흔들림 · 바의 잔상을 낸다.
//시간은 60 분의 1 초 단위(ticks)다. 그리는 쪽은 여기서 읽기만 한다.
struct StatPulse {
    long long target=0,delta=0,maximum=0;
    double from=0,trailFrom=0;
    int start=-100000,context=-1;
    static float clamp01(float v){return std::max(0.f,std::min(1.f,v));}
    float seconds(int now) const{return std::max(0,now-start)/60.f;}
    //처음 보는 값, 주인이 바뀐 칸, 새 적(snap)은 연출 없이 그 값에서 시작한다.
    void observe(long long value,long long max,int owner,int now,bool snap=false){
        if(owner!=context||snap){context=owner;target=value;maximum=max;from=trailFrom=(double)value;delta=0;start=now-100000;return;}
        maximum=max;
        if(value==target)return;
        const long long change=value-target;
        const double here=shown(now),behind=trail(now);
        //잇달아 맞으면 합친 수를 보인다.
        delta=seconds(now)<.30f&&(delta<0)==(change<0)?delta+change:change;
        from=here;trailFrom=change<0?std::max(behind,here):(double)value;
        target=value;start=now;
    }
    //숫자: 0.5초 동안 빠르게 시작해 천천히 닿는다.
    double shown(int now) const{const float r=1.f-clamp01(seconds(now)/.50f);return from+(target-from)*(1.0-r*r*r);}
    //깎인 몫의 잔상: 0.35초 머문 뒤 0.45초 동안 따라 내려온다.
    double trail(int now) const{
        if(delta>=0)return shown(now);
        const float t=clamp01((seconds(now)-.35f)/.45f);return trailFrom+(target-trailFrom)*(t*t*(3-2*t));
    }
    bool active(int now) const{return delta!=0&&seconds(now)<1.0f;}
    float pop(int now) const{const float t=seconds(now)/.38f;return delta&&t<1?1.f+.42f*std::sin(3.14159265f*t):1.f;}
    float flash(int now) const{return delta?1.f-clamp01(seconds(now)/.65f):0.f;}
    //줄면 좌우로 흔들리고(-1~1), 늘면 위로 한 번 튄다(0~1).
    float shake(int now) const{const float t=seconds(now);return delta<0&&t<.40f?std::sin(t*62.f)*(1-t/.40f):0.f;}
    float hop(int now) const{const float t=seconds(now)/.34f;return delta>0&&t<1?std::sin(3.14159265f*t):0.f;}
    float sweep(int now) const{return clamp01(seconds(now)/.45f);}
};
inline float bulletAppearance(int elapsed,int release) {
    return std::max(0.f,std::min(1.f,(elapsed-(release-BulletSpawnFrames))/(float)BulletGrowthFrames));
}
inline float actorStep(int elapsed,int end) {
    return 12.f*std::max(0.f,std::min(1.f,std::min(elapsed/10.f,(end-elapsed)/12.f)));
}
// The legacy table stores [idle, cooldown, (approach, attack, return, rest, hits, range) x 3].
struct EnemyPattern {
    int index=-1,approach=0,attack=0,back=0,rest=0,hits=1,range=0;
};
inline EnemyPattern enemyPattern(const signed short* row,int turn,int validMask=7) {
    int available[3],count=0;
    for(int i=0;i<3;++i)if((validMask&(1<<i))&&row[2+i*6+4]>0&&row[2+i*6+5]>0)available[count++]=i;
    EnemyPattern result;
    if(!count)return result;
    result.index=available[std::max(0,turn)%count];
    const signed short* p=row+2+result.index*6;
    result.approach=p[0];result.attack=p[1];result.back=p[2];result.rest=p[3];
    result.hits=p[4];result.range=p[5];
    return result;
}
constexpr float EnemyFormationSpacing=86.f;
inline float enemyAttackPosition(float home,float target,int range,float zoom,bool canMove,float frontClearance=0) {
    // Same origin-to-origin distance and zoom as ENEMYMOVETURN. Never move closer
    // when already in range; stationary approach states stay at their home position.
    return canMove?std::min(home,target+std::max(frontClearance,std::max(0,range)*zoom)):home;
}
// Defeat, travel with an empty deck, incoming monster, then a short ready hold.
struct WaveTransition {
    enum { DefeatFrames=24, TravelFrames=120, TravelDistance=480, EnterFrames=48, SettleFrames=18,
           EnterStart=DefeatFrames+TravelFrames, SettleStart=EnterStart+EnterFrames,
           Duration=SettleStart+SettleFrames };
    int age=-1;
    void begin(){age=0;}
    void advance(){if(active())++age;}
    bool active() const{return age>=0&&age<Duration;}
    bool defeatedVisible() const{return active()&&age<DefeatFrames;}
    bool incomingVisible() const{return !active()||age>=EnterStart;}
    bool travelling() const{return active()&&age>=DefeatFrames&&age<EnterStart;}
    float distance() const{
        const float t=std::max(0.f,std::min(1.f,(age-DefeatFrames)/(float)TravelFrames));
        return TravelDistance*t*t*(3-2*t);
    }
    float arrival() const{return std::max(0.f,std::min(1.f,(age-EnterStart)/(float)EnterFrames));}
    float defeatAlpha() const{return std::max(0.f,1.f-age/(float)DefeatFrames);}
    float speed() const{
        if(travelling())return 3.f*std::min(1.f,(age-DefeatFrames)/18.f);
        if(active()&&age>=EnterStart&&age<SettleStart)return 3.f*(1.f-arrival());
        return 0;
    }
    float incomingX(float offscreen,float home) const{
        const float t=arrival(),ease=1-(1-t)*(1-t);
        return offscreen+(home-offscreen)*ease;
    }
};
// Monsters materialize on their fixed foot anchor; only opacity and the native heart animate.
struct SummonPose {
    float lift=0;        // 발이 바닥에서 떠오른 높이(640 폭 기준 픽셀, 화면 배율 s 를 곱해 쓴다)
    float zoomMul=1;     // 몬스터 배율에 곱하는 값
    int alpha=32;        // 0~32
    bool flipped=false;  // true 면 기본 방향의 반대를 본다
    int heartMotion=0;   // summonMotion 첨자(0~29)
    bool landed=true;
};
inline SummonPose summonPose(int frame,int frames) {
    SummonPose p;
    if(frames<=0||frame>=frames)return p;
    const float t=std::max(0.f,std::min(1.f,frame/(float)std::max(1,frames-1)));
    const float ease=t*t*(3.f-2.f*t);
    p.alpha=12+(int)(20*ease); // Start translucent, then reveal the original colors.
    p.heartMotion=std::min(29,frame*30/frames);
    p.landed=false;
    return p;
}
struct EnemyPhases {
    int approach=0,attack=30,recovery=12,returnFrames=0;
    void begin(int walkFrames,int attackFrames,int backFrames=-1,int restFrames=12){
        approach=std::max(0,walkFrames);attack=std::max(30,attackFrames);
        returnFrames=backFrames<0?approach:std::max(0,backFrames);recovery=std::max(0,restFrames);
    }
    int returnStart() const {return approach+attack;}
    int recoveryStart() const {return returnStart()+returnFrames;}
    int end() const {return recoveryStart()+recovery;}
    int impact() const {return approach+attack/2;}
    bool walkingIn(int elapsed) const {return elapsed>=0&&elapsed<approach;}
    bool walkingBack(int elapsed) const {return elapsed>=returnStart()&&elapsed<recoveryStart();}
};
inline float walkProgress(const std::vector<float>& distance,float phase){
    if(distance.size()<2||distance.back()<=0)return 0;
    const float position=std::max(0.f,std::min(1.f,phase))*(distance.size()-1);
    const int index=std::min((int)distance.size()-2,(int)position);
    return (distance[index]+(distance[index+1]-distance[index])*(position-index))/distance.back();
}
// Damage is committed once, at impact; the next actor waits for recovery as well.
struct Timeline {
    int elapsed=0,release=0,impact=0,end=0;
    bool applied=false;
    void begin(int motionEnd,int releaseFrame,int flightFrames,int recovery=8) {
        elapsed=0;applied=false;
        release=std::max(1,releaseFrame);
        impact=release+std::max(0,flightFrames);
        end=std::max(motionEnd,impact)+std::max(1,recovery);
    }
    bool advance() {
        ++elapsed;
        if(!applied&&elapsed>=impact){applied=true;return true;}
        return false;
    }
    bool flying() const {return elapsed>=release&&elapsed<impact;}
    bool finished() const {return elapsed>=end;}
};
struct DeckPosition {float x,y;};
// 데크의 줄 간격. 히어로 뒤 첫 동료까지의 거리(DeckGap)가 동료 사이 간격의 기준이다 -
// 둘이 같아야 "히어로 - 동료 - 동료" 가 한 줄로 고르게 선다. 자리가 모자라면 그만큼 좁힌다.
constexpr float DeckGap=52.f;
// The board's rightmost column is the front on BOTH sides. Mirror only the
// world pose; never invert the opponent's saved board or sort by crew identity.
inline DeckPosition formationPosition(int col,int row,int w,int h,int columns,int rows,
 int viewportWidth,float heroX,float ground,float scale,int direction,int rearHeroes){
 const float captain=direction<0?viewportWidth-heroX:heroX;
 const float front=captain-(DeckGap+rearHeroes*HeroRearSpacing)*scale;
 const float back=front-std::min(220.f,(columns-1)*44.f)*scale;
 // Each column owns one bounded longitudinal band. Upper cards lead;
 // lower cards step back within that band, stopping before the left column.
 const float pitch=(front-back)/std::max(1,columns);
 const float column=std::max(0.f,std::min((float)std::max(0,columns-1),col+(w-1)*.5f));
 const float depth=std::max(0.f,std::min(1.f,row/(float)std::max(1,rows-h)));
 const float x=back+(column+1)*pitch-depth*pitch*.8f;
 // Board rows are inventory geometry, not elevated lanes in the world.
 // All grounded residents share the captain's rail baseline. Their native
 // motion can still jump or fly without moving the formation's foot anchor.
 return {direction<0?viewportWidth-x:x,ground};
}
// Resolve only occupied seats. A lower row must not erase almost all of the
// next column's spacing. Retain board order, ground and native actor zoom.
inline std::vector<DeckPosition> separateFormation(std::vector<DeckPosition> positions,
 int viewportWidth,float heroX,float scale,int direction,int rearHeroes){
 if(positions.size()<2)return positions;
 const float captain=direction<0?viewportWidth-heroX:heroX;
 const float front=captain-(DeckGap+rearHeroes*HeroRearSpacing)*scale;
 const float left=std::min(front,20.f*scale);
 const float gap=std::min(DeckGap*scale,std::max(0.f,front-left)/(positions.size()-1));
 std::vector<int> order;for(int i=0;i<(int)positions.size();++i){order.push_back(i);if(direction<0)positions[i].x=viewportWidth-positions[i].x;}
 std::stable_sort(order.begin(),order.end(),[&](int a,int b){return positions[a].x<positions[b].x;});
 for(int i=0;i<(int)order.size();++i)positions[order[i]].x=std::max(i?positions[order[i-1]].x+gap:left,std::min(front,positions[order[i]].x));
 positions[order.back()].x=std::min(front,positions[order.back()].x);
 for(int i=(int)order.size()-2;i>=0;--i)positions[order[i]].x=std::min(positions[order[i]].x,positions[order[i+1]].x-gap);
 if(direction<0)for(auto& p:positions)p.x=viewportWidth-p.x;
 return positions;
}
inline DeckPosition position(int index,int count,float right,float ground,float scale,float availableWidth) {
    const float step=std::min(DeckGap*scale,std::max(0.f,availableWidth)/std::max(1,count-1));
    return {right-index*step,ground};
}
}
