/*_______________________________________________________________________________
* file:       	Physics.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions calculate and resolve collisions.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <math.h>
#include "Physics.h"
#include "SKUtil.h"
#include "GameObject.h"
#include "TrapSystem.h"
#include <stdio.h>
#include <string.h>

const float gravity = 9.81f;
const float accelSpeed = 100.0f;
const float decelSpeed = 8.0f;
const float epsilonBounce = 1.0f;

// Returns a normal of a ray casted onto an AABB
CP_Vector GetRayNormal(CP_Vector contactNear, CP_Vector contactFar, CP_Vector rayDirection)
{
	if (contactNear.x > contactNear.y)
	{
		if (rayDirection.x < 0)
			return (CP_Vector){1, 0};

		return (CP_Vector){-1, 0};
	}
	else if (contactNear.x < contactNear.y)
	{
		if (rayDirection.y < 0)
			return (CP_Vector){0, 1};

		return (CP_Vector){0, -1};
	}

	return (CP_Vector){0, 0};
}

// Returns a boolean value if a point is within the bounds of an AABB
bool IsCollidingPointvsAABB(CP_Vector point, CP_Vector pos, CP_Vector size)
{
	bool intersectTopLeft = (point.x >= pos.x && point.y >= pos.y);
	bool intersectBottomRight = (point.x < pos.x + size.x && point.y < pos.y + size.y);

	return (intersectTopLeft && intersectBottomRight);
}

// Returns a boolean value if a ray is intersecting with an AABB
bool IsCollidingRayvsAABB(CP_Vector rayOrigin, CP_Vector rayDirection, GameObject gameObj, CP_Vector *contactPoint, CP_Vector *contactNormal, float *contactTime)
{
	// getting the 2 intersection points, near and far (from the origin of the ray)
	CP_Vector contactNear = CP_Vector_Subtract(gameObj.position, rayOrigin);
	CP_Vector contactFar = CP_Vector_Subtract(CP_Vector_Add(gameObj.position, gameObj.size), rayOrigin);

	contactNear = SKUtil_Vector_Divide(contactNear, rayDirection);
	contactFar = SKUtil_Vector_Divide(contactFar, rayDirection);

	// if the close is actually far, and vice versa, then swap them
	if (contactNear.x > contactFar.x)
	{
		SKUtil_SwapFloat(&contactNear.x, &contactFar.x);
	}
	if (contactNear.y > contactFar.y)
	{
		SKUtil_SwapFloat(&contactNear.y, &contactFar.y);
	}

	// if the points dont match a collision, return false (Reject values caused by rays that are parallel to axis vectors)
	if (contactNear.x > contactFar.y || contactNear.y > contactFar.x)
	{
		return false;
	}

	*contactTime = max(contactNear.x, contactNear.y);
	float t_hit_far = min(contactFar.x, contactFar.y);

	if (t_hit_far < 0)
		return false;

	*contactPoint = CP_Vector_Add(rayOrigin, CP_Vector_Scale(rayDirection, *contactTime)); // first intersection
	*contactNormal = GetRayNormal(contactNear, contactFar, rayDirection);

	return (*contactTime <= 1.0f);
}

// Returns a boolean value if an AABB is intersecting with another AABB
bool IsCollidingAABBvsAABB(GameObject gameObjA, GameObject gameObjB, CP_Vector *contactPoint, CP_Vector *contactNormal, float *contactTime)
{
	GameObject expandedB = gameObjB;
	expandedB.size = CP_Vector_Add(expandedB.size, gameObjA.size);

	CP_Vector maxA = CP_Vector_Add(gameObjA.position, gameObjA.size);
	CP_Vector velocityInAFrame = CP_Vector_Scale(gameObjA.velocity, CP_System_GetDt());

	if (IsCollidingRayvsAABB(maxA, velocityInAFrame, expandedB, contactPoint, contactNormal, contactTime))
	{
		if (*contactTime <= 1.0f)
			return true;
	}

	return false;
}

// Returns a boolean value if circle is intersecting with an AABB
bool IsCollidingCirclevsAABB(CP_Vector circleCentrePoint, float circleRadius, GameObject gameObj)
{
	CP_Vector normal = {max(gameObj.position.x, min(gameObj.position.x, circleCentrePoint.x)), max(gameObj.position.y, min(gameObj.position.y, circleCentrePoint.y))};
	return (CP_Vector_Length(normal) < circleRadius);
}

// Returns a boolean value if a circle is intersecting with another circle
bool IsCollidingCirclevsCircle(CP_Vector centreA, float radiusA, CP_Vector centreB, float radiusB)
{
	return CP_Vector_Length(CP_Vector_Subtract(centreA, centreB)) < radiusA + radiusB;
}

// Negate the velocity of a gameobject with a loss of energy
void Bounce(GameObject *gameObj)
{
	float absVel = fabsf(gameObj->velocity.y);

	if (absVel < epsilonBounce) // No more bouncing if it's insignificant
	{
		gameObj->velocity.y = 0;
	}
	else
	{
		gameObj->velocity.y *= -gameObj->bounciness;
	}
}

// Applies a force to a gameobject
void ApplyForce(GameObject *gameObj, CP_Vector force)
{
	force.x *= CP_System_GetDt() * accelSpeed;
	CP_Vector scaledForce = CP_Vector_Scale(force, CP_System_GetDt());

	CP_Vector counterVelocity = CP_Vector_Subtract(gameObj->velocity, CP_Vector_Zero());
	counterVelocity = CP_Vector_Scale(counterVelocity, CP_System_GetDt() * decelSpeed);
	counterVelocity.y = 0;

	gameObj->acceleration = CP_Vector_Subtract(scaledForce, counterVelocity);
	gameObj->velocity = CP_Vector_Add(gameObj->velocity, gameObj->acceleration);
	gameObj->position = CP_Vector_Add(gameObj->position, gameObj->velocity);
}

// Applies a downwards force to a gameobject (aka gravity)
void ApplyGravity(GameObject *gameObj)
{
	CP_Vector gravityDirection = CP_Vector_Zero();
	gravityDirection.y = gravity * accelSpeed * gameObj->gravity * CP_System_GetDt();

	ApplyForce(gameObj, gravityDirection);
}

// Applies gravity to the entire layer
void ApplyGravityToLayer(GameObject *layer, int utilisedSize)
{
	for (int i = 0; i < utilisedSize; ++i)
	{
		if (layer[i].gravity)
		{
			ApplyGravity(&layer[i]);
		}
	}
}

// Resolves an AABB vs AABB collision
void ResolveAABBvsAABB(GameObject *gameObjA, GameObject *gameObjB)
{
	if (gameObjA->collider.isTrigger || gameObjB->collider.isTrigger)
		return;

	CP_Vector contactPoint;
	CP_Vector contactNormal;

	float contactTime = 0.0f;

	if (IsCollidingAABBvsAABB(*gameObjA, *gameObjB, &contactPoint, &contactNormal, &contactTime))
	{
		CP_Vector resolutionVector = (CP_Vector){
			contactNormal.x * fabsf(gameObjA->velocity.x * CP_System_GetDt()) * (1.0f - contactTime),
			contactNormal.y * fabsf(gameObjA->velocity.y * CP_System_GetDt()) * (1.0f - contactTime)};

		if (fabsf(resolutionVector.x) != 0 && !_isnanf(resolutionVector.x)) // plaster fix
		{
			gameObjA->position.x += resolutionVector.x;
		}

		if (fabsf(resolutionVector.y) != 0 && !_isnanf(resolutionVector.y)) // plaster fix
		{
			gameObjA->position.y += resolutionVector.y;
			Bounce(gameObjA);
		}
	}
}

// Resolve all AABB vs AABB collisions in the entire layer
void ResolveCollisionsInLayer(GameObject *layer, int utilisedSize)
{
	CP_Vector contactPoint;
	CP_Vector contactNormal;
	float contactTime;

	bool isColliding = false;
	bool isPlayerColliding = false;

	GameObject *player = &layer[0];

	for (int i = 1; i < utilisedSize; ++i)
	{
		switch (layer[i].collider.type)
		{
		case COLLIDERTYPE_NONE:
			isColliding = false;
			break;

		case COLLIDERTYPE_AABB:
			isColliding = IsCollidingAABBvsAABB(*player, layer[i], &contactPoint, &contactNormal, &contactTime);

			if (isColliding)
			{
				ResolveAABBvsAABB(player, &layer[i]);
			}
			break;
		}

		if (isColliding)
		{
			if (!isPlayerColliding)
				isPlayerColliding = true;
		}

		layer[i].collider.isColliding = isColliding;
	}

	player->collider.isColliding = isPlayerColliding;
}

void ResolveCollisions_PlayerWithLayer(GameObject *player, GameObject *layer, int utilisedSize, bool *pCollision)
{
	CP_Vector contactPoint = CP_Vector_Zero();
	CP_Vector contactNormal = CP_Vector_Zero();
	float contactTime = 0.0f;

	bool isColliding = false;
	*pCollision = false;

	for (int i = 0; i < utilisedSize; ++i)
	{
		if (layer[i].isColliderEnabled)
		{
			switch (layer[i].collider.type)
			{
			case COLLIDERTYPE_NONE:
				isColliding = false;
				break;

			case COLLIDERTYPE_AABB:
				if (!(SKUtil_String_CompareStrings(layer[i].name, player->name, 10)))
				{
					isColliding = IsCollidingAABBvsAABB(*player, layer[i], &contactPoint, &contactNormal, &contactTime);
				}

				if (isColliding)
				{
					ResolveAABBvsAABB(player, &layer[i]);
				}
				break;
			}

			if (isColliding)
			{
				if (!*pCollision)
				{
					*pCollision = true;
					player->collisionNormal = contactNormal;
				}

				// SPEED trap
				if (strcmp(layer[i].name, "speedTrap") == 0)
				{
					AffectSpeed(&layer[i]);
				}
				// TIME trap
				if (strcmp(layer[i].name, "timeTrap") == 0)
				{
					AffectTime(&layer[i]);
				}
			}

			layer[i].collider.isColliding = isColliding;
		}
	}
}

// Resolves all AABB vs AABB collisions in the entire scene
void ResolveCollisionsInScene(GameObject *player, SceneLayers *layers)
{
	bool staticColl = false;
	bool darkColl = false;
	bool lightColl = false;

	ResolveCollisions_PlayerWithLayer(player, layers->staticLevelObjects, layers->staticLOSize, &staticColl);
	ResolveCollisions_PlayerWithLayer(player, layers->darkLevelObjects, layers->darkLOSize, &darkColl);
	ResolveCollisions_PlayerWithLayer(player, layers->lightLevelObjects, layers->lightLOSize, &lightColl);

	if (staticColl || darkColl || lightColl)
	{
		player->collider.isColliding = true;
	}
	else
	{
		player->collider.isColliding = false;
	}
}
