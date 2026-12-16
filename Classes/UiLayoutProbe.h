#pragma once
#include <cstdlib>
#include <string>
#include <vector>
// Opt-in diagnostics only. Does not alter rendering, hit testing or layout.
namespace UiLayoutProbe {
struct Item {float x,top,w,h,visibleW,visibleH;int command,surface;bool enabled;std::string label;};
inline bool enabled(){static const bool on=std::getenv("CS_ALL_MENU_REVIEW")!=nullptr;return on;}
inline std::vector<Item>& items(){static std::vector<Item> value;return value;}
inline void clear(){if(enabled())items().clear();}
}
