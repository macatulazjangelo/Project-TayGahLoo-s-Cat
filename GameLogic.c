/*_______________________________________________________________________________
* file:       	GameLogic.c
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu), Ho Zheng Rong (h.zhengrong@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to run the main game logic.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "GameLogic.h"
#include "Renderer.h"
#include "Types.h"
#include "Physics.h"
#include "Camera.h"
#include "SKUtil.h"
#include "UIController.h"
#include "SceneLoader.h"
#include "TrapSystem.h"

CP_Vector respawnPoint;
const float respawnDelay = 1.5f;
float respawnElapsedTime = 0.0f;
float respawnCountdown = false;

float mouseTrapTimer = 0.0f;
bool hasSwitchedLighting = false;

// Reset the respawn timer
void ResetRespawnCountdown(void)
{
	respawnCountdown = false;
	respawnElapsedTime = 0.0f;
}

#pragma region CHECK_HIGHSCORE
// Updates the highscore based on the game timer
void CheckHighscore(float gameTime, LEVEL_TITLE currentLevel)
{
	float standard = 0.0f;

	switch (currentLevel)
	{
	case LEVELTITLE_ONE:
		standard = 30.0f;
		break;

	case LEVELTITLE_TWO:
		standard = 60.0f;
		break;

	case LEVELTITLE_THREE:
		standard = 110.0f;
		break;

	case LEVELTITLE_FOUR:
		standard = 110.0f;
		break;
	case LEVELTITLE_TUTORIAL:
		standard = (float)INFINITE;
		break;
	}

	if (gameTime <= standard)
	{
		G_GAME_HIGHSCORE = 3;
	}
	else if (gameTime > standard && gameTime <= (standard * 1.5f))
	{
		G_GAME_HIGHSCORE = 2;
	}
	else if (gameTime > (standard * 1.5f) && gameTime <= (standard * 2.f))
	{
		G_GAME_HIGHSCORE = 1;
	}
	else
	{
		G_GAME_HIGHSCORE = 0;
	}
}
#pragma endregion

#pragma region COLLISION_CHECKS
// Check if the player is colliding with an object of a specific tag
bool IsPlayerCollidingWithTag(GameObject layer[], int layerSize, const char *tag, int *collidingIndex)
{
	if (G_GAMEOBJ_PLAYER == NULL || layer == NULL)
		return false;

	for (int i = 0; i < layerSize; ++i)
	{
		if (strcmp(layer[i].name, tag) == 0)
		{
			if (G_GAMEOBJ_PLAYER->collider.isColliding && layer[i].collider.isColliding)
			{
				*collidingIndex = i;
				return true;
			}
		}
	}

	return false;
}

// Check if the player has unlocked the flashlight
void CheckForFlashlightUnlock()
{
	if (!(G_DATA_SAVE.unlockedFlashlight))
	{
		int index = 0;

		if (IsPlayerCollidingWithTag(G_LAYER_CURRENTLEVEL.staticLevelObjects, G_LAYER_CURRENTLEVEL.staticLOSize, "FlashL", &index))
		{
			G_DATA_SAVE.unlockedFlashlight = true;
			G_LAYER_CURRENTLEVEL.staticLevelObjects[index].isRenderEnabled = false;
			G_LAYER_CURRENTLEVEL.staticLevelObjects[index].isColliderEnabled = false;
			G_LAYER_CURRENTLEVEL.staticLevelObjects[index].collider.isColliding = false;

			PlaySound(G_SFX_FLASHPICKUP, SOUNDTYPE_SFX);
		}
	}
}

// Check if the player has collided with a checkpoint
void CheckForCheckpoint()
{
	int index = 0;
	if (IsPlayerCollidingWithTag(G_LAYER_CURRENTLEVEL.staticLevelObjects, G_LAYER_CURRENTLEVEL.staticLOSize, "CPoint", &index))
	{
		respawnPoint = G_LAYER_CURRENTLEVEL.staticLevelObjects[index].position;
		G_LAYER_CURRENTLEVEL.staticLevelObjects[index].isColliderEnabled = false;
		G_LAYER_CURRENTLEVEL.staticLevelObjects[index].collider.isColliding = false;

		PlaySound(G_SFX_CHECKPOINT, SOUNDTYPE_SFX);
	}
}

// Check if the player has collided with a switch
void CheckForSwitchHit()
{
	bool hitSwitch = false;
	int index = 0;
	if (IsPlayerCollidingWithTag(G_LAYER_CURRENTLEVEL.staticLevelObjects, G_LAYER_CURRENTLEVEL.staticLOSize, "Switch", &index))
	{
		hitSwitch = true;
	}

	if (hitSwitch)
	{
		if (!hasSwitchedLighting)
		{
			G_GAME_LIGHTON = !G_GAME_LIGHTON;
			hasSwitchedLighting = true;
			PlaySound(G_SFX_SWITCH, SOUNDTYPE_SFX);
		}
	}
	else
	{
		hasSwitchedLighting = false;
	}
}

// Check if the player has collided with the fish
void CheckForLevelEnd()
{
	if (G_GAMEOBJ_PLAYER == NULL || G_GAMEOBJ_FISH == NULL)
		return;
	if (G_GAMEOBJ_PLAYER->collider.isColliding && G_GAMEOBJ_FISH->collider.isColliding)
	{
		G_LEVEL_ENDED = true;
		CheckHighscore(G_GAME_TIMER, G_LEVEL_CURRENTTITLE);

		switch (G_DATA_SAVE.current_level)
		{
		case LEVELTITLE_ONE:
			if (G_DATA_SAVE.levelOneTiming > G_GAME_TIMER || G_DATA_SAVE.levelOneTiming == 0)
			{
				G_DATA_SAVE.levelOneTiming = G_GAME_TIMER;
			}
			break;
		case LEVELTITLE_TWO:
			if (G_DATA_SAVE.levelTwoTiming > G_GAME_TIMER || G_DATA_SAVE.levelTwoTiming == 0)
			{
				G_DATA_SAVE.levelTwoTiming = G_GAME_TIMER;
			}
			break;
		case LEVELTITLE_THREE:
			if (G_DATA_SAVE.levelThreeTiming > G_GAME_TIMER || G_DATA_SAVE.levelThreeTiming == 0)
			{
				G_DATA_SAVE.levelThreeTiming = G_GAME_TIMER;
			}
			break;
		case LEVELTITLE_FOUR:
			if (G_DATA_SAVE.levelFourTiming > G_GAME_TIMER || G_DATA_SAVE.levelFourTiming == 0)
			{
				G_DATA_SAVE.levelFourTiming = G_GAME_TIMER;
			}
			break;
		default:
			break;
		}

		EmitLevelEndParticles(G_GAME_TIMER);
	}
}

// Check if the player has died
void CheckForPlayerDeath()
{
	if (G_GAMEOBJ_PLAYER->position.y > G_RESOLUTION_V + G_GAMEOBJ_PLAYER->size.y && !G_GAME_PLAYERDEAD && !respawnCountdown)
	{
		OnPlayerDeath();
	}

	if (respawnCountdown && !G_GAME_PAUSED && G_GAME_PLAYERDEAD)
	{
		if (respawnElapsedTime >= respawnDelay)
		{
			OnPlayerRespawn();
		}

		respawnElapsedTime += CP_System_GetDt();
	}
}
#pragma endregion

#pragma region PLAYER_EVENTS

// Event called when the player dies
void OnPlayerDeath()
{
	G_GAME_PLAYERDEAD = true;
	respawnCountdown = true;
	G_GAME_ONSPEEDTRAP = false;

	EmitDeathParticles(CP_Vector_Add(G_GAMEOBJ_PLAYER->position, (CP_Vector){0.0f, 200.0f}));
	PlaySound(G_SFX_DEATH, SOUNDTYPE_SFX);
	ShakeCameraOnce(&G_CAMERA_MAIN, CAMERA_SHAKE_STRONG);
}

// Event called when the player respawns
void OnPlayerRespawn()
{
	G_GAMEOBJ_PLAYER->velocity = CP_Vector_Zero();
	G_GAMEOBJ_PLAYER->position = respawnPoint;

	G_GAME_PLAYERDEAD = false;
	G_GAME_LIGHTON = true;

	ResetRespawnCountdown();
	PlaySound(G_SFX_RESPAWN, SOUNDTYPE_SFX);
}
#pragma endregion

#pragma region LEVEL_LOADING_SWITCHING
// Updates the fish pointer on new level load
void UpdateFishGameObject()
{
	for (int i = 0; i < G_LAYER_CURRENTLEVEL.staticLOSize; ++i)
	{
		if (strcmp(G_LAYER_CURRENTLEVEL.staticLevelObjects[i].name, "LvlEnd") == 0)
		{
			G_GAMEOBJ_FISH = &G_LAYER_CURRENTLEVEL.staticLevelObjects[i];
			return;
		}
	}

	G_GAMEOBJ_FISH = NULL;
}

// Loads a new level based on level name
void LoadLevelObjects(LEVEL_TITLE levelName)
{
	G_CAMERA_MAIN.clampY = (CP_Vector){ -(float)INFINITE, 0.0f };
	switch (levelName)
	{
	case LEVELTITLE_MENU:
		LoadSceneMenu(&G_LAYER_CURRENTLEVEL);
		PlaySound(G_BGM_MENU, SOUNDTYPE_MUSIC);
		G_CAMERA_MAIN.clampX = (CP_Vector){0.0f, 0.0f};
		G_CAMERA_MAIN.clampY = (CP_Vector){ -100.0f , 0.0f };
		break;
	case LEVELTITLE_SELECT:
		LoadSceneLvlSelect(&G_LAYER_CURRENTLEVEL);
		G_CAMERA_MAIN.clampX = (CP_Vector){0.0f, 400.0f};
		G_CAMERA_MAIN.clampY = (CP_Vector){ 0.0f , 0.0f };
		break;
	case LEVELTITLE_TUTORIAL:
		LoadSceneTutorial(&G_LAYER_CURRENTLEVEL);
		PlaySound(G_BGM_GAME, SOUNDTYPE_MUSIC);
		G_CAMERA_MAIN.clampX = (CP_Vector){0.0f, 6000.0f};
		G_CAMERA_MAIN.clampY = (CP_Vector){ -100.0f , 0.0f };
		break;
	case LEVELTITLE_ONE:
		LoadSceneLevelOne(&G_LAYER_CURRENTLEVEL);
		PlaySound(G_BGM_GAME, SOUNDTYPE_MUSIC);
		G_CAMERA_MAIN.clampX = (CP_Vector){0.0f, 4300.0f};
		break;
	case LEVELTITLE_TWO:
		LoadSceneLevelTwo(&G_LAYER_CURRENTLEVEL);
		PlaySound(G_BGM_GAME, SOUNDTYPE_MUSIC);
		G_CAMERA_MAIN.clampX = (CP_Vector){-900.0f, 7200.0f};
		break;
	case LEVELTITLE_THREE:
		LoadSceneLevelThree(&G_LAYER_CURRENTLEVEL);
		PlaySound(G_BGM_GAME, SOUNDTYPE_MUSIC);
		G_CAMERA_MAIN.clampX = (CP_Vector){0.0f, 16600.f};
		G_CAMERA_MAIN.clampY = (CP_Vector){ -200.0f , 0.0f };
		break;
	case LEVELTITLE_FOUR:
		LoadSceneLevelFour(&G_LAYER_CURRENTLEVEL);
		PlaySound(G_BGM_GAME, SOUNDTYPE_MUSIC);
		G_CAMERA_MAIN.clampX = (CP_Vector){ 0.0f, 4000.0f };
		G_CAMERA_MAIN.clampY = (CP_Vector){ -200.0f , 0.0f };
		break;
	default:
		LoadSceneDemo(&G_LAYER_CURRENTLEVEL);
		break;
	}

	G_DATA_SAVE.current_level = levelName;
	if (G_DATA_SAVE.unlocked_level_data < G_DATA_SAVE.current_level)
	{
		G_DATA_SAVE.unlocked_level_data = G_DATA_SAVE.current_level;
	}

	G_LEVEL_CURRENTTITLE = levelName;
	G_LEVEL_INGAME = !(levelName == LEVELTITLE_MENU || levelName == LEVELTITLE_SELECT);

	if (!G_LEVEL_INGAME)
	{
		G_GAME_PAUSED = false;
		G_GAME_PLAYERDEAD = false;

		ResetRespawnCountdown();
	}

	UpdateFishGameObject();
}

// Reset level-related values
void ResetLevelValues()
{
	StopEmitLevelEndParticles();

	for (int i = 0; i < G_LAYER_CURRENTLEVEL.staticLOSize; ++i)
	{
		if (strcmp(G_LAYER_CURRENTLEVEL.staticLevelObjects[i].name, "Player") == 0)
		{
			G_GAMEOBJ_PLAYER = &G_LAYER_CURRENTLEVEL.staticLevelObjects[i];
			break;
		}
	}

	G_LEVEL_ENDED = false;
	G_GAME_LIGHTON = true;
	G_DATA_SAVE.unlockedFlashlight = false;
	G_TIMER_FLASH = MAX_FLASH_TIMER;
}

// Loads a new level
void LoadLevel(LEVEL_TITLE levelToLoad)
{
	LoadLevelObjects(levelToLoad);
	ResetLevelValues();
}

// Load the next level in line
void LoadNextLevel(void)
{
	int nextLevelIndex = (++G_DATA_SAVE.current_level) % (LEVELTITLE_MAX - 1);

	if (nextLevelIndex)
	{
		LoadLevel(nextLevelIndex);
	}
	else
	{
		LoadLevel(LEVELTITLE_MENU);
	}
}
#pragma endregion

// Apply controls to the player
void ApplyPlayerControls(GameObject *controllable)
{
	G_PLAYER_STANCE = PLAYERSTANCE_IDLE;

	if (G_LEVEL_ENDED || G_GAME_PAUSED || G_GAME_PLAYERDEAD)
		return;

	if (G_LEVEL_INGAME && !G_UI_INCREASE_GAMETIMER)
		return;

	CP_Vector movementVector = CP_Vector_Zero();

	float speed = 30.0f;
	float jumpPower = 350.0f;

	if (G_GAME_ONSPEEDTRAP)
	{
		speed = 0.f;
		jumpPower = 0.f;

		mouseTrapTimer += CP_System_GetDt();

		if (mouseTrapTimer >= G_GAME_MOUSETRAP_TIMER)
		{
			mouseTrapTimer = 0.f;
			G_GAME_ONSPEEDTRAP = false;
		}
	}

	if (CP_Input_KeyDown(KEY_A))
	{
		movementVector.x -= speed;
		controllable->sprite.flipX = true;

		if (!G_GAME_ONSPEEDTRAP)
			G_PLAYER_STANCE = PLAYERSTANCE_WALK;
	}

	if (CP_Input_KeyDown(KEY_D))
	{
		movementVector.x += speed;
		controllable->sprite.flipX = false;

		if (!G_GAME_ONSPEEDTRAP)
			G_PLAYER_STANCE = PLAYERSTANCE_WALK;
	}

	if (CP_Input_KeyTriggered(KEY_SPACE))
	{
		if (controllable->collider.isColliding && !G_GAME_ONSPEEDTRAP) // Only jump when player is colliding with something
		{
			if (controllable->collisionNormal.y != 0) //can only jump on collisions on the y axis //BREAKS ON SMALL CORNERS
			{
				controllable->velocity.y = 0.0f; // Cancel gravity just for this frame
				movementVector.y = jumpPower * (controllable->gravity > 0 ? -1 : 1);

				PlaySound(G_SFX_JUMP, SOUNDTYPE_SFX);
				G_PLAYER_STANCE = PLAYERSTANCE_JUMP;
			}
		}
	}

	ApplyForce(controllable, movementVector);
}

//If cheat code "SKISDUM" is entered, moves the player to the mouse's position
int cheatCounter = 0;
void CheckForCheatCode(void)
{
	CP_Vector mouseWorldPos = (CP_Vector) { G_CAMERA_MAIN.position.x + (float)CP_Input_GetMouseX(),
											G_CAMERA_MAIN.position.y + (float)CP_Input_GetMouseY()};
	if (CP_Input_KeyTriggered(KEY_S))
	{
		cheatCounter++;
	}
	else if (CP_Input_KeyTriggered(KEY_K) && cheatCounter == 1)
	{
		cheatCounter++;
	}
	else if (CP_Input_KeyTriggered(KEY_I) && cheatCounter == 2)
	{
		cheatCounter++;
	}
	else if (CP_Input_KeyTriggered(KEY_S) && cheatCounter == 3)
	{
		cheatCounter++;
	}
	else if (CP_Input_KeyTriggered(KEY_D) && cheatCounter == 4)
	{
		cheatCounter++;
	}
	else if (CP_Input_KeyTriggered(KEY_U) && cheatCounter == 5)
	{
		cheatCounter++;
	}
	else if (CP_Input_KeyTriggered(KEY_M) && cheatCounter == 6)
	{
		G_GAMEOBJ_PLAYER->position = mouseWorldPos;
		cheatCounter = 0;
	}
	else if (cheatCounter > 0 && CP_Input_KeyTriggered(KEY_ANY) &&
		!CP_Input_KeyTriggered(KEY_S) && !CP_Input_KeyTriggered(KEY_K)
	 && !CP_Input_KeyTriggered(KEY_I) && !CP_Input_KeyTriggered(KEY_D)
	 && !CP_Input_KeyTriggered(KEY_U) && !CP_Input_KeyTriggered(KEY_M))
	{
		cheatCounter = 0;
	}
}

// Initialise game logic
void Start_GameLogic(void)
{
	G_PLAYER_STANCE = PLAYERSTANCE_IDLE;
	G_GAME_TIMER = 0.f;
	G_LEVEL_INGAME = false;
	G_GAME_PAUSED = false;
	G_GAME_LIGHTON = false;
	G_GAME_FLASHENABLED = false;
}

// Update game logic
void Update_GameLogic(float elapsedTime)
{
	ApplyPlayerControls(G_GAMEOBJ_PLAYER);

	CheckForPlayerDeath();
	CheckForFlashlightUnlock();
	CheckForSwitchHit();
	CheckForCheckpoint();
	CheckForLevelEnd();
	CheckForCheatCode();

	SKUtil_PrintPlayerStats(*G_GAMEOBJ_PLAYER, false);
}