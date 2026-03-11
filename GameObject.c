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
#include <stdio.h>
#include "GameObject.h"
#include "SKUtil.h"
#include "Camera.h"
#include "GameLogic.h"

// Initialize the game object
void InitialiseGameObject(GameObject *gameObj)
{
	SKUtil_String_Randomise(gameObj->name, 10);

	gameObj->size = CP_Vector_Zero();
	gameObj->position = CP_Vector_Zero();
	gameObj->velocity = CP_Vector_Zero();
	gameObj->acceleration = CP_Vector_Zero();

	gameObj->rotationAngle = 0.0f;
	gameObj->bounciness = 0.0f;
	gameObj->gravity = 0.0f;
	gameObj->alpha = 255;

	// Collider
	gameObj->collider.isColliding = false;
	gameObj->collider.isTrigger = false;
	gameObj->collider.type = COLLIDERTYPE_NONE;

	// Sprite
	gameObj->sprite.sourceImage = NULL;
	gameObj->sprite.sliceX = 1;
	gameObj->sprite.sliceY = 1;
	gameObj->sprite.flipX = false;
	gameObj->sprite.flipY = false;
	gameObj->sprite.animationSpeed = 1.0f;
	gameObj->sprite.isTileable = false;

	// Screen space position and size
	gameObj->screenPosition = CP_Vector_Zero();
	gameObj->screenSize = CP_Vector_Zero();

	gameObj->isAnchored = true;

	gameObj->isColliderEnabled = true;
	gameObj->isRenderEnabled = true;

	gameObj->isMoving = false;
	gameObj->max = 0.f;
	gameObj->min = 0.f;
	gameObj->platformSpeed = 0.f;

	//Elevator
	gameObj->isMovingUp = false;

	gameObj->maxUP = 0.f;
	gameObj->minUP = 0.f;
	gameObj->elevatorSpeed = 0.f;

	gameObj->sprite.animated = true;
	gameObj->sprite.spriteFrame = CP_Vector_Zero();

	gameObj->collisionNormal = CP_Vector_Zero();
}

// Get the vertices of the game object
void GetGameObjectVertexes(GameObject gameObj, CP_Vector *vertex1, CP_Vector *vertex2, CP_Vector *vertex3, CP_Vector *midpoint)
{
	CP_Vector v1 = CP_Vector_Scale(CP_Vector_MatrixMultiply(CP_Matrix_Rotate(gameObj.rotationAngle), (CP_Vector){1, 0}), gameObj.screenSize.x);
	CP_Vector v2 = CP_Vector_Scale(CP_Vector_MatrixMultiply(CP_Matrix_Rotate(90), CP_Vector_Normalize(v1)), gameObj.screenSize.y);
	CP_Vector v3 = CP_Vector_Add(v1, v2);

	*vertex1 = CP_Vector_Add(gameObj.screenPosition, v1);
	*vertex2 = CP_Vector_Add(gameObj.screenPosition, v2);
	*vertex3 = CP_Vector_Add(gameObj.screenPosition, v3);

	*midpoint = CP_Vector_Add(gameObj.screenPosition, CP_Vector_Scale(v3, 0.5f));
}

// Initialise roomba positions
void AssignValues(GameObject *gameObj, float boundary)
{
	//assign values once
	if (gameObj->max == 0.f)
	{
		gameObj->min = gameObj->position.x - boundary;
		gameObj->max = gameObj->position.x + boundary;
	}
}

// Update roomba position
void Travellator(GameObject *gameObj)
{
	if (G_GAME_PAUSED)
		return;

	bool isOutOfBounds = (gameObj->position.x > gameObj->max || gameObj->position.x < gameObj->min);

	if (isOutOfBounds)
	{
		gameObj->platformSpeed *= -1;
		gameObj->sprite.flipX = !(gameObj->sprite.flipX);
	}

	float step = gameObj->platformSpeed * CP_System_GetDt();
	gameObj->position.x += step;
}

