/*_______________________________________________________________________________
* file:       	SKUtil.h
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains helper functions 

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <cprocessing.h>
#include <stdbool.h>
#include "Types.h"

void SKUtil_SwapFloat(float *x, float *y);
void SKUtil_PrintPlayerStats(GameObject player, bool enabled);

bool SKUtil_IsWithinScreenBounds(CP_Vector screenPos);
float SKUtil_GetAreaFormedByTwoPoints(CP_Vector nearPoint, CP_Vector farPoint);

CP_Vector SKUtil_Vector_ConvertWorldSpaceToImageSpace(CP_Vector pointToConvert, CP_Vector anchorPoint, CP_Vector imageSize, CP_Vector imagePixelStartPos, CP_Vector imageSizeInPixels);
CP_Vector SKUtil_Vector_GetScreenSpace(CP_Vector vecInWorldSpace);
CP_Vector SKUtil_Vector_GetWorldSpace(CP_Vector vecInScreenSpace);
CP_Vector SKUtil_Vector_GetUIPosition(GameObject gameObj);
CP_Vector SKUtil_Vector_Lerp(CP_Vector start, CP_Vector end, float lerpFactor);
CP_Vector SKUtil_Vector_Divide(CP_Vector a, CP_Vector b);
CP_Vector SKUtil_Vector_FastNormalise(CP_Vector vec);

char *SKUtil_String_ConvertFromFloat(float num, int precision);
char *SKUtil_String_ConvertFromInt(int num, int precision);
bool SKUtil_String_CompareStrings(char *string1, char *string2, int sizeOfString);
char *SKUtil_String_Concat(char *str1, char *str2);
void SKUtil_String_Randomise(char *string, int sizeOfString);

void SKUtil_UI_ButtonTrackGameObject(UIButton *button, GameObject refObj);
void SKUtil_UI_TextTrackGameObjectWithOffset(UIText *txt, GameObject refObj, CP_Vector offset);
void SKUtil_UI_AddAlphaClamped(float *alpha, float step);