// Explicit native catalog audit. No inventory grants or campaign writes.
if(review&&std::getenv("CS_SHARED_SCALE_REVIEW")){
 static int page=0;static bool checked=false;
 if(reviewCapturePending||page>=19)return;
 entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;
 if(!checked){
  checked=true;reviewTrace(NativeArtworkScale::auditReferences()?"PASS frozen reference matches native catalog":"FAIL frozen reference differs");const auto& c=NativeArtworkScale::crew();const auto& r=NativeArtworkScale::interior();
  char info[220];snprintf(info,sizeof(info),"REFERENCE crew=%.1fx%.1f widest=%d tallest=%d zoom=%.6f interior=%.1fx%.1f gear=%.9f",c.width,c.height,c.widest,c.tallest,NativeArtworkScale::crewCard(1),r.width,r.height,NativeArtworkScale::gear());reviewTrace(info);
  for(int castle=0;castle<19;++castle){
   float low=1e9f;for(int n=CastleInteriorParts::Begin(castle);n<CastleInteriorParts::End(castle);++n)if(!CastleInteriorParts::Parts[n].structure)low=std::min(low,(float)CastleInteriorParts::Parts[n].h);
   const float z=NativeArtworkScale::room(castle,1.f,1.f);
   reviewTrace(r.height*z<=low*.8f-4+.001f?"PASS shared interior scale clears the lowest room":"FAIL interior roof clearance");
  }
 }
 UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;cocos2d::Director::getInstance()->setDisplayStats(false);MemRect(0,DY,DX,DY,0x263538);
 label("SHARED REFERENCE SCALE / NATIVE ART",DX/2,DY-20,.55f,0xFFE071);
 bool valid=true;
 for(int slot=0;slot<16;++slot){
  const int id=page*16+slot;if(id>=289)break;
  const int x=slot%4*160+8,y=DY-64-slot/4*188;
  if(id<225){
   const int type=GridItems::Type(id),detail=GridItems::Detail(id);
   for(int turn=0;turn<2;++turn){
    valid=DrawGridItemInBox(type,detail,x+turn*76,y,68,134,32,turn!=0)&&valid;
    const auto* node=renderSprite[getSpriteIdx];
    const bool equal=std::abs(node->getScaleX()-node->getScaleY())<.0001f&&std::abs(node->getScaleX()-NativeArtworkScale::gearFor(id,DX/640.f))<.0001f;
    if(!equal){char note[120];snprintf(note,sizeof(note),"SCALE id=%d turn=%d texture=%d scale=%.6f,%.6f",id,turn,getSpriteTexture,node->getScaleX(),node->getScaleY());reviewTrace(note);}
    valid=valid&&equal;
   }
  }else{
   const int crew=id-225;Block b;b.family=MergeTrees::Role(crew);b.crew=crew;b.level=MergeTrees::Star(crew);
   drawBlock(b,{x,y,60,128});const float a=gridCrewZoomSeen[crew];b.rot=true;drawBlock(b,{x+68,y-24,84,42});
   valid=valid&&std::abs(a-NativeArtworkScale::crewCard(DX/640.f))<.0001f&&std::abs(a-gridCrewZoomSeen[crew])<.0001f;
  }
 }
 reviewTrace(valid?"PASS one catalog scale independent of identity and rotation":"FAIL shared catalog scale");
 char name[48];snprintf(name,sizeof(name),"shared-scale-%02d",page);reviewCapture(name);
 if(++page==19)reviewTrace("DONE shared reference scale review");return;
}
