#pragma once
namespace MonthlySupplyAccess {
// Saved campaign clears and actual free-supply receipts survive restarts.
// Inspecting this feature never starts a paid period or grants a trial entitlement.
inline bool unlocked(int kind,int cleared,int savedLevel,long long existingUntil){return kind>=0&&kind<2&&(existingUntil>0||(kind==0?cleared>=1:savedLevel>=4));}
inline bool experienced(int freeClaimDay,long long existingUntil){return freeClaimDay>0||existingUntil>0;}
inline bool canUpgrade(int kind,int cleared,int savedLevel,int freeClaimDay,long long existingUntil,long long now){
 return unlocked(kind,cleared,savedLevel,existingUntil)&&experienced(freeClaimDay,existingUntil)&&existingUntil<=now;
}
}
