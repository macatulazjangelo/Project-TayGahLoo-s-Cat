/*_______________________________________________________________________________
* file:       	main.c
* author:     	Macatula ZJ Angelo Dela Cruz (m.delacruz@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu), Yin Shengkai (y.shengkai@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the entry point, as well as the initialisation and update 
				of every major section of the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "cprocessing.h"
#include "Renderer.h"
#include "GameLogic.h"
#include "UIController.h"
#include "FileIO.h"
#include "Audio.h"
#include "AssetLoader.h"

float elapsedTime = 0.0f;

// Initialise the game
void game_init(void)
{
	CP_Settings_NoStroke();
	CP_System_SetWindowSize(G_RESOLUTION_H, G_RESOLUTION_V);
	CP_System_SetWindowTitle("Taygahloo's Cat");
	CP_System_SetFrameRate(120);

	Start_AssetLoader();
	Start_Audio();
	Start_Renderer();
	Start_GameLogic();
	Start_UI();

	LoadLevel(LEVELTITLE_MENU);
	FileIO_ReadDataPacket(&G_DATA_SAVE, (FILE *)NULL);
}

// Update the game
void game_update(void)
{
	if (CP_System_GetFrameRate() <= 40.0f)
		return;

	elapsedTime += CP_System_GetDt();

	Update_GameLogic(elapsedTime);
	Update_Renderer(elapsedTime);
	Update_UI(elapsedTime);
}

// Exit the game
void game_exit(void)
{
	Exit_AssetLoader();
	Exit_Audio();

	G_DATA_SAVE.unlockedFlashlight = false;
	FileIO_SaveDataPacket(G_DATA_SAVE, (FILE *)NULL);
}

int main(void)
{
	CP_Engine_SetNextGameState(game_init, game_update, game_exit);
	CP_Engine_Run();

	return 0;
}
