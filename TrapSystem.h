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
#include "Types.h"

#define G_GAME_MOUSETRAP_TIMER 2.5f

bool G_GAME_ONSPEEDTRAP;

void DisableTrap(GameObject *trap);
void AffectSpeed(GameObject *trap);
void AffectTime(GameObject *trap);
