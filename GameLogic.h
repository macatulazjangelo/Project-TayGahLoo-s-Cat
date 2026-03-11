/*_______________________________________________________________________________
* file:       	GameLogic.h
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu), Ho Zheng Rong (h.zhengrong@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to run the main game logic.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "FileIO.h"
#include "Types.h"

enum PlayerStance
{
    PLAYERSTANCE_IDLE,
    PLAYERSTANCE_WALK,
    PLAYERSTANCE_JUMP
};

enum PlayerStance G_PLAYER_STANCE;

typedef struct _Flashlight
{
	CP_Vector cornerPos;
	CP_Vector middlePos;
	CP_Vector radius; //the only thing we should need to change

} Flashlight;


GameObject* G_GAMEOBJ_PLAYER;
GameObject* G_GAMEOBJ_FISH;

bool G_GAME_LIGHTON;
bool G_GAME_FLASHENABLED;
bool G_GAME_PAUSED;
bool G_GAME_PLAYERDEAD;
float G_GAME_TIMER;
int G_GAME_HIGHSCORE;

bool G_LEVEL_INGAME;
bool G_LEVEL_ENDED;
bool G_LEVEL_NEXTLVLUI;

void Start_GameLogic(void);
void Update_GameLogic(float elapsedTime);

void LoadNextLevel(void);
void LoadLevel(LEVEL_TITLE levelToLoad);

bool IsPlayerCollidingWithTag(GameObject layer[], int layerSize, const char *tag, int *collidingIndex);

void OnPlayerDeath(void);
void OnPlayerRespawn(void);
