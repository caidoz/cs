// Catalog renderer fixtures only: no account writes or grants.
if(review&&std::getenv("CS_CARD_SHADOW_REVIEW")){
 static int page=0;const int total=(GridItems::Count+64)*2;
 const int limit=std::getenv("CS_CARD_SHADOW_REVIEW_LIMIT")?std::min(total,std::atoi(std::getenv("CS_CARD_SHADOW_REVIEW_LIMIT"))):total;
 if(reviewCapturePending||page*4>=limit)return;
 UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;
 MemRect(0,DY,DX,DY,0x17252F);
 label("BOARD SHADOWS / NATIVE CATALOG",DX/2,DY-16,.58f,0xFFE071);
 bool valid=true;
 for(int slot=0;slot<4;++slot){
  const int sample=page*4+slot;if(sample>=limit)break;
  const int id=sample/2;const bool rotated=(sample%2)!=0;int cols=1,rows=2;
  ITEM item={};
  if(id<GridItems::Count){item.type=GridItems::Type(id);item.detail=GridItems::Detail(id);item.grade=GRADE_NORMAL;item.lv=1;MergeBoardGearShape(&item,&cols,&rows);}
  if(rotated)std::swap(cols,rows);
  const float unit=64.f; // Match actual board cells; never squeeze catalog fixtures.
  const int w=(int)(cols*unit),h=(int)(rows*unit);
  const Box box={slot%2*320+(320-w)/2,DY-62-slot/2*360,w,h};
  DrawIllustratedCardFrame(box.x,box.y,box.w,box.h,1,false,id<GridItems::Count?item.type:ITEM_CREW,0,0x617681);
  const Box art=inset(box,4);
  if(id<GridItems::Count)boardGearArtwork(item,art,.96f,0,rotated);
  else{
   const int crew=id-GridItems::Count;Box standing=art;
   if(rotated){standing.w=(art.w+8)/2-8;standing.h=(art.h+8)*2-8;}
   crewArt(crew,art,.9f,0,-1,RIGHT,-1.f,rotated?&standing:nullptr);
  }
  const auto shadow=cardShadowBounds;
  valid=valid&&shadow.x>=art.x&&shadow.x+shadow.w<=art.x+art.w&&shadow.y<=art.y&&shadow.y-shadow.h>=art.y-art.h;
  valid=valid&&(art.h>art.w?shadow.h>shadow.w&&shadow.x<art.x+art.w/2:shadow.w>shadow.h&&shadow.y<art.y-art.h/2);
  char line[200];snprintf(line,sizeof(line),"CARD %d %d %d %d %d %d %d %d %d",sample,box.x,box.y,box.w,box.h,shadow.x,shadow.y,shadow.w,shadow.h);reviewTrace(line);
  if(slot%2)MemRectFrame(box.x,box.y,box.w,box.h,0xFFE071);
 }
 reviewTrace(valid?"PASS oriented shadows stay inside their displayed cards":"FAIL card shadow geometry");
 char name[48];snprintf(name,sizeof(name),"card-shadow-%02d",page);reviewCapture(name);
 if((++page)*4>=limit)reviewTrace("DONE card shadow review");
 return;
}
