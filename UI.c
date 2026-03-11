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
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "UI.h"
#include "Types.h"
#include "SKUtil.h"
#include "AssetLoader.h"

#define UI_TINT_DEFAULT CP_Color_Create(255, 255, 255, 255)
#define MOUSEPOS_NULL (CP_Vector) { (float)INFINITE, (float)INFINITE }
const float epsilonUIPanel = 1.0f;

#pragma region UI_INITIALIZE
// Initialise a UIMouseState
void InitialiseUIMouseState(UIMouseState *mouseState)
{
	mouseState->clicked = false;
	mouseState->hovering = false;
	mouseState->hold = false;
	mouseState->entered = false;
	mouseState->enabled = true;
	mouseState->interactable = true;
	mouseState->mouseClickPos = MOUSEPOS_NULL;
}

// Initialise a UITransform
void InitialiseUITransform(UITransform *transform, CP_Vector position, CP_Vector size)
{
	transform->position = position;
	transform->size = size;
	transform->animationSize = size;

	transform->screenPosition = position;
	transform->screenSize = size;
	transform->screenAnimationSize = size;
}

// Initialise a UIAnimation
void InitialiseUIAnimation(UIAnimation *animation)
{
	animation->minSize = 0.9f;
	animation->maxSize = 1.05f;
	animation->speed = 0.33f;
}

// Initialise a UIText
void InitialiseUIText(UIText *text, CP_Vector position, CP_Vector size)
{
	InitialiseUITransform(&text->transform, position, size);

	text->visible = true;
	text->font = CP_Font_Load("./Assets/tight_pixel.ttf");
	text->color = CP_Color_Create(255, 255, 255, 255);
	text->caption = "New text";
	text->fontSize = 23.0f;
	text->alignX = CP_TEXT_ALIGN_H_CENTER;
	text->alignY = CP_TEXT_ALIGN_V_MIDDLE;
}

// Initialise a UIButton
void InitialiseUIButton(UIButton *button, CP_Vector position, CP_Vector size)
{
	InitialiseUIMouseState(&button->mouseState);
	InitialiseUITransform(&button->transform, position, size);
	InitialiseUIAnimation(&button->animation);
	InitialiseUIText(&button->text, position, size);

	button->visible = true;
	button->fillImage = G_IMG_SQUARE;
	button->fillColor = CP_Color_Create(255, 255, 255, 255);
	button->text.caption = "";

	button->mouseClickSound = &G_SFX_UI_CLICK;
	button->mouseEnteredSound = &G_SFX_UI_MOUSEENTERED;
}

// Initialise a UISlider
void InitialiseUISlider(UISlider *slider, CP_Vector position, CP_Vector size)
{
	InitialiseUITransform(&slider->transform, position, size);
	InitialiseUIMouseState(&slider->mouseState);
	InitialiseUIAnimation(&slider->animation);
	InitialiseUIText(&slider->text, position, size);

	slider->visible = true;
	slider->displayText = true;
	slider->mouseClickPosInRect = false;
	slider->bgImage = G_IMG_SQUARE;
	slider->fillImage = G_IMG_SQUARE;
	slider->bgColor = CP_Color_Create(255, 255, 255, 100);
	slider->fillColor = CP_Color_Create(255, 255, 255, 255);
	slider->min = 0.0f;
	slider->max = 1.0f;
	slider->value = 0.5f;
	slider->percentage = 0.5f;
	slider->savedValue = slider->value;

	slider->mouseClickSound = &G_SFX_UI_CLICK;
	slider->mouseEnteredSound = &G_SFX_UI_MOUSEENTERED;
}

// Initialise a UIPanel
void InitialiseUIPanel(UIPanel *panel, CP_Vector position, CP_Vector size)
{
	InitialiseUITransform(&panel->transform, position, size);
	InitialiseUIMouseState(&panel->mouseState);

	panel->visible = true;
	panel->mouseState.enabled = false;
	panel->opened = false;
	panel->bgImage = G_IMG_SQUARE;
	panel->bgColor = (CP_Color){255, 255, 255, 100};
	panel->closedPosition = position;
	panel->openedPosition = position;
	panel->tweenSpeed = 6.0f;
	panel->uiTextCount = 0;
	panel->uiButtonCount = 0;
	panel->uiSliderCount = 0;
}
#pragma endregion

