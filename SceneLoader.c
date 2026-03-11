/*_______________________________________________________________________________
* file:       	SceneLoader.c
* author:     	Macatula ZJ Angelo Dela Cruz (m.delacruz@digipen.edu), Ho Zheng Rong (h.zhengrong@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to load scenes and store them
				into a scene object.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdio.h>
#include "SceneLoader.h"
#include "GameObject.h"
#include "AssetLoader.h"

// Draw tiled sprites based on game object's tag
void TileTextures(GameObject *gameObj)
{
	float xSize = 0.f;
	float ySize = 0.f;
	if ((strcmp(gameObj->name, "Ground")) == 0 || (strcmp(gameObj->name, "Grass")) == 0)
	{
		xSize = 100.f;
		ySize = 100.f;
	}
	else if (strcmp(gameObj->name, "Ceiling") == 0)
	{
		xSize = 400.f;
		ySize = 200.f;
	}
	else if ((strcmp(gameObj->name, "Brick")) == 0 || (strcmp(gameObj->name, "Wood")) == 0)
	{
		xSize = 80.f;
		ySize = 40.f;
	}

	float screenScaleX = (float)CP_System_GetWindowWidth() / 1600.f;
	float screenScaleY = (float)CP_System_GetWindowHeight() / 900.f;

	float tileAmountX = gameObj->size.x / xSize;
	float tileAmountY = gameObj->size.y / ySize;

	float offsetX = 0;
	float offsetY = 0;

	for (int i = 0; i < (int)tileAmountX; ++i)
	{
		for (int j = 0; j < (int)tileAmountY; ++j)
		{
			if (strcmp(gameObj->name, "Ground") == 0)
			{
				CP_Image_Draw(G_SPRITE_WOOD, gameObj->screenPosition.x + offsetX + ((xSize * screenScaleX) / 2.f), gameObj->screenPosition.y + offsetY + ((ySize * screenScaleY) / 2.f), xSize * screenScaleX, ySize * screenScaleY, 255);
			}
			else if (strcmp(gameObj->name, "Ceiling") == 0)
			{
				CP_Image_Draw(G_SPRITE_CEMENT, gameObj->screenPosition.x + offsetX + ((xSize * screenScaleX) / 2.f), gameObj->screenPosition.y + offsetY + ((ySize * screenScaleY) / 2.f), xSize * screenScaleX, ySize * screenScaleY, 255);
			}
			else if (strcmp(gameObj->name, "Brick") == 0)
			{
				CP_Image_Draw(G_SPRITE_BRICK, gameObj->screenPosition.x + offsetX + ((xSize * screenScaleX) / 2.f), gameObj->screenPosition.y + offsetY + ((ySize * screenScaleY) / 2.f), xSize * screenScaleX, ySize * screenScaleY, 255);
			}
			else if (strcmp(gameObj->name, "Wood") == 0)
			{
				CP_Image_Draw(G_SPRITE_WOOD2, gameObj->screenPosition.x + offsetX + ((xSize * screenScaleX) / 2.f), gameObj->screenPosition.y + offsetY + ((ySize * screenScaleY) / 2.f), xSize * screenScaleX, ySize * screenScaleY, 255);
			}
			else if (strcmp(gameObj->name, "Grass") == 0)
			{
				if (offsetY == 0)
				{
					CP_Image_Draw(G_SPRITE_GRASS, gameObj->screenPosition.x + offsetX + ((xSize * screenScaleX) / 2.f), gameObj->screenPosition.y + offsetY + ((ySize * screenScaleY) / 2.f), xSize * screenScaleX, ySize * screenScaleY, 255);
				}
				else
				{
					CP_Image_Draw(G_SPRITE_SOIL, gameObj->screenPosition.x + offsetX + ((xSize * screenScaleX) / 2.f), gameObj->screenPosition.y + offsetY + ((ySize * screenScaleY) / 2.f), xSize * screenScaleX, ySize * screenScaleY, 255);
				}
			}

			offsetY += ySize * screenScaleY;
		}
		offsetX += xSize * screenScaleX;
		offsetY = 0;
	}
}

// Load the demo scene
void LoadSceneDemo(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){77.0f, 64.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}

	//Flashlight
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){200.0f, 685.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TORCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "FlashL");

		++currentLayerSize;
	}

	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 685.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	// Left ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){0.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){650.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		//layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;

		++currentLayerSize;
	}

	// Bridge
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){650.0f, 730.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){300.0f, 20.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;

		++darkLayerSize;
	}

	// Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){600.0f, 700.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.0f, 40.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	// Right ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){950.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1700.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		//layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;

		++currentLayerSize;
	}

	// Obsctale 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){300.0f, 700.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	// Stairs 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){1100.0f, 700.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		++lightLayerSize;
	}

	// Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1000.0f, 685.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){50.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	// Stairs 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){1200.0f, 650.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		++lightLayerSize;
	}

	//Endpoint
	//fish
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1400.0f, 685.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){50.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISH;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 8.0f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "LvlEnd");

		++currentLayerSize;
	}

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Lodas the tutorial scene
void LoadSceneTutorial(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 100.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 77.0f, 64.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}

#pragma region Room 1 : Movement Tutorial

	//Room 1 Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 800.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Back wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ -100.0f, 0.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 1000.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	//Room 1 Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.0f, -300.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 800.0f, 400.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}

	//Spawnpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 100.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//A Button UI
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 200.0f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 50.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_UIA;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 2.0f;

		++currentLayerSize;
	}

	//D Button UI
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 275.0f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 50.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_UID;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 2.0f;

		++currentLayerSize;
	}

	//Movement Tutorial Text UI
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 350.0f, 575.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOVETUT;

		++currentLayerSize;
	}
#pragma endregion

#pragma region Room 2 : Jump Tutorial
	//Room 2 Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 800.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 1600.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//R1- R2 Divider wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 600.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 480.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Room 2 Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 800.0f, -500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 1600.0f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");
		++currentLayerSize;
	}

	//Space Button UI
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1000.0f, 400.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 150.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_UISPACE;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 2.0f;

		++currentLayerSize;
	}

	//Jump Tutorial UI
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1200.0f, 375.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_JUMPTUT;

		++currentLayerSize;
	}

	//Chair 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1000.0f, 660.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 120.0f, 90.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++currentLayerSize;
	}

	//Table Collider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1250.0f, 575.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 400.0f, 30.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}

	//Table Sprite
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1250.0f, 575.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 400.0f, 175.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 1 };

		++currentLayerSize;
	}

	//Chair 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1775.0f, 660.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 120.0f, 90.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++currentLayerSize;
	}

	//Crate? something to elvate the player on the table to the shelf
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1500.0f, 500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 1 };

		++currentLayerSize;
	}

	//Frame
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1760.0f, 425.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++currentLayerSize;
	}

	//Window
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2050.0f, 335.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 220.f, 110.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_WINDOW;

		++currentLayerSize;
	}

	//R2- R3 Divider wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2300.0f, 250.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 800.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

#pragma endregion

#pragma region Room 3 : Basic Light Mechanics Tutorial
	//Room 3 Left Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2400.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 600.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Room 3 Right Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3500.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 550.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Room 3 Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2400.0f, -500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 1600.0f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}

	//Room 3 LightON
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 3175.0f, 100.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 150.0f, 150.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_NONE;

		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++lightLayerSize;
	}

	//Room 3 LightOFF
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3175.0f, 100.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 150.0f, 150.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_NONE;

		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 2 };

		++darkLayerSize;
	}

	//Room 3 Checkpoint 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2600.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Room 3 Bridge of boxes -- 500x100 ----------------------------------------------------------------------
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3000.0f, 750.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++darkLayerSize;
	}

	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3100.0f, 750.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 1 };

		++darkLayerSize;
	}

	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3200.0f, 750.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 2 };

		++darkLayerSize;
	}

	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3300.0f, 750.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 2 };

		++darkLayerSize;
	}

	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3400.0f, 750.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 1 };

		++darkLayerSize;
	}
	//end of bridge ----------------------------------------------------------------------

	//Room 3 Checkpoint 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3650.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Room 3 Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2800.0f, 640.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Switch Tutorial Text
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2500.0f, 550.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TOGGLETUT;
		++currentLayerSize;
	}

	//Bridge Tutorial Text
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3100.0f, 575.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_LIGHTHINT;

		++darkLayerSize;
	}

	//R3-R4 Divider wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3920.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 400.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

#pragma endregion

#pragma region Room 4 : Flashlight Mechanics Tutorial
	//Room 4 Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 1600.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Room 4 Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.0f, -700.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 4000.0f, 800.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}

	//Room 4 Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4100.0f, 550.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Room 4 Shelf 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4420.0f, 590.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 480.f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Room 4 Shelf 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.f, 440.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 480.f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Room 4 Shelf 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4420.0f, 230.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 480.f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Room 4 Crate 1 on Shelf 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4620.0f, 515.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 1 };

		++darkLayerSize;
	}

	//Room 4 Crate 1 on Shelf 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4300.0f, 365.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 2 };

		++lightLayerSize;
	}

	//Room 4 Crate 2 on Shelf 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4250.0f, 290.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++lightLayerSize;
	}

	//Room 4 Crate 3 on Shelf 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4200.0f, 365.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 1 };

		++lightLayerSize;
	}

	//Room 4 Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4230.0f, 675.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 2 };

		++currentLayerSize;
	}

	//Room 4 Top Crate
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4970.f, 155.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 1 };

		++darkLayerSize;
	}

	//Storage Room Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4980.0f, 230.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 560.f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Storage Room left wall btm
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4900.0f, 510.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 240.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Storage Room left wall top
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4900.0f, 230.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 120.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Storage Room right wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5540.0f, 230.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 520.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Flashlight
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5250.0f, 645.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 15.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TORCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "FlashL");

		++currentLayerSize;
	}

	//Room 4 Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5450.0f, 640.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Flashlight Tutorial
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5125.0f, 400.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FLASHLIGHTTUT;

		++currentLayerSize;
	}

	//Flashlight Tutorial Btn
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5050.0f, 420.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 50.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_UIE;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 2.0f;

		++currentLayerSize;
	}

	//Flashlight Tutorial Additional Info
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5125.0f, 530.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FLASHLIGHTHINT;

		++currentLayerSize;
	}

	//Storage Room Crate 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4980.0f, 600.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 1 };

		++lightLayerSize;
	}

	//Storage Room Crate 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 5040.0f, 675.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 2 };

		++lightLayerSize;
	}
#pragma endregion

#pragma region Room 5: Trap Room
	//Room 5 Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5600.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 2000.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Trap Room Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5400.0f, 180.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}
	
	//Speed Trap Tutorial Text
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 6000.f, 600.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SPEEDTRAPTUT;
		++currentLayerSize;
	}

	//Speed Trap Example
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 6100.f, 720.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 60.f, 30.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; 
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");

		++currentLayerSize;
	}
	
	//Time Trap Example UI
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 6500.f, 600.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAPTUT;
		++currentLayerSize;
	}

	//Time Trap Example
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 6600.f, 720.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 60.f, 30.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");

		++currentLayerSize;
	}
	
	//"Eat Me..." Text
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 7200.f, 550.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISHTUT;
		++currentLayerSize;
	}

	//Fish
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 7300.f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 120.f, 120.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISH;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 8.0f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "LvlEnd");

		++currentLayerSize;
	}

#pragma endregion

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Loads the menu scene
void LoadSceneMenu(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	int overallPosBool = (CP_Random_RangeInt(0, 1));
	float crate1xPos = (overallPosBool ? CP_Random_RangeFloat(400, 600) : CP_Random_RangeFloat(800, 1200));
	float crate2xPos = crate1xPos + 100;
	float crate3xPos = crate1xPos + 50;
	float chair1xPos = (overallPosBool ? CP_Random_RangeFloat(900, 1000) : CP_Random_RangeFloat(300, 400));
	float tablePos = chair1xPos + 85;
	float chair2xPos = tablePos + 170;

	CP_Vector playerSpawnPos = (CP_Random_RangeInt(0, 1) ? (CP_Vector){crate3xPos, 500.0f} : (CP_Vector){chair1xPos, 600.0f});

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = playerSpawnPos;
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){77.0f, 64.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}

	//Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){0.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1600.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Left Wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-300.0f, -1000.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){300.0f, 2000.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	//Right Wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1600.0f, -1000.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 2000.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	//Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){0.0f, -500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){2000.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	// Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1500.0f, 685.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.0f, 40.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){crate1xPos, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){crate2xPos, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++currentLayerSize;
	}

	//Crate 3
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){crate3xPos, 600.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){3, 1};

		++lightLayerSize;
	}

	//chair
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){chair1xPos, 700.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//other chair
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){chair2xPos, 700.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.flipX = true;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//table (only in dark)
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){tablePos, 675.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.0f, 75.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;

		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 1;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++darkLayerSize;
	}

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Loads the level select scene
void LoadSceneLvlSelect(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){77.0f, 64.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}

	//Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){0.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){2000.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Left Wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-300.0f, -1000.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){300.0f, 2000.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	//Right Wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2000.0f, -1000.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 2000.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;

		++currentLayerSize;
	}

	//Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){00.0f, -400.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){2000.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}

	//Level Tutorial Select Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){200.0f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){150.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		G_GAMEOBJ_PLAT_LVLTUT = &layers->staticLevelObjects[currentLayerSize];
		++currentLayerSize;
	}

	//Level 1 Select Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){500.0f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){150.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		G_GAMEOBJ_PLAT_LVL1 = &layers->staticLevelObjects[currentLayerSize];
		++currentLayerSize;
	}

	//Level 2 Select Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){800.0f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){150.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		G_GAMEOBJ_PLAT_LVL2 = &layers->staticLevelObjects[currentLayerSize];
		++currentLayerSize;
	}

	//Level 3 Select Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1100.0f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){150.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		G_GAMEOBJ_PLAT_LVL3 = &layers->staticLevelObjects[currentLayerSize];
		++currentLayerSize;
	}

	//Level 4 Select Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1400.0f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 150.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		G_GAMEOBJ_PLAT_LVL4 = &layers->staticLevelObjects[currentLayerSize];
		++currentLayerSize;
	}

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Loads the level one scene
void LoadSceneLevelOne(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){77.0f, 64.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}
#pragma region Grass Area
	//Spawnpoint Flag
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Grass 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-80.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1300.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");
		
		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 700.f, 675.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++currentLayerSize;
	}
#pragma endregion
#pragma region Room 1
	//Ceiling 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1220.f, -500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){10000.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");
		
		++currentLayerSize;
	}

	//Door
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1220.f, 550.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 200.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_DOOR;

		++currentLayerSize;
	}

	//Brick Wall Upper
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1220.f, -210.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 760.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Brick Wall Lower
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1220, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 320.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Ground 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1300.f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1200.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");
		
		++currentLayerSize;
	}

	//Chair 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1520.0f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}
	//Table 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1650.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Chair 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1925.0f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Cupboard
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2120.0f, 575.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){175.f, 175.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_CUPBOARD;

		++currentLayerSize;
	}

	//Fridge
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2350.0f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){125.f, 250.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FRIDGE;

		++currentLayerSize;
	}

	//FlashLight
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2380.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TORCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "FlashL");
		layers->staticLevelObjects[currentLayerSize].isMovingUp = true;
		layers->staticLevelObjects[currentLayerSize].boundaryUP = 20.f;
		layers->staticLevelObjects[currentLayerSize].elevatorSpeed = 10.f;

		++currentLayerSize;
	}

	//Checkpoint on Fridge
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2400.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}
#pragma endregion
#pragma region Floating Area
	//Frame Platform 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2675.0f, 500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++currentLayerSize;
	}

	//Light Source
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){2925.0f, -100.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++lightLayerSize;
	}

	//Dark Source
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){2925.0f, -100.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++darkLayerSize;
	}

	//Ground Platform 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2860.0f, 500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){240.f, 520.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2975.f, 425.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Frame Light Platform 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){3175.0f, 500.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Frame Platform 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3400.0f, 500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_WINDOW;

		++currentLayerSize;
	}

	//Dark Frame Platform
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){3750.0f, 550.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++darkLayerSize;
	}
#pragma endregion
#pragma region Sofa Area

	//Ground 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4000.f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){800.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");
		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4000.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4000.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++currentLayerSize;
	}

	//Checkpoint after Crates
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.f, 500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Light Switch 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4250.f, 520.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Sofa
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4150.f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.f, 150.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SOFA;

		++currentLayerSize;
	}
#pragma endregion

	//Roomba Moving Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4950.f, 700.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 200.f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 100.f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++currentLayerSize;
	}
#pragma region End Room
	//Brick Wall Upper
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5350.f, -125.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 600.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Door
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5350.f, 475.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 200.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_DOOR;

		++currentLayerSize;
	}

	//End Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5350.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){800.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");

		++currentLayerSize;
	}

	//Fish
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5750.f, 480.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 120.0f};
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISH;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 8.0f;
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "LvlEnd");

		++currentLayerSize;
	}

	//End collider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5800.f, 575.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){50.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}
#pragma endregion

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Loads the level two scene
void LoadSceneLevelTwo(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-800.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){77.0f, 64.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}
#pragma region Grass Area

	//Spawnpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ -800.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].isAnchored = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Left Collider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ -900.0f, -120.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 900.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}

	//Grass 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ -900.0f, 750.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 900.f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");

		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ -600.f, 675.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++currentLayerSize;
	}

	//Rat Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ -350.f, 720.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 60.0f, 30.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");

		++currentLayerSize;
	}
#pragma endregion
#pragma region Room 1
	//Door
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.f, 550.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 200.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_DOOR;

		++currentLayerSize;
	}

	//Brick Wall Upper
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.f, -370.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 920.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Ceiling
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){80.0f, -500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){8000.f, 400.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}

	//Light Source
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){1500.0f, -100.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++lightLayerSize;
	}

	//Dark Source
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){1500.0f, -100.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++darkLayerSize;
	}

	//Ground 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){0.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1200.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){550.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){625.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++currentLayerSize;
	}

	//Crate 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){700.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Crate 4
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){625.f, 600.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){3, 1};

		++currentLayerSize;
	}

	//FlashLight
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 645.f, 500.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TORCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "FlashL");
		layers->staticLevelObjects[currentLayerSize].isMovingUp = true;
		layers->staticLevelObjects[currentLayerSize].boundaryUP = 20.f;
		layers->staticLevelObjects[currentLayerSize].elevatorSpeed = 10.f;

		++currentLayerSize;
	}

	//Crate 5
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){700.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 2};

		++currentLayerSize;
	}

	//Crate 6
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){700.f, 525.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){3, 2};

		++currentLayerSize;
	}

	//Cupboard
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){840.0f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){250.0f, 250.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_CUPBOARD;

		++currentLayerSize;
	}

	//Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){920.f, 350.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}
#pragma endregion

#pragma region Floating Area
	//Light Floating Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){1200.0f, 450.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Window
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1450.0f, 400.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_WINDOW;

		++currentLayerSize;
	}

	//Dark Platform
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){1820.f, 340.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++darkLayerSize;
	}

	//Wall Block
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2000.0f, 300.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 1000.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Wall Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2030.0f, 200.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2080.0f, 150.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Light Block Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){2340.0f, 350.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Light Block Platform 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){2500.0f, 430.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Platform Static
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2750.0f, 420.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_WINDOW;

		++currentLayerSize;
	}

	//Light Source
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){3000.0f, -100.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){3, 1};

		++lightLayerSize;
	}

	//Dark Source
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){3000.0f, -100.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){3, 2};

		++darkLayerSize;
	}

	//Dark Platform
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){3050.0f, 450.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++darkLayerSize;
	}

	//Light Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){3300.0f, 500.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){120.0f, 60.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}
#pragma endregion

#pragma region Room 2
	//Ground 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3350.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1000.f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Ground 2 Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3550.0f, 550.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Fridge
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){3700.0f, 350.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 300.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRIDGE;

		++darkLayerSize;
	}

	//Light Speed Trap
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){4110.f, 620.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){60.f, 30.f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		layers->lightLevelObjects[lightLayerSize].collider.isTrigger = true;
		strcpy_s(layers->lightLevelObjects[lightLayerSize].name, 10, "speedTrap");

		++lightLayerSize;
	}

	//Dark Time Trap
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){4110.f, 620.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){60.f, 30.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true;
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "timeTrap");

		++darkLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4200.f, 575.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4275.f, 575.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++currentLayerSize;
	}

	//Crate 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4275.f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}
#pragma endregion

#pragma region Room 3
	//Ground 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4600.0f, 700.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){2000.f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4650.f, 400.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Sofa
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4570.0f, 550.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){300.f, 150.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SOFA;

		++currentLayerSize;
	}

	//Light Source
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){4600.0f, -100.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){3, 1};

		++lightLayerSize;
	}

	//Dark Source
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){4600.0f, -100.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){3, 2};

		++darkLayerSize;
	}

	//Chair
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5050.f, 620.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 80.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Light Speed Trap
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){5100, 590.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		layers->lightLevelObjects[lightLayerSize].collider.isTrigger = true; 
		strcpy_s(layers->lightLevelObjects[lightLayerSize].name, 10, "speedTrap");

		++lightLayerSize;
	}

	//Table
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5200.f, 550.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){400.0f, 150.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5300.0f, 520.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5470.0f, 520.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");

		++currentLayerSize;
	}

	//Chair
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5650.f, 620.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 80.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Light Speed Trap
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){5650, 590.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		layers->lightLevelObjects[lightLayerSize].collider.isTrigger = true;
		strcpy_s(layers->lightLevelObjects[lightLayerSize].name, 10, "speedTrap");

		++lightLayerSize;
	}

	//Ground 3 Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){5850.0f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Light Clock
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){6200.f, 350.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 350.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_CLOCK;

		++darkLayerSize;
	}
#pragma endregion

#pragma region Last Room
	//light platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){6700.f, 620.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Light Source
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){6700.f, -100.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++lightLayerSize;
	}

	//Dark Source
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){6700.f, -100.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){150.f, 150.0f};
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++darkLayerSize;
	}

	//Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){6850, 650.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){600.f, 400.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){6900, 560.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Light Speed Trap
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){7150.0f, 610.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){60.f, 40.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true; 
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "speedTrap");
		
		++darkLayerSize;
	}

	//Light Cupboard
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){7100.f, 450.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){200.f, 200.f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_CUPBOARD;

		++lightLayerSize;
	}

	//Roomba
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){7650.f, 580.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 200.f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 100.f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++currentLayerSize;
	}

	//Door
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 8000.f, 400.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 200.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_DOOR;

		++currentLayerSize;
	}

	//Brick Wall Upper
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 8000.f, -360.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 760.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}
#pragma endregion

#pragma region End Grass Area
	//End Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){8000.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){800.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");

		++currentLayerSize;
	}

	//Fish
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){8350.f, 450.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 120.0f};
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISH;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 8.0f;
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "LvlEnd");

		++currentLayerSize;
	}

	//End Collider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){8500.f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){50.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}
#pragma endregion

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Loads the level three scene
void LoadSceneLevelThree(SceneLayers *layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

#pragma region First Ground
	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){77.0f, 64.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.3f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}

	//FlashLight
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2175, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.0f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TORCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "FlashL");
		layers->staticLevelObjects[currentLayerSize].isMovingUp = true;
		layers->staticLevelObjects[currentLayerSize].boundaryUP = 20.f;
		layers->staticLevelObjects[currentLayerSize].elevatorSpeed = 10.f;

		++currentLayerSize;
	}

	//Spawnpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 685.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Flag
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){100.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_NONE;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;

		++currentLayerSize;
	}

	//Left collider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-10.0f, 0.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){10.0f, 900.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isAnchored = true;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}

	//Ceiling
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-50.0f, -500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20000.f, 400.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}

	//Ground 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){0.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){800.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){575.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){650.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++currentLayerSize;
	}

	//Crate 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){725.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Crate 4
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){650.f, 600.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){3, 1};

		++currentLayerSize;
	}

	//Crate 5
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){725.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 2};

		++currentLayerSize;
	}

	//Crate 6
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){725.f, 525.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){3, 2};

		++currentLayerSize;
	}
#pragma endregion

#pragma region Ground 2
	//Ground 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1000.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1200.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Table
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1000.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){400.0f, 150.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1100.0f, 570.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1290.0f, 570.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;

		++currentLayerSize;
	}

	//Chair After Table 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1450.f, 670.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 80.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Speed Trap After Chair
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1600.0f, 720.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}

	//Light Source
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 1500.0f, -100.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 150.f, 150.0f };
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++lightLayerSize;
	}

	//Dark Source
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 1500.0f, -100.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 150.f, 150.0f };
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_LIGHTS;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 2 };

		++darkLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){1900, 600.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Ground 2 Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2050.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}
#pragma endregion

#pragma region Roomba Platforms
	//Light Roomba
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2400.f, 700.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 200.f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 100.f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++currentLayerSize;
	}
	/*****2600*****/

	//Light Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){2700.f, 625.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++lightLayerSize;
	}

	//Pillar Connected to Light Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2800.f, 450.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Pillar Connected To Dark Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2200.f, -100.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 700.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Dark Platform
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){2400.f, 550.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Dark Picture Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){2600.f, 475.f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++lightLayerSize;
	}

	//CheckPoint 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){2850.0f, 350.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}