// Initialise roomba positions
void AssignElevator(GameObject *gameObj, float boundaryUP)
{
	//assign values once
	if (gameObj->max == 0.f)
	{
		gameObj->min = gameObj->position.y; // -boundaryUP;
		gameObj->max = gameObj->position.y + boundaryUP;
	}
}

// Update roomba position
void Elevator(GameObject *gameObj)
{
	if (G_GAME_PAUSED)
		return;
		
	bool isOutOfBounds = (gameObj->position.y > gameObj->max || gameObj->position.y < gameObj->min);

	if (isOutOfBounds)
	{
		gameObj->elevatorSpeed *= -1;
	}

	float step = gameObj->elevatorSpeed * CP_System_GetDt();
	gameObj->position.y += step; 
}

// Draw a game object's spritesheet based on the camera offset
void DrawGameObject(GameObject *gameObj, Camera cam, float elapsedTime)
{
	if (!cam.enabled || gameObj->alpha == 0)
		return;

	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Settings_ImageFilterMode(CP_IMAGE_FILTER_NEAREST); // Scale pixel art with sharp edges

	if (gameObj->sprite.sourceImage == NULL) // Draw a rectangle if there's no source image
	{
		//CP_Graphics_DrawRectAdvanced(gameObj->screenPosition.x, gameObj->screenPosition.y, gameObj->screenSize.x, gameObj->screenSize.y, gameObj->rotationAngle, 0.0f);
	}
	else // There is a source image, draw the image
	{
		float offsetPosX = gameObj->screenPosition.x + gameObj->screenSize.x / 2.0f;
		float offsetPosY = gameObj->screenPosition.y + gameObj->screenSize.y / 2.0f;

		float imageDirX = gameObj->screenSize.x * ((gameObj->sprite.flipX) ? -1.0f : 1.0f);
		float imageDirY = gameObj->screenSize.y * ((gameObj->sprite.flipY) ? -1.0f : 1.0f);

		if (gameObj->sprite.sliceX > 1 || gameObj->sprite.sliceY > 1) // The source image is a SpriteSheet
		{
			if (gameObj->sprite.animated)
			{
				int scaledElapsedTime = (int)(elapsedTime * gameObj->sprite.animationSpeed);
				int colToDraw = scaledElapsedTime % gameObj->sprite.sliceX + 1;
				int rowToDraw = (scaledElapsedTime / gameObj->sprite.sliceX) % gameObj->sprite.sliceY + 1;

				DrawFrameFromSpriteSheet(gameObj->sprite.sourceImage, gameObj->sprite.sliceX, gameObj->sprite.sliceY, rowToDraw, colToDraw,
										 offsetPosX, offsetPosY, imageDirX, imageDirY, gameObj->alpha);
			}
			else
			{
				DrawFrameFromSpriteSheet(gameObj->sprite.sourceImage, gameObj->sprite.sliceX, gameObj->sprite.sliceY, (int)gameObj->sprite.spriteFrame.x, (int)gameObj->sprite.spriteFrame.y,
										 offsetPosX, offsetPosY, imageDirX, imageDirY, gameObj->alpha);
			}
		}
		else // There's only 1 slice to the entire image (1x1), not a SpriteSheet
		{
			CP_Image_DrawAdvanced(gameObj->sprite.sourceImage, offsetPosX, offsetPosY,
								  imageDirX, imageDirY, gameObj->alpha, gameObj->rotationAngle);
		}
	}

	//tile textures
	if (gameObj->sprite.isTileable == true)
	{
		TileTextures(gameObj);
	}
	//moving platforms
	if (gameObj->isMoving == true)
	{
		AssignValues(gameObj, gameObj->boundary);
		Travellator(gameObj);
	}

	if (gameObj->isMovingUp == true)
	{
		AssignElevator(gameObj, gameObj->boundaryUP);
		Elevator(gameObj);
	}
}

