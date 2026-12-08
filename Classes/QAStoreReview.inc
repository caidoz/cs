// Offline, isolated export of the same integer-ticket pool used by purchases.
#include "json/writer.h"
#include "json/stringbuffer.h"
#include "Text.h"
#include "DeviceSettings.h"
static bool QAStoreReview(const char* path){
 if(!getenv("CS_QA_STORE_REVIEW"))return false;
 static bool done=false;if(done)return true;done=true;
 const char* account=getenv("CS_QA_ACCOUNT_PATH");
 if(!account||std::string(account).find("/output/store-review/")==std::string::npos){CastleReviewTrace("FAIL store review needs isolated output account");return true;}
 std::unique_ptr<ROBINDATA> saved(new ROBINDATA(robin));const auto before=QAAccountSnapshot();
 rapidjson::StringBuffer buffer;rapidjson::Writer<rapidjson::StringBuffer> w(buffer);
 w.StartObject();w.Key("version");w.Int(1);w.Key("profiles");w.StartArray();
 bool valid=true;size_t lockedCount=0;
 const auto service=Mailbox::service;const bool ready=IapVerificationReady();const int receipts=IapPendingCount();
 IapSetVerificationReady(false);valid&=!IapVerificationReady();
 Mailbox::acceptStatus("{\"maintenance\":{\"enabled\":false},\"billing\":{\"android\":true}}");valid&=IapVerificationReady();
 Mailbox::acceptStatus("{\"maintenance\":{\"enabled\":true},\"billing\":{\"android\":true}}");valid&=!IapVerificationReady();
 Mailbox::acceptStatus("{\"maintenance\":{\"enabled\":false},\"billing\":{\"ios\":true}}");valid&=!IapVerificationReady();
 Mailbox::acceptStatus("{\"maintenance\":{\"enabled\":false}}");valid&=!IapVerificationReady();
 Mailbox::service=service;IapSetVerificationReady(ready);valid&=IapPendingCount()==receipts;
 CastleReviewTrace(valid?"PASS public verifier capability and maintenance gate new sales without touching pending receipts":"FAIL store readiness gate");
 for(int mask:{1,3,5,7}){
  robin.heroFragmentVersion=1;robin.heroFragments[1]=mask&2?100:0;robin.heroFragments[2]=mask&4?100:0;
  w.StartObject();w.Key("hero_mask");w.Int(mask);w.Key("tiers");w.StartArray();
  for(int tier=0;tier<6;++tier){const auto rule=ShopTreasure::LootFor(tier);const auto pool=ShopBoxCandidates(tier);
   double sum=0;int total=0;for(const auto& c:pool){sum+=c.chance;total+=c.weight;}valid&=!pool.empty()&&sum>99.999999&&sum<100.000001;
   if(tier==5){if(mask==1)lockedCount=pool.size();if(mask==7)valid&=pool.size()>lockedCount;}
   w.StartObject();w.Key("tier");w.Int(tier);w.Key("cards_min");w.Int(rule.cardsMin);w.Key("cards_max");w.Int(rule.cardsMax);
   w.Key("gold_min");w.Int(rule.goldMin);w.Key("gold_max");w.Int(rule.goldMax);w.Key("gold_pct");w.Int(rule.goldRate);
   w.Key("total_tickets");w.Int(total);w.Key("items");w.StartArray();
   for(const auto& c:pool){const int name=c.type==ITEM_CREW?TEXT_MONSTERNAME_START+crewData[c.detail*CREWDATASIZE+CREWDATA_TYPE]:TEXT_ITEMNAME_START+GetItemName(c.type,c.detail,c.grade);
    w.StartObject();w.Key("type");w.Int(c.type);w.Key("detail");w.Int(c.detail);w.Key("stars");w.Int(c.grade+1);w.Key("name");w.String(textId[name]);w.Key("tickets");w.Int(c.weight);w.Key("percent");w.Double(c.chance);w.EndObject();}
   w.EndArray();w.EndObject();
  }w.EndArray();w.EndObject();
 }w.EndArray();w.EndObject();
 robin=*saved;valid&=QAAccountSnapshot()==before;
 const int oldDraw=drawHandle;drawHandle=MD_LOBBY;
 OptionDraw(0,0,1);bool privacyTarget=false,inside=true;
 for(int i=0;i<touchIndex;++i){privacyTarget|=touchRect[i][4]==DeviceSettings::AdPrivacyCommand;inside&=touchRect[i][0]>=0&&touchRect[i][0]+touchRect[i][2]<=DX&&touchRect[i][1]-touchRect[i][3]>=0&&touchRect[i][1]<=DY;}
 valid&=privacyTarget&&inside;
 CastleReviewTrace(privacyTarget&&inside?"PASS full mobile settings privacy and notification controls remain inside viewport":"FAIL mobile settings overflow");
 cocos2d::utils::captureScreen([](bool ok,const std::string&){CastleReviewTrace(ok?"PASS mobile privacy settings capture":"FAIL mobile privacy capture");},std::string(path)+"mobile-privacy-settings.png");
 drawHandle=oldDraw;
 std::ofstream file(std::string(path)+"odds.json",std::ios::binary);file<<buffer.GetString();file.close();valid&=bool(file);
 CastleReviewTrace(valid?"PASS actual paid odds four hero masks six tiers exact tickets and unchanged account":"FAIL paid odds export");
 CastleReviewTrace("DONE store review export");return true;
}