#pragma endregion

#pragma region Ground 3
	//Ground 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3150.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1800.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Clock
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3150.f, 400.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){150.f, 350.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_CLOCK;

		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3350.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3350.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 2};

		++currentLayerSize;
	}

	//Crate 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3425.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Dark Time Trap
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){3450.f, 645.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){60.f, 30.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "timeTrap");
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for speed traps

		++darkLayerSize;
	}

	//Dark Time Trap 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){3840.f, 720.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){60.f, 30.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "timeTrap");
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for speed traps

		++darkLayerSize;
	}

	//Crate 4
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){3900.f, 675.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){75.0f, 75.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Dark Time Trap 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){4025.f, 720.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){60.f, 30.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "speedTrap");
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for speed traps

		++darkLayerSize;
	}

	//Sofa
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4100.0f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){300.f, 150.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SOFA;

		++currentLayerSize;
	}

	//Dark Time Trap 3
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){4225.f, 570.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){60.f, 30.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "speedTrap");
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for speed traps

		++darkLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4700, 600.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//CheckPoint 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){4800.0f, 650.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}
#pragma endregion

#pragma region Jump Map
	//Light Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){5100.f, 675.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		++lightLayerSize;
	}

	//Light Platform 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){5300.f, 600.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;

		++lightLayerSize;
	}

	//Light Roomba
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){5700.f, 600.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].isMoving = true;
		layers->lightLevelObjects[lightLayerSize].boundary = 200.f;
		layers->lightLevelObjects[lightLayerSize].platformSpeed = 100.f;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++lightLayerSize;
	}

	//Window
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){6100.0f, 550.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){200.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_WINDOW;

		++currentLayerSize;
	}

	//CheckPoint 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){6500.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 100.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){6450.f, 500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){320.f, 80.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Window 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){6950.0f, 550.f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){200.f, 100.f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WINDOW;

		++darkLayerSize;
	}

	//Frame
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){7250.f, 500.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){6575.f, 375.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Dark Mini JumpSpot 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){7500.f, 500.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++darkLayerSize;
	}

	//Dark Mini JumpSpot 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){7730.f, 450.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){80.0f, 40.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Dark Mini JumpSpot 3
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){7900.f, 550.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){80.0f, 40.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Dark Mini JumpSpot 4
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){8125.f, 550.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++darkLayerSize;
	}

	//Dark Mini JumpSpot 5
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){8325.f, 550.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){80.0f, 40.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Dark Mini JumpSpot 6
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){8550.f, 550.0f};
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){80.0f, 40.0f};
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Light Frame
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){8775.0f, 625.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		++lightLayerSize;
	}
