namespace RetroLobbyArt {
static void Draw(int id,const Box& b,bool pressed){DrawLobbyShortcutArtwork(b.x,b.y-(pressed?4*DX/640:0),std::min(b.w,b.h),id);}
}
