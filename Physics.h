/*_______________________________________________________________________________
* file:       	Physics.h
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions calculate and resolve collisions.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdbool.h>
#include <cprocessing.h>
#include "Types.h"

CP_Vector GetRayNormal(CP_Vector contactNear, CP_Vector contactFar, CP_Vector rayDirection);

bool IsCollidingPointvsAABB(CP_Vector point, CP_Vector pos, CP_Vector size);
bool IsCollidingRayvsAABB(CP_Vector rayOrigin, CP_Vector rayDirection, GameObject gameObj, CP_Vector* contactPoint, CP_Vector* contactNormal, float* contactTime);
bool IsCollidingAABBvsAABB(GameObject gameObjA, GameObject gameObjB, CP_Vector* contactPoint, CP_Vector* contactNormal, float* contactTime);
bool IsCollidingCirclevsAABB(CP_Vector circleCentrePoint, float circleRadius, GameObject gameObj);
bool IsCollidingCirclevsCircle(CP_Vector centreA, float radiusA, CP_Vector centreB, float radiusB);

void ApplyForce(GameObject* gameObj, CP_Vector force);
void ApplyGravityToLayer(GameObject* layer, int utilisedSize);

void Bounce(GameObject* gameObj);

void ResolveCollisionsInLayer(GameObject* layer, int utilisedSize);
void ResolveCollisionsInScene(GameObject* player, SceneLayers* layers);
