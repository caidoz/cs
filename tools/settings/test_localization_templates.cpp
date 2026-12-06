#include "../../Classes/LocalizationTemplate.h"
#include <cassert>
#include <cstdio>
int main(){
 using namespace LocalizationTemplate;
 auto source=split("Gold %lld / %lld (%.1f%%)");assert(source.formats.size()==3);
 auto patternValue=std::regex(pattern(source));std::smatch m;std::string actual="Gold 1,234 / 9,000 (12.5%)";
 assert(std::regex_match(actual,m,patternValue)&&m.size()==4&&m[1]=="1,234"&&m[3]=="12.5");
 auto french=split("Or %lld / %lld (%.1f%%)");assert(french.formats==source.formats);
 assert(fill(french,{"1,234","9,000","12.5"})=="Or 1,234 / 9,000 (12.5%)");
 source=split("|r%s|s requires %+08d coins.");actual="|rWooden Club|s requires +0000012 coins.";
 assert(std::regex_match(actual,m,std::regex(pattern(source)))&&m[1]=="Wooden Club"&&m[2]=="+0000012");
 source=split("%s\n%d days@%s");actual="A [rare] item\n3 days@Done";
 assert(std::regex_match(actual,m,std::regex(pattern(source)))&&m[1]=="A [rare] item"&&m[2]=="3");
 assert(!std::regex_match(std::string("Unrelated player name"),patternValue));
 assert(fill(french,{"1"}).empty());
 puts("PASS localized format templates preserve actual amounts, argument order, percentages, colors and paragraphs");
}
