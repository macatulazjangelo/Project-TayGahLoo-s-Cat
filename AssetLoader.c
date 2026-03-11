/*_______________________________________________________________________________
* file:       	AssetLoader.c
* author:     	Macatula ZJ Angelo Dela Cruz (m.delacruz@digipen.edu)
* co-author:  	Yin Shengkai (y.shengkai@digipen.edu)
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains functions to load image assets into the game.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#include "AssetLoader.h"

// Load all images into the game
void Start_AssetLoader(void)
{
	G_IMG_BLACK = CP_Image_Load("./Assets/UI/UI_Black.png");
	G_IMG_SQUARE = CP_Image_Load("./Assets/UI/UI_Square.png");

	G_LOGO_DIGIPEN = CP_Image_Load("./Assets/Logos/Logo_Digipen.png");
	G_LOGO_DISTANTGOATS = CP_Image_Load("./Assets/Logos/Logo_DistantGoats.png");
	G_LOGO_DIGIPEN_PIXELISED = CP_Image_Load("./Assets/Logos/Logo_Digipen_Pixelised.png");
	G_LOGO_DISTANTGOATS_PIXELISED = CP_Image_Load("./Assets/Logos/Logo_DistantGoats_Pixelised.png");
	G_LOGO_FMOD_PIXELISED = CP_Image_Load("./Assets/Logos/Logo_FMOD_Pixelised.png");

	G_UI_BLANKFISH = CP_Image_Load("./Assets/UI/blankFish.png");
	G_UI_FISH = CP_Image_Load("./Assets/Sprites/World/SPRITE_FISH_SINGLE.png");
	G_UI_SETTINGS = CP_Image_Load("./Assets/UI/UI_Icon_Settings.png");
	G_UI_CREDITS = CP_Image_Load("./Assets/UI/UI_Icon_Credits.png");
	G_UI_EXIT = CP_Image_Load("./Assets/UI/UI_Icon_Exit.png");
	G_UI_LOCK = CP_Image_Load("././Assets/UI/UI_Icon_Lock.png");
	G_UI_SFXON = CP_Image_Load("./Assets/UI/UI_Icon_SFX_On.png");
	G_UI_SFXOFF = CP_Image_Load("./Assets/UI/UI_Icon_SFX_Off.png");
	G_UI_MUSICON = CP_Image_Load("./Assets/UI/UI_Icon_Music_On.png");
	G_UI_MUSICOFF = CP_Image_Load("./Assets/UI/UI_Icon_Music_Off.png");
	G_UI_FULLSCREEN = CP_Image_Load("./Assets/UI/UI_Icon_Fullscreen.png");
	G_UI_DELETE = CP_Image_Load("./Assets/UI/UI_Icon_Delete.png");
	G_UI_GAMELOGO = CP_Image_Load("./Assets/Logos/Logo_Taygahloo'sCat.png");

	G_OVERLAY_DARK = CP_Image_Load("./Assets/UI/UI_Overlay_Vignette.png");
	G_OVERLAY_LIGHT = CP_Image_Load("./Assets/UI/UI_Overlay_Light.png");

	G_PARALLAX_BG1 = CP_Image_Load("./Assets/Sprites/World/Sprite_BaseBG.png");
	G_PARALLAX_BG2 = CP_Image_Load("./Assets/Sprites/World/Sprite_Parallax_BG_Mid.png");

	G_PARTICLE_DEATH = CP_Image_Load("./Assets/Sprites/Particles/Particle_Death.png");
	G_PARTICLE_LVLEND = CP_Image_Load("./Assets/Sprites/Particles/Particle_Celebrate.png");

	G_SPRITE_BLACKCAT_IDLE = CP_Image_Load("./Assets/Sprites/Player/SpriteSheet_BlackCat_Idle.png");
	G_SPRITE_BLACKCAT_WALK = CP_Image_Load("./Assets/Sprites/Player/SpriteSheet_BlackCat_Move.png");
	G_SPRITE_WHITECAT_IDLE = CP_Image_Load("./Assets/Sprites/Player/SpriteSheet_WhiteCat_Idle.png");
	G_SPRITE_WHITECAT_WALK = CP_Image_Load("./Assets/Sprites/Player/SpriteSheet_WhiteCat_Move.png");

	//WORLD
	G_SPRITE_WOOD = CP_Image_Load("./Assets/Sprites/World/Sprite_Wood.png");
	G_SPRITE_WOOD2 = CP_Image_Load("./Assets/Sprites/World/Sprite_Wood_2.png");
	G_SPRITE_FISH = CP_Image_Load("./Assets/Sprites/World/SpriteSheet_Fish_4.png");
	G_SPRITE_SWITCH = CP_Image_Load("./Assets/Sprites/World/Sprite_Switch.png");
	G_SPRITE_TORCH = CP_Image_Load("./Assets/Sprites/World/Sprite_Torch.png");
	G_SPRITE_CEMENT = CP_Image_Load("./Assets/Sprites/World/Sprite_Cement.png");
	G_SPRITE_ROOMBA = CP_Image_Load("./Assets/Sprites/World/Sprite_Roomba.png");
	G_SPRITE_TRAP_ROOMBA = CP_Image_Load("./Assets/Sprites/World/Sprite_EnemyRoomba.png");
	G_SPRITE_BRICK = CP_Image_Load("./Assets/Sprites/World/Sprite_Brick.png");
	G_SPRITESHEET_LIGHTS = CP_Image_Load("./Assets/Sprites/World/SpriteSheet_LightSources.png");
	G_SPRITESHEET_FLAG = CP_Image_Load("./Assets/Sprites/World/SpriteSheet_Flag.png");
	G_SPRITE_GRASS = CP_Image_Load("./Assets/Sprites/World/SpriteSheet_Grass.png");
	G_SPRITE_SOIL = CP_Image_Load("./Assets/Sprites/World/SpriteSheet_Soil.png");
	G_SPRITE_DOOR = CP_Image_Load("./Assets/Sprites/World/SpriteSheet_Door.png");
	
	//OBSTACLES
	G_SPRITE_CLOCK = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Clock.png");
	G_SPRITE_CUPBOARD = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Cupboard.png");
	G_SPRITE_SOFA = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Sofa.png");
	G_SPRITE_FRIDGE = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Fridge.png");
	G_SPRITE_FRAME = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Frame.png");
	G_SPRITE_WINDOW = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Window.png");
	G_SPRITE_TIMETRAP = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_Rotten.png");
	G_SPRITE_MOUSETRAP = CP_Image_Load("./Assets/Sprites/Obstacles/Sprite_RatTrap.png");
	G_SPRITESHEET_FURNITURES = CP_Image_Load("./Assets/Sprites/Obstacles/SpriteSheet_Furniture.png");
	G_SPRITESHEET_CRATES = CP_Image_Load("./Assets/Sprites/Obstacles/SpriteSheet_Crates.png");

	G_SPRITE_UIA = CP_Image_Load("./Assets/Sprites/UI/btn_A.png");
	G_SPRITE_UID = CP_Image_Load("./Assets/Sprites/UI/btn_D.png");
	G_SPRITE_UIE = CP_Image_Load("./Assets/Sprites/UI/btn_E.png");
	G_SPRITE_UISPACE = CP_Image_Load("./Assets/Sprites/UI/btn_space.png");

	G_SPRITE_MOVETUT = CP_Image_Load("./Assets/Sprites/UI/text_movement.png");
	G_SPRITE_JUMPTUT = CP_Image_Load("./Assets/Sprites/UI/text_jump.png");
	G_SPRITE_TOGGLETUT = CP_Image_Load("./Assets/Sprites/UI/text_togglelight.png");
	G_SPRITE_LIGHTHINT = CP_Image_Load("./Assets/Sprites/UI/text_lighthint.png");
	G_SPRITE_FLASHLIGHTTUT = CP_Image_Load("./Assets/Sprites/UI/text_flashlight.png");
	G_SPRITE_FLASHLIGHTHINT = CP_Image_Load("./Assets/Sprites/UI/text_flashhint.png");
	G_SPRITE_SPEEDTRAPTUT = CP_Image_Load("./Assets/Sprites/UI/text_mousetrap.png");
	G_SPRITE_TIMETRAPTUT = CP_Image_Load("./Assets/Sprites/UI/text_rottenfish.png");
	G_SPRITE_FISHTUT = CP_Image_Load("./Assets/Sprites/UI/text_eatme.png");
}

// Free all images from the game
void Exit_AssetLoader(void)
{
	CP_Image_Free(&G_IMG_BLACK);
	CP_Image_Free(&G_IMG_SQUARE);

	CP_Image_Free(&G_LOGO_DIGIPEN);
	CP_Image_Free(&G_LOGO_DISTANTGOATS);
	CP_Image_Free(&G_LOGO_DIGIPEN_PIXELISED);
	CP_Image_Free(&G_LOGO_DISTANTGOATS_PIXELISED);
	CP_Image_Free(&G_LOGO_FMOD_PIXELISED);

	CP_Image_Free(&G_UI_BLANKFISH);
	CP_Image_Free(&G_UI_FISH);
	CP_Image_Free(&G_UI_SETTINGS);
	CP_Image_Free(&G_UI_CREDITS);
	CP_Image_Free(&G_UI_EXIT);
	CP_Image_Free(&G_UI_LOCK);
	CP_Image_Free(&G_UI_SFXON);
	CP_Image_Free(&G_UI_SFXOFF);
	CP_Image_Free(&G_UI_MUSICON);
	CP_Image_Free(&G_UI_MUSICOFF);
	CP_Image_Free(&G_UI_FULLSCREEN);
	CP_Image_Free(&G_UI_DELETE);
	CP_Image_Free(&G_UI_GAMELOGO);

	CP_Image_Free(&G_OVERLAY_DARK);
	CP_Image_Free(&G_OVERLAY_LIGHT);

	CP_Image_Free(&G_PARALLAX_BG1);
	CP_Image_Free(&G_PARALLAX_BG2);

	CP_Image_Free(&G_PARTICLE_DEATH);
	CP_Image_Free(&G_PARTICLE_LVLEND);

	CP_Image_Free(&G_SPRITE_BLACKCAT_IDLE);
	CP_Image_Free(&G_SPRITE_BLACKCAT_WALK);
	CP_Image_Free(&G_SPRITE_WHITECAT_IDLE);
	CP_Image_Free(&G_SPRITE_WHITECAT_WALK);

	//WORLD
	CP_Image_Free(&G_SPRITE_WOOD);
	CP_Image_Free(&G_SPRITE_WOOD2);
	CP_Image_Free(&G_SPRITE_FISH);
	CP_Image_Free(&G_SPRITE_SWITCH);
	CP_Image_Free(&G_SPRITE_TORCH);
	CP_Image_Free(&G_SPRITE_CEMENT);
	CP_Image_Free(&G_SPRITE_ROOMBA);
	CP_Image_Free(&G_SPRITE_BRICK);
	CP_Image_Free(&G_SPRITESHEET_LIGHTS);
	CP_Image_Free(&G_SPRITESHEET_FLAG);

	//OBSTACLES
	CP_Image_Free(&G_SPRITE_CLOCK);
	CP_Image_Free(&G_SPRITE_CUPBOARD);
	CP_Image_Free(&G_SPRITE_SOFA);
	CP_Image_Free(&G_SPRITE_FRIDGE);
	CP_Image_Free(&G_SPRITE_FRAME);
	CP_Image_Free(&G_SPRITE_WINDOW);
	CP_Image_Free(&G_SPRITE_TIMETRAP);
	CP_Image_Free(&G_SPRITE_MOUSETRAP);
	CP_Image_Free(&G_SPRITESHEET_FURNITURES);
	CP_Image_Free(&G_SPRITESHEET_CRATES);

	CP_Image_Free(&G_SPRITE_UIA);
	CP_Image_Free(&G_SPRITE_UID);
	CP_Image_Free(&G_SPRITE_UIE);
	CP_Image_Free(&G_SPRITE_UISPACE);

	CP_Image_Free(&G_SPRITE_MOVETUT);
	CP_Image_Free(&G_SPRITE_JUMPTUT);
	CP_Image_Free(&G_SPRITE_TOGGLETUT);
	CP_Image_Free(&G_SPRITE_LIGHTHINT);
	CP_Image_Free(&G_SPRITE_FLASHLIGHTTUT);
	CP_Image_Free(&G_SPRITE_FLASHLIGHTHINT);
}