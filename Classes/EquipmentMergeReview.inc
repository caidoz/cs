#include "CastleTutorialModel.h"
namespace EquipmentMergeReview {
static const char* directory=nullptr;static bool pending=false;static int tick=0;
static void trace(const char* s){FILE* f=fopen((std::string(directory)+"phases.log").c_str(),"a");if(f){fprintf(f,"%s\n",s);fclose(f);}}
static void capture(const char* name){pending=true;cocos2d::utils::captureScreen([](bool ok,const std::string&){pending=false;trace(ok?"PASS merge popup capture":"FAIL merge capture");},std::string(directory)+name+".png");}
static bool tap(int cmd){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==cmd){const float x=touchRect[i][0]+touchRect[i][2]/2.f,y=touchRect[i][1]-touchRect[i][3]/2.f;EquipmentMenuV2Touch(0,919,x,y);EquipmentMenuV2Touch(2,919,x,y);PlayKey(PLAYER);systemKey=0;return true;}return false;}
static void clear(){for(int i=0;i<GetMaxInven();++i){robin.inven[i]={};robin.inven[i].type=EMPTY;}robin.count=0;
 for(int h=0;h<TOTALPLAYER;++h)for(int e=0;e<TOTALEQUIP;++e){robin.charData[h].equip[e]={};robin.charData[h].equip[e].type=EMPTY;ao[h].equip[e]=robin.charData[h].equip[e];}UiAttentionInvalidate();}
static bool rare(int from){for(int t=ITEM_SWORD;t<ITEM_NECK;++t)for(int d=0;d<itemStartCnt[t+1]-itemStartCnt[t];++d){ITEM it={};it.type=t;it.detail=d;it.lv=1;
 const int next=EquipmentMergeTarget(&it);if(next>=0&&GetItemStar(t,d,0)==from&&GetItemStar(t,next,0)==from+1){for(int n=0;n<EquipmentMergeRequired(&it)*2;++n)if(!GetItem(t,1,d,0,1,false))return false;return true;}
 }return false;}
