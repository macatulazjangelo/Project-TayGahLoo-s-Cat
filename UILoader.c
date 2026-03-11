/*_______________________________________________________________________________
* file:       	UILoader.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to load UI elements into the
                game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdio.h>
#include "UIController.h"
#include "Renderer.h"
#include "GameLogic.h"
#include "SKUtil.h"
#include "AssetLoader.h"

#define SIZE_ICON (CP_Vector) { 48, 48 }

#define COLOR_TRANSPARENT (CP_Color){0, 0, 0, 0};
#define COLOR_PANELBG (CP_Color){40, 40, 40, 245};
#define COLOR_GREEN_STRONG (CP_Color){19, 235, 135, 255}
#define COLOR_ORANGE_STRONG (CP_Color){255, 163, 97, 255}
#define COLOR_ORANGE_LIGHT (CP_Color){235, 172, 127, 255}
#define COLOR_PINK (CP_Color){206, 84, 102, 255}
#define COLOR_LIME (CP_Color){204, 255, 102, 255}
#define COLOR_WHITE (CP_Color){255, 255, 255, 255}
#define COLOR_YELLOW (CP_Color){235, 186, 52, 255}
#define COLOR_GREEN_LIGHT (CP_Color){142, 192, 169, 255}
#define COLOR_BLUEGREEN (CP_Color){0, 255, 162, 255}

const float fontsizePanelTitle = 76.0f;
const float fontsizeSubtitle = 30.0f;

// Loads the main menu panel
void LoadUIPanelMenu(UIPanel *panel)
{
    const float MENU_ALIGNX_MID = G_RESOLUTION_H / 2;
    const float MENU_ALIGNY_BUTTON = 800.0f;

    InitialiseUIPanel(panel, (CP_Vector){0, 0}, (CP_Vector){1600, 900});
    {
        panel->openedPosition = CP_Vector_Zero();
        panel->closedPosition = (CP_Vector){0, 900};
        panel->bgColor = COLOR_TRANSPARENT;
    }

    // [Press any key]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){MENU_ALIGNX_MID, 650}, (CP_Vector){0, 0});
    {
        panel->uiTexts[panel->uiTextCount].caption = "press [enter] to start game";
        
        panel->uiTextCount++;
    }

    // [Start Game]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){MENU_ALIGNX_MID, 350}, (CP_Vector){700, 350});
    {
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_GAMELOGO;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.20f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 1.5f;
        panel->uiButtons[panel->uiButtonCount].text.fontSize = 80;
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_PLAY;
        G_UI_BTN_GAMELOGO = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Credits button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){MENU_ALIGNX_MID - 250, MENU_ALIGNY_BUTTON}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_CREDITS;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.1f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        G_UI_BTN_CREDITS = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Credits text]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){MENU_ALIGNX_MID - 250, MENU_ALIGNY_BUTTON + 50.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "credits";
        panel->uiTexts[panel->uiTextCount].fontSize = 18.0f;
        panel->uiTextCount++;
    }

    // [Settings button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){MENU_ALIGNX_MID, MENU_ALIGNY_BUTTON}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_SETTINGS;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.1f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        G_UI_BTN_SETTINGS = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Settings text]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){MENU_ALIGNX_MID, MENU_ALIGNY_BUTTON + 50.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "options";
        panel->uiTexts[panel->uiTextCount].fontSize = 18.0f;
        panel->uiTextCount++;
    }

    // [Exit button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){MENU_ALIGNX_MID + 250, MENU_ALIGNY_BUTTON}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_EXIT;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.1f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        G_UI_BTN_EXIT = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Exit text]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){MENU_ALIGNX_MID + 250, MENU_ALIGNY_BUTTON + 50.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "quit game";
        panel->uiTexts[panel->uiTextCount].fontSize = 18.0f;
        panel->uiTextCount++;
    }
}

// Loads the settings panel
void LoadUIPanelSettings(UIPanel *panel)
{
    const float  SETTINGS_ALIGNX_ICON = 75.0f;
    const float  SETTINGS_ALIGNX_ELEMENT = 350.0f;
    const float  SETTINGS_ALIGNY_1 = 350.0f;
    const float  SETTINGS_ALIGNY_2 = 450.0f;
    const float  SETTINGS_ALIGNY_3 = 680.0f;
    const float  SETTINGS_ALIGNY_4 = 780.0f;

    InitialiseUIPanel(panel, (CP_Vector){1600, 0}, (CP_Vector){600, 900});
    {
        panel->openedPosition = (CP_Vector){panel->transform.position.x - panel->transform.size.x, 0};
        panel->bgColor = COLOR_PANELBG;
    }

    #pragma region DEFAULTS
    // [Panel title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector) { 380, 75 }, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "<< OPTIONS";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizePanelTitle;
        panel->uiTexts[panel->uiTextCount].color = (CP_Color){255, 100, 100, 255};
        panel->uiTextCount++;
    }

    // [Back button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){panel->transform.size.x / 2, 70} , (CP_Vector){panel->transform.size.x, 140});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){0, 0, 0, 50};
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.0f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 1.0f;
        UnloadUIButtonSound(&panel->uiButtons[panel->uiButtonCount]);
        G_UI_BTN_BACKSETTINGS = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }
    #pragma endregion

    #pragma region AUDIO
    // [Audio sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){panel->transform.size.x / 2, SETTINGS_ALIGNY_1 - 100.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Audio Controls";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_ORANGE_LIGHT;
        panel->uiTextCount++;
    }

    // [Mute SFX button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ICON, SETTINGS_ALIGNY_1}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_SFXON;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.1f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_MUTE;
        G_UI_BTN_MUTESFX = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [SFX Slider]
    InitialiseUISlider(&panel->uiSliders[panel->uiSliderCount], (CP_Vector){SETTINGS_ALIGNX_ELEMENT, SETTINGS_ALIGNY_1}, (CP_Vector){400, 32});
    {
        panel->uiSliders[panel->uiSliderCount].fillColor = COLOR_PINK;
        panel->uiSliders[panel->uiSliderCount].value = 69.0f;
        panel->uiSliders[panel->uiSliderCount].min = 0.0f;
        panel->uiSliders[panel->uiSliderCount].max = 100.0f;
        G_UI_SLDR_SFX = &panel->uiSliders[panel->uiSliderCount];
        panel->uiSliderCount++;
    }

    // [Mute music button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ICON, SETTINGS_ALIGNY_2}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_MUSICON;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.1f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_MUTE;
        G_UI_BTN_MUTEMUSIC = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Music Slider]
    InitialiseUISlider(&panel->uiSliders[panel->uiSliderCount], (CP_Vector){SETTINGS_ALIGNX_ELEMENT, SETTINGS_ALIGNY_2}, (CP_Vector){400, 32});
    {
        panel->uiSliders[panel->uiSliderCount].fillColor = COLOR_PINK;
        panel->uiSliders[panel->uiSliderCount].value = 42.0f;
        panel->uiSliders[panel->uiSliderCount].min = 0.0f;
        panel->uiSliders[panel->uiSliderCount].max = 100.0f;
        G_UI_SLDR_MUSIC = &panel->uiSliders[panel->uiSliderCount];
        panel->uiSliderCount++;
    }
    #pragma endregion

    #pragma region OTHERS
    // [Others sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){panel->transform.size.x / 2, SETTINGS_ALIGNY_3 - 100.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Display & Data";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_ORANGE_LIGHT;
        panel->uiTextCount++;
    }

    // [Fullscreen image]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ICON, SETTINGS_ALIGNY_3}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_FULLSCREEN;
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        panel->uiButtonCount++;
    }

    // [Fullscreen button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ELEMENT - 110.0f, SETTINGS_ALIGNY_3}, (CP_Vector){180, 50});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){100, 100, 100, 255};
        panel->uiButtons[panel->uiButtonCount].text.caption = "fullscreen";
        G_UI_BTN_FULLSCREEN = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Windowed button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ELEMENT + 110.f, SETTINGS_ALIGNY_3}, (CP_Vector){180, 50});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){100, 100, 100, 255};
        panel->uiButtons[panel->uiButtonCount].text.caption = "windowed";
        G_UI_BTN_WINDOWED = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Delete data image]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ICON, SETTINGS_ALIGNY_4}, SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_DELETE;
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        panel->uiButtonCount++;
    }

    // [Delete data button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){SETTINGS_ALIGNX_ELEMENT, SETTINGS_ALIGNY_4}, (CP_Vector){400, 50});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 100, 100, 255};
        panel->uiButtons[panel->uiButtonCount].text.caption = "delete progress (!)";
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_DELETEDATA;
        G_UI_BTN_DELETEDATA = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }
    #pragma endregion
}

// Loads the credits panel
void LoadUIPanelCredits(UIPanel *panel)
{
    const float CREDITS_ALIGNX_CENTRE = 500.0f;
    const float CREDITS_ALIGNX_LEFT = 250.0f;
    const float CREDITS_ALIGNX_RIGHT = 750.0f;
    const float CREDITS_ALIGNY_SUB_1 = 215.0f;
    const float CREDITS_ALIGNY_SUB_2 = 380.0f;
    const float CREDITS_ALIGNY_SUB_3 = 480.0f;
    const float CREDITS_ALIGNY_SUB_4 = 580.0f;
    const float CREDITS_ALIGNY_SUB_5 = 680.0f;

    InitialiseUIPanel(panel, (CP_Vector){-1000, 0}, (CP_Vector){1000, 900});
    {
        panel->openedPosition = (CP_Vector){panel->transform.position.x + panel->transform.size.x, 0};
        panel->bgColor = COLOR_PANELBG;
    }

    #pragma region DEFAULTS
    // [Back button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){panel->transform.size.x / 2, 70} , (CP_Vector){panel->transform.size.x, 140});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){0, 0, 0, 50};
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.0f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 1.0f;
        UnloadUIButtonSound(&panel->uiButtons[panel->uiButtonCount]);
        G_UI_BTN_BACKCREDITS = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Panel title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector) { 220, 75 }, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = ">> CREDITS";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizePanelTitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_BLUEGREEN;
        panel->uiTextCount++;
    }

    // [Separator]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){CREDITS_ALIGNX_CENTRE, 520} , (CP_Vector){2, 600});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 30};
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.0f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 1.0f;
        UnloadUIButtonSound(&panel->uiButtons[panel->uiButtonCount]);
        panel->uiButtonCount++;
    }
    #pragma endregion

    #pragma region DIGIPEN
    // [Team sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_1}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "By team Distant Goats";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_YELLOW;
        panel->uiTextCount++;
    }

    // [X title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT - 100, 285}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "x";
        panel->uiTexts[panel->uiTextCount].fontSize = 48;
        panel->uiTextCount++;
    }

    // [Digipen Logo]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){CREDITS_ALIGNX_LEFT + 75, 285}, (CP_Vector) { 264, 76 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_LOGO_DIGIPEN_PIXELISED;;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.05f;
        panel->uiButtons[panel->uiButtonCount].animation.minSize = 1.0f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        panel->uiButtonCount++;
    }

    // [Distant Goats Logo]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){CREDITS_ALIGNX_LEFT - 180, 285}, (CP_Vector){96, 96});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_LOGO_DISTANTGOATS_PIXELISED;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.05f;
        panel->uiButtons[panel->uiButtonCount].animation.minSize = 1.0f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        panel->uiButtonCount++;
    }
    #pragma endregion

    #pragma region MEMBERS
    // [SK sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_2}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Physics & UI/UX";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_YELLOW;
        panel->uiTextCount++;
    }

    // [Team member Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_2 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Yin Shengkai";
        G_UI_TXT_SK = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }

    // Stuff 1
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_2 + 40.0f }, (CP_Vector) { 80.0f, 30.0f });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = CP_Color_Create(0, 0, 0, 0);
        panel->uiButtons[panel->uiButtonCount].text.caption = "and Github Co-pilot";
        panel->uiButtons[panel->uiButtonCount].text.visible = false;
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = NULL;
        panel->uiButtons[panel->uiButtonCount].mouseEnteredSound = NULL;
        UnloadUIButtonSound(&panel->uiButtons[panel->uiButtonCount]);
        G_UI_BTN_REVEALSK = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Jed sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_3}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Rendering & Gameplay";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_YELLOW;
        panel->uiTextCount++;
    }

    // [Team member Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_3 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Jed Goh Yujie";
        G_UI_TXT_JED = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }

    // Stuff 2
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_3 + 40.0f }, (CP_Vector) { 80.0f, 30.0f });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = CP_Color_Create(0, 0, 0, 0);
        panel->uiButtons[panel->uiButtonCount].text.caption = "and non-stop HALLUCINATIONS";
        panel->uiButtons[panel->uiButtonCount].text.visible = false;
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = NULL;
        panel->uiButtons[panel->uiButtonCount].mouseEnteredSound = NULL;
        UnloadUIButtonSound(&panel->uiButtons[panel->uiButtonCount]);
        G_UI_BTN_REVEALJED = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Zheng Rong sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_4}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Level Programming & Art";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_YELLOW;
        panel->uiTextCount++;
    }

    // [Team member Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_4 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Ho Zheng Rong";
        panel->uiTextCount++;
    }

    // [ZJ sub-title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_5}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Level Design & Systems";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_YELLOW;
        panel->uiTextCount++;
    }

    // [Team member Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_LEFT, CREDITS_ALIGNY_SUB_5 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Macatula ZJ Angelo Dela Cruz";
        panel->uiTextCount++;
    }

    #pragma endregion

    #pragma region FMOD
    // [fmod Logo title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_1}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Audio Engine";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_GREEN_LIGHT;
        panel->uiTextCount++;
    }

     // [fmod Logo]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, 285}, (CP_Vector) { 264, 64 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = (CP_Color){255, 255, 255, 255};
        panel->uiButtons[panel->uiButtonCount].fillImage = G_LOGO_FMOD_PIXELISED;
        panel->uiButtons[panel->uiButtonCount].animation.maxSize = 1.05f;
        panel->uiButtons[panel->uiButtonCount].animation.minSize = 1.0f;
        panel->uiButtons[panel->uiButtonCount].animation.speed = 0.75f;
        panel->uiButtonCount++;
    }
    #pragma endregion

    #pragma region INSTRUCTORS
    // [Supervisor title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_2}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Instructors";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_GREEN_LIGHT;
        panel->uiTextCount++;
    }

    // [Supervisor member Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_2 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Ding Xiang Cheng, Gerald Wong";
        panel->uiTextCount++;
    }
    #pragma endregion

    #pragma region PRESIDENT
    // [President title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_3}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "President";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_GREEN_LIGHT;
        panel->uiTextCount++;
    }

    // [President Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_3 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Claude Comair";
        panel->uiTextCount++;
    }

    #pragma endregion

    #pragma region EXECUTIVES
    // [Exec title]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_4}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Executives";
        panel->uiTexts[panel->uiTextCount].fontSize = fontsizeSubtitle;
        panel->uiTexts[panel->uiTextCount].color = COLOR_GREEN_LIGHT;
        panel->uiTextCount++;
    }

    // [Exec Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_4 + 40.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Jason Chu, Christophor Comair, Michael Gats";
        panel->uiTextCount++;
    }

    // [Exec Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_4 + 80.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Michele Comair, Raymond Yan, Samir Abou Samra";
        panel->uiTextCount++;
    }

    // [Exec Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_4 + 120.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Prasanna Ghali, John Bauer, Erik Mohrmann";
        panel->uiTextCount++;
    }

    // [Exec Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_4 + 160.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Melvin Gonsalvez, Angela Kugler, Charles Duba";
        panel->uiTextCount++;
    }

    // [Exec Name]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_RIGHT, CREDITS_ALIGNY_SUB_4 + 200.0f}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "Ben Ellinger, Johnny Deek";
        panel->uiTextCount++;
    }

    #pragma endregion

    #pragma region FOOTER
    // [Footer 1]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_CENTRE, 855}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "www.digipen.edu";
        panel->uiTexts[panel->uiTextCount].fontSize = 13.0f;
        panel->uiTextCount++;
    }

    // [Footer 2]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector){CREDITS_ALIGNX_CENTRE, 875}, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "All contents (C) 2021 DigiPen Institute of Technology Singapore. All Rights Reserved";
        panel->uiTexts[panel->uiTextCount].fontSize = 13.0f;
        panel->uiTextCount++;
    }
    #pragma endregion
}

// Loads the level selection panel
void LoadUIPanelLvlSelect(UIPanel *panel)
{
    InitialiseUIPanel(panel, (CP_Vector){0, -1000}, (CP_Vector){1600, 900});
    {
        panel->openedPosition = CP_Vector_Zero();
        panel->closedPosition = (CP_Vector){0, -1000};
        panel->bgColor = (CP_Color){0, 0, 0, 0};
    }

    //THESE HAVE TO BE IN ORDER TO WORK
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "Best Time";
        panel->uiTextCount++;
    }

    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "Best Time";
        panel->uiTextCount++;
    }

    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "Best Time";
        panel->uiTextCount++;
    }

    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "Best Time";
        panel->uiTextCount++;
    }

    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "0.00s";
        G_UI_TXT_LVL1TIME = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }

    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "0.00s";
        G_UI_TXT_LVL2TIME = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }

    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "0.00s";
        G_UI_TXT_LVL3TIME = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }


    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiTexts[panel->uiTextCount].caption = "0.00s";
        G_UI_TXT_LVL4TIME = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }

    //THESE HAVE TO BE IN ORDER FOR LVL UNLOCKING TO WORK
    // [Level Tutorial button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "Tutorial";
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_PLAY2;
        G_UI_BTN_LOADTUT = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Level 1 button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), (CP_Vector){150, 50});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "Level 1";
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_PLAY2;
        G_UI_BTN_LOADLVL1 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Level 2 button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), (CP_Vector){150, 50});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "Level 2";
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_PLAY2;
        G_UI_BTN_LOADLVL2 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Level 3 button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), (CP_Vector){150, 50});
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "Level 3";
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_PLAY2;
        G_UI_BTN_LOADLVL3 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Level 4 button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), (CP_Vector) { 150, 50 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "Level 4";
        panel->uiButtons[panel->uiButtonCount].mouseClickSound = &G_SFX_UI_PLAY2;
        G_UI_BTN_LOADLVL4 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Level 1 Lock Icon]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_WHITE;
        panel->uiButtons[panel->uiButtonCount].text.caption = NULL;
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_LOCK;
        panel->uiButtonCount++;
    }

    // [Level 2 Lock Icon]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_WHITE;
        panel->uiButtons[panel->uiButtonCount].text.caption = NULL;
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_LOCK;
        panel->uiButtonCount++;
    }

    // [Level 3 Lock Icon]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_WHITE;
        panel->uiButtons[panel->uiButtonCount].text.caption = NULL;
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_LOCK;
        panel->uiButtonCount++;
    }

    // [Level 4 Lock Icon]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], CP_Vector_Zero(), SIZE_ICON);
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_WHITE;
        panel->uiButtons[panel->uiButtonCount].text.caption = NULL;
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        panel->uiButtons[panel->uiButtonCount].fillImage = G_UI_LOCK;
        panel->uiButtonCount++;
    }
}

// Loads the level end panel
void LoadUIPanelLvlEnd(UIPanel* panel)
{
    InitialiseUIPanel(panel, (CP_Vector) { (G_RESOLUTION_H - 1000) / 2, -900}, (CP_Vector) { 1000, 650 });
    {
        panel->openedPosition = (CP_Vector){ (G_RESOLUTION_H - 1000) / 2, (G_RESOLUTION_V - 600) / 2 };
        panel->closedPosition = (CP_Vector){ (G_RESOLUTION_H - 1000) / 2, -1000 };
        panel->bgColor = COLOR_PANELBG;
    }

    // [Panel title]
    float panelCenterX = (panel->transform.size.x / 2.0f);
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector) { panelCenterX, 150 }, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "CONGRATULATIONS";
        panel->uiTexts[panel->uiTextCount].fontSize = 100;
        panel->uiTexts[panel->uiTextCount].color = COLOR_WHITE;

        panel->uiTextCount++;
    }

    // [Empty Fish Image]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX - 220, 300 }, (CP_Vector) { 192, 96 });
    {
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        G_UI_BTN_STAR1 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Empty Fish Image]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX, 300 }, (CP_Vector) { 192, 96 });
    {
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        G_UI_BTN_STAR2 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Empty Fish Image]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX + 220, 300 }, (CP_Vector) { 192, 96 });
    {
        panel->uiButtons[panel->uiButtonCount].mouseState.interactable = false;
        G_UI_BTN_STAR3 = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Next Level Button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX, 450 }, (CP_Vector) { 200, 64 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "next level";
        G_UI_BTN_NEXTLVL = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Return to Menu Button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX, 550 }, (CP_Vector) { 200, 64 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "return to menu";
        G_UI_BTN_MENULVLEND = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }
}

// Loads the game panel
void LoadUIPanelGame(UIPanel* panel)
{
    InitialiseUIPanel(panel, (CP_Vector){ 0, -900 }, (CP_Vector) { G_RESOLUTION_H, G_RESOLUTION_V });
    {
        panel->openedPosition = CP_Vector_Zero();
        panel->closedPosition = (CP_Vector){ 0, -900 };
        panel->bgColor = COLOR_TRANSPARENT;
    }

    // [Progress Slider]
    InitialiseUISlider(&panel->uiSliders[panel->uiSliderCount], (CP_Vector){G_RESOLUTION_H / 2, 6}, (CP_Vector){G_RESOLUTION_H, 12});
    {
        panel->uiSliders[panel->uiSliderCount].mouseState.interactable = false;
        panel->uiSliders[panel->uiSliderCount].fillColor = COLOR_PINK;
        panel->uiSliders[panel->uiSliderCount].value = 0.0f;
        panel->uiSliders[panel->uiSliderCount].displayText = false;
        G_UI_SLDR_GAMEPROGRESS = &panel->uiSliders[panel->uiSliderCount];
        panel->uiSliderCount++;
    }

    // [Timer Text]
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector) { panel->transform.size.x / 2.0f, panel->transform.size.y / 2.0f }, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "LEVEL 1";
        panel->uiTexts[panel->uiTextCount].fontSize = 240;
        panel->uiTexts[panel->uiTextCount].color = COLOR_WHITE;
        G_UI_TXT_GAMETIMER = &panel->uiTexts[panel->uiTextCount];
        panel->uiTextCount++;
    }
}

// Loads the pause panel
void LoadUIPanelPause(UIPanel* panel)
{
    InitialiseUIPanel(panel, (CP_Vector) { (G_RESOLUTION_H - 1000) / 2, G_RESOLUTION_V + 600}, (CP_Vector) { 1000, 600 });
    {
        panel->openedPosition = (CP_Vector){ (G_RESOLUTION_H - 1000) / 2, (G_RESOLUTION_V - 600) / 2 };
        panel->closedPosition = (CP_Vector){ (G_RESOLUTION_H - 1000) / 2, G_RESOLUTION_V + 600 };
        panel->bgColor = COLOR_TRANSPARENT;
    }

    // [Panel title]
    float panelCenterX = (panel->transform.size.x / 2.0f);
    InitialiseUIText(&panel->uiTexts[panel->uiTextCount], (CP_Vector) { panelCenterX, 150 }, CP_Vector_Zero());
    {
        panel->uiTexts[panel->uiTextCount].caption = "GAME PAUSED";
        panel->uiTexts[panel->uiTextCount].fontSize = 100;
        panel->uiTexts[panel->uiTextCount].color = COLOR_WHITE;
        panel->uiTextCount++;
    }

    // [Settings Button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX, 400 }, (CP_Vector) { 200, 64 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "settings";
        G_UI_BTN_SETTINGSPAUSE = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }

    // [Return to Menu Button]
    InitialiseUIButton(&panel->uiButtons[panel->uiButtonCount], (CP_Vector) { panelCenterX, 500 }, (CP_Vector) { 200, 64 });
    {
        panel->uiButtons[panel->uiButtonCount].fillColor = COLOR_PINK;
        panel->uiButtons[panel->uiButtonCount].text.caption = "return to menu";
        G_UI_BTN_MENUPAUSE = &panel->uiButtons[panel->uiButtonCount];
        panel->uiButtonCount++;
    }
}