// Update the game object's screen space scalers
void UpdateGameObjectScreenSpace(GameObject *gameObj, Camera cam)
{
	if (!cam.enabled)
		return;

	CP_Vector camOffsetPos = GetCameraPosition(cam, gameObj->position);
	camOffsetPos = CP_Vector_Add(cam.offset, camOffsetPos);

	gameObj->screenSize = SKUtil_Vector_GetScreenSpace(gameObj->size);
	gameObj->screenPosition = SKUtil_Vector_GetScreenSpace(camOffsetPos);
}

// Draw an entire layer of game objects
void DrawLayer(GameObject *layer, Camera cam, int utilisedSize, float elapsedTime)
{
	for (int i = 0; i < utilisedSize; ++i)
	{
		UpdateGameObjectScreenSpace(&layer[i], cam);

		if (layer[i].isRenderEnabled)
		{
			DrawGameObject(&layer[i], cam, elapsedTime);
		}
	}
}

// Draw a specific frame of a spritesheet
void DrawFrameFromSpriteSheet(CP_Image img, int totalRows, int totalCols, int row, int col, float posx, float posy, float sizex, float sizey, int alpha)
{
	CP_Vector topLeft = GetTLSpritePosFromSS(img, totalRows, totalCols, row, col);
	CP_Vector btmRight = GetTLSpritePosFromSS(img, totalRows, totalCols, row + 1, col + 1);

	CP_Image_DrawSubImage(img, posx, posy, sizex, sizey, topLeft.x, topLeft.y, btmRight.x, btmRight.y, alpha);
}

// Return the top left position of a sprite in a spritesheet
CP_Vector GetTLSpritePosFromSS(CP_Image img, int totalRows, int totalCols, int row, int col)
{
	float sliceWidth = (float)CP_Image_GetWidth(img) / totalRows;
	float sliceHeight = (float)CP_Image_GetHeight(img) / totalCols;

	return (CP_Vector){((col - 1) * sliceWidth), ((row - 1) * sliceHeight)};
}

// Enable or disables a entire layer
void SetEnableForLayer(GameObject *layer, int utilisedSize, bool inEnabled)
{
	for (int i = 0; i < utilisedSize; ++i)
	{
		layer[i].isColliderEnabled = inEnabled;
		layer[i].isRenderEnabled = inEnabled;
	}
}

