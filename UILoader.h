/*_______________________________________________________________________________
* file:       	UILoader.h
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to load UI elements into the
                game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "Types.h"
#include "UI.h"

void LoadUIPanelMenu(UIPanel *panel);
void LoadUIPanelSettings(UIPanel *panel);
void LoadUIPanelCredits(UIPanel *panel);
void LoadUIPanelLvlSelect(UIPanel *panel);
void LoadUIPanelLvlEnd(UIPanel *panel);
void LoadUIPanelGame(UIPanel *panel);
void LoadUIPanelPause(UIPanel *panel);
