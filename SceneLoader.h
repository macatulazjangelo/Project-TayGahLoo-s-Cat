/*_______________________________________________________________________________
* file:       	SceneLoader.h
* author:     	Macatula ZJ Angelo Dela Cruz (m.delacruz@digipen.edu), Ho Zheng Rong (h.zhengrong@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to load scenes and store them
				into a scene object.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdbool.h>
#include <cprocessing.h>
#include "Types.h"

GameObject *G_GAMEOBJ_PLAT_LVLTUT;
GameObject *G_GAMEOBJ_PLAT_LVL1;
GameObject *G_GAMEOBJ_PLAT_LVL2;
GameObject *G_GAMEOBJ_PLAT_LVL3;
GameObject* G_GAMEOBJ_PLAT_LVL4;

void LoadSceneDemo(SceneLayers *layers);
void LoadSceneMenu(SceneLayers *layers);
void LoadSceneLvlSelect(SceneLayers *layers);
void LoadSceneTutorial(SceneLayers *layers);
void LoadSceneLevelOne(SceneLayers *layers);
void LoadSceneLevelTwo(SceneLayers *layers);
void LoadSceneLevelThree(SceneLayers *layers);
void LoadSceneLevelFour(SceneLayers* layers);