#pragma region UI_EVENT
// Returns a boolean value indicating whether the mouse is hovering over the a UITransform
bool IsMousePosInTransform(CP_Vector mousePos, UITransform transform, CP_POSITION_MODE anchor)
{
	if (anchor == CP_POSITION_CENTER)
	{

		return (mousePos.x >= transform.screenPosition.x - transform.screenAnimationSize.x / 2 && mousePos.x <= transform.screenPosition.x + transform.screenAnimationSize.x / 2 &&
				mousePos.y >= transform.screenPosition.y - transform.screenAnimationSize.y / 2 && mousePos.y <= transform.screenPosition.y + transform.screenAnimationSize.y / 2);
	}

	return (mousePos.x >= transform.screenPosition.x && mousePos.x <= transform.screenPosition.x + transform.screenAnimationSize.x &&
			mousePos.y >= transform.screenPosition.y && mousePos.y <= transform.screenPosition.y + transform.screenAnimationSize.y);
}

// Expands the UITransform if the mouse is hovering over the UITransform
void ExpandTransformOnMouseState(UITransform *transform, UIMouseState mouseState, UIAnimation animation, bool forceExpand)
{
	float animStep = animation.speed * CP_System_GetDt();

	if (!forceExpand)
	{
		animStep *= mouseState.hovering ? 1.0f : -1.0f;
	}

	animStep += 1;

	transform->animationSize = CP_Vector_Scale(transform->animationSize, animStep);
	transform->animationSize.x = CP_Math_ClampFloat(transform->animationSize.x, transform->size.x, animation.maxSize * transform->size.x);
	transform->animationSize.y = CP_Math_ClampFloat(transform->animationSize.y, transform->size.y, animation.maxSize * transform->size.y);
}
#pragma endregion

#pragma region UI_UPDATE
// Updates the UIMouseState based on mouse position
void UpdateUIMouseStateOnMousePos(UIMouseState *mouseState, UITransform transform, CP_POSITION_MODE anchor)
{
	if (!mouseState->enabled || !mouseState->interactable)
	{
		mouseState->hold = false;
		mouseState->hovering = false;
		mouseState->clicked = false;
		mouseState->mouseInTransform = false;
		mouseState->mouseClickPos = MOUSEPOS_NULL;
		return;
	}

	CP_Vector mousePos = (CP_Vector){CP_Input_GetMouseX(), CP_Input_GetMouseY()};
	bool newHovering = IsMousePosInTransform(mousePos, transform, anchor);

	mouseState->entered = newHovering && !mouseState->hovering;
	mouseState->hold = CP_Input_MouseDown(MOUSE_BUTTON_1);
	mouseState->hovering = newHovering;
	mouseState->clicked = (mouseState->hovering && CP_Input_MouseTriggered(MOUSE_BUTTON_1));
	mouseState->mouseInTransform = IsMousePosInTransform(mousePos, transform, anchor);

	if (mouseState->clicked)
	{
		mouseState->mouseClickPos = mousePos;
	}

	if (CP_Input_MouseReleased(MOUSE_BUTTON_1))
	{
		mouseState->mouseClickPos = MOUSEPOS_NULL;
	}
}

// Updates the UITransform's screen scalars
void UpdateUITransform(UITransform *transform, CP_Vector posOffset)
{
	CP_Vector newScreenPos = CP_Vector_Add(transform->position, posOffset);

	transform->screenPosition = SKUtil_Vector_GetScreenSpace(newScreenPos);
	transform->screenSize = SKUtil_Vector_GetScreenSpace(transform->size);
	transform->screenAnimationSize = SKUtil_Vector_GetScreenSpace(transform->animationSize);
}

// Update the UIText's transform
void UpdateUIText(UIText *text, CP_Vector posOffset)
{
	UpdateUITransform(&text->transform, posOffset);
}

// Update the UIButton position, mouse states and animation
void UpdateUIButton(UIButton *button, CP_Vector posOffset)
{
	UpdateUITransform(&button->transform, posOffset);
	UpdateUIText(&button->text, posOffset);
	UpdateUIMouseStateOnMousePos(&button->mouseState, button->transform, CP_POSITION_CENTER);

	if (button->mouseState.interactable && button->mouseState.enabled)
	{
		if (button->mouseState.clicked && button->mouseClickSound != NULL)
		{
			button->transform.animationSize = CP_Vector_Scale(button->transform.animationSize, button->animation.minSize);
			PlaySound(*(button->mouseClickSound), SOUNDTYPE_SFX);
		}

		if (button->mouseState.entered && button->mouseEnteredSound != NULL)
		{
			PlaySound(*(button->mouseEnteredSound), SOUNDTYPE_SFX);
		}

		ExpandTransformOnMouseState(&button->transform, button->mouseState, button->animation, false);
	}
}

