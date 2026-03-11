/*_______________________________________________________________________________
* file:       	TrapSystem.c
* author:     	Ho Zheng Rong (h.zhengrong@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to handle the trap system.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "TrapSystem.h"
#include "Audio.h"
#include "Camera.h"
#include "Renderer.h"
#include "GameLogic.h"

// Disables a trap after it's activated
void DisableTrap(GameObject *trap)
{
	trap->size = CP_Vector_Zero();
	trap->collider.isColliding = false;
	trap->collider.isTrigger = false;
	trap->collider.type = COLLIDERTYPE_NONE;
	trap->alpha = 0;
	trap->sprite.sourceImage = NULL;
}

// Affect speed of player
void AffectSpeed(GameObject *trap)
{
	G_GAME_ONSPEEDTRAP = true;

	DisableTrap(trap);
	PlaySound(G_SFX_MOUSETRAP, SOUNDTYPE_SFX);
	ShakeCameraOnce(&G_CAMERA_MAIN, CAMERA_SHAKE_STRONG);
}

// Affect time of game
void AffectTime(GameObject *trap)
{
	// if its not a negative timer
	if (G_GAME_TIMER > 0)
	{
		G_GAME_TIMER += 8.0f;
	}

	DisableTrap(trap);
	PlaySound(G_SFX_TIMETRAP, SOUNDTYPE_SFX);
	ShakeCameraOnce(&G_CAMERA_MAIN, CAMERA_SHAKE_MEDIUM);
}
