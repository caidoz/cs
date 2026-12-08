namespace EquipmentSalvageUi {
bool opened=false,rewardsOpen=false;ITEM quoted={};unsigned long long fingerprint=0;int owner=-1,pressed=0;
float downX=0,downY=0;bool moved=false;
std::string notice;
int index(){for(int n=0;n<GetMaxInven();++n)if(robin.inven[n].type!=EMPTY&&robin.inven[n].id==quoted.id)return n;return -1;}
}
bool EquipmentSalvageOpen(){using namespace EquipmentSalvageUi;if(opened&&(drawHandle!=MD_LOBBY||curMenu!=MENU_COLLECTIONS||menuDepth!=1||popUpCnt<=0))opened=false;return opened;}
bool EquipmentSalvageCommand(int command){
 using namespace EquipmentSalvageUi;
 if(command!=EquipmentSalvageOpenCommand&&command!=EquipmentSalvageConfirmCommand&&command!=EquipmentSalvageCloseCommand)return false;
 if(command==EquipmentSalvageCloseCommand){opened=false;owner=-1;PlayMusic(M_CLOSEWINDOW);return true;}
 if(IsTutorialPlaying()||RailStoryActive()||MergeRouletteLobbyDeparting()||BattleEntryLocked()||drawHandle!=MD_LOBBY||curMenu!=MENU_COLLECTIONS||menuDepth!=1)return true;
 if(command==EquipmentSalvageOpenCommand){if(!CanSalvageEquipment(menuItem)){PlayMusic(M_ERROR);return true;}quoted=robin.inven[menuItem];fingerprint=EquipmentSalvageFingerprint(&quoted);notice.clear();opened=true;owner=-1;PlayMusic(M_OPENWINDOW);return true;}
 if(!EquipmentSalvageOpen())return true;const int n=index();
 if(n<0||!CanSalvageEquipment(n)){PlayMusic(M_ERROR);notice=u8"장비 상태가 바뀌었습니다. 다시 확인해 주세요.";return true;}
 if(EquipmentSalvageFingerprint(&robin.inven[n])!=fingerprint){PlayMusic(M_ERROR);quoted=robin.inven[n];fingerprint=EquipmentSalvageFingerprint(&quoted);notice=u8"장비가 변경되었습니다. 보상을 확인한 뒤 다시 확정해 주세요.";return true;}
 const int reward=EquipmentSalvageHammers(&quoted);
 if(SalvageEquipmentInventory(n,fingerprint)){opened=false;owner=-1;menuDepth=0;ITEM item={};item.type=ITEM_HAMMER;item.lv=1;item.count=reward;SharedCollectionShow(u8"장비 분해",&item,1);rewardsOpen=true;PlayMusic(M_UI_CONFIRM);}else PlayMusic(M_ERROR);
 return true;
}
bool EquipmentSalvageTouch(int phase,int id,float x,float y){
 using namespace EquipmentSalvageUi;if(!EquipmentSalvageOpen())return false;
 if(phase==0){if(owner<0){owner=id;pressed=GetTouchFunc(x,y);downX=x;downY=y;moved=false;}return true;}
 if(id!=owner)return true;if(std::abs(x-downX)>=8||std::abs(y-downY)>=8)moved=true;if(phase==2||phase==3){const int command=pressed;owner=-1;pressed=0;if(phase==2&&!moved&&command==GetTouchFunc(x,y))EquipmentSalvageCommand(command);}return true;
}
void EquipmentSalvageDraw(){
 using namespace EquipmentSalvageUi;if(!EquipmentSalvageOpen())return;
 ResetRectPoint();ScreenDarken(SCREENDARKEN);const auto r=RetroUi::Dialog(DX,DY),x=RetroUi::Close(r,DX);const float s=DX/640.f;
 DrawUiPopupFrame(r.x,r.top,r.w,r.h);DrawUiOutlinedText(u8"장비 분해",r.x+48*s,r.top-20*s,r.w-96*s,36*s,PixelTextStyle::Large);
 UiAction::Button close;close.surface=UiAction::PopupClose;close.command=EquipmentSalvageCloseCommand;DrawUiActionButton(x.x,x.top,x.w,x.h,close);
 const int art=144*s;DrawItemCard(quoted.type,quoted.detail,quoted.grade,Max(1,(int)quoted.lv),1,false,DX/2-art/2,r.top-82*s,0,art/240.f,false,0,0,0,0,true);
 if(quoted.cooldown>0){const auto enhancement="+"+std::to_string(quoted.cooldown);DrawUiOutlinedText(enhancement.c_str(),DX/2-art/2,r.top-292*s,art,24*s,18);}
 DrawUiOutlinedText(textId[TEXT_ITEMNAME_START+GetItemName(quoted.type,quoted.detail,quoted.grade)],r.x+24*s,r.top-326*s,r.w-48*s,30*s,PixelTextStyle::Medium);
 const int bottom=r.top-r.h;DrawUiOutlinedText(u8"획득 해머",r.x+24*s,bottom+270*s,r.w-48*s,28*s,20);
 DrawRewardIconCard(ITEM_HAMMER,0,0,EquipmentSalvageHammers(&quoted),DX/2-47*s,bottom+230*s,94*s,110*s,false);
 DrawUiOutlinedText(notice.empty()?u8"확정하면 이 장비 1개가 사라집니다.":notice.c_str(),r.x+24*s,bottom+112*s,r.w-48*s,36*s,PixelTextStyle::Small);
 UiAction::Button confirm;confirm.text=u8"분해 확정";confirm.command=EquipmentSalvageConfirmCommand;confirm.fill=0xD94B40;confirm.enabled=CanSalvageEquipment(index())&&!(NetLastRequest()==NETREQ_SAVE&&NetLastResult()==NETRESULT_ERR_CONFLICT);
 DrawUiActionButton(r.x+24*s,bottom+68*s,r.w-48*s,48*s,confirm);
}
void EquipmentSalvageRewardsDraw(){using namespace EquipmentSalvageUi;if(!rewardsOpen)return;if(!SharedRewardOpen()){rewardsOpen=false;return;}gTouchRectLocked=false;SharedRewardDraw();gTouchRectLocked=true;}
