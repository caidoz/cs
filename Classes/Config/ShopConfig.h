#pragma once
// Android: Play Billing adapter (PlayBilling.java) + server-side Google Play verification
// (server/go/purchase_google.go, enabled by GOOGLE_PLAY_SA_FILE). Without the server
// credential the server answers 503 and the pending ledger keeps the purchase.
// iOS: StoreKit adapter (NativeInterface.mm) + server-side App Store Server API verification
// (server/go/purchase_apple.go, enabled by APPLE_IAP_KEY_FILE). Win32 uses the fake store.
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
#define SHOP_STORE_CONNECTED 1
#define SHOP_RECEIPTS_VERIFIED 1
#else
#define SHOP_STORE_CONNECTED 0
#define SHOP_RECEIPTS_VERIFIED 0
#endif
// TODO: balance approval. Zero means unavailable, never a zero-price live reward.
#define SHOP_DAILY_ENABLED 0
#define SHOP_DAILY_GOLD 0LL
#define SHOP_DAILY_RESET_SECONDS 0LL

// Purchase prices are independent of stage reward-box valuation.
namespace ShopTreasure {
struct Loot {int cardsMin,cardsMax,goldMin,goldMax,goldRate;int stars[6];};
inline const Loot& LootFor(int tier){
 static const Loot rows[]={
  {1,1,100,200,50,{70,30,0,0,0,0}},
  {1,1,300,600,65,{45,40,15,0,0,0}},
  {1,2,1000,2000,75,{25,40,25,10,0,0}},
  {2,2,3000,6000,85,{15,25,35,25,0,0}},
  {2,3,10000,20000,95,{800,1700,3000,4490,10,0}},
  {3,3,30000,60000,100,{300,1000,3000,5680,20,0}}
 };return rows[tier<0?0:tier>5?5:tier];
}
inline long long Price(int tier){static const long long p[]={100,10,30,100,300,1000};return tier>=0&&tier<6?p[tier]:-1;}
inline bool UsesGems(int tier){return tier>=1&&tier<6;}
inline bool CanPurchase(int tier,long long gold,long long gems,long long goldCap){
 if(tier<0||tier>=6||gold<0||gold>goldCap)return false;
 const long long price=Price(tier);if((UsesGems(tier)?gems:gold)<price)return false;
 const auto& loot=LootFor(tier);const long long maximumGold=loot.goldRate>0?loot.goldMax:0;
 const long long afterPayment=gold-(UsesGems(tier)?0:price);
 return maximumGold<=goldCap&&afterPayment<=goldCap-maximumGold;
}
inline int GoldReward(int tier,int amount){const auto& row=LootFor(tier);return amount<row.goldMin?row.goldMin:amount>row.goldMax?row.goldMax:amount;}
inline int HeartReward(int tier,int amount){static const int cap[]={3,5,8,12,16,20};return tier>=0&&tier<6&&amount>cap[tier]?cap[tier]:amount;}
}
namespace ShopGold {
inline long long Amount(int tier){static const long long v[]={1000,2200,6000,25000,65000,140000};return tier>=0&&tier<6?v[tier]:0;}
inline long long Price(int tier){static const long long v[]={10,20,50,200,500,1000};return tier>=0&&tier<6?v[tier]:0;}
inline bool Buy(int tier,long long& gems,long long& gold,long long cap){
 const long long amount=Amount(tier),price=Price(tier);
 if(amount<=0||price<=0||gems<price||gold<0||gold>cap-amount)return false;
 gems-=price;gold+=amount;return true;
}
}
// Energy refill for diamonds. Selling energy for cash is deliberately not a store SKU.
// A refill must fit under the current energy cap, so it cannot be stockpiled past a full bar.
namespace ShopEnergy {
enum { Tiers=3 };
inline int Amount(int tier){static const int v[]={5,10,20};return tier>=0&&tier<Tiers?v[tier]:0;}
inline long long Price(int tier){static const long long v[]={10,19,36};return tier>=0&&tier<Tiers?v[tier]:0;}
inline bool Buy(int tier,long long& gems,long long& energy,long long cap){
 const long long amount=Amount(tier),price=Price(tier);
 if(amount<=0||price<=0||gems<price||energy<0||cap<=0||energy>cap-amount)return false;
 gems-=price;energy+=amount;return true;
}
}
