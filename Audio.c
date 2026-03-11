/*_______________________________________________________________________________
* file:       	Audio.c
* author:     	Yin Shengkai (y.shengkai@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains functions to load and play audio assets.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#include <stdio.h>
#include <stdbool.h>
#include "Audio.h"

// Load audio assets into the game
void Start_Audio(void)
{
	G_BGM_MENU = CP_Sound_LoadMusic("./Assets/Audio/BGM_Menu.wav");
	G_BGM_GAME = CP_Sound_LoadMusic("./Assets/Audio/BGM_Game.wav");

	G_SFX_DEATH = CP_Sound_Load("./Assets/Audio/SFX_Death.wav");
	G_SFX_JUMP = CP_Sound_Load("./Assets/Audio/SFX_Jump.wav");
	G_SFX_RESPAWN = CP_Sound_Load("./Assets/Audio/SFX_Respawn.wav");
	G_SFX_SWITCH = CP_Sound_Load("./Assets/Audio/SFX_Switch.wav");
	G_SFX_FLASHSWITCH = CP_Sound_Load("./Assets/Audio/SFX_FlashSwitch.wav");
	G_SFX_FLASHPICKUP = CP_Sound_Load("./Assets/Audio/SFX_FlashPickup.wav");
	G_SFX_MOUSETRAP = CP_Sound_Load("./Assets/Audio/SFX_MouseTrap.wav");
	G_SFX_TIMETRAP = CP_Sound_Load("./Assets/Audio/SFX_TimeTrap.wav");
	G_SFX_WIN = CP_Sound_Load("./Assets/Audio/SFX_Win.wav");
	G_SFX_CHECKPOINT = CP_Sound_Load("./Assets/Audio/SFX_Checkpoint.wav");
	G_SFX_COUNTDOWN = CP_Sound_Load("./Assets/Audio/SFX_Countdown.wav");

	G_SFX_UI_DELETEDATA = CP_Sound_Load("./Assets/Audio/SFX_UI_DeleteData.wav");
	G_SFX_UI_MOUSEENTERED = CP_Sound_Load("./Assets/Audio/SFX_UI_MouseEntered.wav");
	G_SFX_UI_MUTE = CP_Sound_Load("./Assets/Audio/SFX_UI_Mute.wav");
	G_SFX_UI_PLAY = CP_Sound_Load("./Assets/Audio/SFX_UI_Play.wav");
	G_SFX_UI_PLAY2 = CP_Sound_Load("./Assets/Audio/SFX_UI_Play2.wav");
	G_SFX_UI_UNMUTE = CP_Sound_Load("./Assets/Audio/SFX_UI_Unmute.wav");
	G_SFX_UI_CLICK = CP_Sound_Load("./Assets/Audio/SFX_UI_Click.wav");
	G_SFX_UI_PAUSE = CP_Sound_Load("./Assets/Audio/SFX_UI_Pause.wav");
}

// Unload autio assets from the game
void Exit_Audio()
{
	CP_Sound_Free(&G_BGM_MENU);
	CP_Sound_Free(&G_BGM_GAME);

	CP_Sound_Free(&G_SFX_DEATH);
	CP_Sound_Free(&G_SFX_JUMP);
	CP_Sound_Free(&G_SFX_RESPAWN);
	CP_Sound_Free(&G_SFX_SWITCH);
	CP_Sound_Free(&G_SFX_FLASHSWITCH);
	CP_Sound_Free(&G_SFX_MOUSETRAP);
	CP_Sound_Free(&G_SFX_TIMETRAP);
	CP_Sound_Free(&G_SFX_WIN);
	CP_Sound_Free(&G_SFX_CHECKPOINT);
	CP_Sound_Free(&G_SFX_COUNTDOWN);
	CP_Sound_Free(&G_SFX_FLASHPICKUP);

	CP_Sound_Free(&G_SFX_UI_DELETEDATA);
	CP_Sound_Free(&G_SFX_UI_MOUSEENTERED);
	CP_Sound_Free(&G_SFX_UI_MUTE);
	CP_Sound_Free(&G_SFX_UI_PLAY);
	CP_Sound_Free(&G_SFX_UI_PLAY2);
	CP_Sound_Free(&G_SFX_UI_UNMUTE);
	CP_Sound_Free(&G_SFX_UI_CLICK);
	CP_Sound_Free(&G_SFX_UI_PAUSE);
}

// Play a sound effect based on sound type
void PlaySound(const CP_Sound sound, const enum SoundType soundType)
{
	if (&sound == NULL)
		return;

	switch(soundType)
	{
		case SOUNDTYPE_SFX:
			CP_Sound_Play(sound);
			break;
		case SOUNDTYPE_MUSIC:
			CP_Sound_StopGroup(soundType);
			CP_Sound_PlayMusic(sound);
			break;
	}
}