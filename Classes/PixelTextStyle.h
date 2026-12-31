#pragma once
#include "UiButtonSizing.h"
#include "UiButtonColorPolicy.h"
namespace PixelTextStyle {
// Logical pixels at 640px width. Choose a role; never size copy to fill a panel.
enum Size { Small=22,Medium=24,Large=UiAction::Sizing::PrimaryFont };
// Text-entry controls use a larger face inside their dedicated 64px input area.
constexpr int Input=40;
// A single native glyph-pixel edge; never add a second outer stroke.
constexpr int OutlinePixels=1,OutlineColor=0x000000;
inline Size NearestSize(float pixels){return pixels>=(Medium+Large)*.5f?Large:pixels>=(Small+Medium)*.5f?Medium:Small;}
constexpr int Light=UiButtonColorPolicy::LightText,Dark=UiButtonColorPolicy::DarkText;
inline int On(int background){
 return UiButtonColorPolicy::ink(background);
}
// Ordinary UI keeps its default white face. Only action captions opt into ink.
inline int& captionInkOverride(){static int color=-1;return color;}
struct CaptionInkScope {
 int previous;
 explicit CaptionInkScope(int color):previous(captionInkOverride()){captionInkOverride()=color;}
 ~CaptionInkScope(){captionInkOverride()=previous;}
 CaptionInkScope(const CaptionInkScope&)=delete;
 CaptionInkScope& operator=(const CaptionInkScope&)=delete;
};
}
