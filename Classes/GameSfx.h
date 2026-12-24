#pragma once
#include <string>
// Stable legacy IDs are preserved. nullptr = retired cue (no caller in the current game): it stays silent.
inline std::string GameSfxPath(int id){
 static const char* names[52]={
  "sfx-roulette-spin.ogg",
  nullptr,
  nullptr,
  nullptr,
  "sfx-blade-swing.ogg",
  "sfx-blade-heavy.ogg",
  "sfx-gun-shot.ogg",
  "sfx-cannon-blast.ogg",
  "sfx-boomerang-throw.ogg",
  "sfx-boomerang-spin.ogg",
  "sfx-blade-hit.ogg",
  "sfx-projectile-hit.ogg",
  nullptr,
  "sfx-reload.ogg",
  "sfx-laser-beam.ogg",
  "sfx-flame-burst.ogg",
  "sfx-buff-heal.ogg",
  "sfx-buff-haste.ogg",
  "sfx-buff-mana.ogg",
  "sfx-buff-power.ogg",
  "sfx-explosion.ogg",
  "sfx-monster-death.ogg",
  "sfx-ground-impact.ogg",
  "sfx-door-open.ogg",
  "sfx-item-pickup.ogg",
  "sfx-level-up.ogg",
  "sfx-tile-land.ogg",
  nullptr,
  nullptr,
  "sfx-heartbeat.ogg",
  "sfx-coin-drop.ogg",
  "sfx-menu-navigate.ogg",
  "sfx-ui-denied.ogg",
  "sfx-ui-click.ogg",
  "sfx-jump.ogg",
  nullptr,
  "sfx-monster-summon.ogg",
  nullptr,
  "sfx-metal-clang.ogg",
  "sfx-panel-open.ogg",
  "sfx-panel-close.ogg",
  "sfx-upgrade.ogg",
  "sfx-laser-charge.ogg",
  "sfx-card-reveal.ogg",
  "sfx-victory.ogg",
  nullptr,
  "sfx-boss-warning.ogg",
  "sfx-ui-drag.ogg",
  "sfx-ui-shake.ogg",
  "sfx-fireworks.ogg",
  "sfx-crowd-cheer.ogg",
  "sfx-ui-confirm.ogg",
 };
 const char* name=id>=23&&id<75?names[id-23]:nullptr;
 return name?std::string("res/")+name:std::string();
}
bool DispatchGameSfx(int id);
bool DispatchGameSfxGain(int id,float gain);
namespace TurretAttack {struct Sequence;}
void BeginTurretSfx(const TurretAttack::Sequence&);
void AdvanceTurretSfx(const TurretAttack::Sequence&);
void StopTurretSfx();
int TurretSfxLoopCount();
int GameSfxPlayedCount();
int GameSfxSuppressedCount();
int GameSfxActiveCount();
void StopGameSfx();
int GameSfxRequestCount();
// A command's explicit success/back/error sound replaces its generic click.
class GameUiSoundScope {
 int before;bool enabled;const int* pending;
public:
 GameUiSoundScope(bool active,const int* queued=nullptr):before(GameSfxRequestCount()),enabled(active),pending(queued){}
 ~GameUiSoundScope();
};
