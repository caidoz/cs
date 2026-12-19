// Read-only native renderer proof; accounts are isolated by the runner.
if(review&&std::getenv("CS_IRREGULAR_ART_REVIEW")){
 static int page=0;if(reviewCapturePending||page>=113)return;
 const bool projected=std::getenv("CS_IRREGULAR_ART_PROJECTED")!=nullptr;
 entryElapsed=MergeCastleTransition::Duration;introElapsed=-1;startEventElapsed=-1;
 UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;cocos2d::Director::getInstance()->setDisplayStats(false);MemRect(0,DY,DX,DY,0x263538);
 label("NATIVE GRID ART / AUTHORED SHAPE / ROTATION",DX/2,DY-16,.45f,0xFFE071);
 const char* directory=std::getenv("CS_MERGE_REVIEW_PATH");FILE* csv=directory?fopen((std::string(directory)+"artwork.csv").c_str(),page?"a":"w"):nullptr;
 if(csv&&page==0)fprintf(csv,"id,turn,x,top,w,h,zoom\n");
 bool valid=true;
 for(int row=0;row<2;++row){const int id=page*2+row;if(id>=225)break;
  const int type=GridItems::Type(id),detail=GridItems::Detail(id);const auto native=EquipmentFootprint::of(type,detail);
  for(int pose=0;pose<2;++pose){int turn=std::getenv("CS_IRREGULAR_ART_HALF")?pose+2:pose-(projected?1:0);auto display=native;for(int k=0;k<(turn%4+4)%4;++k)display=EquipmentFootprint::turn(display);
   const int x=36+pose*300,top=DY-66-row*360,w=display.w*64,h=display.h*64;
   char note[96];snprintf(note,sizeof(note),"%d:%02d %dx%d / %d cells / %d deg",type,detail+1,display.w,display.h,EquipmentFootprint::count(display),turn*90);label(note,x+110,top+20,.36f,0xFFFFFF);
   valid=DrawGridItemInBox(type,detail,x,top,w,h,32,turn)&&valid;
   const auto* node=renderSprite[getSpriteIdx];const float zoom=NativeArtworkScale::gearFor(id,DX/640.f);
   valid=valid&&node->getTexture()==sprite[GRID_ITEM_FIRST_IMG+id]->getTexture()&&std::abs(node->getScaleX()-zoom)<.00001f&&std::abs(node->getScaleY()-zoom)<.00001f&&std::abs(node->getRotation()-(turn+EquipmentFootprint::artworkTurns(type))*90.f)<.001f;
   if(std::getenv("CS_CARD_BOUND_REVIEW")){
    const auto bounds=node->getBoundingBox();
    const bool inside=bounds.getMinX()>=x-.05f&&bounds.getMaxX()<=x+w+.05f
        &&bounds.getMinY()>=top-h-.05f&&bounds.getMaxY()<=top+.05f;
    if(!inside){char error[200];snprintf(error,sizeof(error),"FAIL card bounds id=%d turn=%d actual=%g,%g,%g,%g expected=%d,%d,%d,%d",id,turn,bounds.getMinX(),bounds.getMinY(),bounds.getMaxX(),bounds.getMaxY(),x,top-h,x+w,top);reviewTrace(error);}
    valid=valid&&inside;
   }
   if(csv)fprintf(csv,"%d,%d,%d,%d,%d,%d,%.9f\n",id,turn,x,top,w,h,zoom);
  }
 }
 if(csv)fclose(csv);reviewTrace(valid?"PASS native grid texture, uniform original aspect and rotation":"FAIL native grid texture/aspect/rotation");
 char name[48];snprintf(name,sizeof(name),"irregular-art-%03d",page);reviewCapture(name);
 if(++page==113)reviewTrace("DONE irregular native artwork review");return;
}
