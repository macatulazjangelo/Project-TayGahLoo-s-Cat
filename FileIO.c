/*_______________________________________________________________________________
* file:       	FileIO.c
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to read and write data packets
                to a file.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#include "FileIO.h"

#define FORMAT "Ul: %d 1t: %f 2t: %f 3t: %f 4t: %f\n"

// Initialisation of a data packet
void FileIO_CreateDataPacket(LevelDataPacket *inPacket)
{
    inPacket->unlockedFlashlight = false;
    inPacket->unlocked_level_data = 0;
    inPacket->current_level = 0;
    inPacket->levelOneTiming = 0.0f;
    inPacket->levelTwoTiming = 0.0f;
    inPacket->levelThreeTiming = 0.0f;
    inPacket->levelFourTiming = 0.0f;
}

// Reads the data packet and saves it to a file
void FileIO_SaveDataPacket(LevelDataPacket inPacket, FILE *inOutputStream)
{
    char output_buffer[256];
    errno_t err = fopen_s(&inOutputStream, "saveData.txt", "w");

    if (err == 0)
    {
        sprintf_s(output_buffer, 256, FORMAT, inPacket.unlocked_level_data, inPacket.levelOneTiming, inPacket.levelTwoTiming, inPacket.levelThreeTiming, inPacket.levelFourTiming);

        if (inOutputStream != 0)
        {
            fwrite(output_buffer, sizeof(char), strlen(output_buffer), inOutputStream);
            fclose(inOutputStream);
        }
        else
        {
            printf("The output stream was invalid\n");
        }
    }
    else
    {
        printf("The file to write to was not opened\n");
    }
}

// Reads the data packet from a file
void FileIO_ReadDataPacket(LevelDataPacket *inPacket, FILE *inInputStream)
{
    char input_buffer[256];
    errno_t err = fopen_s(&inInputStream, "saveData.txt", "r");

    if (err == 0)
    {
        if (inInputStream != 0)
        {
            if (fgets(input_buffer, 256, inInputStream) == NULL)
            {
                printf("Unable to read file! No data found!\n");
            }
            else
            {
                sscanf_s(input_buffer, FORMAT, &inPacket->unlocked_level_data, &inPacket->levelOneTiming, &inPacket->levelTwoTiming, &inPacket->levelThreeTiming, &inPacket->levelFourTiming);
            }
            fclose(inInputStream);
        }
        else
        {
            printf("The input stream was invalid\n");
        }
    }
    else
    {
        printf("The file to read was not opened! Creating blank file\n");
        FileIO_CreateDataPacket(inPacket);
        FileIO_SaveDataPacket(*inPacket, inInputStream);
    }
}