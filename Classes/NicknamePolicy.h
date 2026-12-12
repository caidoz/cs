#pragma once
#include <string>
// Display names are not account identifiers. Accept mixed supported scripts;
// never interpret user text as localization keys or renderer markup.
namespace NicknamePolicy {
enum Error { Valid, Length, Character, Encoding };
enum { MinCharacters=2,MaxCharacters=15,MaxScalars=24 };
inline bool letter(unsigned c){
 return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||
  (c>=0xC0&&c<=0x2AF&&c!=0xD7&&c!=0xF7)||
  (c>=0x391&&c<=0x3A1)||(c>=0x3A3&&c<=0x3CE)||
  (c>=0x400&&c<=0x481)||(c>=0x48A&&c<=0x52F)||
  (c>=0x1E00&&c<=0x1EFF)||(c>=0x3041&&c<=0x3096)||
  (c>=0x30A1&&c<=0x30FA)||c==0x30FC||
  (c>=0x3400&&c<=0x4DBF)||(c>=0x4E00&&c<=0x9FFF)||
  (c>=0xAC00&&c<=0xD7A3)||(c>=0xE01&&c<=0xE30)||
  c==0xE32||c==0xE33||(c>=0xE40&&c<=0xE46)||(c>=0xE50&&c<=0xE59);
}
inline Error validate(const std::string& text,int* visible=nullptr){
 int count=0,scalars=0,marks=0;unsigned base=0;
 for(size_t i=0;i<text.size();){
  unsigned c=(unsigned char)text[i++];int n=0;unsigned minimum=0;
  if(c>=0xC2&&c<=0xDF){c&=31;n=1;minimum=0x80;}
  else if(c>=0xE0&&c<=0xEF){c&=15;n=2;minimum=0x800;}
  else if(c>=0xF0&&c<=0xF4){c&=7;n=3;minimum=0x10000;}
  else if(c>=0x80)return Encoding;
  for(int j=0;j<n;++j){if(i>=text.size())return Encoding;unsigned b=(unsigned char)text[i++];if((b&0xC0)!=0x80)return Encoding;c=(c<<6)|(b&63);}
  if(c<minimum||c>0x10FFFF||(c>=0xD800&&c<=0xDFFF))return Encoding;
  if(++scalars>MaxScalars)return Length; // Existing server VARCHAR(24), without truncation.
  const bool accent=c>=0x300&&c<=0x36F&&c!=0x34F;
  const bool kanaMark=c==0x3099||c==0x309A;
  const bool thaiMark=c==0xE31||(c>=0xE34&&c<=0xE3A)||(c>=0xE47&&c<=0xE4E);
  if(accent||kanaMark||thaiMark){
   if(!base||++marks>(thaiMark?4:2))return Character;
   if(accent&&!(base<=0x2AF||(base>=0x391&&base<=0x52F)||(base>=0x1E00&&base<=0x1EFF)))return Character;
   if(kanaMark&&!(base>=0x3041&&base<=0x30FA))return Character;
   if(thaiMark&&!(base>=0xE01&&base<=0xE46))return Character;
  }else{
   if(!letter(c)&&!(c>='0'&&c<='9')&&c!='_'&&c!='.'&&c!='-')return Character;
   base=letter(c)?c:0;marks=0;++count;
  }
 }
 if(visible)*visible=count;
 return count>=MinCharacters&&count<=MaxCharacters?Valid:Length;
}
}
