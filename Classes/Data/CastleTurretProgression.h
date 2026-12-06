#pragma once
#include "../Config/BalanceGenerated.h"
// One 19-stage contract shared by art export, mounting, UI and combat.
namespace TurretAttack {
enum Kind { Stone, Shell, Missiles, Rapid, Laser, Magnetic, Bolt, Mortar, Composite };
}
namespace CastleTurrets {
constexpr int Count=19;
constexpr int PreviewReferenceHeight=190;
struct Port {float x,y;};
struct Stage {
 const char* name;TurretAttack::Kind kind;
 int width,foot,shots,entryPercent,maxPercent,portCount;Port ports[4];
};
static const Stage Stages[Count]={
 {u8"투석기",TurretAttack::Stone,112,61,1,MERGE_STARTER_CANNON_PCT,850,1,{{.20f,.32f}}},
 {u8"기본 철제포",TurretAttack::Shell,120,67,1,850,935,1,{{.98f,.34f}}},
 {u8"강화 철제포",TurretAttack::Shell,128,72,1,935,1030,1,{{.98f,.34f}}},
 {u8"경량 박격포",TurretAttack::Mortar,136,76,1,1030,1135,1,{{.94f,.24f}}},
 {u8"강화 박격포",TurretAttack::Mortar,144,81,1,1135,1250,1,{{.97f,.27f}}},
 {u8"중형 박격포",TurretAttack::Mortar,152,85,1,1250,1375,1,{{.84f,.20f}}},
 {u8"3연장 미사일포",TurretAttack::Missiles,160,90,3,1375,1515,3,{{.96f,.18f},{.96f,.38f},{.96f,.58f}}},
 {u8"장포신 중포",TurretAttack::Shell,168,94,1,1515,1670,1,{{.96f,.31f}}},
 {u8"쌍열 중미사일포",TurretAttack::Missiles,176,99,2,1670,1840,2,{{.95f,.13f},{.95f,.43f}}},
 {u8"회전 기관포",TurretAttack::Rapid,184,103,12,1840,2025,1,{{.95f,.33f}}},
 {u8"4연장 미사일포",TurretAttack::Missiles,200,112,4,2025,2230,4,{{.98f,.075f},{.98f,.233f},{.98f,.391f},{.98f,.549f}}},
 {u8"공성 중포",TurretAttack::Shell,208,116,1,2230,2455,1,{{.97f,.36f}}},
 {u8"수정 동력포",TurretAttack::Laser,216,121,1,2455,2705,1,{{.97f,.40f}}},
 {u8"집속 수정포",TurretAttack::Laser,224,125,1,2705,2980,1,{{.97f,.40f}}},
 {u8"자기장 포탑",TurretAttack::Magnetic,232,130,1,2980,3280,1,{{.97f,.40f}}},
 {u8"쌍열 광선포",TurretAttack::Laser,240,134,2,3280,3610,2,{{.97f,.23f},{.97f,.55f}}},
 {u8"삼중 수정포",TurretAttack::Laser,248,139,1,3610,3975,1,{{.97f,.40f}}},
 {u8"그리핀 복합포",TurretAttack::Composite,256,143,3,3975,4375,3,{{.45f,.65f},{.45f,.82f},{.97f,.34f}}},
 {u8"사자왕 복합포",TurretAttack::Composite,272,152,4,4375,4815,3,{{.46f,.58f},{.46f,.75f},{.97f,.35f}}}
};
inline int Clamp(int c){return c<0?0:c>=Count?Count-1:c;}
inline const Stage& Of(int c){return Stages[Clamp(c)];}
inline int Percent(int c,int level){
 static const int growth[6]={0,80,180,300,450,650};
 const auto& s=Of(c);level=level<0?0:level>5?5:level;
 return s.entryPercent+(s.maxPercent-s.entryPercent)*growth[level]/650;
}
inline Port Muzzle(int c,int shot){
 const auto& s=Of(c);int port=0;
 if(shot<0)return s.ports[s.kind==TurretAttack::Composite?s.portCount-1:0];
 if(s.kind==TurretAttack::Composite)port=shot>=s.shots-1?s.portCount-1:shot%(s.portCount-1);
 else port=(shot<0?0:shot)%s.portCount;
 return s.ports[port];
}
}
