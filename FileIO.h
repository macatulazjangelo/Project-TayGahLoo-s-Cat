/*_______________________________________________________________________________
* file:       	FileIO.h
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to read and write data packets
                to a file.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <stdbool.h>
#include <cprocessing.h>
#include <stdio.h>
#include "Types.h"

typedef struct _LevelDataPacket
{
    LEVEL_TITLE current_level;
    
    int unlockedFlashlight;
    int unlocked_level_data;

    float levelOneTiming;
    float levelTwoTiming;
    float levelThreeTiming;
    float levelFourTiming;

} LevelDataPacket;

LevelDataPacket G_DATA_SAVE;

void FileIO_CreateDataPacket(LevelDataPacket *inPacket);
void FileIO_SaveDataPacket(LevelDataPacket inPacket, FILE *inOutputStream);
void FileIO_ReadDataPacket(LevelDataPacket *inPacket, FILE *inInputStream);