#pragma endregion

#pragma region Vents
	//CheckPoint 4
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 9150.0f, 475.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 11100.f, 150.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Crate 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 10050.f, 500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++currentLayerSize;
	}

	//Crate 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 10125.f, 500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 2 };

		++currentLayerSize;
	}

	//Crate 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 10125.f, 425.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 3;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 1 };

		++currentLayerSize;
	}

	//Wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 10500.0f, 275.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 10900.f, 500.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Roomba in Vent 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 9900.f, 150.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 200.f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 200.f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TRAP_ROOMBA;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;

		++currentLayerSize;
	}
 
	//Vent Ground 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){9000.0f, 575.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1200.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 9320.f, 400.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Vent Ground 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){10500.0f, 575.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){3000.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Vent Gate
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 9520.0f, -100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 520.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Light Crate To Block
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 9520.f, 500.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 2 };

		++lightLayerSize;
	}
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 9520.f, 425.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 2 };

		++lightLayerSize;
	}

	//Vent Platform Connected to Gate
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 9600.0f, 350.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 9680.0f, 350.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 9760.0f, 350.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 9840.0f, 350.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Platform Between Gate Platform and Wall Platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 10100.0f, 300.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 100.0f, 50.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Light Platform in Vent 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 10350.0f, 225.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 150.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Solid Platform between Light and Dark	
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){10500.f, 235.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){560.f, 40.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Flag
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){10600.0f, 135.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");
		++currentLayerSize;
	}

	//Dark Platform connected to Light Platform
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 11060.f, 235.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 90.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}

	/***********TRAP ROOM ****************************/
	//Wall of Tiny Vents 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11150.f, -100.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){320.f, 600.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Wall Divider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){12175.f, 200.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 240.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}
	
	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11500.f, 330.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Dark Platform In Vent 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 11470.0f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 11550.f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 11630.f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Static Platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11710.f, 460.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){320.f, 40.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Dark Platform in Vent 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12030.0f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12110.0f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12190.0f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12270.0f, 460.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Static Platform 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 12350.f, 460.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320, 40.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Dark Platform In Vent 3
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12670.0f, 460.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12750.0f, 460.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12830.0f, 460.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12910.0f, 460.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 12990.0f, 460.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Time Trap On Static Platform 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11880.0f, 430.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}
	
	//Table Time Trap Below Static Platform 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11880.0f, 545.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}
	
	
	//Table Time Trap On Static Platform 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){12510.0f, 430.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}
	
	//Table Time Trap Below Static Platform 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){12510.0f, 545.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;

		++currentLayerSize;
	}

	//Roof Of Tiny Vents
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11470.f, -150.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1600.f, 400.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ceiling");

		++currentLayerSize;
	}
	
	//Wall Of Tiny Vents Gate
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 11150.0f, 500.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 1 };

		++lightLayerSize;
	}

	//Wall Of Tiny Vents 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){13000.f, -100.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){240.f, 600.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");
		++currentLayerSize;
	}

	//Gate Of Last Wall 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 12950.0f, 500.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 75.0f, 75.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceX = 2;
		layers->lightLevelObjects[lightLayerSize].sprite.sliceY = 3;
		layers->lightLevelObjects[lightLayerSize].sprite.animated = false;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->lightLevelObjects[lightLayerSize].sprite.spriteFrame = (CP_Vector){ 3, 2 };

		++lightLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){13100.f, 500.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//Roomba In Vent 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){11850.f, 525.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 400.f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 150.f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TRAP_ROOMBA;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		++currentLayerSize;
	}

	//Roomba In Vent 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){12650.f, 525.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 200.f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 175.f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TRAP_ROOMBA;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		++currentLayerSize;
	}

	//Flag
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){13400.0f, 475.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");
		++currentLayerSize;
	}
