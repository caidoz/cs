#pragma once
#include "UiButtonSizing.h"
namespace PixelTextStyle {
// Logical pixels at 640px width. Choose a role; never size copy to fill a panel.
enum Size { Small=22,Medium=24,Large=UiAction::Sizing::PrimaryFont };
// Text-entry controls use a larger face inside their dedicated 64px input area.
constexpr int Input=40;
inline Size NearestSize(float pixels){return pixels>=(Medium+Large)*.5f?Large:pixels>=(Small+Medium)*.5f?Medium:Small;}
constexpr int Light=0xFFFFFF,Dark=0x333333;
inline int On(int background){
 const int r=(background>>16)&255,g=(background>>8)&255,b=background&255;
 return (r*299+g*587+b*114)<70000?Light:Dark;
}
}