static unsigned long long initial=0;
}
bool EquipmentMergeNativeReview(const char* directory){
 if(!getenv("CS_EQUIPMENT_MERGE_REVIEW"))return false;
 using namespace EquipmentMergeReview;using namespace EquipmentV2;EquipmentMergeReview::directory=directory;if(pending)return true;++tick;
 if(tick==1){NewGame();CastleTutorialLoad(CastleTutorial::Done);GotoLobby();while(popUpCnt)ClosePopUp();LoadoutSetOpen(false);clear();robin.gold=10000000;
  for(int type:{ITEM_SWORD,ITEM_ARMOR,ITEM_HELM,ITEM_GUNTLET})for(int n=0;n<12;++n)GetItem(type,1,0,0,1,false);
  trace(rare(4)&&rare(5)?"PASS rare merge fixtures":"FAIL rare fixtures");
  GetItem(ITEM_IRON,1,5,0,1000,false);GetItem(ITEM_IRON,1,6,0,1000,false);GetItem(ITEM_ESSENCE,1,18,0,1000,false);
  for(int i=0;i<GetMaxInven();++i)if(IsEquipItemType(robin.inven[i].type)&&robin.inven[i].type<ITEM_NECK){robin.inven[i].cooldown=3;break;}
 }
 if(tick==10){for(int i=touchIndex-1;i>=0;--i)if(touchRect[i][4]==TOUCH_FUNC_COLLECTIONS){ExecTouchFunc(touchRect[i][0]+touchRect[i][2]/2,touchRect[i][1]-touchRect[i][3]/2);PlayKey(PLAYER);systemKey=0;break;}curEquipTab=EQUIPTAB_GEAR;}
 if(tick==20){trace(tap(TOUCH_FUNC_EQUIPTAB_MERGE)?"PASS open merge through actual button":"FAIL merge entry");initial=BuildEquipmentMergePlan().fingerprint;}
 if(tick==30){long long gold=0;const int n=EquipmentMergePreview(gold);char info[256];snprintf(info,sizeof(info),"INFO quote open=%d ready=%d count=%d/%d gold=%lld/%lld mats=%d,%d,%d stable=%d",mergeOpen,mergePlan.ready,n,(int)mergePlan.steps.size(),gold,mergePlan.gold,mergePlan.materials[0],mergePlan.materials[1],mergePlan.materials[2],BuildEquipmentMergePlan().fingerprint==initial);trace(info);trace(mergeOpen&&mergePlan.ready&&n==(int)mergePlan.steps.size()&&gold==mergePlan.gold&&mergePlan.materials[0]>0&&mergePlan.materials[1]>0&&mergePlan.materials[2]>0&&BuildEquipmentMergePlan().fingerprint==initial?"PASS preview lists every operation and all three material totals without spending":"FAIL merge quote");}
 if(tick==35)capture("recipes-start");
 if(tick==40){const auto list=MergeList();const int previous=scY[MENU_COLLECTIONS];const float x=list.x+list.w/2,y=list.top-12;
  for(int n=0;n<40&&mergeScroll<mergeLimit;++n){EquipmentMenuV2Touch(0,918,x,y);EquipmentMenuV2Touch(1,918,x,y-list.h+24);EquipmentMenuV2Touch(2,918,x,y-list.h+24);}
  trace(mergeScroll>0&&mergeScroll==mergeLimit&&scY[MENU_COLLECTIONS]==previous?"PASS recipe drag scrolls only the popup":"FAIL recipe scroll");}
 if(tick==45)capture("recipes-end");
 if(tick==50){const bool tapped=tap(1900000300);trace(tapped&&!mergeOpen&&BuildEquipmentMergePlan().fingerprint==initial?"PASS red X closes without consuming cards or resources":"FAIL merge cancel");}
 if(tick==55){tap(TOUCH_FUNC_EQUIPTAB_MERGE);--robin.gold;}
 if(tick==60){const auto gold=robin.gold;tap(1900000301);trace(mergeOpen&&mergeChanged&&robin.gold==gold?"PASS changed inventory requotes before confirmation":"FAIL stale merge quote");}
 if(tick==65)capture("requoted");
 if(tick==70){const auto quote=mergePlan;const auto gold=robin.gold,hammer=robin.hammer;const int mats[]={GetItemCount(ITEM_IRON,5,0),GetItemCount(ITEM_IRON,6,0),GetItemCount(ITEM_ESSENCE,18,0)};
  std::vector<ITEM> expected(GetMaxInven());for(int i=0;i<(int)expected.size();++i)expected[i]=robin.inven[i];for(const auto& op:quote.steps){expected[op.indices[0]]=op.output;for(int k=1;k<(int)op.indices.size();++k)expected[op.indices[k]].type=EMPTY;}
  tap(1900000301);bool ok=!mergeOpen&&robin.gold==gold-quote.gold&&robin.hammer==hammer;
  const int after[]={GetItemCount(ITEM_IRON,5,0),GetItemCount(ITEM_IRON,6,0),GetItemCount(ITEM_ESSENCE,18,0)};for(int m=0;m<3;++m)ok=ok&&mats[m]-after[m]==quote.materials[m];
  for(int i=0;i<(int)expected.size();++i){const auto& e=expected[i];if(e.type>=ITEM_SWORD&&e.type<ITEM_NECK)ok=ok&&robin.inven[i].type==e.type&&robin.inven[i].detail==e.detail&&robin.inven[i].grade==e.grade&&robin.inven[i].lv==e.lv&&robin.inven[i].cooldown==e.cooldown;else if(e.type==EMPTY)ok=ok&&robin.inven[i].type==EMPTY;}
  trace(ok?"PASS execution matches every preview card, total cost and retained enhancement":"FAIL merge execution diverged");const auto fingerprint=BuildEquipmentMergePlan().fingerprint;EquipmentMenuV2MergeCommand(1900000301);trace(BuildEquipmentMergePlan().fingerprint==fingerprint?"PASS confirmation cannot spend twice":"FAIL repeated confirmation");}
 if(tick==75)capture("merged");
 if(tick==80){clear();robin.gold=1000000;trace(rare(5)?"PASS blocked merge fixture":"FAIL blocked fixture");}
 if(tick==85)tap(TOUCH_FUNC_EQUIPTAB_MERGE);
 if(tick==90){bool confirm=false,close=false;for(int i=0;i<touchIndex;++i){confirm|=touchRect[i][4]==1900000301;close|=touchRect[i][4]==1900000300;}trace(mergeOpen&&!mergePlan.ready&&!mergePlan.steps.empty()&&mergePlan.materials[1]>0&&mergePlan.materials[2]>0&&!confirm&&close?"PASS insufficient materials show the real recipe with disabled confirmation and active X":"FAIL insufficient materials");}
 if(tick==95)capture("blocked");
 if(tick==100){tap(1900000300);clear();}
 if(tick==105)tap(TOUCH_FUNC_EQUIPTAB_MERGE);
 if(tick==110)capture("empty");
 if(tick==115){trace(mergeOpen&&mergePlan.steps.empty()&&!mergePlan.ready?"PASS empty inventory has no fabricated merge":"FAIL empty merge");tap(1900000300);}
 if(tick==120)trace("DONE equipment merge review");return true;
}
