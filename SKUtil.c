/*_______________________________________________________________________________
* file:       	SKUtil.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains helper functions 

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "SKUtil.h"
#include "Physics.h"

// Swap the value between 2 floats
void SKUtil_SwapFloat(float *x, float *y)
{
	float temp = *x;
	*x = *y;
	*y = temp;
}

// Prints out the player's position, velocity, acceleration and collision status
void SKUtil_PrintPlayerStats(GameObject player, bool enabled)
{
	if (enabled)
	{
		printf("Position: %9.4f x %9.4f || Vel: %9.4f x %-9.4f || Accel: %9.4f x %-9.4f || [%s]\n",
			   player.position.x, player.position.y,
			   player.velocity.x, player.velocity.y,
			   player.acceleration.x, player.acceleration.y,
			   player.collider.isColliding ? "COLLIDING" : "X");
	}
}

// Returns a boolean value that indicates whether a position is within screen bounds
bool SKUtil_IsWithinScreenBounds(CP_Vector screenPos)
{
	float buffer = 10.0f;
	return (screenPos.x > (0 - buffer) && screenPos.y > (0 - buffer)) && (screenPos.x < (CP_System_GetDisplayWidth() + buffer) && screenPos.y < (CP_System_GetDisplayHeight() + buffer));
}

// Returns the area formed by two points
float SKUtil_GetAreaFormedByTwoPoints(CP_Vector nearPoint, CP_Vector farPoint)
{
	float width = farPoint.x - nearPoint.x;
	float height = farPoint.y - nearPoint.y;
	return width * height;
}

// Returns the screen space of an vector
CP_Vector SKUtil_Vector_GetScreenSpace(CP_Vector vecInWorldSpace)
{
	float ratioX = (float)CP_System_GetWindowWidth() / G_RESOLUTION_H;
	float ratioY = (float)CP_System_GetWindowHeight() / G_RESOLUTION_V;

	return (CP_Vector){vecInWorldSpace.x * ratioX, vecInWorldSpace.y * ratioY};
}

// Returns the world space of an vector
CP_Vector SKUtil_Vector_GetWorldSpace(CP_Vector vecInScreenSpace)
{
	float ratioX = G_RESOLUTION_H / (float)CP_System_GetWindowWidth();
	float ratioY = G_RESOLUTION_V / (float)CP_System_GetWindowHeight();

	return (CP_Vector){vecInScreenSpace.x * ratioX, vecInScreenSpace.y * ratioY};
}

// Returns the UI's position in world space
CP_Vector SKUtil_Vector_GetUIPosition(GameObject gameObj)
{
	CP_Vector uiPos = gameObj.screenPosition;
	uiPos = SKUtil_Vector_GetWorldSpace(gameObj.screenPosition);
	uiPos = CP_Vector_Add(uiPos, (CP_Vector){gameObj.size.x / 2, gameObj.size.y / 2});

	return uiPos;
}

// Linearly interpolates between 2 vectors with a given lerp factor
CP_Vector SKUtil_Vector_Lerp(CP_Vector start, CP_Vector end, float lerpFactor)
{
	CP_Vector lerpedVector = start;

	lerpedVector.x = CP_Math_LerpFloat(lerpedVector.x, end.x, lerpFactor);
	lerpedVector.y = CP_Math_LerpFloat(lerpedVector.y, end.y, lerpFactor);

	return lerpedVector;
}

// Divides the elements in the vectors
CP_Vector SKUtil_Vector_Divide(CP_Vector a, CP_Vector b)
{
	return (CP_Vector){a.x / b.x, a.y / b.y};
}

// Converts a float to a string
char *SKUtil_String_ConvertFromFloat(float num, int precision)
{
	char *buffer = NULL;
	size_t size = snprintf(NULL, 0, "%.*f", precision, num);
	buffer = (char *)malloc(size + 1);
	snprintf(buffer, size + 1, "%.*f", precision, num);

	return buffer;
}

// Converts an integer to a string
char *SKUtil_String_ConvertFromInt(int num, int precision)
{
	char *buffer = NULL;
	size_t size = snprintf(NULL, 0, "%.*d", precision, num);
	buffer = (char *)malloc(size + 1);
	snprintf(buffer, size + 1, "%.*d", precision, num);

	return buffer;
}

// A three way comparison between 2 strings
bool SKUtil_String_CompareStrings(char *string1, char *string2, int sizeOfString)
{
	while (sizeOfString--)
	{
		if (*string1 != *string2)
		{
			return false;
		}
		string1++;
		string2++;
	}

	return true;
}

// Concatenates two strings
char *SKUtil_String_Concat(char *str1, char *str2)
{
	size_t sizeOfNewStr = strlen(str1) + strlen(str2) + 1;
	char *newStr = (char *)malloc(sizeOfNewStr);

	strcpy_s(newStr, sizeOfNewStr, str1);
	strcat_s(newStr, sizeOfNewStr, str2);

	return newStr;
}

// Returns a randomised string of size 'sizeOfString'
void SKUtil_String_Randomise(char *string, int sizeOfString)
{
	while (sizeOfString--)
	{
		string[sizeOfString] = (char)CP_Random_RangeInt(32, 126);
	}
	string[sizeOfString - 1] = '\0';
}

// Converts the vector from world space to image space
CP_Vector SKUtil_Vector_ConvertWorldSpaceToImageSpace(CP_Vector pointToConvert, CP_Vector anchorPoint, CP_Vector imageSize, CP_Vector imagePixelStartPos, CP_Vector imageSizeInPixels)
{
	CP_Matrix transform = CP_Matrix_Inverse(CP_Matrix_Scale(imageSize));
	CP_Vector vectorInWorldSpace = CP_Vector_Subtract(pointToConvert, anchorPoint);
	CP_Vector unscaledDrawPoint = CP_Vector_MatrixMultiply(transform, vectorInWorldSpace);
	CP_Vector drawPoint = (CP_Vector){(unscaledDrawPoint.x * imageSizeInPixels.x), (unscaledDrawPoint.y * imageSizeInPixels.y)};

	return CP_Vector_Add(drawPoint, imagePixelStartPos);
}

// Update the UI position to track a game object
void SKUtil_UI_ButtonTrackGameObject(UIButton *button, GameObject refObj)
{
	button->transform.position = SKUtil_Vector_GetUIPosition(refObj);
	UpdateUIText(&button->text, SKUtil_Vector_GetWorldSpace(button->transform.screenPosition));
}

// Update the UI position to track a game object with an offset
void SKUtil_UI_TextTrackGameObjectWithOffset(UIText *txt, GameObject refObj, CP_Vector offset)
{
	CP_Vector objPos = SKUtil_Vector_GetUIPosition(refObj);
	CP_Vector offsetScreenSpace = SKUtil_Vector_GetScreenSpace(offset);

	UpdateUIText(txt, CP_Vector_Add(objPos, offsetScreenSpace));
}

// Addition of alpha values that are clamped between 0 and 255
void SKUtil_UI_AddAlphaClamped(float *alpha, float step)
{
	*alpha += step;
	*alpha = CP_Math_ClampFloat(*alpha, 0.0f, 255.0f);
}

// Quick inverse square root
float QInvSqrt(float number)
{
	const float x2 = number * 0.5F;
	const float threehalfs = 1.5F;

	union
	{
		float f;
		uint32_t i;
	} conv = {.f = number};
	conv.i = 0x5f3759df - (conv.i >> 1);
	conv.f *= threehalfs - (x2 * conv.f * conv.f);
	return conv.f;
}

// Normalise a vector (but it's way faster!)
CP_Vector SKUtil_Vector_FastNormalise(CP_Vector vec)
{
	float magnitudeSqr = (vec.x * vec.x) + (vec.y * vec.y);
	float inversedSqrRt = QInvSqrt(magnitudeSqr);
	return (CP_Vector){vec.x * inversedSqrRt, vec.y * inversedSqrRt};
}