#pragma endregion

#pragma region Jump Map 2
	//Light Platform after Vents 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){13625.0f, 550.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Light Platform 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){13875.0f, 475.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Solid Platform 3
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){14125.0f, 400.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){320.0f, 40.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}
	
	//Flag
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){14375.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 100.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){14275.f, 275.f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	} 

	//Dark Platform 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 14600.0f, 350.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Dark Platform 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 14900.0f, 275.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Light Platform 3
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){14650.0f, 175.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++lightLayerSize;
	}

	//Dark Platform 4
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 14900.0f, 75.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Light Platform 4
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){15160.0f, 100.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Dark Platform 6
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 15500.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 480.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//Dark Platform 7
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 16150.0f, 100.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 50.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++darkLayerSize;
	}

	//Light Platform 8
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){16400.0f, 125.0f};
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 100.0f, 50.0f};
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_FRAME;

		++lightLayerSize;
	}

	//Dark Platform 9
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 16650.0f, 125.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 16730.0f, 125.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 16810.0f, 125.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 16890.0f, 125.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Light Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){16900.f, 50.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){20.f, 50.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	} 
#pragma endregion

#pragma region End Portion
	//Fridge
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){16900.0f, 550.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){100.0f, 200.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FRIDGE;
	

		++currentLayerSize;
	}

	//Ground 4
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){16900.0f, 750.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){1800.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Table
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){17000.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){400.0f, 150.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){2, 1};

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){17000.0f, 570.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){17250.0f, 570.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}

	//Table Time Trap
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){17400.0f, 720.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){60.f, 30.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "speedTrap");
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++currentLayerSize;
	}

	//Chair After Table 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){17500.f, 670.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 80.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = false;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FURNITURES;
		layers->staticLevelObjects[currentLayerSize].sprite.spriteFrame = (CP_Vector){1, 1};

		++currentLayerSize;
	}

	//Fish
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){17900.f, 600.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){120.0f, 120.0f};
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISH;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 8.0f;
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "LvlEnd");

		++currentLayerSize;
	}

	//End Collider
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 18200.f, 500.0f};
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){50.0f, 300.0f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}
#pragma endregion

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}

