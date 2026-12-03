#pragma once
namespace PixelTextStyle {
constexpr int Light=0xFFFFFF,Dark=0x333333;
inline int On(int background){
 const int r=(background>>16)&255,g=(background>>8)&255,b=background&255;
 return (r*299+g*587+b*114)<70000?Light:Dark;
}
}
