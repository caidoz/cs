#pragma once
#include <regex>
#include <string>
#include <vector>
namespace LocalizationTemplate {
inline const std::regex& conversion(){static const std::regex value("%[-+ #0']*(?:[0-9]+|\\*)?(?:\\.(?:[0-9]*|\\*))?(?:hh|ll|[hljztL])?[diuoxXfFeEgGaAcsp%]");return value;}
struct Parts {std::vector<std::string> literals,formats;};
inline Parts split(const std::string& source){
 Parts p;std::string literal;size_t offset=0;
 for(std::sregex_iterator i(source.begin(),source.end(),conversion()),end;i!=end;++i){
  literal+=source.substr(offset,(size_t)i->position()-offset);const std::string f=i->str();offset=(size_t)i->position()+i->length();
  if(f=="%%")literal+='%';else{p.literals.push_back(literal);literal.clear();p.formats.push_back(f);}
 }literal+=source.substr(offset);p.literals.push_back(literal);return p;
}
inline std::string escape(const std::string& s){std::string result;for(char c:s){if(std::string(".^$|()[]{}*+?\\").find(c)!=std::string::npos)result+='\\';result+=c;}return result;}
inline std::string pattern(const Parts& p){
 std::string result="^"+escape(p.literals[0]);
 for(size_t i=0;i<p.formats.size();++i){char type=p.formats[i].back();
  result+=type=='s'?"([\\s\\S]*?)":type=='c'?"([\\s\\S])":type=='p'?"((?:0x)?[0-9a-fA-F]+)":"([-+]?(?:[0-9][0-9,.]*|inf|nan))";
  result+=escape(p.literals[i+1]);
 }return result+"$";
}
inline std::string fill(const Parts& target,const std::vector<std::string>& values){
 if(values.size()!=target.formats.size())return "";
 std::string result=target.literals[0];for(size_t i=0;i<values.size();++i)result+=values[i]+target.literals[i+1];return result;
}
}