// Loads the level four scene
void LoadSceneLevelFour(SceneLayers* layers)
{
	int currentLayerSize = 0;
	int darkLayerSize = 0;
	int lightLayerSize = 0;

	//Player
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector) { 100.0f, 700.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 77.0f, 64.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].gravity = 1.0f;
		layers->staticLevelObjects[currentLayerSize].bounciness = 0.2f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Player");

		++currentLayerSize;
	}

	//Spawn
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 100.0f, 700.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

#pragma region House
	//LEFT BOUND
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){-100.0f, -1000.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 2000.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isRenderEnabled = false;

		++currentLayerSize;
	}

	//House-Floor1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.0f, 800.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 400.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//House-OutsideWallBtm
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 320.0f, 280.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 320.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//House-Floor2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//House-OutsideWallTop
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 320.0f, -150.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.0f, 200.f};
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//House-Roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 0.0f, -150.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}
#pragma endregion

#pragma region Area 1: Platforms
	//Area 1 Ground
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 400.0f, 800.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 1200.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");

		++currentLayerSize;
	}

	//A1 Dark Crate 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 550.0f, 700.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 1, 1 };

		++darkLayerSize;
	}

	//A1 Platform 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 800.0f, 600.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320.0f, 80.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//A1 Platform 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1300.0f, 500.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320.0f, 80.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//A1 Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1450.0f, 400.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//A1 Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1450.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//A1 Light Platform 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 500.0f, 300.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 580.0f, 300.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}

	//A1 Dark Platform 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 850.0f, 300.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 930.0f, 300.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}

	//A1 Light Platform 3
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 1100.0f, 400.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 1180.0f, 400.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}
#pragma endregion

