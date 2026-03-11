/*_______________________________________________________________________________
* file:       	Camera.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains functions initialise and update the camera, as well
				as smooth camera (lerp), parallax scroll backgrounds and camera shake 
				and helper functions for displacement calculations.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdlib.h>
#include <math.h>
#include "Camera.h"
#include "SKUtil.h"
#include "GameObject.h"
#include "AssetLoader.h"

#define NUM_PARALLAX_BACKGROUNDS 2
#define NUM_PARALLAX_PADDING 2
#define EPSILON_PARALLAX 0.5f;

ParallaxBG parallaxBGs[NUM_PARALLAX_BACKGROUNDS];

// Initialise the camera
void InitialiseCamera(Camera *cam)
{
	cam->position = CP_Vector_Zero();
	cam->offset = CP_Vector_Zero();
	cam->clampX = (CP_Vector){0.0f, (float)INFINITY};
	cam->clampY = (CP_Vector){-(float)INFINITE, 0.0f};
	cam->enabled = true;
	cam->lerpSpeed = 2.0f;

	InitialiseCameraShake(&cam->shake);
}

// Initialise the camera shake
void InitialiseCameraShake(CameraShake *shake)
{
	shake->shakeDurationMax = 10.0f;
	shake->shakeMagnitudeMax = 1000.0f;
	shake->shakeRecoverySpeed = 1.5f;

	shake->shakeDuration = 0.0f;
	shake->shakeMagnitude = 0.0f;
}

// Get the displacement from pos1 to pos2
CP_Vector GetOffset(CP_Vector pos1, CP_Vector pos2)
{
	return (CP_Vector){pos1.x - pos2.x, pos1.y - pos2.y};
}

// Get the displacement from the camera
CP_Vector GetCameraPosition(Camera cam, CP_Vector worldPosition)
{
	return GetOffset(worldPosition, cam.position);
}

// Smoothly transition camera position to the player's position
void LerpCameraPlayer(Camera *cam, GameObject player)
{
	if (cam == NULL)
		return;

	float offsetY = -200.0f;

	CP_Vector targetPos = (CP_Vector){
		player.position.x - (G_RESOLUTION_H / 2.0f),
		player.position.y - (G_RESOLUTION_V / 2.0f) + offsetY};

	LerpCamera(cam, targetPos);
}

// Smoothly transition camera position to the target position
void LerpCamera(Camera *cam, CP_Vector targetPos)
{
	if (cam == NULL)
		return;

	cam->position = SKUtil_Vector_Lerp(cam->position, targetPos, cam->lerpSpeed * CP_System_GetDt());

	cam->position.x = CP_Math_ClampFloat(cam->position.x, cam->clampX.x, cam->clampX.y);
	cam->position.y = CP_Math_ClampFloat(cam->position.y, cam->clampY.x, cam->clampY.y);

	ShakeCamera(cam);
	RecoverCameraShake(cam);
}

// Recovers the camera shake over time
void RecoverCameraShake(Camera *cam)
{
	if (cam == NULL)
		return;

	CP_Vector recoveryVector = CP_Vector_Subtract(CP_Vector_Zero(), cam->offset);
	cam->offset = SKUtil_Vector_Lerp(cam->offset, recoveryVector, cam->shake.shakeRecoverySpeed * CP_System_GetDt());

	cam->shake.shakeDuration -= CP_System_GetDt();

	if (cam->shake.shakeDuration <= 0.0f)
	{
		cam->shake.shakeDuration = 0.0f;
		cam->shake.shakeMagnitude = 0.0f;
	}
}

// Shake the camera
void ShakeCamera(Camera *cam)
{
	if (cam == NULL)
		return;

	if (cam->shake.shakeDuration > 0.0f)
	{
		float mag = cam->shake.shakeMagnitude * CP_System_GetDt();
		cam->shake.shakeMagnitude *= (cam->shake.shakeDuration / cam->shake.shakeDurationMax);

		CP_Matrix randomDirMatrix = CP_Matrix_Rotate(CP_Random_RangeFloat(0.0f, 360.0f));
		CP_Vector shakeVector = CP_Vector_MatrixMultiply(randomDirMatrix, (CP_Vector){mag, 0});

		cam->offset = CP_Vector_Add(cam->offset, shakeVector);
	}
}

// Shake the camera once with a specified shake profile
void ShakeCameraOnce(Camera *cam, enum CameraShakeProfile shakeProfile)
{
	if (cam == NULL)
		return;

	switch (shakeProfile)
	{
	case CAMERA_SHAKE_STRONG:
		cam->shake.shakeDurationMax = 10.0f;
		cam->shake.shakeMagnitudeMax = 1000.0f;
		break;

	case CAMERA_SHAKE_MEDIUM:
		cam->shake.shakeDurationMax = 5.0f;
		cam->shake.shakeMagnitudeMax = 500.0f;
		break;

	case CAMERA_SHAKE_WEAK:
		cam->shake.shakeDurationMax = 3.0f;
		cam->shake.shakeMagnitudeMax = 250.0f;
		break;
	}

	cam->shake.shakeDuration = cam->shake.shakeDurationMax;
	cam->shake.shakeMagnitude = cam->shake.shakeMagnitudeMax;
}

// Initialise the parallax backgrounds
void InitialiseParallaxBGs(void)
{
	for (int i = 0; i < NUM_PARALLAX_BACKGROUNDS; i++)
	{
		parallaxBGs[i].position = CP_Vector_Zero();
		parallaxBGs[i].size = (CP_Vector){G_RESOLUTION_H, G_RESOLUTION_V};
		parallaxBGs[i].parallaxFactor = (CP_Vector){1.0f, 0.0f};

		parallaxBGs[i].sourceImage = G_IMG_SQUARE;
		parallaxBGs[i].alpha = 255;

		parallaxBGs[i].originX = parallaxBGs[i].position.x;
	}

	parallaxBGs[0].sourceImage = G_PARALLAX_BG1;
	parallaxBGs[0].parallaxFactor.x = 0.3f;

	parallaxBGs[1].position = (CP_Vector){0, G_RESOLUTION_V / 2};
	parallaxBGs[1].size = (CP_Vector){G_RESOLUTION_H / 3, G_RESOLUTION_V / 2};
	parallaxBGs[1].sourceImage = G_PARALLAX_BG2;
	parallaxBGs[1].parallaxFactor.x = 0.6f;
	parallaxBGs[1].parallaxFactor.y = 0.3f;
}

// Update and draw the parallax backgrounds
void DrawParallaxBGs(CP_Vector trackerPos)
{
	for (int i = 0; i < NUM_PARALLAX_BACKGROUNDS; i++)
	{
		float spriteLength = parallaxBGs[i].size.x - EPSILON_PARALLAX;
		int spritesToFit = (int)(G_RESOLUTION_H / spriteLength) + NUM_PARALLAX_PADDING;

		CP_Vector refPos = trackerPos;
		{
			refPos.x *= parallaxBGs[i].parallaxFactor.x;
			refPos.y *= parallaxBGs[i].parallaxFactor.y;
		}

		for (int j = 0; j < spritesToFit; j++)
		{
			float thisSpritePosX = parallaxBGs[i].originX + (spriteLength * (j - NUM_PARALLAX_PADDING / 2));
			float sizeToJump = G_RESOLUTION_H + (spriteLength * NUM_PARALLAX_PADDING);

			CP_Vector thisSpritePos = (CP_Vector){thisSpritePosX, parallaxBGs[i].position.y};

			bool isBeforeLeftEdge = (parallaxBGs[i].originX + spriteLength < refPos.x);
			bool isAfterRightEdge = (thisSpritePos.x > refPos.x + G_RESOLUTION_H);

			if (isBeforeLeftEdge)
			{
				parallaxBGs[i].originX += spriteLength;
				thisSpritePos.x += sizeToJump;
			}
			else if (isAfterRightEdge)
			{
				parallaxBGs[i].originX -= spriteLength;
				thisSpritePos.x -= sizeToJump;
			}

			CP_Vector thisSpriteScreenPos = GetOffset(thisSpritePos, refPos);
			thisSpriteScreenPos = SKUtil_Vector_GetScreenSpace(thisSpriteScreenPos);
			CP_Vector thisSpriteScreenSize = SKUtil_Vector_GetScreenSpace(parallaxBGs[i].size);

			CP_Settings_ImageMode(CP_POSITION_CORNER);
			CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST);
			CP_Image_Draw(parallaxBGs[i].sourceImage, thisSpriteScreenPos.x, thisSpriteScreenPos.y, thisSpriteScreenSize.x, thisSpriteScreenSize.y, parallaxBGs[i].alpha);
		}
	}
}
