#pragma once
namespace RailStoryModel {
enum Step {Legacy=0,Ruins=1,Rails,Evening,Camp,CampReply,Warning,Battle,AfterBattle,Equipment,EquipmentCard,Equip,Castle,CastlePart,CastleConfirm,Shop,FreeChest,Finish,Complete};
inline bool intro(int s){return s>=Ruins&&s<=Evening;}
inline bool camp(int s){return s>=Camp&&s<=Warning;}
inline bool dialogue(int s){return intro(s)||camp(s)||s==AfterBattle||s==Finish;}
inline bool active(int s){return s>Legacy&&s<Complete;}
inline bool beginOnLobby(int s,bool inLobby,bool combatActive){return s==Legacy&&inLobby&&!combatActive;}
inline int next(int s){return dialogue(s)?s+1:s;}
}
