// Actual-play QA must let the renderer show the finger path. Keep the fast
// synchronous helper for isolated fixtures; this driver spans real frames.
struct VisibleQaDrag {
 bool active=false,document=false,cancelled=false;int frame=0,serial=0;
 Box from={},to={};cocos2d::Touch touch;std::function<void()> completed;
};
static VisibleQaDrag visibleDrag;
static void queueVisibleDrag(const Box& from,const Box& to,std::function<void()> completed={},bool document=false,bool cancelled=false){
 visibleDrag.from=from;visibleDrag.to=to;visibleDrag.frame=0;visibleDrag.active=true;
 visibleDrag.document=document;visibleDrag.cancelled=cancelled;visibleDrag.completed=completed;++visibleDrag.serial;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core){trace("FAIL visible QA drag has no Core");visibleDrag.active=false;return;}
 visibleDrag.touch.setTouchInfo(978,from.x+from.w*.5f,DY-from.y+from.h*.5f);
 core->onTouchBegan(&visibleDrag.touch,nullptr);
}
static bool stepVisibleDrag(){
 auto& d=visibleDrag;if(!d.active)return false;
 Core* core=nullptr;for(auto node:curScene->getChildren())if((core=dynamic_cast<Core*>(node)))break;
 if(!core){trace("FAIL visible QA drag has no Core");d.active=false;return true;}
 const float t=std::max(0.f,std::min(1.f,(d.frame-5)/24.f));
 const float x0=d.from.x+d.from.w*.5f,y0=d.from.y-d.from.h*.5f,x1=d.to.x+d.to.w*.5f,y1=d.to.y-d.to.h*.5f;
 d.touch.setTouchInfo(978,x0+(x1-x0)*t,DY-(y0+(y1-y0)*t));
 if(d.frame<36)core->onTouchMoved(&d.touch,nullptr);
 else{if(d.cancelled)core->onTouchCancelled(&d.touch,nullptr);else core->onTouchEnded(&d.touch,nullptr);d.active=false;if(d.completed)d.completed();}
 if(d.document&&(d.frame==3||d.frame==19||d.frame==36)){
  char name[96];snprintf(name,sizeof(name),"qa-visible-drag-%03d-%s",d.serial,d.frame==3?"before":d.frame==19?"moving":"after");capture(name);
 }
 ++d.frame;return true;
}
