// Read-only readiness notices. Claims stay with their existing source buttons.
namespace LobbyTimedAppeal {
int seen=0,active=-1,day=-1;float age=0;std::vector<int> queue;
void enter(){seen=0;active=-1;age=0;queue.clear();}
int ready(){
 int mask=0;const long long now=MC_knlCurrentTimeStamp();ITEM materials[4];
 const auto plan=CastleVault::plan();
 if((plan.gold>0&&robin.castleIncomeTs>0&&now-robin.castleIncomeTs>=60)||CastleMaterialIncomeNow(materials,4)>0)mask|=1;
 if(ShopHasClaimableSupply())mask|=2;
 if(ProgressionHasClaimable(7))mask|=4;
 if(ProgressionHasClaimable(8))mask|=8;
 for(int view=0;view<6;++view)if(ProgressionHasClaimable(view)){mask|=16;break;}
 if(Mailbox::claimable())mask|=32;
 return mask;
}
void draw(){
 if(HeroUnlockPresentation::open()||CastleCompletionScene::open()||!CastleCompletionScene::safe())return;
 const int today=Progression::day(MC_knlCurrentTimeStamp());if(day!=today){day=today;enter();}
 const int mask=ready();seen&=mask;
 for(int group=0;group<6;++group)if((mask&(1<<group))&&!(seen&(1<<group))){queue.push_back(group);seen|=1<<group;}
 if(active>=0&&!(mask&(1<<active))){active=-1;age=0;}
 while(active<0&&!queue.empty()){const int next=queue.front();queue.erase(queue.begin());if(mask&(1<<next)){active=next;age=0;}}
 if(active<0)return;
 age+=std::min(.05f,std::max(0.f,cocos2d::Director::getInstance()->getDeltaTime()));
 const float fade=std::min(1.f,age/.2f)*std::min(1.f,std::max(0.f,(2.6f-age)/.4f));
 const float s=DX/640.f;const int top=AdaptiveUi::wideLobby()?AdaptiveUi::lobbyRegionTop()-40:DY-(int)((CastleConstructionBusy()?160:110)*s),old=m_lgrpAlpha;
 SetAlpha((int)(old*fade));DrawRenewalPanel((AdaptiveUi::wideLobby()?(int)(AdaptiveUi::state().layout.width/2):DX/2)-(DX-224*s)/2,top,DX-224*s,32*s,0x17242C,0xB39857);
 static const char* names[]={u8"요새 보급품 수령 가능",u8"일일 보급 수령 가능",u8"오늘의 출석 보상 수령 가능",u8"오늘의 무료 상자 수령 가능",u8"달성한 성장·패스 보상 수령 가능",u8"우편함에 수령할 보상이 있습니다."};
 SetFontColor(COLOR_WHITE);FittedTextStrSolid(names[active],AdaptiveUi::wideLobby()?(int)(AdaptiveUi::state().layout.width/2):DX/2,top-7*s,DX-248*s,24*s,.58f*s,CENTER);
 SetAlpha(old);if(age>=2.6f){active=-1;age=0;}
}
}
void MergeRouletteLobbyTimedEntry(){LobbyTimedAppeal::enter();}
