#pragma once
#include "Def/EnemyDef.h"
namespace CombatElement {
enum Kind { Physical, Fire, Frost, Thunder, Holy, Dark, Count };
// Native action enums restart at 11 for each hero. An action ID alone does
// not identify a skill: Robin's stab and Diana's laser both have ID 12.
inline int skillElement(int hero,int attack){return hero==1&&attack==13?Fire:Physical;}
inline bool skillPierces(int hero,int attack){return (hero==1&&attack==12)||(hero==0&&attack==16);}
inline int skillStatus(int hero,int attack){return hero==0&&(attack==13||attack==15)?3:-1;}
inline int weapon(int hero,int detail){
 // Native weapon detail IDs: all unlisted weapons remain physical.
 if(hero==0){if(detail==10||detail==14)return Fire;if(detail==11)return Frost;if(detail==12)return Thunder;if(detail==22)return Holy;if(detail==23||detail==25)return Dark;}
 if(hero==1){if(detail==18||detail==21||detail==24)return Fire;if(detail==13)return Frost;if(detail==14)return Thunder;if(detail==17||detail==31)return Holy;if(detail==19||detail==28)return Dark;}
 if(hero==2){if(detail==10||detail==18||detail==25)return Fire;if(detail==12)return Frost;if(detail==11)return Thunder;if(detail==29)return Holy;if(detail==9||detail==24||detail==26)return Dark;}
 return Physical;
}
inline int affinity(int type){
 if(type<3)return Physical;const int species=3+(type-3)%51;
 switch(species){
 case ENEMY_FLAME:case ENEMY_SALAMANDER:case ENEMY_PHOENIX:case ENEMY_IFRIT:return Fire;
 case ENEMY_SNOWMAN:case ENEMY_ICESUN:case ENEMY_MAMMOTH:return Frost;
 case ENEMY_LIGHTNING:case ENEMY_THUNDER:return Thunder;
 case ENEMY_FAIRY:case ENEMY_ANGEL:return Holy;
 case ENEMY_GHOST:case ENEMY_SKELETON:case ENEMY_DEATH:case ENEMY_DARKGIANT:return Dark;
 default:return Physical;
 }
}
inline int percent(int type,int element){
 const int target=affinity(type);if(element<=Physical||element>=Count)return 100;
 if((element==Fire&&target==Frost)||(element==Frost&&target==Fire))return 200;
 if((element==Holy&&target==Dark)||(element==Dark&&target==Holy))return 175;
 const int species=type>=3?3+(type-3)%51:-1;
 if(element==Thunder&&(species==ENEMY_JELLYFISH||species==ENEMY_FROG))return 175;
 return element==target?75:100;
}
inline const char* name(int kind){static const char* names[]={u8"물리",u8"화염",u8"냉기",u8"번개",u8"빛",u8"어둠"};return names[kind>=0&&kind<Count?kind:0];}
}