#pragma region Area 2: Moving Cave

	//A2 roomba 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2000.f, 500.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 400.0f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 150.0f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++currentLayerSize;
	}

	//Cave MidWall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2500.f, 100.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 200.f, 600.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//Cave dark MidWall
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 2500.f, 700.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 2600.f, 700.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD;

		++darkLayerSize;
	}
	//-----------------------------------

	//Cave Flashlight platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2200.f, 800.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 300.f, 300.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");

		++currentLayerSize;
	}

	//A2 Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2200.0f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//A2 Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2300.0f, 700.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//FlashLight
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2300.0f, 700.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 50.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TORCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "FlashL");
		layers->staticLevelObjects[currentLayerSize].isMovingUp = true;
		layers->staticLevelObjects[currentLayerSize].boundaryUP = 20.f;
		layers->staticLevelObjects[currentLayerSize].elevatorSpeed = 10.f;

		++currentLayerSize;
	}

#pragma endregion

#pragma region Area 3: Jump quest cave
	//A3 roomba 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 2725.f, 800.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].isMoving = true;
		layers->staticLevelObjects[currentLayerSize].boundary = 225.0f;
		layers->staticLevelObjects[currentLayerSize].platformSpeed = 100.0f;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++currentLayerSize;
	}

	//Static platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3300.f, 700.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 700.f, 300.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Grass");

		++currentLayerSize;
	}

	//time traps 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3450.f, 670.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 60.f, 30.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");

		++currentLayerSize;

	}

	//time traps 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3750.f, 670.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 60.f, 30.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_TIMETRAP;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "timeTrap");

		++currentLayerSize;

	}

	//Dark Platform -- Grass ------------------------------------
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3100.f, 700.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_GRASS;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3100.f, 800.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_SOIL;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3100.f, 900.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_SOIL;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3200.f, 700.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_GRASS;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3200.f, 800.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_SOIL;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3200.f, 900.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_SOIL;

		++darkLayerSize;
	}
	//End Grass------------------------

	//A3 light platform 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 2950.f, 600.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}

	//A3 light platform 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 2900.f, 400.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++lightLayerSize;
	}

	//A3 dark platform 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 2700.f, 500.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 2780.f, 500.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}

	//A3 Static mid platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3100.f, 400.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 160.f, 80.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Wood");

		++currentLayerSize;
	}

	//A3 mid wall
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3100.f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 160.f, 80.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//A3 MidSwitch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 3150.f, 275.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//A3 light platform 3
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 3440.f, 450.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++lightLayerSize;
	}

	//A3 light roomba
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 3720.f, 400.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 120.f, 50.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].isMoving = true;
		layers->lightLevelObjects[lightLayerSize].boundary = 100.f;
		layers->lightLevelObjects[lightLayerSize].platformSpeed = 100.f;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++lightLayerSize;
	}

	//A3 end wall top
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 80.f, 160.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//A3 end blockade
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4000.f, 200.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 100.f, 200.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_DOOR;

		++lightLayerSize;
	}
