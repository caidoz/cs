#pragma once
// Opt-in isolated QA only. Ordinary gameplay rendering is unchanged.
static void ReviewRangedArtworkAxes(cocos2d::Sprite* drawn,int image,const char* route){
    static const bool enabled=std::getenv("CS_RANGED_AXIS_REVIEW")!=nullptr;
    if(!enabled)return;
    const int id=WeaponArtworkView::Id(image);if(id<35||id>=105)return;
    const char* path=std::getenv("CS_MERGE_REVIEW_PATH");if(!path)return;
    const auto rect=drawn->getTextureRect();const auto texture=drawn->getTexture()->getContentSizeInPixels();
    const float sx=drawn->getScaleX(),sy=drawn->getScaleY();
    const bool valid=std::abs(std::abs(sx)-std::abs(sy))<.00001f
        &&std::abs(drawn->getSkewX())<.00001f&&std::abs(drawn->getSkewY())<.00001f
        &&std::abs(drawn->getRotationSkewX()-drawn->getRotationSkewY())<.00001f
        &&rect.getMinX()>=0&&rect.getMinY()>=0&&rect.getMaxX()<=texture.width+.01f&&rect.getMaxY()<=texture.height+.01f
        &&drawn->isFlippedY()==(id>=70);
    FILE* log=fopen((std::string(path)+"ranged-axes.log").c_str(),"a");
    if(log){fprintf(log,"%s id=%d route=%s sx=%.7f sy=%.7f skew=%.3f,%.3f rotation=%.3f flip=%d,%d\n",valid?"PASS":"FAIL",id,route,sx,sy,drawn->getSkewX(),drawn->getSkewY(),drawn->getRotation(),drawn->isFlippedX(),drawn->isFlippedY());fclose(log);}
}
