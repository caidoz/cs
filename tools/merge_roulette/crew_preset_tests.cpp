#include "../../Classes/MergeRouletteModel.h"
#include "../../Classes/GridItemCatalog.h"
#include "../../Classes/CrewPreset.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
 assert(CrewPreset::slots(0)==0&&CrewPreset::slots(1)==1&&CrewPreset::slots(9)==1&&CrewPreset::slots(10)==2&&CrewPreset::slots(29)==2&&CrewPreset::slots(30)==3);
 int packed=0;for(int i=0;i<3;++i)assert(CrewPreset::get(packed,i)==-1);
 for(int i=0;i<3;++i)packed=CrewPreset::set(packed,i,63-i);
 for(int i=0;i<3;++i)assert(CrewPreset::get(packed,i)==63-i);
 packed=CrewPreset::set(packed,1,-1);assert(CrewPreset::get(packed,0)==63&&CrewPreset::get(packed,1)==-1&&CrewPreset::get(packed,2)==61);
 std::vector<Block> items;
 for(int hero=0;hero<3;++hero){Block b;b.family=Sword;b.weaponHero=hero;b.visualW=GridItems::WeaponColumns(hero,34);b.visualH=GridItems::WeaponRows(hero,34);items.push_back(b);}
 for(int i=0;i<3;++i){Block b;b.family=i;b.crew=i;b.level=6;items.push_back(b);}
 int minimum=0;
 for(int width=4;width<=8;++width){Run r;r.shape.width=width;r.shape.height=4;for(int y=0;y<Height;++y)r.shape.rows[y]=y<4?(1u<<width)-1:0;
 const bool fits=r.packOpening(items);if(width==4)assert(!fits);
 if(fits){assert(r.boardResolved());if(!minimum){minimum=width*4;printf("Minimum footprint: %dx4 = %d cells\n",width,minimum);for(int n=0;n<6;++n){const auto& b=r.board[n];printf("piece %d: %dx%d at (%d,%d) rotated=%d\n",n,Wide(b),Tall(b),b.x,b.y,b.rot);}}}
 }
 assert(minimum==20);
 {
  Run r;r.setBattleShape(0);std::vector<Block> weapons(items.begin(),items.begin()+3),crew(items.begin()+3,items.end());
  for(auto& b:crew)b.level=1;
  assert(r.start({Sword,Armor,Boots},nullptr,false,false,&weapons,&crew));
  assert(r.board.size()==6&&r.boardResolved()&&r.spins==SpinLimit);
  const auto wire=r.encode();Run restored;assert(restored.decode(wire)&&restored.encode()==wire);
  assert(!restored.start({Sword,Armor,Boots},nullptr,false,false,&weapons,&crew)&&restored.encode()==wire);
 }
 // Every actual weapon variant combination must pack, not only the last tier.
 for(int a=0;a<35;++a)for(int b=0;b<35;++b)for(int c=0;c<35;++c){auto check=items;int details[]={a,b,c};for(int h=0;h<3;++h){check[h].visualW=GridItems::WeaponColumns(h,details[h]);check[h].visualH=GridItems::WeaponRows(h,details[h]);}
 Run r;r.shape.width=5;r.shape.height=4;for(int y=0;y<Height;++y)r.shape.rows[y]=y<4?31:0;assert(r.packOpening(check)&&r.boardResolved());}
 puts("PASS unlock thresholds, packed presets, geometric packing of 42,875 weapon combinations");
}
