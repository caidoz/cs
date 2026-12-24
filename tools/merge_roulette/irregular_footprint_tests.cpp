#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <iostream>
using namespace MergeRoulette;
Block gear(int w,int h,unsigned cells,int x,int y){Block b;b.family=Sword;b.level=1;b.x=x;b.y=y;b.visualW=w;b.visualH=h;b.cells=cells;b.geometryExplicit=true;return b;}
static void targetedDropRegression(){
 int cases=0;
 for(bool tray:{false,true})for(bool reverse:{false,true})for(bool fillHole:{false,true})for(int mt=0;mt<4;++mt)for(int tt=0;tt<4;++tt){
  Run r;r.choosing=false;r.setBattleShape(0,4);r.setVitals(100,20);r.rng=777;r.spins=2;r.battleEnergy=4;r.crewCooldown[5]=2;
  Block moving=gear(1,2,0,6,0);moving.level=2;moving.ownedId=1;moving.ownedPower=100;moving.ownedDetail=0;moving.ownedW=1;moving.ownedH=2;SetTurns(moving,mt);
  Block target=gear(3,3,0x722,2,0);target.level=2;SetTurns(target,tt);
  if(tray){r.board.push_back(target);r.tray.push_back(moving);}
  else r.board=reverse?std::vector<Block>{target,moving}:std::vector<Block>{moving,target};
  if(fillHole){bool found=false;for(int y=0;y<Tall(target)&&!found;++y)for(int x=0;x<Wide(target)&&!found;++x)if(!Occupies(target,x,y)){Block other=gear(1,1,0,target.x+x,target.y+y);other.family=Armor;r.board.push_back(other);found=true;}assert(found);}
  const int source=tray?0:reverse?1:0,targetIndex=tray||reverse?0:1;
  assert(r.boardResolved());Block preview;assert(r.mergedPreview(targetIndex,moving,tray?-1:source,preview));
  int tx=-1,ty=-1;for(int y=0;y<r.shape.height&&tx<0;++y)for(int x=0;x<r.shape.width&&tx<0;++x)if(r.at(x,y)==targetIndex){tx=x;ty=y;}
  assert(tx>=0);const auto oldCount=r.board.size(),oldSeq=r.mergeSeq;
  assert(r.drop(tray,source,tx+.5f+(Wide(moving)-1)*.5f,ty+.5f+(Tall(moving)-1)*.5f));
  assert(r.mergeSeq==oldSeq+1&&r.board.size()==oldCount+(tray?0:-1)&&r.tray.empty());
  int merged=0,others=0;for(const auto& b:r.board){if(b.family==Sword){assert(b.level==3&&b.ownedId==1&&b.ownedPower==100);++merged;}else{assert(b.family==Armor&&b.level==1);++others;}}
  assert(merged==1&&others==int(fillHole)&&r.boardResolved());assert(r.rng==777&&r.spins==2&&r.battleEnergy==4&&r.lives==100&&r.crewCooldown[5]==2);
  Run loaded;const auto encoded=r.encode();assert(loaded.decode(encoded)&&loaded.encode()==encoded);++cases;
 }
 // A deliberately selected terminal pair rejects without becoming an overlapping move.
 Run terminal;terminal.choosing=false;terminal.setBattleShape(0,4);auto a=gear(1,2,0,0,0),b=gear(3,3,0x722,2,0);a.level=b.level=MaxLevel;terminal.board={a,b};const auto before=terminal.encode();assert(!terminal.drop(false,0,3.5f,1.f)&&terminal.encode()==before);
 std::cout<<"PASS "<<cases<<" targeted irregular drops: all rotations, tray/board order, occupied holes, owned identity, resources/cooldowns and save roundtrip; terminal rejection\n";
}
int main(){
 targetedDropRegression();
 for(int t=0;t<18;++t)for(int d=0;d<(t<3?35:8);++d){
  auto a=EquipmentFootprint::of(t,d),b=a;assert((a.w>=1&&a.w<=4&&a.h>=1&&a.h<=4)||(t==0&&d==25&&a.w==1&&a.h==5&&a.cells==0));int n=EquipmentFootprint::count(a);assert(n>0);
  for(int k=0;k<4;++k){auto c=EquipmentFootprint::turn(b);assert(EquipmentFootprint::count(c)==n);for(int y=0;y<b.h;++y)for(int x=0;x<b.w;++x)assert(EquipmentFootprint::at(b,x,y)==EquipmentFootprint::at(c,b.h-1-y,x));b=c;}
  assert(a.w==b.w&&a.h==b.h&&a.cells==b.cells);
 }
 for(int d=0;d<35;++d){auto base=kInventoryBoomerangShapes[d];auto corrected=EquipmentFootprint::of(2,d);auto expected=EquipmentFootprint::turn(EquipmentFootprint::turn({base.cols,base.rows,base.cells}));assert(corrected.cells==expected.cells);}
 auto tree=EquipmentFootprint::of(0,20);assert(tree.w==3&&tree.h==3&&tree.cells==0x722&&EquipmentFootprint::count(tree)==5);
 Run treeRun;treeRun.choosing=false;treeRun.setBattleShape(0);treeRun.board.push_back(gear(3,3,tree.cells,0,0));assert(treeRun.freeCells()==15);for(int y=1;y<3;++y)for(int x:{0,2}){auto fill=gear(1,1,0,x,y);assert(treeRun.fits(fill));treeRun.board.push_back(fill);}assert(treeRun.boardResolved()&&treeRun.freeCells()==11);
 auto boot=EquipmentFootprint::of(15,0);assert(boot.w==1&&boot.h==1&&boot.cells==0&&EquipmentFootprint::count(boot)==1);
 for(int t=3;t<18;++t)for(int d=0;d<8;++d){auto f=EquipmentFootprint::of(t,d);const bool big=(t==6&&(d==0||d==1||d>=5))||((t==7||t==8)&&d>=6);assert(f.w==1&&f.cells==0&&f.h==(big?2:1));}
 // The approved open boomerang32 uses eight cells within3x3;
 // keep the synthetic five-cell cross below to exercise interlocking holes.
 auto ranged=EquipmentFootprint::of(2,31);assert(ranged.w==3&&ranged.h==3&&EquipmentFootprint::count(ranged)==8);
 Run r;r.choosing=false;r.setBattleShape(0);Block large=gear(3,3,0x272,0,0);r.board.push_back(large);
 assert(r.at(0,0)==-1&&r.at(1,0)==0&&r.freeCells()==15);
 r.tray.push_back(gear(1,1,0,-1,-1));assert(r.drop(true,0,.5f,.5f));assert(r.board.size()==2&&r.board[0].level==1&&r.board[1].level==1);assert(r.boardResolved()&&r.at(0,0)==1);
 for(auto xy: {std::pair<int,int>{2,0},{0,2},{2,2}}){auto small=gear(1,1,0,xy.first,xy.second);assert(r.fits(small));r.board.push_back(small);}
 assert(r.boardResolved()&&r.freeCells()==11);
 auto collision=gear(1,1,0,1,1);assert(!r.fits(collision));
 Run locked;locked.choosing=false;locked.tray.push_back(gear(1,1,0,-1,-1));locked.attacking=true;assert(!locked.autoPlace(0));locked.attacking=false;locked.lost=true;assert(!locked.autoPlace(0));
 Run origin;origin.choosing=false;origin.setBattleShape(0);origin.board.push_back(gear(1,1,0,0,0));origin.tray.push_back(gear(2,2,0x23,-1,-1));
 assert(origin.place(true,0,0,0,false)&&origin.board.size()==2&&origin.board[0].level==1&&origin.board[1].level==1&&origin.boardResolved());
 Run automatic;automatic.choosing=false;automatic.setBattleShape(0);automatic.board.push_back(gear(1,1,0,0,0));automatic.tray.push_back(gear(2,2,0x23,-1,-1));assert(automatic.autoPlace(0)&&automatic.board.size()==2&&automatic.board[1].x==0&&automatic.board[1].y==0);
 auto wire=r.encode();assert(wire.find("MR3 35 ")==0);Run loaded;assert(loaded.decode(wire)&&loaded.encode()==wire&&loaded.boardResolved()&&loaded.at(0,0)==1);
 Run square;square.choosing=false;square.setBattleShape(0);square.board.push_back(gear(2,2,0x32,0,0));assert(square.at(0,1)==-1&&square.at(0,0)==0);assert(square.rotate(0));assert(square.at(0,0)==-1&&square.at(1,1)==0);assert(square.rotate(0));assert(QuarterTurns(square.board[0])==2&&square.at(1,0)==-1);assert(square.rotate(0));assert(QuarterTurns(square.board[0])==3&&square.at(1,1)==-1);assert(square.rotate(0));assert(QuarterTurns(square.board[0])==0&&square.at(0,1)==-1);
 Stats st;st.weapon=100;r.enemyHp=r.enemyMax=100000;r.setVitals(10000,1000);long long damage=r.preview(st);assert(damage>0&&r.attack(st));auto paid=r.encode();Run pending;assert(pending.decode(paid)&&pending.encode()==paid);assert(pending.board.size()==5&&pending.shots.size()==r.shots.size());while(pending.step()){}pending.finish();assert(pending.enemyHp<100000);
 Run migration;migration.choosing=false;migration.setBattleShape(0);migration.board={gear(1,2,0,4,2),gear(1,1,0,0,0)};migration.rng=123;migration.spins=2;migration.setVitals(100,0);migration.lives=19;migration.battleEnergy=3;
 auto authored=[](const Block&){return EquipmentFootprint::Shape{3,3,0x272};};
 migration.attacking=true;assert(!migration.restoreFootprints(authored)&&Wide(migration.board[0])==1);migration.attacking=false;
 assert(migration.restoreFootprints(authored));assert(migration.board.size()+migration.tray.size()==2&&migration.rng==123&&migration.spins==2&&migration.lives==19&&migration.battleEnergy==3);
 for(const auto& b:migration.board)assert(migration.fits(b,-1,-1,true));auto migrated=migration.encode();Run replay;assert(replay.decode(migrated)&&replay.encode()==migrated);assert(!migration.restoreFootprints(authored));
 Run compact;compact.choosing=false;compact.setBattleShape(0);compact.setVitals(100,0);compact.rng=456;compact.spins=3;Block worn;worn.family=Armor;worn.level=4;worn.x=1;worn.y=0;worn.ownedId=12345;worn.ownedDetail=6;worn.ownedGrade=2;worn.ownedPower=345;worn.ownedW=2;worn.ownedH=3;worn.geometryExplicit=true;SetTurns(worn,1);compact.board.push_back(worn);assert(compact.freeCells()==14);
 const auto compactShape=[](const Block&){return EquipmentFootprint::of(6,6);};compact.attacking=true;assert(!compact.restoreFootprints(compactShape));compact.attacking=false;assert(compact.restoreFootprints(compactShape));const auto& kept=compact.board[0];assert(compact.board.size()==1&&compact.tray.empty()&&compact.freeCells()==18&&Wide(kept)==2&&Tall(kept)==1&&kept.ownedId==12345&&kept.level==4&&kept.ownedPower==345&&kept.ownedGrade==2&&compact.rng==456&&compact.spins==3&&compact.lives==100);Run compactLoaded;auto compactWire=compact.encode();assert(compactLoaded.decode(compactWire)&&compactLoaded.encode()==compactWire);
 MergeBoard::SetLegacyGearShape(0,1,1,2);Run implicit;implicit.choosing=false;implicit.setBattleShape(0);Block plain;plain.family=Sword;plain.x=plain.y=0;implicit.board.push_back(plain);implicit.crewCooldown[6]=1;implicit.setVitals(1000,0);implicit.enemyHp=implicit.enemyMax=10000;assert(implicit.attack(st));auto runtimeWire=implicit.encode();assert(runtimeWire.find("MR3 35 ")==0);Run runtimeCopy;assert(runtimeCopy.decode(runtimeWire)&&runtimeCopy.encode()==runtimeWire);
 std::cout<<"PASS 225 authored shapes, four-turn cell invariance, square holes, interlocking hit/drag/merge, paid attack/save roundtrip and combat damage\n";
}
