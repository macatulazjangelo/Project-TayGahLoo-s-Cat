/*_______________________________________________________________________________
* file:       	ParticleSystem.h
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to initialise, draw and update
                particles.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#include <stdio.h>
#include <stdbool.h>
#include "cprocessing.h"

typedef struct _Particle
{
    CP_Vector position;
    CP_Vector currentSize;
    CP_Vector velocity;
    float acceleration;
    CP_Vector maxSize;
    CP_Vector size;

    float rotation;
    float lifetime;
    float maxLifetime;
    float fadeTime;
    float maxFadeTime;
    int alpha;

    CP_Image sprite;

    bool isActive;

} Particle;

typedef struct _ParticleEmitter
{
    CP_Vector position;

    CP_Vector emitForceRange;
    CP_Vector emitDirectionOffsetRange;

    int emitRate;
    float emitDelay;
    float emitTimer;
    Particle particle[50];

    bool isActive;
    bool triggered;

} ParticleEmitter;

void InitialiseParticle(Particle *prt);
void InitialiseParticleEmitter(ParticleEmitter *prtEmit, Particle *prt);
void UpdateParticleEmitter(ParticleEmitter *prtEmit);
void UpdateParticleEmitterOnce(ParticleEmitter *prtEmit);