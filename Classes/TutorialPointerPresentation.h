#pragma once
namespace TutorialPointer {
constexpr float ReadingDelay=.7f;
inline bool ready(float captionAge,bool actionable){return actionable&&captionAge>=ReadingDelay;}
inline int& permits(){static int value=0;return value;}
inline int& paints(){static int value=0;return value;}
struct Scope {Scope(){++permits();}~Scope(){--permits();}};
inline bool allowed(bool guided){return !guided||permits()>0;}
}
