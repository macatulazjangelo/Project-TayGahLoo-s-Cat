/*_______________________________________________________________________________
* file:       	AssetLoader.h
* author:     	Macatula ZJ Angelo Dela Cruz (m.delacruz@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains functions to load image assets into the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "cprocessing.h"

CP_Image G_IMG_BLACK;
CP_Image G_IMG_SQUARE;

CP_Image G_LOGO_DIGIPEN, G_LOGO_DIGIPEN_PIXELISED;
CP_Image G_LOGO_DISTANTGOATS, G_LOGO_DISTANTGOATS_PIXELISED;
CP_Image G_LOGO_FMOD_PIXELISED;

CP_Image G_UI_FISH, G_UI_BLANKFISH;
CP_Image G_UI_SETTINGS, G_UI_CREDITS, G_UI_EXIT;
CP_Image G_UI_LOCK;
CP_Image G_UI_SFXON, G_UI_SFXOFF;
CP_Image G_UI_MUSICON, G_UI_MUSICOFF;
CP_Image G_UI_FULLSCREEN;
CP_Image G_UI_DELETE;
CP_Image G_UI_GAMELOGO;

CP_Image G_OVERLAY_DARK, G_OVERLAY_LIGHT;

CP_Image G_PARALLAX_BG1, G_PARALLAX_BG2;

CP_Image G_PARTICLE_DEATH;
CP_Image G_PARTICLE_LVLEND;

CP_Image G_SPRITE_BLACKCAT_IDLE, G_SPRITE_BLACKCAT_WALK;
CP_Image G_SPRITE_WHITECAT_IDLE, G_SPRITE_WHITECAT_WALK;

CP_Image G_SPRITE_TIMETRAP, G_SPRITE_MOUSETRAP, G_SPRITE_WOOD, G_SPRITE_WOOD2, G_SPRITE_SWITCH, G_SPRITE_TORCH, G_SPRITE_FISH, G_SPRITE_CLOCK,
    G_SPRITE_CUPBOARD, G_SPRITE_SOFA, G_SPRITE_FRIDGE, G_SPRITE_FRAME, G_SPRITE_BRICK, G_SPRITE_CEMENT, G_SPRITE_WINDOW, G_SPRITE_ROOMBA, G_SPRITE_TRAP_ROOMBA,G_SPRITE_GRASS, G_SPRITE_SOIL, G_SPRITE_DOOR;

CP_Image G_SPRITESHEET_FURNITURES, G_SPRITESHEET_CRATES, G_SPRITESHEET_LIGHTS, G_SPRITESHEET_FLAG;
CP_Image G_SPRITE_UIA, G_SPRITE_UID, G_SPRITE_UISPACE, G_SPRITE_UIE;
CP_Image G_SPRITE_MOVETUT, G_SPRITE_JUMPTUT, G_SPRITE_TOGGLETUT, G_SPRITE_LIGHTHINT, G_SPRITE_FLASHLIGHTTUT, G_SPRITE_FLASHLIGHTHINT, G_SPRITE_SPEEDTRAPTUT, G_SPRITE_TIMETRAPTUT, G_SPRITE_FISHTUT;

void Start_AssetLoader(void);
void Exit_AssetLoader(void);