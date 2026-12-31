#pragma once
namespace RailStoryModel {
enum Step {Legacy=0,Ruins=1,Rails,Evening,Camp,CampReply,Warning,Battle,AfterBattle,Equipment,EquipmentCard,Equip,Castle,CastlePart,CastleConfirm,Shop,FreeChest,Finish,Complete};
inline bool intro(int s){return s>=Ruins&&s<=Evening;}
inline bool camp(int s){return s>=Camp&&s<=Warning;}
// Camp IDs remain save-compatible, but no longer describe spoken scenes.
inline bool dialogue(int s){return intro(s);}
inline bool notice(int s){return s==Finish;}
inline int resumeStep(int s){return s==Camp||s==CampReply?Warning:s;}
inline bool active(int s){return s>Legacy&&s<Complete;}
inline bool extraLesson(int s){return s>=AfterBattle&&s<Complete;}
inline bool beginOnLobby(int s,bool inLobby,bool combatActive){return s==Legacy&&inLobby&&!combatActive;}
inline int next(int s){return s==Evening||camp(s)?(s==Warning?Battle:Warning):intro(s)||notice(s)?s+1:s;}
}