#pragma endregion

#pragma region Area 4: Cave Exit
	//A4 Static checkpoint platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.f, 400.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320.f, 880.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//A4 Static checkpoint roof
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4000.f, 0.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 320.f, 80.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Roof light platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4400.f, 50.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}

	//light mouse trap
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4375.0f, 20.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 60.f, 30.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->lightLevelObjects[lightLayerSize].name, 10, "speedTrap");
		layers->lightLevelObjects[lightLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++lightLayerSize;
	}

	//A4 Checkpoint
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4150.0f, 300.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//A4 Static Platform 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4320.f, 400.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 200.f, 100.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//A4 Static Platform 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4320.f, 700.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 200.f, 100.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//A4 Switch
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4400.f, 650.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//RIGHT BOUND
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5200.f, -500.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 480.f, 2000.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Btm Platform RBound
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5000.f, 350.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 240.f, 600.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Wall RBound
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 5000.f, -100.f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 240.f, 200.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Brick");

		++currentLayerSize;
	}

	//Light Platform 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4800.f, 550.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD;

		++lightLayerSize;
	}
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4800.f, 550.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_BRICK; 

		++lightLayerSize;
	}

	//Dark Platform 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4600.f, 650.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4700.f, 650.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD;

		++darkLayerSize;
	}

	//Dark mouse trap
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4650.0f, 620.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 60.f, 30.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->darkLevelObjects[darkLayerSize].name, 10, "speedTrap");
		layers->darkLevelObjects[darkLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++darkLayerSize;
	}

	//Dark Crate 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4900.f, 450.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.f, 100.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD;

		++darkLayerSize;
	}

	//Dark Platform 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4820.f, 250.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 4900.f, 250.f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_BRICK;

		++darkLayerSize;
	}

	//Roof light platform
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 4600.f, 150.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 80.f, 40.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++lightLayerSize;
	}

