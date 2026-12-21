#include "../../Classes/MergeCombatPresentation.h"
#include <cassert>
#include <cmath>
#include <cstdio>
using namespace MergeCombat;
int main(){
 for(float scale:{.5f,1.f,1.6875f}){
  const int width=(int)(640*scale);const float hero=307*scale,ground=500*scale;
  std::vector<DeckPosition> original;
  for(auto cell:std::vector<DeckPosition>{{1,0},{4,0},{2,2}})original.push_back(formationPosition((int)cell.x,(int)cell.y,1,2,5,4,width,hero,ground,scale,1,0));
  assert(original[2].x-original[0].x<8*scale); // User's actual grid geometry.
  auto fixed=separateFormation(original,width,hero,scale,1,0);
  assert(fixed[2].x-fixed[0].x>=51.99f*scale&&fixed[1].x-fixed[2].x>=51.99f*scale);
  for(const auto& p:fixed)assert(p.y==ground&&p.x>=20*scale&&p.x<=hero-52*scale);
  auto reverse=original;for(auto& p:reverse)p.x=width-p.x;
  reverse=separateFormation(reverse,width,width-hero,scale,-1,0);
  for(int i=0;i<3;++i)assert(std::abs(reverse[i].x+fixed[i].x-width)<.01f&&reverse[i].y==ground);
  std::swap(original[0],original[2]);auto reordered=separateFormation(original,width,hero,scale,1,0);
  assert(std::abs(reordered[0].x-fixed[2].x)<.01f&&std::abs(reordered[2].x-fixed[0].x)<.01f);
  std::vector<DeckPosition> crowd;for(int i=0;i<8;++i)crowd.push_back(formationPosition(i%4,i/4*2,1,2,5,4,width,hero,ground,scale,1,0));
  auto packed=separateFormation(crowd,width,hero,scale,1,0);std::sort(packed.begin(),packed.end(),[](DeckPosition a,DeckPosition b){return a.x<b.x;});
  for(int i=1;i<8;++i)assert(packed[i].x-packed[i-1].x>=33*scale);
  for(auto p:packed)assert(p.x>=19.99f*scale&&p.x<=hero-51.99f*scale&&p.y==ground);
 }
 puts("PASS reported grid gap, duplicates/order, dense bounds, mirror, 3 scales and unchanged ground");
}
