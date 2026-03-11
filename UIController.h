/*_______________________________________________________________________________
* file:       	UIController.h
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to control the UI flow of the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "Types.h"
#include "UI.h"

#define G_UI_SPLASH_LOGO_NUM 2

bool G_UI_BLACKSCREEN_TRIGGERED;
bool G_UI_SPLASH_FINISHED;
bool G_UI_INCREASE_GAMETIMER;

#pragma region UI_PANELS
UIPanel G_UI_PANEL_MENU;
UIPanel G_UI_PANEL_SETTINGS;
UIPanel G_UI_PANEL_CREDITS;
UIPanel G_UI_PANEL_LVLSELECT;
UIPanel G_UI_PANEL_LVLEND;
UIPanel G_UI_PANEL_GAME;
UIPanel G_UI_PANEL_PAUSE;
#pragma endregion

#pragma region ELEMENTS_GAME
UISlider *G_UI_SLDR_GAMEPROGRESS;
UIText *G_UI_TXT_GAMETIMER;
#pragma endregion

#pragma region ELEMENTS_PAUSE
UIButton *G_UI_BTN_MENUPAUSE;
UIButton *G_UI_BTN_SETTINGSPAUSE;
#pragma endregion

#pragma region ELEMENTS_MENU
UIButton *G_UI_BTN_GAMELOGO;
UIButton *G_UI_BTN_CREDITS;
UIButton *G_UI_BTN_SETTINGS;
UIButton *G_UI_BTN_EXIT;
#pragma endregion

#pragma region ELEMENTS_SETTINGS
UIButton *G_UI_BTN_BACKSETTINGS;
UIButton *G_UI_BTN_MUTESFX;
UIButton *G_UI_BTN_MUTEMUSIC;
UISlider *G_UI_SLDR_SFX;
UISlider *G_UI_SLDR_MUSIC;
UIButton *G_UI_BTN_FULLSCREEN;
UIButton *G_UI_BTN_WINDOWED;
UIButton *G_UI_BTN_DELETEDATA;
#pragma endregion

#pragma region ELEMENTS_CREDITS
UIButton *G_UI_BTN_BACKCREDITS;
UIButton *G_UI_BTN_REVEALSK;
UIButton *G_UI_BTN_REVEALJED;
UIText *G_UI_TXT_SK;
UIText *G_UI_TXT_JED;
#pragma endregion

#pragma region ELEMENTS_LVLSELECT
UIButton *G_UI_BTN_LOADTUT;
UIButton *G_UI_BTN_LOADLVL1;
UIButton *G_UI_BTN_LOADLVL2;
UIButton *G_UI_BTN_LOADLVL3;
UIButton* G_UI_BTN_LOADLVL4;
UIText *G_UI_TXT_LVL1TIME;
UIText *G_UI_TXT_LVL2TIME;
UIText *G_UI_TXT_LVL3TIME;
UIText* G_UI_TXT_LVL4TIME;
#pragma endregion

#pragma region ELEMENTS_LVLEND
UIButton *G_UI_BTN_NEXTLVL;
UIButton *G_UI_BTN_MENULVLEND;
UIButton *G_UI_BTN_STAR1;
UIButton *G_UI_BTN_STAR2;
UIButton *G_UI_BTN_STAR3;
UIButton *G_UI_BTN_STAR4;
#pragma endregion

// Default
void Start_UI(void);
void Update_UI(float elapsedTime);

// Helpers
void DrawLightOverlay(void);
void OnNewLevelLoaded(LEVEL_TITLE level);
void AdjustVolumeSlider(UIButton *button, UISlider *slider, bool *isMuted, CP_Image unmuteIcon, CP_Image muteIcon, enum SoundType soundType);

// Splash screen
void OnSplashFinished(void);
void HandleSplashScreen(bool show, float elapsedTime, float fadeSpeed, float logoDuration, float initialDelay, float delay);

// Black screen
void BlinkBlackScreen(void);
void DrawBlackScreen(void);

// UI panel interactions
void SetUpLvlSelectButtons(void);
void HandleLevelLoading(void);
void HandleLevelSelectPanelInteractions(void);
void HandleSettingsPanelInteractions(void);
void HandleCreditsPanelInteractions(void);
void HandleLevelEndPanelInteractions(void);
void HandleMenuPanelInteractions(float elapsedTime);
void HandleGamePanelInteractions(void);
void HandlePausePanelInteractions(void);
