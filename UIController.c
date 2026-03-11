/*_______________________________________________________________________________
* file:       	UIController.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to control the UI flow of the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "UIController.h"
#include "Renderer.h"
#include "GameLogic.h"
#include "SceneLoader.h"
#include "SKUtil.h"
#include "UILoader.h"
#include "Audio.h"
#include "FileIO.h"
#include "Camera.h"
#include "AssetLoader.h"

CP_Vector originalGameLogoSize;

bool openedLvlEndUI = false;
bool exitGame = false;
bool sfxMuted = false;
bool musicMuted = false;

// Black screen
float blackScreenAlpha = 215.0f;
const float blackScreenSpeed = 1.0f;
bool blackScreenFadeIn = false;

// Splash screen
SplashLogo splashLogos[G_UI_SPLASH_LOGO_NUM];
int splashLogoIndex = 0;

// Game timer
#define txtGameTimerStartPos (CP_Vector) { G_RESOLUTION_H / 2.0f, G_RESOLUTION_V / 2.0f }
#define txtGameTimerEndPos (CP_Vector) { 100, 90 }
CP_Vector txtGameTimerTargetPos;
const float txtGameTimerStartSize = 200.0f;
const float txtGameTimerEndSize = 74.0f;
const float gameTimerLerpSpeed = 7.0f;
const float gameTimerDelay = 2.25f;
float txtGameTimerTargetSize = 0.0f;
float gameTimerDelayCounter = 0.0f;

// Progress bar
float highestProgress = 0.0f;

// Initialise all UI elements
void Start_UI(void)
{
    splashLogos[0].image = G_LOGO_DIGIPEN;
    splashLogos[0].alpha = 0.0f;
    splashLogos[0].size = (CP_Vector){728, 222};

    splashLogos[1].image = G_LOGO_DISTANTGOATS;
    splashLogos[1].alpha = 0.0f;
    splashLogos[1].size = (CP_Vector){420, 420};

    G_UI_BLACKSCREEN_TRIGGERED = false;
    G_UI_SPLASH_FINISHED = false;
    G_UI_INCREASE_GAMETIMER = false;

    LoadUIPanelMenu(&G_UI_PANEL_MENU);
    LoadUIPanelSettings(&G_UI_PANEL_SETTINGS);
    LoadUIPanelCredits(&G_UI_PANEL_CREDITS);
    LoadUIPanelLvlSelect(&G_UI_PANEL_LVLSELECT);
    LoadUIPanelLvlEnd(&G_UI_PANEL_LVLEND);
    LoadUIPanelGame(&G_UI_PANEL_GAME);
    LoadUIPanelPause(&G_UI_PANEL_PAUSE);

    originalGameLogoSize = G_UI_BTN_GAMELOGO->transform.size;

    CP_Sound_SetGroupVolume(SOUNDTYPE_MUSIC, G_UI_SLDR_MUSIC->percentage * VOLUME_MODIFIER_MUSIC);
    CP_Sound_SetGroupVolume(SOUNDTYPE_SFX, G_UI_SLDR_SFX->percentage);
}

// Update all UI elements
void Update_UI(float elapsedTime)
{
    CP_Settings_NoTint();

    if (G_UI_SPLASH_FINISHED)
    {
        // Update all panels
        UpdateUIPanel(&G_UI_PANEL_MENU);
        UpdateUIPanel(&G_UI_PANEL_SETTINGS);
        UpdateUIPanel(&G_UI_PANEL_CREDITS);
        UpdateUIPanel(&G_UI_PANEL_LVLSELECT);
        UpdateUIPanel(&G_UI_PANEL_LVLEND);
        UpdateUIPanel(&G_UI_PANEL_GAME);
        UpdateUIPanel(&G_UI_PANEL_PAUSE);

        // Handle UI interactions
        HandleLevelSelectPanelInteractions();
        HandleSettingsPanelInteractions();
        HandleCreditsPanelInteractions();
        HandleLevelEndPanelInteractions();
        HandleMenuPanelInteractions(elapsedTime);
        HandleGamePanelInteractions();
        HandlePausePanelInteractions();

        // Misc
        HandleLevelLoading();
        DrawLightOverlay();

        // Draw all panels
        DrawUIPanel(G_UI_PANEL_MENU);
        DrawUIPanel(G_UI_PANEL_SETTINGS);
        DrawUIPanel(G_UI_PANEL_CREDITS);
        DrawUIPanel(G_UI_PANEL_LVLSELECT);
        DrawUIPanel(G_UI_PANEL_LVLEND);
        DrawUIPanel(G_UI_PANEL_GAME);
        DrawUIPanel(G_UI_PANEL_PAUSE);
    }

    DrawBlackScreen();
    HandleSplashScreen(true, elapsedTime, 2.0f, 1.5f, 0.f, 0.5f);
    DrawLevelEndParticles();
}

// Draws a light or vignette overlay based on light status
void DrawLightOverlay(void)
{
    CP_Vector sizeOfScreen = (CP_Vector){(float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight()};
    CP_Vector centreOfScreen = (CP_Vector){sizeOfScreen.x / 2, sizeOfScreen.y / 2};

    CP_Settings_ImageMode(CP_POSITION_CENTER);
    CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_LINEAR);

    CP_Image_Draw(G_GAME_LIGHTON ? G_OVERLAY_LIGHT : G_OVERLAY_DARK, centreOfScreen.x, centreOfScreen.y, sizeOfScreen.x, sizeOfScreen.y, 200);
}

// Event handler for when a new level is loaded
void OnNewLevelLoaded(LEVEL_TITLE level)
{
    if (G_LEVEL_INGAME)
    {
        G_GAME_TIMER = 0.0f;
        gameTimerDelayCounter = 0.0f;
        G_UI_INCREASE_GAMETIMER = false;

        highestProgress = 0.0f;

        txtGameTimerTargetSize = txtGameTimerStartSize;
        txtGameTimerTargetPos = txtGameTimerStartPos;
        G_UI_TXT_GAMETIMER->transform.position = txtGameTimerStartPos;
        G_UI_TXT_GAMETIMER->fontSize = txtGameTimerStartSize;

        if (level == LEVELTITLE_TUTORIAL)
        {
            G_UI_TXT_GAMETIMER->caption = "TUTORIAL";
        }
        else
        {
            char *lvlNumText = SKUtil_String_ConvertFromInt(level - LEVELTITLE_TUTORIAL, 1);
            G_UI_TXT_GAMETIMER->caption = SKUtil_String_Concat("LEVEL ", lvlNumText);

            free(lvlNumText);
        }

        OpenUIPanel(&G_UI_PANEL_GAME);
    }
    else
    {
        switch (level)
        {
        case LEVELTITLE_SELECT:
            OpenUIPanel(&G_UI_PANEL_LVLSELECT);
            SetUpLvlSelectButtons();
            break;

        case LEVELTITLE_MENU:
            OpenUIPanel(&G_UI_PANEL_MENU);
            break;
        }

        // Safety net
        CloseUIPanel(&G_UI_PANEL_LVLEND);
        CloseUIPanel(&G_UI_PANEL_PAUSE);
        CloseUIPanel(&G_UI_PANEL_GAME);
        CloseUIPanel(&G_UI_PANEL_CREDITS);
        CloseUIPanel(&G_UI_PANEL_SETTINGS);
    }
}

#pragma region SPLASH_SCREEN
// Event handler for when the splash screen is finished
void OnSplashFinished(void)
{
    if (!G_UI_SPLASH_FINISHED)
    {
        OpenUIPanel(&G_UI_PANEL_MENU);
        G_UI_SPLASH_FINISHED = true;
    }
}

// Itertate through the splash logos on game start
void HandleSplashScreen(bool show, float elapsedTime, float fadeSpeed, float logoDuration, float initialDelay, float delay)
{
    if (!show)
    {
        OnSplashFinished();
        return;
    }

    if ((CP_Input_KeyTriggered(KEY_ESCAPE) || CP_Input_KeyTriggered(KEY_ENTER)) && !G_UI_SPLASH_FINISHED)
    {
        OnSplashFinished();
        return;
    }

    float splashDuration = initialDelay + (logoDuration + delay + (1.0f / fadeSpeed)) * G_UI_SPLASH_LOGO_NUM - delay;

    if (!G_UI_SPLASH_FINISHED && elapsedTime < splashDuration)
    {
        if (!(elapsedTime > initialDelay))
            return;

        float fadeStep = G_ALPHA_MAX * fadeSpeed * CP_System_GetDt();

        for (int i = 0; i < G_UI_SPLASH_LOGO_NUM; i++)
        {
            bool withinLogoDuration = (elapsedTime > initialDelay + (logoDuration + delay) * i);

            if (withinLogoDuration)
            {
                if (elapsedTime < initialDelay + (logoDuration + delay) * (i + 1))
                {
                    if ((elapsedTime > initialDelay + (logoDuration + delay) * i + delay))
                    {
                        SKUtil_UI_AddAlphaClamped(&splashLogos[i].alpha, fadeStep);
                    }
                }
                else
                {
                    SKUtil_UI_AddAlphaClamped(&splashLogos[i].alpha, -fadeStep);
                }
            }

            CP_Settings_ImageMode(CP_POSITION_CENTER);
            CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_LINEAR);
            CP_Image_Draw(splashLogos[i].image, G_RESOLUTION_H / 2, G_RESOLUTION_V / 2, splashLogos[i].size.x, splashLogos[i].size.y, (int)splashLogos[i].alpha);
        }
    }
    else
    {
        OnSplashFinished();
    }
}
#pragma endregion

#pragma region BLACK_SCREEN
// Fades the screen to black
void BlinkBlackScreen(void)
{
    blackScreenFadeIn = true;
}

// Draws a black screen overlay on top of everything
void DrawBlackScreen(void)
{
    CP_Vector screenSize = (CP_Vector){(float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight()};

    if (G_UI_SPLASH_FINISHED)
    {
        float fadeDirection = blackScreenFadeIn ? 1.0f : -1.0f;
        float newAlphaStep = (G_ALPHA_MAX * blackScreenSpeed * CP_System_GetDt()) * fadeDirection;
        float newAlpha = blackScreenAlpha;

        SKUtil_UI_AddAlphaClamped(&newAlpha, newAlphaStep);

        // Fade out once the black screen is fully visible
        if (newAlpha == G_ALPHA_MAX)
        {
            blackScreenFadeIn = false;
        }

        G_UI_BLACKSCREEN_TRIGGERED = (newAlpha < blackScreenAlpha && !blackScreenFadeIn && (blackScreenAlpha == G_ALPHA_MAX));
        blackScreenAlpha = newAlpha;

        if (G_UI_BLACKSCREEN_TRIGGERED && exitGame)
        {
            CP_Engine_Terminate();
        }
    }

    CP_Settings_ImageMode(CP_POSITION_CORNER);
    CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST);
    CP_Image_Draw(G_IMG_BLACK, 0, 0, screenSize.x, screenSize.y, (int)blackScreenAlpha);
}
#pragma endregion

#pragma region HELPERS
// Adjust a volume slider and update sprites based on its mute status
void AdjustVolumeSlider(UIButton *button, UISlider *slider, bool *isMuted, CP_Image unmuteIcon, CP_Image muteIcon, enum SoundType soundType)
{
    // Mute / Unmute
    if (button->mouseState.clicked)
    {
        button->mouseClickSound = (*isMuted) ? &G_SFX_UI_MUTE : &G_SFX_UI_UNMUTE;

        button->fillImage = *isMuted ? unmuteIcon : muteIcon;
        slider->value = *isMuted ? slider->savedValue : slider->min;

        CP_Sound_SetGroupVolume(soundType, *isMuted ? (soundType == SOUNDTYPE_MUSIC ? slider->percentage * VOLUME_MODIFIER_MUSIC : slider->percentage) : 0.0f);

        *isMuted = !*isMuted;
    }
    else
    {
        if (!(*isMuted))
        {
            slider->savedValue = slider->value;
        }
    }

    // Unmute when clicking on the slider
    if (slider->mouseClickPosInRect)
    {
        button->mouseClickSound = &G_SFX_UI_MUTE;

        button->fillImage = unmuteIcon;
        slider->value = slider->savedValue;
        CP_Sound_SetGroupVolume(soundType, (soundType == SOUNDTYPE_MUSIC ? slider->percentage * VOLUME_MODIFIER_MUSIC : slider->percentage));
        *isMuted = false;
    }
}

#pragma endregion

#pragma region PANEL_INTERACTIONS
// Loads a new level when the player clicks on a level button
void LoadLevelOnButtonClick(UIButton button, enum LEVEL_TITLE level, UIPanel **panelsToClose, int numPanelsToClose)
{
    if (button.mouseState.enabled && button.mouseState.clicked)
    {
        G_LEVEL_LOAD[level] = true;

        BlinkBlackScreen();
        CloseUIPanels(panelsToClose, numPanelsToClose);
    }
}

// Event handler for level loading
void HandleLevelLoading(void)
{
    if (G_UI_BLACKSCREEN_TRIGGERED)
    {
        for (int i = 0; i < LEVELTITLE_MAX; ++i)
        {
            if (G_LEVEL_LOAD[i])
            {
                LoadLevel(i);
                OnNewLevelLoaded(i);
            }

            G_LEVEL_LOAD[i] = false;
        }
    }
}

// Sets interactability of buttons based on player's progress
void SetUpLvlSelectButtons(void)
{
    if (G_DATA_SAVE.unlocked_level_data < LEVELTITLE_TUTORIAL)
    {
        G_DATA_SAVE.unlocked_level_data = LEVELTITLE_TUTORIAL;
    }

    FileIO_SaveDataPacket(G_DATA_SAVE, (FILE *)NULL);

    for (int i = LEVELTITLE_TUTORIAL; i < LEVELTITLE_MAX; i++)
    {
        G_UI_PANEL_LVLSELECT.uiButtons[i - LEVELTITLE_TUTORIAL].mouseState.interactable = (i <= G_DATA_SAVE.unlocked_level_data);
    }
}

// Evvent handler for level select panel
void HandleLevelSelectPanelInteractions(void)
{
    if (!G_UI_PANEL_LVLSELECT.opened)
        return;

    // Update level select button positions
    SKUtil_UI_ButtonTrackGameObject(G_UI_BTN_LOADTUT, *G_GAMEOBJ_PLAT_LVLTUT);
    SKUtil_UI_ButtonTrackGameObject(G_UI_BTN_LOADLVL1, *G_GAMEOBJ_PLAT_LVL1);
    SKUtil_UI_ButtonTrackGameObject(G_UI_BTN_LOADLVL2, *G_GAMEOBJ_PLAT_LVL2);
    SKUtil_UI_ButtonTrackGameObject(G_UI_BTN_LOADLVL3, *G_GAMEOBJ_PLAT_LVL3);
    SKUtil_UI_ButtonTrackGameObject(G_UI_BTN_LOADLVL4, *G_GAMEOBJ_PLAT_LVL4);

    // Update highscore text positions
    SKUtil_UI_TextTrackGameObjectWithOffset(&G_UI_PANEL_LVLSELECT.uiTexts[0], *G_GAMEOBJ_PLAT_LVL1, (CP_Vector){0.0f, -170.0f});
    SKUtil_UI_TextTrackGameObjectWithOffset(&G_UI_PANEL_LVLSELECT.uiTexts[1], *G_GAMEOBJ_PLAT_LVL2, (CP_Vector){0.0f, -170.0f});
    SKUtil_UI_TextTrackGameObjectWithOffset(&G_UI_PANEL_LVLSELECT.uiTexts[2], *G_GAMEOBJ_PLAT_LVL3, (CP_Vector){0.0f, -170.0f});
    SKUtil_UI_TextTrackGameObjectWithOffset(&G_UI_PANEL_LVLSELECT.uiTexts[3], *G_GAMEOBJ_PLAT_LVL4, (CP_Vector) { 0.0f, -170.0f });

    SKUtil_UI_TextTrackGameObjectWithOffset(G_UI_TXT_LVL1TIME, *G_GAMEOBJ_PLAT_LVL1, (CP_Vector){0.0f, -130.0f});
    SKUtil_UI_TextTrackGameObjectWithOffset(G_UI_TXT_LVL2TIME, *G_GAMEOBJ_PLAT_LVL2, (CP_Vector){0.0f, -130.0f});
    SKUtil_UI_TextTrackGameObjectWithOffset(G_UI_TXT_LVL3TIME, *G_GAMEOBJ_PLAT_LVL3, (CP_Vector){0.0f, -130.0f});
    SKUtil_UI_TextTrackGameObjectWithOffset(G_UI_TXT_LVL4TIME, *G_GAMEOBJ_PLAT_LVL4, (CP_Vector) { 0.0f, -130.0f });

    G_UI_TXT_LVL1TIME->caption = SKUtil_String_ConvertFromFloat(G_DATA_SAVE.levelOneTiming, 2);
    G_UI_TXT_LVL2TIME->caption = SKUtil_String_ConvertFromFloat(G_DATA_SAVE.levelTwoTiming, 2);
    G_UI_TXT_LVL3TIME->caption = SKUtil_String_ConvertFromFloat(G_DATA_SAVE.levelThreeTiming, 2);
    G_UI_TXT_LVL4TIME->caption = SKUtil_String_ConvertFromFloat(G_DATA_SAVE.levelFourTiming, 2);

    // Update lock icon positions
    for (int i = 0; i < LEVELTITLE_MAX - LEVELTITLE_TUTORIAL; ++i)
    {
        if (i >= G_UI_PANEL_LVLSELECT.uiButtonCount - 1)
        {
            printf("ERROR: Level select lock icon is less than the number of level select buttons.\n");
            break;
        }

        UIButton *thisButton = &G_UI_PANEL_LVLSELECT.uiButtons[i + 1]; // Offset by 1 because Tutorial does not have lock icon
        UIButton *thisLockIcon = &G_UI_PANEL_LVLSELECT.uiButtons[i + 5];

        if (!thisButton->mouseState.interactable)
        {
            thisLockIcon->visible = true;
            CP_Vector offset = (CP_Vector){thisButton->transform.size.x / 2, -thisButton->transform.size.y / 2};
            thisLockIcon->transform.position = CP_Vector_Add(thisButton->transform.position, offset);
        }
        else
        {
            thisLockIcon->visible = false;
        }
    }

    if (CP_Input_KeyTriggered(KEY_ESCAPE))
    {
        CloseUIPanel(&G_UI_PANEL_LVLSELECT);
        G_LEVEL_LOAD[LEVELTITLE_MENU] = true;
        BlinkBlackScreen();
    }

    UIPanel *panelsToClose[1] = {&G_UI_PANEL_LVLSELECT};

    LoadLevelOnButtonClick(*G_UI_BTN_LOADTUT, LEVELTITLE_TUTORIAL, panelsToClose, 1);
    LoadLevelOnButtonClick(*G_UI_BTN_LOADLVL1, LEVELTITLE_ONE, panelsToClose, 1);
    LoadLevelOnButtonClick(*G_UI_BTN_LOADLVL2, LEVELTITLE_TWO, panelsToClose, 1);
    LoadLevelOnButtonClick(*G_UI_BTN_LOADLVL3, LEVELTITLE_THREE, panelsToClose, 1);
    LoadLevelOnButtonClick(*G_UI_BTN_LOADLVL4, LEVELTITLE_FOUR, panelsToClose, 1);
}

// Event handler for settings panel
void HandleSettingsPanelInteractions(void)
{
    if ((G_UI_BTN_BACKSETTINGS->mouseState.clicked || MouseClickedOutOfPanel(G_UI_PANEL_SETTINGS) || CP_Input_KeyTriggered(KEY_ESCAPE)) && G_UI_PANEL_SETTINGS.opened)
    {
        if (G_LEVEL_INGAME)
        {
            CloseUIPanel(&G_UI_PANEL_SETTINGS);
            OpenUIPanel(&G_UI_PANEL_PAUSE);
        }
        else
        {
            OpenUIPanel(&G_UI_PANEL_MENU);
            CloseUIPanel(&G_UI_PANEL_SETTINGS);
        }
    }

    if (!G_UI_PANEL_SETTINGS.opened)
        return;

    if (G_UI_BTN_FULLSCREEN->mouseState.clicked)
    {
        CP_System_Fullscreen();
    }

    if (G_UI_BTN_WINDOWED->mouseState.clicked)
    {
        CP_System_SetWindowSize(G_RESOLUTION_H, G_RESOLUTION_V);
    }

    if (G_UI_BTN_DELETEDATA->mouseState.clicked)
    {
        FileIO_CreateDataPacket(&G_DATA_SAVE);
        FileIO_SaveDataPacket(G_DATA_SAVE, (FILE *)NULL);
    }

    AdjustVolumeSlider(G_UI_BTN_MUTESFX, G_UI_SLDR_SFX, &sfxMuted, G_UI_SFXON, G_UI_SFXOFF, SOUNDTYPE_SFX);
    AdjustVolumeSlider(G_UI_BTN_MUTEMUSIC, G_UI_SLDR_MUSIC, &musicMuted, G_UI_MUSICON, G_UI_MUSICOFF, SOUNDTYPE_MUSIC);
}

int revealCounterSK = 0;
int revealCounterJed = 0;

// Event handler for credits panel
void HandleCreditsPanelInteractions(void)
{
    if ((G_UI_BTN_BACKCREDITS->mouseState.clicked || MouseClickedOutOfPanel(G_UI_PANEL_CREDITS) || CP_Input_KeyTriggered(KEY_ESCAPE)) && G_UI_PANEL_CREDITS.opened)
    {
        CloseUIPanel(&G_UI_PANEL_CREDITS);
        OpenUIPanel(&G_UI_PANEL_MENU);
    }

    if (G_UI_BTN_REVEALSK->mouseState.clicked)
    {
        revealCounterSK++;
        if (revealCounterSK >= 5 && !G_UI_BTN_REVEALSK->text.visible)
        {
            G_UI_BTN_REVEALSK->text.visible = true;
            G_UI_TXT_SK->visible = false;
            revealCounterSK = 0;
        }
        else
        {
            G_UI_BTN_REVEALSK->text.visible = false;
            G_UI_TXT_SK->visible = true;
        }
    }

    if (G_UI_BTN_REVEALJED->mouseState.clicked)
    {
        revealCounterJed++;
        if (revealCounterJed >= 5 && !G_UI_BTN_REVEALJED->text.visible)
        {
            G_UI_BTN_REVEALJED->text.visible = true;
            G_UI_TXT_JED->visible = false;
            revealCounterJed = 0;
        }
        else
        {
            G_UI_BTN_REVEALJED->text.visible = false;
            G_UI_TXT_JED->visible = true;
        }
    }
}

// Event handler for level end panel
void HandleLevelEndPanelInteractions(void)
{
    if (G_LEVEL_ENDED)
    {
        if (!openedLvlEndUI)
        {
            bool isMaxLevel = ((G_DATA_SAVE.current_level + 1) >= LEVELTITLE_MAX);
            if (!isMaxLevel)
            {
                if (G_DATA_SAVE.unlocked_level_data < G_DATA_SAVE.current_level + 1)
                {
                    G_DATA_SAVE.unlocked_level_data = G_DATA_SAVE.current_level + 1;
                }
            }
            G_UI_BTN_NEXTLVL->mouseState.interactable = !isMaxLevel;
            G_UI_BTN_NEXTLVL->visible = !isMaxLevel;

            OpenUIPanel(&G_UI_PANEL_LVLEND);
            CloseUIPanel(&G_UI_PANEL_GAME);

            PlaySound(G_SFX_WIN, SOUNDTYPE_SFX);

            openedLvlEndUI = true;
        }
    }
    else
    {
        openedLvlEndUI = false;
    }

    if (!G_UI_PANEL_LVLEND.opened)
        return;

    G_UI_BTN_STAR1->fillImage = (G_GAME_HIGHSCORE >= 1) ? G_UI_FISH : G_UI_BLANKFISH;
    G_UI_BTN_STAR2->fillImage = (G_GAME_HIGHSCORE >= 2) ? G_UI_FISH : G_UI_BLANKFISH;
    G_UI_BTN_STAR3->fillImage = (G_GAME_HIGHSCORE >= 3) ? G_UI_FISH : G_UI_BLANKFISH;

    UIPanel *panelsToClose[2] = {&G_UI_PANEL_LVLEND, &G_UI_PANEL_GAME};

    LoadLevelOnButtonClick(*G_UI_BTN_NEXTLVL, G_DATA_SAVE.current_level + 1, panelsToClose, 2);
    LoadLevelOnButtonClick(*G_UI_BTN_MENULVLEND, LEVELTITLE_MENU, panelsToClose, 2);
}

// Event handler for main menu panel
void HandleMenuPanelInteractions(float elapsedTime)
{
    if (!G_UI_PANEL_MENU.opened)
        return;

    // Pulse game logo button
    G_UI_BTN_GAMELOGO->transform.size = CP_Vector_Scale(originalGameLogoSize, (powf(sinf(elapsedTime), 2.0f) * 0.1f + 0.9f));

    // Open credits panel on button click
    if (G_UI_BTN_CREDITS->mouseState.clicked)
    {
        OpenUIPanel(&G_UI_PANEL_CREDITS);
        CloseUIPanel(&G_UI_PANEL_MENU);
    }

    // Open settings panel on button click
    if (G_UI_BTN_SETTINGS->mouseState.clicked)
    {
        OpenUIPanel(&G_UI_PANEL_SETTINGS);
        CloseUIPanel(&G_UI_PANEL_MENU);
    }

    // Exit game on button click
    if (G_UI_BTN_EXIT->mouseState.clicked)
    {
        exitGame = true;
        PlaySound(G_SFX_UI_DELETEDATA, SOUNDTYPE_SFX);
        CloseUIPanel(&G_UI_PANEL_MENU);
        BlinkBlackScreen();
    }

    UIPanel *panelsToClose[3] = {&G_UI_PANEL_MENU, &G_UI_PANEL_SETTINGS, &G_UI_PANEL_CREDITS};

    // Load level select on enter key
    if (CP_Input_KeyTriggered(KEY_ENTER))
    {
        G_UI_BTN_GAMELOGO->mouseState.clicked = true;
    }

    // Load level select on game logo button click
    if (G_UI_BTN_GAMELOGO->mouseState.clicked)
    {
        CloseUIPanels(panelsToClose, 3);
    }

    LoadLevelOnButtonClick(*G_UI_BTN_GAMELOGO, LEVELTITLE_SELECT, panelsToClose, 3);
}

// Event handler for the game panel
void HandleGamePanelInteractions(void)
{
    if (!G_UI_PANEL_GAME.opened || G_GAMEOBJ_FISH == NULL || G_GAME_PAUSED)
        return;

    // Update player progress bar
    float playerProgress = (G_GAMEOBJ_PLAYER->position.x + G_GAMEOBJ_PLAYER->size.x) / G_GAMEOBJ_FISH->position.x;

    if (playerProgress > highestProgress)
    {
        highestProgress = playerProgress;
        G_UI_SLDR_GAMEPROGRESS->value = highestProgress;
    }

    // Update gameTimerDelay
    if (!G_UI_INCREASE_GAMETIMER)
    {
        const char *intermediateText = "FISH ON!";
        gameTimerDelayCounter += CP_System_GetDt();

        // Intermediate state
        if (gameTimerDelayCounter >= gameTimerDelay - 0.75f)
        {
            if (strcmp(G_UI_TXT_GAMETIMER->caption, intermediateText) != 0)
            {
                ShakeCameraOnce(&G_CAMERA_MAIN, CAMERA_SHAKE_WEAK);
                PlaySound(G_SFX_COUNTDOWN, SOUNDTYPE_SFX);
            }

            G_UI_TXT_GAMETIMER->caption = intermediateText;
        }

        if (gameTimerDelayCounter >= gameTimerDelay)
        {
            gameTimerDelayCounter = 0.0f;
            txtGameTimerTargetPos = txtGameTimerEndPos;
            txtGameTimerTargetSize = txtGameTimerEndSize;
            G_UI_INCREASE_GAMETIMER = true;
        }
    }

    G_UI_TXT_GAMETIMER->transform.position = SKUtil_Vector_Lerp(G_UI_TXT_GAMETIMER->transform.position, txtGameTimerTargetPos, CP_System_GetDt() * gameTimerLerpSpeed);
    G_UI_TXT_GAMETIMER->fontSize = CP_Math_LerpFloat(G_UI_TXT_GAMETIMER->fontSize, txtGameTimerTargetSize, CP_System_GetDt() * gameTimerLerpSpeed);

    // Update game timer text
    if (!G_LEVEL_ENDED && G_UI_INCREASE_GAMETIMER)
    {
        G_GAME_TIMER += CP_System_GetDt();
        G_UI_TXT_GAMETIMER->caption = SKUtil_String_ConvertFromFloat(G_GAME_TIMER, 1);
    }
}

// Event handler for the pause panel
void HandlePausePanelInteractions(void)
{
    if (G_LEVEL_INGAME && !G_LEVEL_ENDED)
    {
        if (CP_Input_KeyTriggered(KEY_ESCAPE))
        {
            if (G_UI_PANEL_PAUSE.opened)
            {
                OpenUIPanel(&G_UI_PANEL_GAME);
                CloseUIPanel(&G_UI_PANEL_PAUSE);
            }
            else
            {
                OpenUIPanel(&G_UI_PANEL_PAUSE);
                CloseUIPanel(&G_UI_PANEL_GAME);
            }

            G_GAME_PAUSED = !G_GAME_PAUSED;
            ShakeCameraOnce(&G_CAMERA_MAIN, CAMERA_SHAKE_WEAK);
            PlaySound(G_SFX_UI_PAUSE, SOUNDTYPE_SFX);
        }
    }

    if (!G_UI_PANEL_PAUSE.opened)
        return;

    UIPanel *panelsToClose[2] = {&G_UI_PANEL_PAUSE, &G_UI_PANEL_GAME};

    LoadLevelOnButtonClick(*G_UI_BTN_MENUPAUSE, LEVELTITLE_MENU, panelsToClose, 2);

    if (G_UI_BTN_SETTINGSPAUSE->mouseState.clicked)
    {
        OpenUIPanel(&G_UI_PANEL_SETTINGS);
        CloseUIPanel(&G_UI_PANEL_PAUSE);
        CloseUIPanel(&G_UI_PANEL_GAME);
    }
}
#pragma endregion
