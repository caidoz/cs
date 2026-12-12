#pragma once
// Native debuff IDs are save-stable: slow, blind, poison, stun, curse.
// Palette variants retain species identity; colour alone never grants poison.
namespace EnemyStatusIdentity {
struct Profile {int status,chancePct,maxMs;const char* reason;};
inline int species(int type){return type>=3&&type<360?3+(type-3)%51:-1;}
inline Profile get(int type){
 const int base=species(type);
 switch(base){
 case 8:case 10:case 28:case 35:case 36:return {2,100,0,u8"독액·독성 포자"};
 case 13:case 14:case 39:return {1,100,0,u8"불꽃과 연기의 실명"};
 case 15:return {0,100,0,u8"석상의 결빙·행동 지연"};
 case 16:case 17:case 40:case 46:return {0,100,0,u8"얼음·냉기"};
 case 18:case 19:case 20:case 41:return {3,35,350,u8"전격의 짧은 경직"};
 case 12:case 21:case 22:case 24:case 32:case 37:case 38:case 42:case 43:
 case 49:case 50:case 51:case 53:return {3,100,0,u8"충돌·중격·제압"};
 case 25:case 26:case 45:case 47:return {4,100,0,u8"어둠과 사령의 저주"};
 case 52:return {1,100,0,u8"광선의 눈부심"};
 default:return {-1,0,0,u8"고유 상태이상 없음"};
 }
}
inline int status(int type,int fallback){return species(type)<0?fallback:get(type).status;}
inline int chance(int type,int original){const auto p=get(type);return species(type)<0?original:(original<p.chancePct?original:p.chancePct);}
inline int frames(int type,int original,int fps){const auto p=get(type);const int cap=(p.maxMs*fps+999)/1000;return cap>0&&original>cap?cap:original;}
inline bool attackPose(int motion,const short* poses){for(int i=0;i<5;++i)if(poses[i]>0&&poses[i]==motion)return true;return false;}
}