#pragma region Partial Sprite Drawing and Sprite Partial Masking
// Draw a partial sprite from a spritesheet
void CP_Image_DrawPartialImage(CP_Image img, int totalRows, int totalCols, int rowToDraw, int colToDraw, CP_Vector imgPos, CP_Vector imgSize, CP_Vector boundingAreaPos, CP_Vector boundingAreaSize, int alpha)
{
	CP_Settings_ImageMode(CP_POSITION_CORNER);

	CP_Vector areaTopLeft = (CP_Vector){boundingAreaPos.x - boundingAreaSize.x, boundingAreaPos.y - boundingAreaSize.y};
	CP_Vector areaBtmRight = (CP_Vector){boundingAreaPos.x + boundingAreaSize.x, boundingAreaPos.y + boundingAreaSize.y};

	//world space coordinates from which the img should be drawn
	float WorldDrawPointX = CP_Math_ClampFloat(areaTopLeft.x, imgPos.x, imgPos.x + imgSize.x);
	float WorldDrawPointY = CP_Math_ClampFloat(areaTopLeft.y, imgPos.y, imgPos.y + imgSize.y);
	CP_Vector WorldDrawPoint = (CP_Vector){WorldDrawPointX, WorldDrawPointY};

	//determine the intersecting width and height, clamped to the img
	float intersectingWidth = max(0, min(areaBtmRight.x, imgPos.x + imgSize.x) - max(areaTopLeft.x, imgPos.x));
	float intersectingHeight = max(0, min(areaBtmRight.y, imgPos.y + imgSize.y) - max(areaTopLeft.y, imgPos.y));

	CP_Vector imagePixelTopLeft;
	CP_Vector imagePixelBtmRight;

	if (img != NULL)
	{
		CP_Vector imagePixelSize;
		if (rowToDraw && colToDraw)
		{
			imagePixelTopLeft = GetTLSpritePosFromSS(img, totalRows, totalCols, rowToDraw, colToDraw);
			imagePixelBtmRight = GetTLSpritePosFromSS(img, totalRows, totalCols, rowToDraw + 1, colToDraw + 1);

			imagePixelSize = (CP_Vector){(imagePixelBtmRight.x - imagePixelTopLeft.x), (imagePixelBtmRight.y - imagePixelTopLeft.y)};
		}
		else
		{
			imagePixelTopLeft = CP_Vector_Zero();
			imagePixelSize = (CP_Vector){(float)CP_Image_GetWidth(img), (float)CP_Image_GetHeight(img)};
		}

		float imageIntersectingWidth = intersectingWidth * (imagePixelSize.x / imgSize.x);
		float imageIntersectingHeight = intersectingHeight * (imagePixelSize.y / imgSize.y);

		CP_Vector ImageDrawPoint = SKUtil_Vector_ConvertWorldSpaceToImageSpace(WorldDrawPoint, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
		CP_Vector EndDrawPoint = (CP_Vector){WorldDrawPoint.x + intersectingWidth, WorldDrawPoint.y + intersectingHeight};

		if (SKUtil_GetAreaFormedByTwoPoints(WorldDrawPoint, EndDrawPoint) > 0)
		{
			CP_Image_DrawSubImage(img, WorldDrawPoint.x, WorldDrawPoint.y, intersectingWidth, intersectingHeight, ImageDrawPoint.x, ImageDrawPoint.y, ImageDrawPoint.x + imageIntersectingWidth, ImageDrawPoint.y + imageIntersectingHeight, alpha);
		}
	}
	else
	{
		CP_Graphics_DrawRectAdvanced(WorldDrawPoint.x, WorldDrawPoint.y, intersectingWidth, intersectingHeight, 0, 0);
	}
}

// Hide a partical sprite from a spritesheet
void HidePartialImage(CP_Image img, int totalRows, int totalCols, int rowToDraw, int colToDraw, CP_Vector imgPos, CP_Vector imgSize, CP_Vector boundingAreaPos, CP_Vector boundingAreaSize, int alpha)
{
	CP_Settings_ImageMode(CP_POSITION_CORNER);

	CP_Vector boundingAreaTL = (CP_Vector){boundingAreaPos.x - boundingAreaSize.x, boundingAreaPos.y - boundingAreaSize.y};
	CP_Vector boundingAreaBR = (CP_Vector){boundingAreaPos.x + boundingAreaSize.x, boundingAreaPos.y + boundingAreaSize.y};
	CP_Vector imagePixelSize;

	CP_Vector imagePixelTopLeft;
	CP_Vector imagePixelBtmRight;

	if (rowToDraw && colToDraw)
	{
		imagePixelTopLeft = GetTLSpritePosFromSS(img, totalRows, totalCols, rowToDraw, colToDraw);
		imagePixelBtmRight = GetTLSpritePosFromSS(img, totalRows, totalCols, rowToDraw + 1, colToDraw + 1);

		imagePixelSize = (CP_Vector){(imagePixelBtmRight.x - imagePixelTopLeft.x), (imagePixelBtmRight.y - imagePixelTopLeft.y)};
	}
	else
	{
		imagePixelTopLeft = CP_Vector_Zero();
		imagePixelSize = (CP_Vector){(float)CP_Image_GetWidth(img), (float)CP_Image_GetHeight(img)};
	}

	CP_Vector imgBR = CP_Vector_Add(imgPos, imgSize);

#pragma region Corner Definitions
	//upper left corner draw box boundaries
	CP_Vector ulcWorldDrawPointStart = imgPos;
	CP_Vector ulcWorldDrawPointEnd = (CP_Vector){CP_Math_ClampFloat(boundingAreaTL.x, imgPos.x, imgBR.x), CP_Math_ClampFloat(boundingAreaTL.y, imgPos.y, imgBR.y)};

	//lower right corner draw box boundaries
	CP_Vector lrcWorldDrawPointStart = (CP_Vector){CP_Math_ClampFloat(boundingAreaBR.x, imgPos.x, imgBR.x), CP_Math_ClampFloat(boundingAreaBR.y, imgPos.y, imgBR.y)};
	CP_Vector lrcWorldDrawPointEnd = imgBR;

	//lower left corner
	CP_Vector llcWorldDrawPointStart = (CP_Vector){imgPos.x, CP_Math_ClampFloat(boundingAreaBR.y, imgPos.y, imgBR.y)};
	CP_Vector llcWorldDrawPointEnd = (CP_Vector){CP_Math_ClampFloat(boundingAreaTL.x, imgPos.x, imgBR.x), imgBR.y};

	//upper right corner
	CP_Vector urcWorldDrawPointStart = (CP_Vector){CP_Math_ClampFloat(boundingAreaBR.x, imgPos.x, imgBR.x), imgPos.y};
	CP_Vector urcWorldDrawPointEnd = (CP_Vector){imgBR.x, CP_Math_ClampFloat(boundingAreaTL.y, imgPos.y, imgBR.y)};
#pragma endregion

#pragma region Edge Definitions
	//top edge
	CP_Vector teWorldDrawPointStart = (CP_Vector){CP_Math_ClampFloat(boundingAreaTL.x, imgPos.x, imgBR.x), imgPos.y};
	CP_Vector teWorldDrawPointEnd = (CP_Vector){CP_Math_ClampFloat(boundingAreaBR.x, imgPos.x, imgBR.x), CP_Math_ClampFloat(boundingAreaTL.y, imgPos.y, imgBR.y)};

	//left edge
	CP_Vector leWorldDrawPointStart = (CP_Vector){imgPos.x, CP_Math_ClampFloat(boundingAreaTL.y, imgPos.y, imgBR.y)};
	CP_Vector leWorldDrawPointEnd = (CP_Vector){CP_Math_ClampFloat(boundingAreaTL.x, imgPos.x, imgBR.x), CP_Math_ClampFloat(boundingAreaBR.y, imgPos.y, imgBR.y)};

	//right edge
	CP_Vector reWorldDrawPointStart = (CP_Vector){CP_Math_ClampFloat(boundingAreaBR.x, imgPos.x, imgBR.x), CP_Math_ClampFloat(boundingAreaTL.y, imgPos.y, imgBR.y)};
	CP_Vector reWorldDrawPointEnd = (CP_Vector){imgBR.x, CP_Math_ClampFloat(boundingAreaBR.y, imgPos.y, imgBR.y)};

	//btm edge
	CP_Vector beWorldDrawPointStart = (CP_Vector){CP_Math_ClampFloat(boundingAreaTL.x, imgPos.x, imgBR.x), CP_Math_ClampFloat(boundingAreaBR.y, imgPos.y, imgBR.y)};
	CP_Vector beWorldDrawPointEnd = (CP_Vector){CP_Math_ClampFloat(boundingAreaBR.x, imgPos.x, imgBR.x), imgBR.y};
#pragma endregion

#pragma region Corner Square Drawing
	if (SKUtil_GetAreaFormedByTwoPoints(ulcWorldDrawPointStart, ulcWorldDrawPointEnd) > 0)
	{
		float width = ulcWorldDrawPointEnd.x - ulcWorldDrawPointStart.x;
		float height = ulcWorldDrawPointEnd.y - ulcWorldDrawPointStart.y;
		if (img != NULL)
		{
			CP_Vector ulcImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(ulcWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector ulcImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(ulcWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Image_DrawSubImage(img, ulcWorldDrawPointStart.x, ulcWorldDrawPointStart.y, width, height, ulcImageDrawPointStart.x, ulcImageDrawPointStart.y, ulcImageDrawPointEnd.x, ulcImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(ulcWorldDrawPointStart.x, ulcWorldDrawPointStart.y, width, height, 0, 0);
		}
	}

	if (SKUtil_GetAreaFormedByTwoPoints(lrcWorldDrawPointStart, lrcWorldDrawPointEnd) > 0)
	{
		float width = lrcWorldDrawPointEnd.x - lrcWorldDrawPointStart.x;
		float height = lrcWorldDrawPointEnd.y - lrcWorldDrawPointStart.y;

		if (img != NULL)
		{
			CP_Vector lrcImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(lrcWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector lrcImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(lrcWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);

			CP_Image_DrawSubImage(img, lrcWorldDrawPointStart.x, lrcWorldDrawPointStart.y, width, height, lrcImageDrawPointStart.x, lrcImageDrawPointStart.y, lrcImageDrawPointEnd.x, lrcImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(lrcWorldDrawPointStart.x, lrcWorldDrawPointStart.y, width, height, 0, 0);
		}
	}

	if (SKUtil_GetAreaFormedByTwoPoints(llcWorldDrawPointStart, llcWorldDrawPointEnd) > 0)
	{
		float width = llcWorldDrawPointEnd.x - llcWorldDrawPointStart.x;
		float height = llcWorldDrawPointEnd.y - llcWorldDrawPointStart.y;

		if (img != NULL)
		{
			CP_Vector llcImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(llcWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector llcImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(llcWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);

			CP_Image_DrawSubImage(img, llcWorldDrawPointStart.x, llcWorldDrawPointStart.y, width, height, llcImageDrawPointStart.x, llcImageDrawPointStart.y, llcImageDrawPointEnd.x, llcImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(llcWorldDrawPointStart.x, llcWorldDrawPointStart.y, width, height, 0, 0);
		}
	}

	if (SKUtil_GetAreaFormedByTwoPoints(urcWorldDrawPointStart, urcWorldDrawPointEnd) > 0)
	{
		float width = urcWorldDrawPointEnd.x - urcWorldDrawPointStart.x;
		float height = urcWorldDrawPointEnd.y - urcWorldDrawPointStart.y;

		if (img != NULL)
		{
			CP_Vector urcImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(urcWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector urcImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(urcWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);

			CP_Image_DrawSubImage(img, urcWorldDrawPointStart.x, urcWorldDrawPointStart.y, width, height, urcImageDrawPointStart.x, urcImageDrawPointStart.y, urcImageDrawPointEnd.x, urcImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(urcWorldDrawPointStart.x, urcWorldDrawPointStart.y, width, height, 0, 0);
		}
	}
#pragma endregion

#pragma region Edge Square Drawing
	if (SKUtil_GetAreaFormedByTwoPoints(teWorldDrawPointStart, teWorldDrawPointEnd) > 0)
	{
		float width = teWorldDrawPointEnd.x - teWorldDrawPointStart.x;
		float height = teWorldDrawPointEnd.y - teWorldDrawPointStart.y;
		if (img != NULL)
		{
			CP_Vector teImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(teWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector teImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(teWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Image_DrawSubImage(img, teWorldDrawPointStart.x, teWorldDrawPointStart.y, width, height, teImageDrawPointStart.x, teImageDrawPointStart.y, teImageDrawPointEnd.x, teImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(teWorldDrawPointStart.x, teWorldDrawPointStart.y, width, height, 0, 0);
		}
	}

	if (SKUtil_GetAreaFormedByTwoPoints(leWorldDrawPointStart, leWorldDrawPointEnd) > 0)
	{
		float width = leWorldDrawPointEnd.x - leWorldDrawPointStart.x;
		float height = leWorldDrawPointEnd.y - leWorldDrawPointStart.y;

		if (img != NULL)
		{
			CP_Vector leImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(leWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector leImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(leWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);

			CP_Image_DrawSubImage(img, leWorldDrawPointStart.x, leWorldDrawPointStart.y, width, height, leImageDrawPointStart.x, leImageDrawPointStart.y, leImageDrawPointEnd.x, leImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(leWorldDrawPointStart.x, leWorldDrawPointStart.y, width, height, 0, 0);
		}
	}

	if (SKUtil_GetAreaFormedByTwoPoints(reWorldDrawPointStart, reWorldDrawPointEnd) > 0)
	{
		float width = reWorldDrawPointEnd.x - reWorldDrawPointStart.x;
		float height = reWorldDrawPointEnd.y - reWorldDrawPointStart.y;

		if (img != NULL)
		{
			CP_Vector reImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(reWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector reImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(reWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);

			CP_Image_DrawSubImage(img, reWorldDrawPointStart.x, reWorldDrawPointStart.y, width, height, reImageDrawPointStart.x, reImageDrawPointStart.y, reImageDrawPointEnd.x, reImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(reWorldDrawPointStart.x, reWorldDrawPointStart.y, width, height, 0, 0);
		}
	}

	if (SKUtil_GetAreaFormedByTwoPoints(beWorldDrawPointStart, beWorldDrawPointEnd) > 0)
	{
		float width = beWorldDrawPointEnd.x - beWorldDrawPointStart.x;
		float height = beWorldDrawPointEnd.y - beWorldDrawPointStart.y;

		if (img != NULL)
		{
			CP_Vector beImageDrawPointStart = SKUtil_Vector_ConvertWorldSpaceToImageSpace(beWorldDrawPointStart, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);
			CP_Vector beImageDrawPointEnd = SKUtil_Vector_ConvertWorldSpaceToImageSpace(beWorldDrawPointEnd, imgPos, imgSize, imagePixelTopLeft, imagePixelSize);

			CP_Image_DrawSubImage(img, beWorldDrawPointStart.x, beWorldDrawPointStart.y, width, height, beImageDrawPointStart.x, beImageDrawPointStart.y, beImageDrawPointEnd.x, beImageDrawPointEnd.y, alpha);
		}
		else
		{
			CP_Graphics_DrawRectAdvanced(beWorldDrawPointStart.x, beWorldDrawPointStart.y, width, height, 0, 0);
		}
	}
#pragma endregion
}

// Draw a partial layer
void DrawPartialLayer(GameObject *layer, Camera cam, int utilisedSize, float elapsedTime, CP_Vector bbPos, CP_Vector bbSize, bool shouldHide)
{
	for (int i = 0; i < utilisedSize; ++i)
	{
		UpdateGameObjectScreenSpace(&layer[i], cam);

		if (layer[i].isRenderEnabled)
		{
			if (shouldHide)
			{
				if (!layer[i].sprite.animated && layer[i].sprite.spriteFrame.x != 0)
				{
					HidePartialImage(layer[i].sprite.sourceImage, layer[i].sprite.sliceX, layer[i].sprite.sliceY,
									 (int)layer[i].sprite.spriteFrame.x, (int)layer[i].sprite.spriteFrame.y, layer[i].screenPosition, layer[i].screenSize, bbPos, bbSize, 255);
				}
				else
				{
					HidePartialImage(layer[i].sprite.sourceImage, 0, 0, 0, 0, layer[i].screenPosition, layer[i].screenSize, bbPos, bbSize, 255);
				}
			}
			else
			{
				if (!layer[i].sprite.animated && layer[i].sprite.spriteFrame.x != 0)
				{
					CP_Image_DrawPartialImage(layer[i].sprite.sourceImage, layer[i].sprite.sliceX, layer[i].sprite.sliceY,
											  (int)layer[i].sprite.spriteFrame.x, (int)layer[i].sprite.spriteFrame.y, layer[i].screenPosition, layer[i].screenSize, bbPos, bbSize, 255);
				}
				else
				{
					CP_Image_DrawPartialImage(layer[i].sprite.sourceImage, 0, 0, 0, 0, layer[i].screenPosition, layer[i].screenSize, bbPos, bbSize, 255);
				}
			}
		}
	}
}
#pragma endregion