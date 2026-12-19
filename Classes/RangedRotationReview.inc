// Actual card renderer, all four synchronized rotations, isolated from saves.
if(review&&std::getenv("CS_RANGED_ROTATION_REVIEW")){
    static int page=0,hold=0;if(page>=70||reviewCapturePending)return;
    cocos2d::Director::getInstance()->setDisplayStats(false);
    UnSectionClip(false);SetAlpha(32);SetColor(0);grayScale=0;MemRect(0,DY,DX,DY,0x263538);
    const int type=page/35+1,detail=page%35,id=type*35+detail;
    const auto source=EquipmentFootprint::of(type,detail);
    char title[80];snprintf(title,sizeof(title),"%s %02d / FOUR NATIVE ROTATIONS",type==1?"GUN":"BOOMERANG",detail+1);label(title,DX/2,DY-24,.45f,0xFFE071);
    bool valid=true;auto shape=source;
    for(int turn=0;turn<4;++turn){
        const int w=shape.w*64,h=shape.h*64,cellLeft=(turn%2)*320,top=DY-95-(turn/2)*350;
        const int left=cellLeft+(320-w)/2;
        char text[50];snprintf(text,sizeof(text),"%d deg / %dx%d / %d cells",turn*90,shape.w,shape.h,EquipmentFootprint::count(shape));label(text,cellLeft+160,top+22,.4f,0xFFFFFF);
        for(int cy=0;cy<shape.h;++cy)for(int cx=0;cx<shape.w;++cx)if(EquipmentFootprint::at(shape,cx,cy))MemRectFrame(left+cx*64,top-cy*64,64,64,0x56737F);
        valid=DrawGridItemInBox(type,detail,left,top,w,h,32,turn)&&valid;
        const auto* node=renderSprite[getSpriteIdx];const auto bounds=node->getBoundingBox();const float zoom=NativeArtworkScale::gearFor(id);
        valid=valid&&node->getTexture()==sprite[GRID_ITEM_FIRST_IMG+id]->getTexture()
            &&std::abs(node->getScaleX()-zoom)<.00001f&&std::abs(node->getScaleY()-zoom)<.00001f
            &&std::abs(node->getRotation()-(turn+EquipmentFootprint::artworkTurns(type))*90.f)<.001f
            &&bounds.getMinX()>=left-.05f&&bounds.getMaxX()<=left+w+.05f
            &&bounds.getMinY()>=top-h-.05f&&bounds.getMaxY()<=top+.05f;
        shape=EquipmentFootprint::turn(shape);
    }
    if(++hold>4){reviewTrace(valid?"PASS ranged four rotations, equal axes, texture, card bounds":"FAIL ranged four rotations");char file[48];snprintf(file,sizeof(file),"ranged-rotation-%02d",page+1);reviewCapture(file);hold=0;if(++page==70)reviewTrace("DONE ranged rotation native review");}
    return;
}
