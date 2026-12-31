#include "ReadableFontCoverage.h"
#include "LocalizationTemplate.h"
#include "MapleUiFontCoverage.h"
#include "FallbackFontCoverage.h"
#include <algorithm>
#include <cstring>
namespace GameLocalization {
namespace {
std::unordered_map<std::string,std::array<std::string,Count>> catalog;
struct Formatted {std::string source,anchor;std::regex pattern;LocalizationTemplate::Parts parts[Count];size_t weight=0;bool ascii=false,rawArguments=false;};
std::vector<Formatted> formatted;
std::vector<const Formatted*> allTemplates,asciiTemplates;
std::unordered_map<unsigned char,std::vector<std::string>> fragments;
bool loaded=false;
thread_local int rawDepth=0;
std::string unescape(const std::string& value){
 std::string result;for(size_t i=0;i<value.size();++i){if(value[i]=='\\'&&i+1<value.size()){char c=value[++i];result+=c=='n'?'\n':c=='r'?'\r':c=='t'?'\t':c;}else result+=value[i];}return result;
}
void load(){
 if(loaded)return;loaded=true;
 for(const char* file:{"locales/ui.tsv","locales/game.tsv"}){
 std::istringstream input(cocos2d::FileUtils::getInstance()->getStringFromFile(file));std::string line;
 while(std::getline(input,line)){
  if(line.empty()||line[0]=='#')continue;if(line.back()=='\r')line.pop_back();
  std::array<std::string,Count> values;std::istringstream row(line);bool valid=true;std::string key;
  if(std::string(file)=="locales/game.tsv"&&!std::getline(row,key,'\t'))continue;
  for(int i=0;i<Count;++i)if(!std::getline(row,values[i],'\t')){valid=false;break;}
  if(std::string(file)=="locales/game.tsv")for(auto& value:values)value=unescape(value);
  if(std::string(file)=="locales/game.tsv")key=unescape(key);else key=values[0];
  if(valid&&!key.empty())catalog.emplace(key,std::move(values));
 }
 }
 for(const auto& entry:catalog){
  auto parts=LocalizationTemplate::split(entry.first);
  if(!parts.formats.empty()){
   Formatted f;f.source=entry.first;f.parts[0]=parts;f.ascii=std::all_of(entry.first.begin(),entry.first.end(),[](unsigned char c){return c<128;});bool valid=true;
   for(const char* marker:{u8"코드",u8"닉네임",u8"사용자 ID",u8"쿠폰",u8"주문",u8"영수증",u8"토큰",u8"파일",u8"폴더",u8"계정"})if(f.source.find(marker)!=std::string::npos)f.rawArguments=true;
   for(const auto& literal:parts.literals){f.weight+=literal.size();if(literal.size()>f.anchor.size())f.anchor=literal;}
   for(int i=0;i<Count;++i){f.parts[i]=LocalizationTemplate::split(entry.second[i]);valid&=f.parts[i].formats==parts.formats;}
   if(valid&&f.weight){f.pattern=std::regex(LocalizationTemplate::pattern(parts),std::regex::optimize);formatted.push_back(std::move(f));}
  }else if(entry.first.size()>=3)fragments[(unsigned char)entry.first[0]].push_back(entry.first);
 }
 std::sort(formatted.begin(),formatted.end(),[](const Formatted& a,const Formatted& b){return a.weight>b.weight;});
 for(const auto& f:formatted){allTemplates.push_back(&f);if(f.ascii)asciiTemplates.push_back(&f);}
 for(auto& group:fragments)std::sort(group.second.begin(),group.second.end(),[](const std::string& a,const std::string& b){return a.size()>b.size();});
}
}
int normalized(int language){return language>=0&&language<Count?language:0;}
RawScope::RawScope(){++rawDepth;}
RawScope::~RawScope(){--rawDepth;}
const char* code(int language){static const char* codes[]={"ko","en","ja","zh-Hans","zh-Hant","es","pt","fr","de","th","id","vi"};return codes[normalized(language)];}
const char* name(int language){static const char* names[]={u8"한국어","English",u8"日本語",u8"简体中文",u8"繁體中文",u8"Español",u8"Português",u8"Français","Deutsch",u8"ภาษาไทย","Bahasa Indonesia",u8"Tiếng Việt"};return names[normalized(language)];}
const char* text(const char* source,int language){
 if(!source)return "";if(rawDepth)return source;language=normalized(language<0?option.language:language);
 load();const auto found=catalog.find(source);return found!=catalog.end()&&!found->second[language].empty()?found->second[language].c_str():source;
}
int entries(){load();return (int)catalog.size();}
std::string render(const char* source,int language){
 if(!source)return "";if(rawDepth)return source;language=normalized(language<0?option.language:language);
 load();auto found=catalog.find(source);if(found!=catalog.end())return found->second[language];
 static thread_local int depth=0;
 static thread_local std::unordered_map<std::string,std::string> rendered[Count];
 const bool memoizable=depth==0;auto& cache=rendered[language];
 if(memoizable){const auto cached=cache.find(source);if(cached!=cache.end())return cached->second;}
 const auto remember=[&](const std::string& value){if(memoizable){if(cache.size()>=2048)cache.clear();cache[source]=value;}return value;};
 // Numeric labels are extremely frequent in combat and never need a dictionary scan.
 bool hangul=false;for(const unsigned char* c=(const unsigned char*)source;*c;){unsigned cp=*c++;if(cp<128)continue;int n=cp>=240?3:cp>=224?2:1;cp&=n==3?7:n==2?15:31;for(int i=0;i<n&&*c;++i)cp=(cp<<6)|(*c++&63);hangul|=(cp>=0xAC00&&cp<=0xD7A3)||(cp>=0x3130&&cp<=0x318F);}
 if(!language&&hangul)return source;
 if(!hangul&&std::strspn(source,"0123456789,.+-/% ")==std::strlen(source))return source;
 const std::string input=source;
 if(depth<3){++depth;
  for(const auto* candidate:hangul?allTemplates:asciiTemplates){const auto& f=*candidate;if(input.find(f.anchor)==std::string::npos)continue;std::smatch match;
   if(std::regex_match(input,match,f.pattern)){
    std::vector<std::string> values;for(size_t i=1;i<match.size();++i){auto value=match[i].str();values.push_back(!f.rawArguments&&f.parts[0].formats[i-1].back()=='s'?render(value.c_str(),language):value);}
    auto result=LocalizationTemplate::fill(f.parts[language],values);--depth;return remember(result);
   }
  }--depth;
 }
 if(!hangul)return remember(input);
 // Preserve generated numbers/punctuation while translating concatenated labels.
 std::string result;size_t at=0;
 while(at<input.size()){
  bool matched=false;auto group=fragments.find((unsigned char)input[at]);
  if(group!=fragments.end())for(const auto& key:group->second)if(input.compare(at,key.size(),key)==0){result+=catalog.find(key)->second[language];at+=key.size();matched=true;break;}
  if(!matched)result+=input[at++];
 }return remember(result);
}
// Whole-string fallback preserves mixed-script names, punctuation and symbols.
const char* font(const char* value){
 bool themed=true,primary=true,fallback=true;
 const unsigned char* s=(const unsigned char*)(value?value:"");
 while(*s){unsigned cp=*s++;if(cp<=32)continue;
  int n=cp<128?0:cp>=240?3:cp>=224?2:1;
  if(n){cp&=n==3?7:n==2?15:31;for(int i=0;i<n&&*s;++i)cp=(cp<<6)|(*s++&63);}
  if(!MapleUiFont::Contains(cp))themed=false;
  if(!ReadableFont::PrimaryContains(cp))primary=false;
  if(!FallbackFont::Contains(cp))fallback=false;
 }
 // 한 글자라도 위 폰트에 없으면 이름 전체를 unifont 하나로 그린다(글자별로 서체를 섞지 않는다).
 return themed?"fonts/MaplestoryBold.ttf":primary?"fonts/Pretendard-Medium.otf":fallback?"fonts/CastleUiFallback-Medium.ttf":"fonts/unifont-16.0.01.otf";
}
}
