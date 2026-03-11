/*_______________________________________________________________________________
* file:       	GameObject.c
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to initialise, update, modify
				and draw game objects.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdbool.h>
#include <cprocessing.h>
#include "Types.h"
#include "Camera.h"

void InitialiseGameObject(GameObject* gameObj);
void DrawGameObject(GameObject* gameObj, Camera cam, float elapsedTime);
void DrawLayer(GameObject* layer, Camera cam,  int utilisedSize, float elapsedTime);
void GetGameObjectVertexes(GameObject gameObj, CP_Vector* vertex1, CP_Vector* vertex2, CP_Vector* vertex3, CP_Vector* midpoint);
void UpdateGameObjectScreenSpace(GameObject *gameObj, Camera cam);

void DrawFrameFromSpriteSheet(CP_Image img, int totalRows, int totalCols, int row, int col, float posx, float posy, float sizex, float sizey, int alpha);
CP_Vector GetTLSpritePosFromSS(CP_Image img, int totalRows, int totalCols, int row, int col);

void SetEnableForLayer(GameObject* layer, int utilisedSize, bool inEnabled);
void DrawPartialLayer(GameObject* layer, Camera cam, int utilisedSize, float elapsedTime, CP_Vector bbPos, CP_Vector bbSize, bool shouldHide);
void HidePartialImage(CP_Image img, int totalRows, int totalCols, int rowToDraw, int colToDraw, CP_Vector imgPos, CP_Vector imgSize, CP_Vector boundingAreaPos, CP_Vector boundingAreaSize, int alpha);
void TileTextures(GameObject *gameObj);
