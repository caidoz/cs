#pragma once
#include "LobbyUiMotion.h"
// Only UI draw calls inside a motion scope receive this offset. World sprites remain fixed.
extern float titleLobbyClock;
extern float uiSceneMotionY;
extern float lobbyUiExitClock;
extern float lobbyUiEntryClock;
void BeginLobbyUiMotion();
void AdvanceLobbyUiMotion(float dt);
LobbyUiMotion::Pose GetLobbyUiMotion(LobbyUiMotion::Group group,int row=0);
void BeginTitleLobbyMotion();
void AdvanceTitleLobbyMotion(float dt);
float TitleLobbyEase(float begin,float end);
void DrawTitleLobbyDeparture();
void DrawTitleCampOverlay();
extern float titleEntranceClock;
extern float uiSceneMotionX;
float TitleEntranceEase(float begin,float end);
float LobbyTopbarDrop();
void PlayCampMusic(bool lobby=false);
void MarkCampfireAudio();
void MarkCastleTravelAudio();

// Scoped arena presentation; UI and touch coordinates stay in screen space.
extern float battleSceneZoom,battleSceneFocusX,battleSceneFocusY;
