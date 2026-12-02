#pragma once
namespace GameBgm {
enum Scene { Title, Lobby, Shop, Equipment, Companions, Castle, Event, Stage, Siege, Raid, Count };
inline const char* path(int scene){
 static const char* const files[]={
  "res/lobby-embers-at-rest.ogg", "res/lobby-base-morning-patrol.ogg",
  "res/bgm-shop-clockwork-bazaar.ogg", "res/bgm-equipment-pixel-forge.ogg",
  "res/bgm-companions-caravan-tales.ogg", "res/bgm-castle-railway-keep.ogg",
  "res/bgm-event-star-ticket.ogg", "res/bgm-battle-rails-of-courage.ogg",
  "res/bgm-siege-iron-standard.ogg", "res/bgm-raid-heart-of-the-abyss.ogg"
 };
 return files[scene>=0&&scene<Count?scene:Stage];
}
}
int GameBgmCurrentScene();
void UpdateGameBgm();
bool GameBgmNativeReview(const char* path);
