/*_______________________________________________________________________________
* file:       	Types.h
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu), Ho Zheng Rong (h.zhengrong@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the type definitions of all the objects in the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include "cprocessing.h"
#include "stdbool.h"
#include "UI.h"

#define G_RESOLUTION_H 1600
#define G_RESOLUTION_V 900

enum COLLIDERTYPE
{
	COLLIDERTYPE_AABB,
	COLLIDERTYPE_CIRCLE,
	COLLIDERTYPE_DIAGONAL,
	COLLIDERTYPE_NONE
};

#pragma region COMPONENTS

typedef struct _Sprite
{
	CP_Image sourceImage;

	int sliceX;
	int sliceY;

	bool flipX;
	bool flipY;
	bool isTileable;

	float animationSpeed; // How many frames per second
	bool animated;
	CP_Vector spriteFrame;
} Sprite;

typedef struct _Collider
{
	bool isColliding;
	bool isTrigger; // True = pass through but still detects collision

	enum COLLIDERTYPE type;
} Collider;
#pragma endregion

typedef struct _GameObject
{
	char name[10];

	CP_Vector position;
	CP_Vector size;
	CP_Vector velocity;
	CP_Vector acceleration;

	float rotationAngle;
	float bounciness;
	float gravity;
	int alpha;

	Sprite sprite;
	Collider collider;

	// READ-ONLY!!
	CP_Vector screenPosition;
	CP_Vector screenSize;

	bool isAnchored;
	bool isColliderEnabled;
	bool isRenderEnabled;

	//for moving platform
	bool isMoving;
	float boundary;
	float max;
	float min;
	float platformSpeed;

	//for elevator
	bool isMovingUp;
	float boundaryUP;
	float maxUP;
	float minUP;
	float elevatorSpeed;

	CP_Vector collisionNormal;

} GameObject;

typedef struct _SceneLayers
{
	GameObject staticLevelObjects[100];
	int staticLOSize;
	GameObject darkLevelObjects[100];
	int darkLOSize;
	bool darkLayerActive;
	GameObject lightLevelObjects[100];
	int lightLOSize;
	bool lightLayerActive;

} SceneLayers;

typedef enum LEVEL_TITLE
{
	LEVELTITLE_DEMO,
	LEVELTITLE_MENU,
	LEVELTITLE_SELECT,
	LEVELTITLE_TUTORIAL,
	LEVELTITLE_ONE,
	LEVELTITLE_TWO,
	LEVELTITLE_THREE,
	LEVELTITLE_FOUR,
	LEVELTITLE_MAX
} LEVEL_TITLE;

bool G_LEVEL_LOAD[LEVELTITLE_MAX];
