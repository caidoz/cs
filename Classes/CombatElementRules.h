#pragma once
#include "Def/EnemyDef.h"
#include "Def/IconDef.h"
namespace CombatElement {
enum Kind { Physical, Fire, Frost, Thunder, Holy, Dark, Earth, Count };
inline bool skillPierces(int hero,int attack){return (hero==1&&attack==12)||(hero==0&&attack==16);}
inline int skillStatus(int hero,int attack){return hero==0&&(attack==13||attack==15)?3:-1;}
// Skills have no intrinsic element: the caller supplies the actual caster weapon.
inline int skillElement(int,int,int equipped=Physical){return equipped;}
inline int opposed(int kind){switch(kind){case Fire:return Frost;case Frost:return Fire;case Thunder:return Earth;case Earth:return Thunder;case Holy:return Dark;case Dark:return Holy;default:return Physical;}}
inline int matchup(int attack,int defense){return attack>Physical&&attack<Count&&opposed(attack)==defense?200:100;}
inline const char* name(int kind){static const char* names[]={u8"무속성",u8"불",u8"얼음",u8"번개",u8"신성",u8"암흑",u8"대지"};return names[kind>=0&&kind<Count?kind:0];}
inline int icon(int kind){static const int icons[]={ICON_EVENT_SWORD,SKILLICON_QUEST_FIRE,SKILLICON_QUEST_FROST,SKILLICON_QUEST_THUNDER,SKILLICON_QUEST_HOLY,SKILLICON_QUEST_DARK,SKILLICON_QUEST_ARMOR};return icons[kind>=0&&kind<Count?kind:0];}
#include "Data/CombatElementsGenerated.inc"
inline int weapon(int hero,int detail){return equipment(hero,detail);}
inline int percent(int type,int element){return matchup(element,affinity(type));}
}
