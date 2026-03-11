/*_______________________________________________________________________________
* file:       	Renderer.c
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions that are used to render the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <cprocessing.h>
#include <stdio.h>
#include "Renderer.h"
#include "GameObject.h"
#include "Physics.h"
#include "UI.h"
#include "Camera.h"
#include "GameLogic.h"
#include "SKUtil.h"
#include "ParticleSystem.h"
#include "Audio.h"
#include "SceneLoader.h"
#include "AssetLoader.h"

UISlider sldrFlashlight;
Flashlight flashlight;

#pragma region Light Rendering
// Toggles world lighting between its on and off states
void SwitchLight(float elapsedTime)
{
	if (G_GAME_LIGHTON)
	{
		CP_Settings_NoTint();
	}
	else
	{
		CP_Settings_Tint(CP_Color_Create(30, 30, 30, 120));
	}

	G_LAYER_CURRENTLEVEL.lightLayerActive = G_GAME_LIGHTON;
	G_LAYER_CURRENTLEVEL.darkLayerActive = !G_GAME_LIGHTON;

	SetEnableForLayer(G_LAYER_CURRENTLEVEL.lightLevelObjects, G_LAYER_CURRENTLEVEL.lightLOSize, G_GAME_LIGHTON);
	SetEnableForLayer(G_LAYER_CURRENTLEVEL.darkLevelObjects, G_LAYER_CURRENTLEVEL.darkLOSize, !G_GAME_LIGHTON);
}

// Render the flashlight on the screen
void DrawFlashlightScreen()
{
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST);
	HidePartialImage(G_IMG_BLACK, 0, 0, 0, 0, CP_Vector_Zero(), (CP_Vector){(float)CP_System_GetDisplayWidth(), (float)CP_System_GetDisplayHeight()},
							  flashlight.middlePos, flashlight.radius, 50);
}

// Hides/reveals game objects based on the flashlight's position and radius
void RunFlashlight(SceneLayers *layers)
{
	flashlight.middlePos = (CP_Vector){(float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()};
	flashlight.cornerPos = (CP_Vector){flashlight.middlePos.x - flashlight.radius.x, flashlight.middlePos.y - flashlight.radius.y};

	for (int i = 0; i < layers->lightLOSize; ++i)
	{
		float pointXL = CP_Math_ClampFloat(flashlight.middlePos.x, layers->lightLevelObjects[i].screenPosition.x, layers->lightLevelObjects[i].screenPosition.x + layers->lightLevelObjects[i].screenSize.x);
		float pointYL = CP_Math_ClampFloat(flashlight.middlePos.y, layers->lightLevelObjects[i].screenPosition.y, layers->lightLevelObjects[i].screenPosition.y + layers->lightLevelObjects[i].screenSize.y);
		CP_Vector closestObjPointToAreaL = (CP_Vector){pointXL, pointYL};

		if (IsCollidingPointvsAABB(closestObjPointToAreaL, flashlight.cornerPos, (CP_Vector){flashlight.radius.x * 2, flashlight.radius.y * 2}))
		{
			layers->lightLevelObjects[i].isRenderEnabled = true;

			CP_Vector playerMiddlePos = CP_Vector_Add(G_GAMEOBJ_PLAYER->screenPosition, CP_Vector_Scale(G_GAMEOBJ_PLAYER->screenSize, 0.5));

			if (CP_Vector_Distance(playerMiddlePos, flashlight.middlePos) < flashlight.radius.x)
			{
				layers->lightLevelObjects[i].isColliderEnabled = true;
			}
		}
	}

	for (int i = 0; i < layers->darkLOSize; ++i)
	{
		float pointXD = CP_Math_ClampFloat(flashlight.middlePos.x, layers->darkLevelObjects[i].screenPosition.x, layers->darkLevelObjects[i].screenPosition.x + layers->darkLevelObjects[i].screenSize.x);
		float pointYD = CP_Math_ClampFloat(flashlight.middlePos.y, layers->darkLevelObjects[i].screenPosition.y, layers->darkLevelObjects[i].screenPosition.y + layers->darkLevelObjects[i].screenSize.y);
		CP_Vector closestObjPointToAreaD = (CP_Vector){pointXD, pointYD};

		if (IsCollidingPointvsAABB(closestObjPointToAreaD, flashlight.cornerPos, (CP_Vector){flashlight.radius.x * 2, flashlight.radius.y * 2}))
		{
			CP_Vector playerMiddlePos = CP_Vector_Add(G_GAMEOBJ_PLAYER->screenPosition, CP_Vector_Scale(G_GAMEOBJ_PLAYER->screenSize, 0.5));
			if (CP_Vector_Distance(playerMiddlePos, flashlight.middlePos) < flashlight.radius.x)
			{
				layers->darkLevelObjects[i].isColliderEnabled = false;
			}
		}
	}
}

// Draw the flashlight battery levels as a slider
void DrawFlashlightSlider()
{
	UpdateUISlider(&sldrFlashlight, CP_Vector_Zero());

	sldrFlashlight.fillColor = CP_Color_Lerp(CP_Color_Create(160, 38, 19, 255), CP_Color_Create(250, 200, 0, 255), sldrFlashlight.value / sldrFlashlight.max);
	sldrFlashlight.visible = true;
	sldrFlashlight.transform.position = SKUtil_Vector_GetWorldSpace(CP_Vector_Add(G_GAMEOBJ_PLAYER->screenPosition, (CP_Vector){G_GAMEOBJ_PLAYER->screenSize.x / 2, -50}));
	sldrFlashlight.value = G_TIMER_FLASH;

	DrawUISlider(sldrFlashlight);
}

// Handles the flashlight battery levels
void CheckFlashlight(SceneLayers *layers, float elapsedTime)
{
	if (G_DATA_SAVE.unlockedFlashlight && !G_GAME_LIGHTON)
	{
		if (G_GAME_FLASHENABLED)
		{
			G_TIMER_FLASH -= CP_System_GetDt();

			if (G_TIMER_FLASH > 0)
			{
				RunFlashlight(layers);
			}
			else
			{
				G_GAME_FLASHENABLED = false;
			}
		}
	}
	else if (G_DATA_SAVE.unlockedFlashlight && G_GAME_LIGHTON)
	{
		G_TIMER_FLASH += CP_System_GetDt() * 1.5f;
	}

	G_TIMER_FLASH = CP_Math_ClampFloat(G_TIMER_FLASH, 0, MAX_FLASH_TIMER);
}
#pragma endregion

#pragma region PARTICLES
ParticleEmitter deathParticleEmitter;
ParticleEmitter levelEndParticleEmitter;
Particle levelEndParticle;
Particle deathParticle;
CP_Vector playerDeathPos;

// Emits the death particles
void EmitDeathParticles(CP_Vector pos)
{
	playerDeathPos = pos;
	deathParticleEmitter.triggered = false;
}

// Emits the level end particles
void EmitLevelEndParticles(float elapsedTime)
{
	levelEndParticleEmitter.isActive = true;

	if (!((int)elapsedTime % (int)levelEndParticleEmitter.emitDelay))
	{
		CP_Vector screenDimensions = (CP_Vector){ (float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight() };
		float randomSPosX = (CP_Random_RangeInt(0, 1) ? CP_Random_RangeFloat(100, 500) : CP_Random_RangeFloat(screenDimensions.x - 500, screenDimensions.x - 100));
		float randomSPosY = (CP_Random_RangeInt(0, 1) ? CP_Random_RangeFloat(50, 200) : CP_Random_RangeFloat(screenDimensions.y - 200, screenDimensions.y - 50));
		levelEndParticleEmitter.position = (CP_Vector){ randomSPosX, randomSPosY };
	}
}

// Stop emitting level end particles
void StopEmitLevelEndParticles()
{
	levelEndParticleEmitter.isActive = false;
}

// Initialise death and level end particle emitters
void InitialiseParticles()
{
	InitialiseParticle(&deathParticle);
	{
		deathParticle.sprite = G_PARTICLE_DEATH;
		deathParticle.size = (CP_Vector){10, 10};
		deathParticle.maxLifetime = 0.2f;
		deathParticle.maxFadeTime = 0.4f;
		deathParticle.maxSize = (CP_Vector){100, 100};
		deathParticle.acceleration = -8;
	}

	InitialiseParticleEmitter(&deathParticleEmitter, &deathParticle);
	{
		deathParticleEmitter.position = (CP_Vector){200, 900};
		deathParticleEmitter.emitForceRange = (CP_Vector){20, 80};
		deathParticleEmitter.emitDirectionOffsetRange = (CP_Vector){270 - 15, 270 + 15};
		deathParticleEmitter.emitRate = 50;
		deathParticleEmitter.emitTimer = 50.0f;
		deathParticleEmitter.isActive = true;
	}

	InitialiseParticle(&levelEndParticle);
	{
		levelEndParticle.sprite = G_PARTICLE_LVLEND;
		levelEndParticle.size = (CP_Vector){ 30,30 };
		levelEndParticle.maxLifetime = 0.2f;
		levelEndParticle.maxFadeTime = 0.6f;
		levelEndParticle.maxSize = (CP_Vector){ 5,5 };
		levelEndParticle.acceleration = -4.0f;
	}

	InitialiseParticleEmitter(&levelEndParticleEmitter, &levelEndParticle);
	{
		levelEndParticleEmitter.position = (CP_Vector){ 400, 400 };
		levelEndParticleEmitter.emitForceRange = (CP_Vector){ 5,10 };
		levelEndParticleEmitter.emitDirectionOffsetRange = (CP_Vector){ 0, 359 };
		levelEndParticleEmitter.emitDelay = 1.0f;
		levelEndParticleEmitter.emitRate = 30;
		levelEndParticleEmitter.isActive = false;
	}
}

// Draws the level end particles
void DrawLevelEndParticles()
{
	UpdateParticleEmitter(&levelEndParticleEmitter);
}

// Draws the death particles
void DrawDeathParticles()
{
	CP_Vector posToDraw = GetCameraPosition(G_CAMERA_MAIN, playerDeathPos);
	posToDraw = SKUtil_Vector_GetScreenSpace(posToDraw);

	deathParticleEmitter.position = posToDraw;
	UpdateParticleEmitterOnce(&deathParticleEmitter);
}
#pragma endregion

#pragma region playerAnim
// Update the player's spritesheet based on player's stance
void UpdatePlayerMovementAnim(GameObject *controllable, enum PlayerStance stance)
{
	switch (stance)
	{
	case PLAYERSTANCE_IDLE:
		controllable->sprite.sourceImage = G_GAME_LIGHTON ? G_SPRITE_WHITECAT_IDLE : G_SPRITE_BLACKCAT_IDLE;
		controllable->sprite.sliceX = 4;
		controllable->sprite.sliceY = 1;
		controllable->sprite.animated = true;
		controllable->sprite.animationSpeed = 4.f;
		break;

	case PLAYERSTANCE_WALK:
		controllable->sprite.sourceImage = G_GAME_LIGHTON ? G_SPRITE_WHITECAT_WALK : G_SPRITE_BLACKCAT_WALK;
		controllable->sprite.sliceX = 8;
		controllable->sprite.sliceY = 1;
		controllable->sprite.animated = true;
		controllable->sprite.animationSpeed = 20.f;
		break;

	case PLAYERSTANCE_JUMP:
		break;
	}
}

#pragma endregion
// Initialise the renderer
void Start_Renderer(void)
{
	G_GAME_LIGHTON = true;
	G_GAME_FLASHENABLED = false;
	G_TIMER_FLASH = MAX_FLASH_TIMER;

	InitialiseCamera(&G_CAMERA_MAIN);
	InitialiseParticles();
	InitialiseParallaxBGs();

	flashlight.cornerPos = CP_Vector_Zero();
	flashlight.middlePos = CP_Vector_Zero();
	flashlight.radius = (CP_Vector){150, 150};

	InitialiseUISlider(&sldrFlashlight, CP_Vector_Zero(), (CP_Vector){100, 10});
	{
		sldrFlashlight.visible = false;
		sldrFlashlight.displayText = false;
		sldrFlashlight.max = MAX_FLASH_TIMER;
		sldrFlashlight.value = 1;
		sldrFlashlight.mouseState.interactable = false;
	}
}

// Update the renderer
void Update_Renderer(float elapsedTime)
{
	CP_Graphics_ClearBackground(CP_Color_Create(80, 80, 80, 255));
	CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255)); // Defaults all shapes to off-white

	if (CP_Input_KeyTriggered(KEY_E) && !G_GAME_LIGHTON && !G_GAME_PAUSED && G_DATA_SAVE.unlockedFlashlight)
	{
		G_GAME_FLASHENABLED = !G_GAME_FLASHENABLED;
		PlaySound(G_SFX_FLASHSWITCH, SOUNDTYPE_SFX);
	}

	if (G_GAME_LIGHTON)
	{
		G_GAME_FLASHENABLED = false;
	}

	SwitchLight(elapsedTime);
	CheckFlashlight(&G_LAYER_CURRENTLEVEL, elapsedTime);

	UpdatePlayerMovementAnim(G_GAMEOBJ_PLAYER, G_PLAYER_STANCE);
	LerpCameraPlayer(&G_CAMERA_MAIN, *G_GAMEOBJ_PLAYER);

	// Resolve physics
	if (!G_GAME_PAUSED)
	{
		ApplyGravityToLayer(G_LAYER_CURRENTLEVEL.staticLevelObjects, G_LAYER_CURRENTLEVEL.staticLOSize);
		ResolveCollisionsInScene(G_GAMEOBJ_PLAYER, &G_LAYER_CURRENTLEVEL);
	}

	DrawParallaxBGs(G_CAMERA_MAIN.position);
	DrawLayer(G_LAYER_CURRENTLEVEL.staticLevelObjects, G_CAMERA_MAIN, G_LAYER_CURRENTLEVEL.staticLOSize, elapsedTime);
	DrawDeathParticles();

	//layer rendering
	if (!G_GAME_LIGHTON && G_GAME_FLASHENABLED)
	{
		DrawPartialLayer(G_LAYER_CURRENTLEVEL.lightLevelObjects, G_CAMERA_MAIN, G_LAYER_CURRENTLEVEL.lightLOSize, elapsedTime,
						 flashlight.middlePos, flashlight.radius, false);

		DrawPartialLayer(G_LAYER_CURRENTLEVEL.darkLevelObjects, G_CAMERA_MAIN, G_LAYER_CURRENTLEVEL.darkLOSize, elapsedTime,
						 flashlight.middlePos, flashlight.radius, true);

		if (G_DATA_SAVE.unlockedFlashlight)
		{
			DrawFlashlightScreen();
			DrawFlashlightSlider();
		}
	}
	else
	{
		if (G_TIMER_FLASH < MAX_FLASH_TIMER && G_GAME_LIGHTON && G_DATA_SAVE.unlockedFlashlight)
		{
			DrawFlashlightSlider();
		}

		DrawLayer(G_LAYER_CURRENTLEVEL.darkLevelObjects, G_CAMERA_MAIN, G_LAYER_CURRENTLEVEL.darkLOSize, elapsedTime);
		DrawLayer(G_LAYER_CURRENTLEVEL.lightLevelObjects, G_CAMERA_MAIN, G_LAYER_CURRENTLEVEL.lightLOSize, elapsedTime);
	}
}
