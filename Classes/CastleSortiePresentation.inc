// Visual identities follow individual board residents, including duplicate crews.
void resetCastleSorties(bool settled){
 castleSorties.clear();heroSortieAge=settled?CastleSortieFrames:0;
 partySortieAge=settled?CastleSortieFrames+20:0;
 for(int i=0;i<(int)run.board.size();++i){const auto& b=run.board[i];
  if(b.family<Roles&&b.crew>=0)castleSorties.push_back({b,i,settled?CastleSortieFrames:-1,0});
 }
 openingWeaponPending=!settled;
}
bool castleSortiesArriving(){
 if(heroSortieAge>=0&&heroSortieAge<CastleSortieFrames)return true;
 for(int h=1;h<3;++h)if(IsGetHero(h)&&partySortieAge>=0&&partySortieAge<CastleSortieFrames+h*10)return true;
 for(const auto& a:castleSorties)if(a.age>=0&&a.age<CastleSortieFrames+a.delay)return true;
 return false;
}
void advanceCastleSorties(int steps){
 if(siegeActive||defenseOn())return;
 if(heroSortieAge>=0)heroSortieAge=std::min((int)CastleSortieFrames,heroSortieAge+steps);
 if(partySortieAge>=0)partySortieAge=std::min((int)CastleSortieFrames+20,partySortieAge+steps);
 std::vector<CastleSortie> next;std::vector<bool> used(castleSorties.size(),false);int stagger=0;
 for(int i=0;i<(int)run.board.size();++i){const auto& b=run.board[i];if(b.family>=Roles||b.crew<0)continue;
  int found=-1;
  for(int pass=0;pass<2&&found<0;++pass)for(int j=0;j<(int)castleSorties.size();++j){const auto& a=castleSorties[j];
   if(!used[j]&&a.block.crew==b.crew&&a.block.level==b.level&&(pass|| (a.block.x==b.x&&a.block.y==b.y))){found=j;break;}
  }
  CastleSortie a={b,i,-1,0};if(found>=0){used[found]=true;a=castleSorties[found];a.block=b;a.index=i;}
  const bool merged=deckMerge.time.running()&&deckMerge.result.crew==b.crew&&deckMerge.result.x==b.x&&deckMerge.result.y==b.y;
  if(merged)a.age=CastleSortieFrames;
  else if(gridBlockLanded(i)||(i>=3&&introElapsed>=3.6f)){
   if(a.age<0){a.age=0;a.delay=stagger++*10;}
   else a.age=std::min(CastleSortieFrames+a.delay,a.age+steps);
  }
  next.push_back(a);
 }
 castleSorties.swap(next);

}
int castleSortieAge(int index){for(const auto& a:castleSorties)if(a.index==index)return a.age<0?-1:std::max(0,a.age-a.delay);return CastleSortieFrames;}
struct SortiePose {float x,y;bool visible,running;int direction;};
bool castleSortieOnFoot(int age){
 const float t=age/(float)CastleSortieFrames;
 return (t>=.18f&&t<.34f)||(t>=.58f&&t<1.f);
}
SortiePose castleSortiePose(const Box& door,float targetX,float targetY,float scale,int age){
 const float t=std::max(0.f,std::min(1.f,age/(float)CastleSortieFrames));
 const float fromX=door.x+door.w*.5f,fromY=door.y-door.h,side=targetX>=fromX?1.f:-1.f;
 const float stepX=fromX+side*std::min(40*scale,std::abs(targetX-fromX)*.35f);
 SortiePose p={fromX,fromY,t>=.12f,t>=.18f&&t<1,side>0?RIGHT:LEFT};
 if(t<.34f){const float q=BaseCamp::ease(t,.12f,.34f);p.x=fromX+(stepX-fromX)*q;}
 else if(t<.58f){const float q=(t-.34f)/.24f;p.x=stepX;p.y=fromY+(targetY-fromY)*q+std::sin(q*3.14159265f)*18*scale;}
 else{const float q=BaseCamp::ease(t,.58f,1.f);p.x=stepX+(targetX-stepX)*q;p.y=targetY;}
 if(t>=1){p.x=targetX;p.y=targetY;p.direction=RIGHT;}
 return p;
}
float castleSortieDoorOpen(){
 float open=0;
 const auto phase=[](int age){const float t=age/(float)CastleSortieFrames;return BaseCamp::ease(t,0,.12f)*(1-BaseCamp::ease(t,.42f,.65f));};
 if(heroSortieAge>=0&&heroSortieAge<CastleSortieFrames)open=phase(heroSortieAge);
 for(int h=1;h<3;++h)if(IsGetHero(h)&&partySortieAge>=h*10&&partySortieAge<CastleSortieFrames+h*10)open=std::max(open,phase(partySortieAge-h*10));
 for(const auto& a:castleSorties)if(a.age>=a.delay&&a.age<a.delay+CastleSortieFrames)open=std::max(open,phase(a.age-a.delay));
 return open;
}
