// 모드 안내(공성전 · 보스 습격). Included inside Func_MergeRoulette.cpp's private namespace.
//
//그 모드에 처음 들어갔을 때 한 번만 쪽을 넘기며 알려 준다. 본 것은 로비 힌트와 같은 저장 비트
//(CastleTutorial::HintRaid · HintSiege)에 남는다. 끝까지 보거나 「건너뛰기」를 눌러야 본 것이 되고,
//도중에 나가면 다음에 다시 나온다. 마스크·카드·손가락은 첫 튜토리얼과 같은 것(CastleModeGuideDraw)이다.
namespace ModeGuide {
struct Session {
    int bit=0,page=-1,pages=0,finger=-1;bool onSkipDown=false;
    int skip[4]={0,0,0,0};
    std::chrono::steady_clock::time_point since;
    bool running()const{return page>=0;}
    void begin(int hintBit,int count){
        if(running()||!CastleModeGuideAllowed()||CastleTutorialHintSeen(hintBit))return;
        bit=hintBit;pages=count;page=0;finger=-1;skip[2]=0;since=std::chrono::steady_clock::now();
    }
    float age()const{return std::chrono::duration<float>(std::chrono::steady_clock::now()-since).count();}
    //카드가 뜨기도 전에 누른 손가락이 쪽을 넘기지 않게 한다.
    bool readable()const{return age()>.5f;}
    void finish(){page=-1;finger=-1;CastleModeGuideDone(bit);}
    void next(){since=std::chrono::steady_clock::now();skip[2]=0;finger=-1;if(++page>=pages)finish();}
    void stop(){page=-1;finger=-1;skip[2]=0;}
    bool onSkip(float x,float y)const{return skip[2]>0&&Box{skip[0],skip[1],skip[2],skip[3]}.has(x,y);}
    //「건너뛰기」와, 읽는 쪽(observe)의 "아무 데나 누르면 계속". 안내 중의 터치는 모두 여기서 끝난다.
    bool touch(int phase,int id,float x,float y,bool observe){
        if(phase==0){if(finger<0){finger=id;onSkipDown=onSkip(x,y);}return true;}
        if(id!=finger||(phase!=2&&phase!=3))return true;
        finger=-1;
        if(phase!=2)return true;
        if(onSkipDown){if(onSkip(x,y)){PlayMusic(M_BUTTON);finish();}}
        else if(observe&&readable()){PlayMusic(M_BUTTON);next();}
        return true;
    }
    //밝힐 네모 한둘과 글. hand 가 있으면 그 네모 위에 손가락을 올린다.
    void draw(const Box* boxes,int count,const char* title,const char* text,bool observe,const Box* hand=nullptr){
        if(!running())return;
        int rects[2][4]={};
        for(int i=0;i<count&&i<2;++i){rects[i][0]=boxes[i].x;rects[i][1]=boxes[i].y;rects[i][2]=boxes[i].w;rects[i][3]=boxes[i].h;}
        int at[2]={0,0};if(hand){at[0]=hand->x+hand->w/2;at[1]=hand->y-hand->h/2;}
        CastleModeGuideDraw(rects,std::max(1,std::min(2,count)),title,text,page,pages,observe,age(),hand?at:nullptr,skip);
    }
};
}
