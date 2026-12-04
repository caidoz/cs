#pragma once
// Include after Core.h: item IDs are saved identities; image indices start at 0.
namespace ChestCatalog {
constexpr int CastleCount=19,RewardCount=8,ShopCount=6,Count=CastleCount+RewardCount+ShopCount;
static_assert(BOX_REWARD0-BOX_CASTLE0==CastleCount,"castle chest range");
static_assert(BOX_PAID0-BOX_REWARD0==RewardCount,"reward chest range");
static_assert(BOX_PAID5-BOX_PAID0+1==ShopCount,"shop chest range");
static_assert(BOX32_IMG-BOX0_IMG+1==Count,"chest image range");
inline int ImageIndex(int detail){return detail>=BOX_CASTLE0&&detail<=BOX_PAID5?detail-BOX_CASTLE0:-1;}
}
