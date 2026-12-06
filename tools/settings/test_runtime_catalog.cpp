// Execute the real runtime catalog/matcher without starting a battle or account.
#include <array>
#include <unordered_map>
#include <sstream>
#include <fstream>
#include <iostream>
#include <chrono>
#include "../../Classes/GameLocalization.h"
struct DeviceOption {unsigned char language=0;} option;
namespace cocos2d {class FileUtils {public:
 static FileUtils* getInstance(){static FileUtils value;return &value;}
 std::string getStringFromFile(const char* path){std::ifstream file(std::string("content/")+path,std::ios::binary);std::ostringstream content;content<<file.rdbuf();return content.str();}
};}
#include "../../Classes/GameLocalization.inc"
int main(){
 using namespace GameLocalization;
 if(entries()<6000){std::cerr<<"FAIL incomplete game catalog\n";return 1;}
 std::ofstream errors("output/localization-tools/runtime-template-errors.tsv",std::ios::binary);
 int exact=0,templates=0,mismatches=0;
 {RawScope raw;for(int language=0;language<Count;++language)if(render(u8"검사",language)!=u8"검사"||std::string(text(u8"검사",language))!=u8"검사")return 1;}
 for(int language=1;language<Count;++language){
  const auto preserved=render(u8"!! 덮어쓰기 폴더가 켜져 있다: 검사",language);
  if(preserved.size()<6||preserved.substr(preserved.size()-6)!=u8"검사"){std::cerr<<"FAIL path argument was translated\n";return 1;}
 }
 for(const auto& entry:catalog){
  for(int language=0;language<Count;++language){
   if(render(entry.first.c_str(),language)!=entry.second[language]){++mismatches;errors<<"EXACT\t"<<language<<'\t'<<entry.first<<'\n';}++exact;
  }
  auto parts=LocalizationTemplate::split(entry.first);if(parts.formats.empty())continue;
  bool hangul=false;for(unsigned char c:entry.first)hangul|=c>=128;
  std::vector<std::string> values;for(const auto& format:parts.formats)values.push_back(format.back()=='s'?u8"검사":format.back()=='c'?"Z":format.back()=='p'?"0x1234":"12345");
  auto actual=LocalizationTemplate::fill(parts,values);
  for(int language=hangul?1:0;language<Count;++language){
   auto translated=LocalizationTemplate::split(entry.second[language]);if(translated.formats!=parts.formats){errors<<"FORMATS\t"<<language<<'\t'<<entry.first<<'\n';++mismatches;continue;}
   bool raw=false;for(const auto& candidate:formatted)if(candidate.source==entry.first){raw=candidate.rawArguments;break;}
   auto arguments=values;for(size_t i=0;i<arguments.size();++i)if(!raw&&parts.formats[i].back()=='s')arguments[i]=render(arguments[i].c_str(),language);
   auto expected=LocalizationTemplate::fill(translated,arguments),got=render(actual.c_str(),language);
   if(expected!=got){++mismatches;errors<<"DYNAMIC\t"<<language<<'\t'<<entry.first<<'\t'<<actual<<'\t'<<expected<<'\t'<<got<<'\n';}
   ++templates;
  }
 }
 auto begin=std::chrono::steady_clock::now();for(int i=0;i<100000;++i)if(render("1,234",1)!="1,234")return 1;
 std::cout<<"CATALOG entries="<<entries()<<" exact="<<exact<<" formatted="<<templates<<" mismatches="<<mismatches<<" numeric_100k_ms="<<std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-begin).count()<<'\n';
 return mismatches?1:0;
}
