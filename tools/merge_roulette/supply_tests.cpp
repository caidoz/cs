#include "../../Classes/BattleSupplyModel.h"
#include "../../Classes/AccountLevelModel.h"
#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
#include <cstdio>
using namespace MergeRoulette;
int main(){
    assert(AccountLevel::floor(1)==300&&AccountLevel::floor(9)==5400&&AccountLevel::clearStars(0)==300&&AccountLevel::clearStars(18)==1380);
    for(int n=1;n<99;++n){
        assert(AccountLevel::legacyFloor(n+1)<=AccountLevel::floor(n));
        const long long oldNeed=AccountLevel::legacyFloor(n+1)-AccountLevel::legacyFloor(n);
        for(long long progress:{0LL,oldNeed/2,oldNeed-1}){
            const auto total=AccountLevel::normalizedTotal(n,AccountLevel::legacyFloor(n)+progress);
            assert(total==AccountLevel::floor(n)+progress);
            assert(AccountLevel::normalizedTotal(n,total)==total&&AccountLevel::advance(n,total)==n);
        }
    }
    const int levels[]={1,5,10,15,20,25,30,40,50};
    const int amounts[]={4,6,8,10,12,14,16,18,20};
    for(int i=0;i<9;++i){assert(BattleSupply::allowance(levels[i]-1)==amounts[i]);if(i)assert(BattleSupply::allowance(levels[i]-2)==amounts[i-1]);}
    for(int star=1;star<=6;++star){assert(BattleSupply::cost(star)==star);assert(BattleSupply::cost(star,true)==0);}
    for(int lv=0;lv<100;++lv){assert(BattleShape(0,0).width*4==20);assert(BattleShape(lv,4).width*4==36);}
    MergeBoard::ResetGearShapes();MergeBoard::SetGearShape(0,1,1,2);MergeBoard::SetGearShape(1,4,1,2);
    Run initial;initial.setBattleShape(0,0);initial.rng=12345;
    Block sword;sword.family=Sword;sword.x=0;sword.y=0;
    Block armor;armor.family=Armor;armor.level=4;armor.ownedId=42;armor.ownedW=1;armor.ownedH=2;armor.ownedDetail=3;armor.ownedPower=99;armor.geometryExplicit=true;armor.x=2;armor.y=1;
    std::vector<Block> board={sword,armor},tray;
    const auto before=initial.encode();Run supplied=initial;
    assert(supplied.start({Sword,Armor,Boots},nullptr,false,false,nullptr,nullptr,&board,&tray));
    assert(supplied.board.size()==2&&supplied.tray.empty()&&!supplied.choosing);
    assert(supplied.board[1].ownedId==42&&supplied.board[1].x==2&&supplied.board[1].y==1&&supplied.board[1].level==4);
    assert(supplied.spins==initial.spins&&supplied.battleEnergy==initial.battleEnergy&&!supplied.spinPending);
    Run restored;assert(restored.decode(supplied.encode()));assert(restored.board[1].ownedId==42&&restored.board[1].x==2);
    board[1].x=0;board[1].y=0;Run invalid=initial;
    assert(!invalid.start({Sword,Armor,Boots},nullptr,false,false,nullptr,nullptr,&board,&tray));assert(invalid.encode()==before);
    board.clear();assert(!invalid.start({Sword,Armor,Boots},nullptr,false,false,nullptr,nullptr,&board,&tray));
    board={sword};tray={armor};tray[0].x=tray[0].y=-1;
    assert(invalid.start({Sword,Armor,Boots},nullptr,false,false,nullptr,nullptr,&board,&tray));assert(invalid.tray.size()==1&&invalid.board.size()==1);
    Run legacy=initial;assert(legacy.start({Sword,Armor,Boots}));assert(legacy.board.size()==3);
    Block tree=sword;tree.level=4;tree.ownedId=888;tree.ownedDetail=20;tree.ownedW=tree.ownedH=3;tree.cells=0x722;tree.geometryExplicit=true;
    armor.x=0;armor.y=1;board={tree,armor};tray.clear();Run holes=initial;
    assert(holes.start({Sword,Armor,Boots},nullptr,false,false,nullptr,nullptr,&board,&tray));
    assert(holes.boardResolved()&&holes.at(0,1)==1&&holes.at(1,1)==0&&holes.at(2,2)==-1);
    assert(restored.decode(holes.encode())&&restored.boardResolved()&&restored.board[0].cells==0x722);
    std::puts("PASS supply thresholds, star costs, paid capacity, exact preparation, atomic rejection, overflow, save reload and legacy opening");
}