// Update the UISlider position, mouse states and animation
void UpdateUISlider(UISlider *slider, CP_Vector posOffset)
{
	UpdateUITransform(&slider->transform, posOffset);
	UpdateUIText(&slider->text, posOffset);
	UpdateUIMouseStateOnMousePos(&slider->mouseState, slider->transform, CP_POSITION_CENTER);

	if (slider->mouseState.enabled && slider->mouseState.interactable)
	{
		bool expandSliderOnHold = IsMousePosInTransform(slider->mouseState.mouseClickPos, slider->transform, CP_POSITION_CENTER) && slider->mouseState.hold;
		slider->mouseClickPosInRect = expandSliderOnHold;

		CP_Vector mousePos = (CP_Vector){CP_Input_GetMouseX(), CP_Input_GetMouseY()};
		mousePos = SKUtil_Vector_GetWorldSpace(mousePos);

		float percentage = (mousePos.x - slider->transform.position.x - posOffset.x) / slider->transform.animationSize.x + 0.5f;
		percentage = CP_Math_ClampFloat(percentage, 0.0f, 1.0f);

		if (slider->mouseClickPosInRect)
		{
			slider->percentage = percentage;
			slider->value = CP_Math_LerpFloat(slider->min, slider->max, percentage);
		}

		if (slider->mouseState.entered && slider->mouseEnteredSound != NULL)
		{
			PlaySound(*(slider->mouseEnteredSound), SOUNDTYPE_SFX);
		}

		if (slider->mouseState.clicked && slider->mouseClickSound != NULL)
		{
			PlaySound(*(slider->mouseClickSound), SOUNDTYPE_SFX);
		}

		ExpandTransformOnMouseState(&slider->transform, slider->mouseState, slider->animation, expandSliderOnHold);
	}

	if (slider->displayText)
	{
		slider->text.caption = SKUtil_String_ConvertFromFloat(slider->value, 2);
		slider->text.transform = slider->transform;
	}
}

// Update all the UIButtons, UITexts and UISliders in a UIPanel
void UpdateUIPanel(UIPanel *panel)
{
	UpdateUITransform(&panel->transform, CP_Vector_Zero());

	// Tween panel position
	panel->transform.position = SKUtil_Vector_Lerp(panel->transform.position, panel->opened ? panel->openedPosition : panel->closedPosition, panel->tweenSpeed * CP_System_GetDt());

	// Update UITexts
	for (int textIndex = 0; textIndex < panel->uiTextCount; textIndex++)
	{
		UIText *text = &panel->uiTexts[textIndex];
		UpdateUIText(text, panel->transform.position);
	}

	// Draw UIButtons
	for (int buttonIndex = 0; buttonIndex < panel->uiButtonCount; buttonIndex++)
	{
		UIButton *button = &panel->uiButtons[buttonIndex];
		button->mouseState.enabled = panel->mouseState.enabled;
		UpdateUIButton(button, panel->transform.position);
	}

	// Draw UISliders
	for (int sliderIndex = 0; sliderIndex < panel->uiSliderCount; sliderIndex++)
	{
		UISlider *slider = &panel->uiSliders[sliderIndex];
		slider->mouseState.enabled = panel->mouseState.enabled;
		UpdateUISlider(slider, panel->transform.position);
	}

	UpdateUIMouseStateOnMousePos(&panel->mouseState, panel->transform, CP_POSITION_CORNER);
}
#pragma endregion

#pragma region UI_DRAW
// Draw the UIText
void DrawUIText(UIText text)
{
	if (!text.visible || text.caption == NULL)
		return;

	CP_Settings_TextSize(text.fontSize);
	CP_Settings_TextAlignment(text.alignX, text.alignY);
	CP_Font_Set(text.font);

	CP_Settings_Fill(text.color);

	CP_Font_DrawText(text.caption, text.transform.screenPosition.x, text.transform.screenPosition.y);
	CP_Settings_Fill(UI_TINT_DEFAULT);
}

// Draw the UIButton
void DrawUIButton(UIButton button)
{
	if (!button.visible)
		return;

	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST);

	CP_Settings_Tint((CP_Color){button.fillColor.r, button.fillColor.g, button.fillColor.b, G_ALPHA_MAX});
	CP_Image_Draw(button.fillImage, button.transform.screenPosition.x, button.transform.screenPosition.y, button.transform.screenAnimationSize.x, button.transform.screenAnimationSize.y, button.fillColor.a);
	CP_Settings_Tint(UI_TINT_DEFAULT);

	DrawUIText(button.text);
}

