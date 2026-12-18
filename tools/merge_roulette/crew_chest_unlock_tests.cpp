#include "CrewChestUnlock.h"
#include <cassert>
#include <iostream>
int main(){
 using namespace CrewChestUnlock;
 State freshAccount;fresh(freshAccount);assert(!freshAccount.legacyCatalog);
 int previous=0;
 for(int castle=0;castle<19;++castle){int n=0;for(int c=0;c<64;++c)if(castleAllows(freshAccount,c,castle))++n;assert(n>previous);previous=n;}
 assert(previous==64);assert(!castleAllows(freshAccount,-1,18)&&!castleAllows(freshAccount,64,18));
 for(int c=0;c<64;++c){assert(!castleAllows(freshAccount,c,RequiredCastle[c]-1));assert(castleAllows(freshAccount,c,RequiredCastle[c]));}
 State oldAccount;migrate(oldAccount);assert(oldAccount.version==1&&oldAccount.legacyCatalog==1);
 for(int c=0;c<64;++c)assert(castleAllows(oldAccount,c,0));
 migrate(freshAccount);assert(!freshAccount.legacyCatalog);migrate(oldAccount);assert(oldAccount.legacyCatalog==1);
 for(const auto& source:{freshAccount,oldAccount}){State loaded;for(int n=0;n<WireSize;++n)read(loaded,n,byte(source,n));migrate(loaded);assert(loaded.version==source.version&&loaded.legacyCatalog==source.legacyCatalog);}
 std::cout<<"PASS castle boundaries, 64 identities, fresh/legacy migration and wire roundtrip\n";
}