#pragma endregion

#pragma region Area 5: Surfaced
	//A5 Checkpoint 1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4150.0f, -100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}

	//A5 Switch1
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 4250.f, -150.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 20.0f, 40.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_SWITCH;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Switch");

		++currentLayerSize;
	}

	//A5 Dark Platform
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3400.0f, -50.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 3480.0f, -50.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 80.0f, 40.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITE_WOOD2;

		++darkLayerSize;
	}

	//A5 Roomba 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 3800.f, -50.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].isMoving = true;
		layers->lightLevelObjects[lightLayerSize].boundary = 150.0f;
		layers->lightLevelObjects[lightLayerSize].platformSpeed = 200.0f;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++lightLayerSize;
	}

	//A5 Roomba 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 2900.f, 0.f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 100.f, 50.f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].isMoving = true;
		layers->lightLevelObjects[lightLayerSize].boundary = 150.0f;
		layers->lightLevelObjects[lightLayerSize].platformSpeed = 200.0f;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_ROOMBA;

		++lightLayerSize;
	}

	//A5 Static platform
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1700.f, 0.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 1000.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].sprite.isTileable = true;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "Ground");

		++currentLayerSize;
	}

	//A5 light mouse trap 1
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 2150.0f, -30.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 60.f, 30.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->lightLevelObjects[lightLayerSize].name, 10, "speedTrap");
		layers->lightLevelObjects[lightLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++lightLayerSize;
	}

	//A5 Dark Crate 1
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){2000.0f, -100.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 2 };

		++darkLayerSize;
	}

	//A5 Dark Crate 2
	InitialiseGameObject(&layers->darkLevelObjects[darkLayerSize]);
	{
		layers->darkLevelObjects[darkLayerSize].position = (CP_Vector){ 2025.0f, -200.0f };
		layers->darkLevelObjects[darkLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->darkLevelObjects[darkLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceX = 2;
		layers->darkLevelObjects[darkLayerSize].sprite.sliceY = 3;
		layers->darkLevelObjects[darkLayerSize].sprite.animated = false;
		layers->darkLevelObjects[darkLayerSize].sprite.sourceImage = G_SPRITESHEET_CRATES;
		layers->darkLevelObjects[darkLayerSize].sprite.spriteFrame = (CP_Vector){ 2, 1 };

		++darkLayerSize;
	}

	//A5 light mouse trap 2
	InitialiseGameObject(&layers->lightLevelObjects[lightLayerSize]);
	{
		layers->lightLevelObjects[lightLayerSize].position = (CP_Vector){ 1950.0f, -30.0f };
		layers->lightLevelObjects[lightLayerSize].size = (CP_Vector){ 60.f, 30.0f };
		layers->lightLevelObjects[lightLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->lightLevelObjects[lightLayerSize].sprite.sourceImage = G_SPRITE_MOUSETRAP;
		strcpy_s(layers->lightLevelObjects[lightLayerSize].name, 10, "speedTrap");
		layers->lightLevelObjects[lightLayerSize].collider.isTrigger = true; //if trigger must be instantiated true for traps

		++lightLayerSize;
	}

	//A5 Checkpoint 2
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 1750.f, -100.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 100.0f, 100.0f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITESHEET_FLAG;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 2;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 1;
		layers->staticLevelObjects[currentLayerSize].sprite.animated = true;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 4.f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "CPoint");

		++currentLayerSize;
	}
#pragma endregion


	//Fish
	InitialiseGameObject(&layers->staticLevelObjects[currentLayerSize]);
	{
		layers->staticLevelObjects[currentLayerSize].position = (CP_Vector){ 100.f, 150.0f };
		layers->staticLevelObjects[currentLayerSize].size = (CP_Vector){ 120.f, 120.f };
		layers->staticLevelObjects[currentLayerSize].collider.type = COLLIDERTYPE_AABB;
		layers->staticLevelObjects[currentLayerSize].collider.isTrigger = true;
		layers->staticLevelObjects[currentLayerSize].sprite.sourceImage = G_SPRITE_FISH;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceX = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.sliceY = 4;
		layers->staticLevelObjects[currentLayerSize].sprite.animationSpeed = 8.0f;
		strcpy_s(layers->staticLevelObjects[currentLayerSize].name, 10, "LvlEnd");

		++currentLayerSize;
	}

	layers->staticLOSize = currentLayerSize;
	layers->darkLOSize = darkLayerSize;
	layers->lightLOSize = lightLayerSize;
}
