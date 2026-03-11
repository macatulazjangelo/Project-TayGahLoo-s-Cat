/*_______________________________________________________________________________
* file:       	Renderer.h
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions that are used to render the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "Types.h"
#include "Camera.h"

#define MAX_FLASH_TIMER 15.0f

SceneLayers G_LAYER_CURRENTLEVEL;
LEVEL_TITLE G_LEVEL_CURRENTTITLE;
Camera G_CAMERA_MAIN;

float G_TIMER_FLASH;

void Start_Renderer(void);
void Update_Renderer(float elapsedTime);

void EmitDeathParticles(CP_Vector pos);
void LoadPlayerAnimImages(void);

void EmitLevelEndParticles(float elapsedTime);
void StopEmitLevelEndParticles(void);
void DrawLevelEndParticles(void);
