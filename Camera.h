/*_______________________________________________________________________________
* file:       	Camera.h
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
#include <cprocessing.h>
#include <stdbool.h>
#include "Types.h"

enum CameraShakeProfile
{
    CAMERA_SHAKE_STRONG,
    CAMERA_SHAKE_MEDIUM,
    CAMERA_SHAKE_WEAK
};

typedef struct _CameraShake
{
    float shakeMagnitudeMax;
    float shakeDurationMax;
    float shakeRecoverySpeed;

    float shakeDuration;
    float shakeMagnitude;
} CameraShake;

typedef struct _Camera
{
    CP_Vector position;
    CP_Vector offset;

    CP_Vector clampX;
    CP_Vector clampY;

    bool enabled;
    float lerpSpeed;

    CameraShake shake;
} Camera;

typedef struct _ParallaxBG
{
    CP_Vector position;
    CP_Vector size;
    CP_Vector parallaxFactor;

    CP_Image sourceImage;
    int alpha;

    float originX;
} ParallaxBG;

// Camera initialisation
void InitialiseCamera(Camera *cam);

// Coordinate conversions
CP_Vector GetOffset(CP_Vector pos1, CP_Vector pos2);
CP_Vector GetCameraPosition(Camera cam, CP_Vector worldPosition);

// Smooth scrolling
void LerpCameraPlayer(Camera *cam, GameObject player);
void LerpCamera(Camera *cam, CP_Vector targetPos);

// Camera shake
void InitialiseCameraShake(CameraShake *shakeProfile);
void RecoverCameraShake(Camera *cam);
void ShakeCamera(Camera *cam);
void ShakeCameraOnce(Camera *cam, enum CameraShakeProfile shakeProfile);

// Parallax scrolling
void InitialiseParallaxBGs(void);
void DrawParallaxBGs(CP_Vector trackerPos);