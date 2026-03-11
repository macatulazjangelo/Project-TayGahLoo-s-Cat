/*_______________________________________________________________________________
* file:       	Audio.h
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains functions to load and play audio assets.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#pragma once
#include <cprocessing.h>

#define VOLUME_MODIFIER_MUSIC 0.33f

enum SoundType
{
    SOUNDTYPE_SFX = CP_SOUND_GROUP_SFX,
    SOUNDTYPE_MUSIC = CP_SOUND_GROUP_MUSIC
};

// Music
CP_Sound G_BGM_MENU;
CP_Sound G_BGM_GAME;

// Game SFX
CP_Sound G_SFX_DEATH;
CP_Sound G_SFX_JUMP;
CP_Sound G_SFX_RESPAWN;
CP_Sound G_SFX_SWITCH;
CP_Sound G_SFX_FLASHSWITCH;
CP_Sound G_SFX_MOUSETRAP;
CP_Sound G_SFX_TIMETRAP;
CP_Sound G_SFX_WIN;
CP_Sound G_SFX_CHECKPOINT;
CP_Sound G_SFX_COUNTDOWN;
CP_Sound G_SFX_FLASHPICKUP;

// UI SFX
CP_Sound G_SFX_UI_DELETEDATA;
CP_Sound G_SFX_UI_MOUSEENTERED;
CP_Sound G_SFX_UI_MUTE;
CP_Sound G_SFX_UI_PLAY;
CP_Sound G_SFX_UI_PLAY2;
CP_Sound G_SFX_UI_UNMUTE;
CP_Sound G_SFX_UI_CLICK;
CP_Sound G_SFX_UI_PAUSE;

void Start_Audio(void);
void Exit_Audio(void);

void PlaySound(CP_Sound sound, enum SoundType soundType);