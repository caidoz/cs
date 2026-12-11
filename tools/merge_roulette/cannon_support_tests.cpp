#include "../../Classes/MergeRouletteModel.h"
#include <cassert>
using namespace MergeRoulette;
int main(){
 Run r; Stats st; st.crew[36].cannonSupportPct=8;
 assert(r.cannonQuote(st,101)==101);
 Block b;b.family=2;b.crew=36;b.level=4;b.x=0;b.y=0;
 r.tray.push_back(b);assert(r.cannonQuote(st,101)==101);
 r.board.push_back(b);assert(r.cannonQuote(st,101)==133);
 r.board.push_back(b);assert(r.cannonQuote(st,101)==133);
 r.board[1].level=6;assert(r.cannonQuote(st,101)==149);
 r.board[1].crew=-1;assert(r.cannonQuote(st,101)==133);
 r.board.clear();assert(r.cannonQuote(st,101)==101);
 assert(r.cannonQuote(st,-1)==0);
}
