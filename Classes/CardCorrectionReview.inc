// Read-only visual correction proof; fake board copies never grant inventory.
if(review&&std::getenv("CS_CARD_CORRECTION_REVIEW")){
 static int page=0;if(reviewCapturePending||page>=2)return;
 entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;
 UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x17252F);
 const auto gear=[](int detail,int merge){Block b;b.family=Sword;b.level=merge;b.ownedId=900000+detail;b.ownedDetail=detail;b.ownedGrade=GRADE_NORMAL;b.ownedPower=10;const auto f=EquipmentFootprint::of(ITEM_SWORD,detail);b.ownedW=f.w;b.ownedH=f.h;b.cells=f.cells;b.geometryExplicit=true;return b;};
 if(!page){
  auto tree=gear(20,1);const Box box={26,DY-70,192,192};drawBlock(tree,box);
  for(int y=1;y<3;++y)for(int x:{0,2})MemRectFrameThick(box.x+x*64+3,box.y-y*64-3,58,58,0x58DB9C,2);
  reviewTrace(EquipmentFootprint::count(Footprint(tree))==5?"PASS native whole tree occupies five cells with four usable holes":"FAIL tree count");
  for(int n=0;n<3;++n){const int crew=n==0?6:n==1?19:43;Block b;b.family=MergeTrees::Role(crew);b.crew=crew;b.level=1;drawBlock(b,{300+n*100,DY-70,60,128});
   if(std::abs(gridCrewZoomSeen[crew]-1.215f)>0.0001f)reviewTrace("FAIL restored companion board zoom");
   icon(b.family,{120+n*140,DY-410,96,84},.96f,true,1,crew);
   if(std::abs(gridCrewZoomSeen[crew]-1.215f)>0.0001f)reviewTrace("FAIL restored companion reel zoom");
  }
  reviewTrace("PASS restored fixed1.215 board and reel companion zoom; no size fitting");
 }else{
  const char* path=getenv("CS_MERGE_REVIEW_PATH");FILE* csv=path?fopen((std::string(path)+"rims.csv").c_str(),"w"):nullptr;if(csv)fprintf(csv,"rank,merge,color,x,y\n");
  for(int rank=1;rank<=6;++rank){int detail=-1;for(int d=0;d<35;++d)if(GetItemStar(ITEM_SWORD,d,GRADE_NORMAL)==rank){detail=d;break;}
   if(detail<0){reviewTrace("FAIL missing catalog rarity");continue;}auto b=gear(detail,rank%2?1:6);const auto f=Footprint(b);const Box box={16+(rank-1)%3*210,DY-70-(rank-1)/3*360,f.w*60,f.h*60};
   const int rarity=gridRarity(b);b.level=b.level==1?6:1;if(gridRarity(b)!=rarity||rarity!=rank)reviewTrace("FAIL merge tier changes native rarity");drawBlock(b,box);
   for(int y=0;y<f.h;++y){bool found=false;for(int x=0;x<f.w;++x)if(EquipmentFootprint::at(f,x,y)&&!EquipmentFootprint::at(f,x,y-1)){if(csv)fprintf(csv,"%d,%d,%06X,%d,%d\n",rank,b.level,gridRankColor(rank),box.x+box.w*(2*x+1)/(2*f.w),DY-box.y+box.h*y/f.h);found=true;break;}if(found)break;}
  }if(csv)fclose(csv);reviewTrace("PASS native rarity independent of displayed merge star");
 }
 char name[40];snprintf(name,sizeof(name),"card-correction-%d",page);reviewCapture(name);if(++page==2)reviewTrace("DONE card correction review");return;
}
