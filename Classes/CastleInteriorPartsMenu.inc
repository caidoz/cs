// Real cutaway rooms are independent upgrade targets.
namespace CastleFinal {
static void InteriorPartImage(int index,int level,int x,int top,int width,int height){
 if(CastleInteriorParts::ImageIndex(index)<0)return;
 const auto& p=CastleInteriorParts::Parts[index];
 DrawCastleRoomLevelArt(p.castle,p.local,level,x,top,width,height);
}

}
void CastleMenuInteriorPartsReviewPosition(int c,int row){
 castleBrowse=Min(18,Max(0,c));castleModal=0;
 scY[MENU_CASTLE]=Min(CastleFinal::ScrollMax(),CastleFinal::InteriorGalleryOffset()+Max(0,row)*154);
}
