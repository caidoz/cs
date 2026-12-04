// Real cutaway rooms are independent upgrade targets.
namespace CastleFinal {
static void InteriorPartImage(int index,int x,int top,int width,int height){
 const int image=CastleInteriorParts::ImageIndex(index);if(image<0)return;
 const int img=CASTLE_INTERIOR_PART_FIRST_IMG+image;
 if(!sprite[img])LoadImg(img);if(!sprite[img])return;
 const auto size=sprite[img]->getTexture()->getContentSizeInPixels();
 const float z=Min(width/(float)size.width,height/(float)size.height);
 const int w=Max(1,(int)(size.width*z)),h=Max(1,(int)(size.height*z));
 DrawMenuBackdropCrop(sprite[img]->getTexture(),0,0,(int)size.width,(int)size.height,x+(width-w)/2,top-(height-h)/2,w,h);
}

}
void CastleMenuInteriorPartsReviewPosition(int c,int row){
 castleBrowse=Min(18,Max(0,c));castleModal=0;
 scY[MENU_CASTLE]=Min(CastleFinal::ScrollMax(),CastleFinal::InteriorGalleryOffset()+Max(0,row)*154);
}
