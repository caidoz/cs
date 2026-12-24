#pragma once
// Approved source heights at the unchanged native body calibration.
namespace BodyEquipmentLayout {
constexpr unsigned char Rows[120]={
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 2,2,1,1,1,2,2,2,
 1,1,1,1,1,1,2,2,
 1,1,1,1,1,1,2,2,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
 1,1,1,1,1,1,1,1,
};
inline int rows(int type,int detail){return type>=3&&type<=17&&detail>=0&&detail<8?Rows[(type-3)*8+detail]:1;}
inline bool compact(int type,int detail){return type>=3&&type<=17&&detail>=0&&detail<8&&rows(type,detail)==1;}
}