// Draw the UISlider
void DrawUISlider(UISlider slider)
{
	if (!slider.visible)
		return;

	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST);

	float valueRange = fabsf(slider.max) + fabsf(slider.min);
	float valuePercent = (slider.value - slider.min) / valueRange;

	float fillWidth = slider.transform.screenAnimationSize.x * valuePercent;
	float fillPosX = slider.transform.screenPosition.x - (slider.transform.screenAnimationSize.x * 0.5f) + (fillWidth * 0.5f);

	// Background
	CP_Settings_Tint((CP_Color){slider.bgColor.r, slider.bgColor.g, slider.bgColor.b, G_ALPHA_MAX});
	CP_Image_Draw(slider.fillImage, slider.transform.screenPosition.x, slider.transform.screenPosition.y, slider.transform.screenAnimationSize.x, slider.transform.screenAnimationSize.y, slider.bgColor.a);

	// Fill
	CP_Settings_Tint((CP_Color){slider.fillColor.r, slider.fillColor.g, slider.fillColor.b, G_ALPHA_MAX});
	CP_Image_Draw(slider.fillImage, fillPosX, slider.transform.screenPosition.y, fillWidth, slider.transform.screenAnimationSize.y, slider.fillColor.a);

	CP_Settings_Tint(UI_TINT_DEFAULT);

	if (slider.displayText)
	{
		DrawUIText(slider.text);
		free(slider.text.caption);
	}
}

// Draw the UIPanel
void DrawUIPanel(UIPanel panel)
{
	if (!panel.visible)
		return;

	if (fabsf(panel.transform.position.x - panel.closedPosition.x) < epsilonUIPanel && fabsf(panel.transform.position.y - panel.closedPosition.y) < epsilonUIPanel)
		return;
		
	// Draw background
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST);
	CP_Settings_Tint((CP_Color){panel.bgColor.r, panel.bgColor.g, panel.bgColor.b, G_ALPHA_MAX});
	CP_Image_Draw(panel.bgImage, panel.transform.screenPosition.x, panel.transform.screenPosition.y, panel.transform.screenAnimationSize.x, panel.transform.screenAnimationSize.y, panel.bgColor.a);
	CP_Settings_Tint(UI_TINT_DEFAULT);

	// Draw UIButtons
	for (int buttonIndex = 0; buttonIndex < panel.uiButtonCount; buttonIndex++)
	{
		DrawUIButton(panel.uiButtons[buttonIndex]);
	}

	// Draw UISliders
	for (int sliderIndex = 0; sliderIndex < panel.uiSliderCount; sliderIndex++)
	{
		DrawUISlider(panel.uiSliders[sliderIndex]);
	}

	// Draw UITexts
	for (int textIndex = 0; textIndex < panel.uiTextCount; textIndex++)
	{
		DrawUIText(panel.uiTexts[textIndex]);
	}
}
#pragma endregion

#pragma region UI_PANEL
// Open the UIPanel
void OpenUIPanel(UIPanel *panel)
{
	panel->opened = true;
	panel->mouseState.enabled = true;
}

// Close the UIPanel
void CloseUIPanel(UIPanel *panel)
{
	panel->opened = false;
	panel->mouseState.enabled = false;
}

// Close multiple UIPanels
void CloseUIPanels(UIPanel **panels, int panelCount)
{
	for (int panelIndex = 0; panelIndex < panelCount; panelIndex++)
	{
		CloseUIPanel(panels[panelIndex]);
	}
}

// Toggle the UIPanel
void ToggleUIPanel(UIPanel *panel)
{
	if (panel->opened)
		CloseUIPanel(panel);
	else
		OpenUIPanel(panel);
}

// Returns a boolean if the mouse is clicked outside of the UIPanel
bool MouseClickedOutOfPanel(UIPanel panel)
{
	bool mouseOutside = !panel.mouseState.mouseInTransform;
	bool mouseClicked = CP_Input_MouseTriggered(MOUSE_BUTTON_1);
	bool panelOpened = panel.opened;

	return (mouseOutside && mouseClicked && panelOpened);
}
#pragma endregion

// Remove click and mouseEntered audio sfx from the UIButton
void UnloadUIButtonSound(UIButton *button)
{
	button->mouseClickSound =  NULL;
	button->mouseEnteredSound = NULL;
}

// Remove click and mouseEntered audio sfx from the UISlider
void UnloadUISliderSound(UISlider *slider)
{
	slider->mouseEnteredSound = NULL;
}
