#include "../../output/qa-autonomous-5h-20261207/PublicProfileModel.h"
#include <fstream>
#include <iostream>
int main(){
 std::ifstream input("output/qa-autonomous-5h-20261207/pvp-chip-public-profile.txt");std::string line;
 while(std::getline(input,line)){auto tab=line.find('\t');if(tab==std::string::npos)continue;auto key=line.substr(0,tab),value=line.substr(tab+1);
  if(key.find("-run")!=std::string::npos){MergeRoulette::Run run;std::cout<<key<<" decode "<<run.decode(value)<<" resolved "<<run.boardResolved()<<"\n";}
  if(key.find("-stats")!=std::string::npos){std::istringstream s(value);long long n;int count=0;while(s>>n)++count;std::cout<<key<<" numbers "<<count<<" expected "<<6+MergeRoulette::GearCount*MergeRoulette::MaxLevel+64*3<<"\n";}
 }
}
