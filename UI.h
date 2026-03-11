/*_______________________________________________________________________________
* file:       	UI.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to initialise, update and draw UI
				elements (buttons, texts, sliders, panels).

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "cprocessing.h"
#include "stdbool.h"
#include "Audio.h"

#define G_ALPHA_MAX 255

#pragma region UI_PRIMITIVES
typedef struct _UIMouseState
{
    bool hovering;
    bool clicked;
    bool hold;
    bool entered;

    bool enabled;
    bool interactable;
    bool mouseInTransform;

    CP_Vector mouseClickPos;
} UIMouseState;

typedef struct _UITransform
{
    CP_Vector position;
    CP_Vector size;
    CP_Vector animationSize;

    CP_Vector screenPosition;
    CP_Vector screenSize;
    CP_Vector screenAnimationSize;
} UITransform;

typedef struct _UIAnimation
{
    float minSize;
    float maxSize;
    float speed;
} UIAnimation;

typedef struct _UIText
{
    UITransform transform;

    CP_Font font;
    CP_Color color;

    char *caption;
    float fontSize;

    bool visible;

    int alignX;
    int alignY;
} UIText;

typedef struct _UIButton
{
    UITransform transform;
    UIMouseState mouseState;
    UIAnimation animation;
    UIText text;

    CP_Sound *mouseClickSound;
    CP_Sound *mouseEnteredSound;

    bool visible;

    CP_Image fillImage;
    CP_Color fillColor;
} UIButton;

typedef struct _UISlider
{
    UITransform transform;
    UIMouseState mouseState;
    UIAnimation animation;
    UIText text;

    CP_Image bgImage;
    CP_Image fillImage;

    CP_Color bgColor;
    CP_Color fillColor;

    CP_Sound *mouseEnteredSound;
    CP_Sound *mouseClickSound;

    bool visible;
    bool displayText;
    bool mouseClickPosInRect;

    float min;
    float max;
    float value;
    float percentage;

    float savedValue;
} UISlider;
#pragma endregion

#pragma region UI_OTHERS
typedef struct _UIPanel
{
    UITransform transform;
    UIMouseState mouseState;

    CP_Image bgImage;
    CP_Color bgColor;

    UIText uiTexts[25];
    UIButton uiButtons[10];
    UISlider uiSliders[5];

    int uiTextCount;
    int uiButtonCount;
    int uiSliderCount;

    bool visible;
    bool opened;

    // Positional tweening
    CP_Vector closedPosition;
    CP_Vector openedPosition;
    float tweenSpeed;
} UIPanel;

typedef struct _SplashLogo
{
    CP_Vector size;
    CP_Image image;
    float alpha;
} SplashLogo;

#pragma endregion

// Initialization
void InitialiseUIMouseState(UIMouseState *mouseState);
void InitialiseUITransform(UITransform *transform, CP_Vector position, CP_Vector size);
void InitialiseUIAnimation(UIAnimation *animation);
void InitialiseUIText(UIText *text, CP_Vector position, CP_Vector size);
void InitialiseUIButton(UIButton *button, CP_Vector position, CP_Vector size);
void InitialiseUISlider(UISlider *slider, CP_Vector position, CP_Vector size);
void InitialiseUIPanel(UIPanel *panel, CP_Vector position, CP_Vector size);

// Event
bool IsMousePosInTransform(CP_Vector mousePos, UITransform transform, CP_POSITION_MODE anchor);
void ExpandTransformOnMouseState(UITransform *transform, UIMouseState mouseState, UIAnimation animation, bool forceExpand);

// Update
void UpdateUIMouseStateOnMousePos(UIMouseState *mouseState, UITransform transform, CP_POSITION_MODE anchor);
void UpdateUITransform(UITransform *transform, CP_Vector origin);
void UpdateUIText(UIText *text, CP_Vector origin);
void UpdateUIButton(UIButton *button, CP_Vector origin);
void UpdateUISlider(UISlider *slider, CP_Vector origin);
void UpdateUIPanel(UIPanel *panel);

// Draw
void DrawUIText(UIText text);
void DrawUIButton(UIButton button);
void DrawUISlider(UISlider slider);
void DrawUIPanel(UIPanel panel);

// UIPanel control
void OpenUIPanel(UIPanel *panel);
void CloseUIPanel(UIPanel *panel);
void CloseUIPanels(UIPanel **panels, int panelCount);
void ToggleUIPanel(UIPanel *panel);
bool MouseClickedOutOfPanel(UIPanel panel);

void UnloadUIButtonSound(UIButton *button);
void UnloadUISliderSound(UISlider *slider);