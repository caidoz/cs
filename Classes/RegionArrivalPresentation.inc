// Presentation only: an uncleared region's first wave names the new scenery.
// No saved flags, rewards, input blocking, combat or economic clocks are changed.
float regionArrivalElapsed=-1.f;
constexpr float RegionArrivalDuration=2.2f;
void beginRegionArrival(bool restored,bool resumed){
 regionArrivalElapsed=option.gameMode==TURNRPG&&!siegeActive&&!defenseOn()&&!restored&&!resumed&&
  run.wave==0&&(run.campaignStage>=0?AdventureCampaign::local(run.campaignStage)==0&&run.campaignStage>0:run.stage>0&&run.stage>=robin.mergeStageCleared)?0.f:-1.f;
}
void drawRegionArrival(const Layout& world){
 if(regionArrivalElapsed<0||regionArrivalElapsed>=RegionArrivalDuration)return;
 const float t=regionArrivalElapsed,s=DX/640.f;
 const float in=MergeCastleTransition::Ease(t,0.f,.32f),out=MergeCastleTransition::Ease(t,1.78f,RegionArrivalDuration);
 const int x=(int)(DX*.64f+(1-in-out)*DX*.13f);
 const int y=world.ground+(int)((DY-world.ground)*.66f);
 SetAlpha((int)(32*std::min(in,1-out)));
 label(u8"새로운 지역",x,y,.55f,0xFFE074);
 label(RaidRegionScenery::name(run.encounterScene()),x,y-(int)(29*s),.92f,0xFFF6DC);
 SetAlpha(32);
}
