/*_______________________________________________________________________________
* file:       	ParticleSystem.c
* author:     	Jed Goh Yujie (jedyujie.goh@digipen.edu)
* co-author:  	-
* course:     	CSD 1400 (Section E)
* git-repo:		https://github.com/yinshengkai/Software-Engineering-Project-1

* brief:      	This file contains the functions to initialise, draw and update
                particles.

* Copyright © 2021 DigiPen, All rights reserved.
* _______________________________________________________________________________*/

#include <math.h>
#include "ParticleSystem.h"
#include "SKUtil.h"

// Initialise a single particle
void InitialiseParticle(Particle* prt)
{
    prt->position = CP_Vector_Zero();
    prt->currentSize = CP_Vector_Zero();
    prt->velocity = CP_Vector_Zero();
    prt->maxSize = CP_Vector_Zero();
    prt->size = prt->currentSize;
    prt->acceleration = 0.0f;

    prt->rotation = 0.0f;
    prt->lifetime = 0.0f;
    prt->maxLifetime = 0.0f;
    prt->fadeTime = 0.0f;
    prt->maxFadeTime = 0.0f;
    prt->alpha = 255;

    prt->sprite = NULL;

    prt->isActive = false;
}

// Reset a particle emitter to its default values
void CP_ParticleEmitter_ResetValues(ParticleEmitter* prtEmit)
{
    prtEmit->position = CP_Vector_Zero();
    prtEmit->emitRate = 0;
    prtEmit->emitDelay = 0.0f;
    prtEmit->emitTimer = 0.0f;
    prtEmit->emitForceRange = CP_Vector_Zero();
    prtEmit->emitDirectionOffsetRange = CP_Vector_Zero();
    prtEmit->isActive = false;
    prtEmit->triggered = false;

    int prtArrSize = sizeof(prtEmit->particle) / sizeof(prtEmit->particle[0]);
    for (int i = 0; i < prtArrSize; i++)
    {
        InitialiseParticle(&prtEmit->particle[i]);
    }
}

// Initialise a particle emitter
void InitialiseParticleEmitter(ParticleEmitter* prtEmit, Particle* prt)
{
    CP_ParticleEmitter_ResetValues(prtEmit);

    int prtArrSize = sizeof(prtEmit->particle) / sizeof(prtEmit->particle[0]);
    for (int i = 0; i < prtArrSize; i++)
    {
        prtEmit->particle[i] = *prt;
    }
}

// Draw a single particle
void DrawParticle(Particle* prt)
{
    if (prt->isActive)
    {
        if (prt->sprite)
        {
            CP_Image_DrawAdvanced(prt->sprite, prt->position.x, prt->position.y, prt->currentSize.x, prt->currentSize.y, prt->alpha, prt->rotation);
        }
        else
        {
            CP_Graphics_DrawCircle(prt->position.x, prt->position.y, prt->currentSize.x);
        }
    }
}

// Add force to a single particle
void AddForceParticle(Particle* prt, CP_Vector force)
{
    prt->velocity = CP_Vector_Add(force, prt->velocity);
}

// Update a single particle based on its properties
void UpdateParticle(Particle* prt)
{
    prt->velocity = CP_Vector_Scale(prt->velocity, (1 + (prt->acceleration * CP_System_GetDt())));
    prt->position = CP_Vector_Add(prt->position, prt->velocity);
    prt->lifetime += CP_System_GetDt();

    if ((prt->maxSize.x > 0 || prt->maxSize.x < 0) || (prt->maxSize.y > 0 || prt->maxSize.y < 0))
    {
        prt->currentSize.x = CP_Math_LerpFloat(prt->size.x, prt->maxSize.x, prt->lifetime/(prt->maxLifetime + prt->maxFadeTime));
        prt->currentSize.y = CP_Math_LerpFloat(prt->size.y, prt->maxSize.y, prt->lifetime/(prt->maxLifetime + prt->maxFadeTime));
    }

    if (prt->lifetime > prt->maxLifetime)
    {
        if ((prt->maxFadeTime > 0) && (prt->fadeTime < prt->maxFadeTime))
        {
            prt->fadeTime = CP_Math_ClampFloat(prt->fadeTime, 0.0f, prt->maxFadeTime);
            prt->fadeTime += CP_System_GetDt();
            float alphaPercentage = (((prt->maxFadeTime - prt->fadeTime) / prt->maxFadeTime) * 255);
            prt->alpha = (int)CP_Math_LerpFloat(alphaPercentage, prt->maxFadeTime, CP_System_GetDt());
        }
        else
        {
            prt->isActive = false;
            prt->lifetime = 0.0f;
        }     
    }
}

// Emit particles from a particle emitter
void EmitParticleEmitter(ParticleEmitter* prtEmit)
{
    int prtArrSize = sizeof(prtEmit->particle) / sizeof(prtEmit->particle[0]);
    for (int i = 0; i < prtEmit->emitRate; i++)
    {
        for (int j = 0; j < prtArrSize; j++)
        {
            if (!prtEmit->particle[j].isActive)
            {
                prtEmit->particle[j].position = prtEmit->position;
                prtEmit->particle[j].velocity = CP_Vector_Zero();
                prtEmit->particle[j].currentSize = prtEmit->particle[j].size;
                prtEmit->particle[j].lifetime = 0.0f;
                prtEmit->particle[j].fadeTime = 0.0f;
                prtEmit->particle[j].alpha = 255;

                float offsetAngle = CP_Random_RangeFloat(prtEmit->emitDirectionOffsetRange.x, prtEmit->emitDirectionOffsetRange.y);
                CP_Vector offsetEmit = SKUtil_Vector_FastNormalise(CP_Vector_MatrixMultiply(CP_Matrix_Rotate(offsetAngle), (CP_Vector) {1,0}));
                
                AddForceParticle(&prtEmit->particle[j], CP_Vector_Scale(offsetEmit, CP_Random_RangeFloat(prtEmit->emitForceRange.x, prtEmit->emitForceRange.y)));

                prtEmit->particle[j].isActive = true;
                break;
            }
        }
    }
}

// Update and draw particles from a particle emitter
void UpdateParticleEmitter(ParticleEmitter* prtEmit)
{
    if (prtEmit->isActive)
    {
        prtEmit->emitTimer += CP_System_GetDt();

        if (prtEmit->emitTimer >= prtEmit->emitDelay)
        {
            EmitParticleEmitter(prtEmit);
            prtEmit->emitTimer = 0.0f;
        }

        int prtArrSize = sizeof(prtEmit->particle) / sizeof(prtEmit->particle[0]);
        for (int i = 0; i < prtArrSize; i++)
        {
            if (&prtEmit->particle[i].isActive)
            {
                UpdateParticle(&prtEmit->particle[i]);
                DrawParticle(&prtEmit->particle[i]);
            }
        }
    }
}

// Update and draw particles from a particle emitter only once
void UpdateParticleEmitterOnce(ParticleEmitter* prtEmit)
{
    if (!prtEmit->isActive)
        return;

    if (!prtEmit->triggered)
    {
        EmitParticleEmitter(prtEmit);

        prtEmit->triggered = true;
    }
    int prtArrSize = sizeof(prtEmit->particle) / sizeof(prtEmit->particle[0]);
    for (int i = 0; i < prtArrSize; i++)
    {
        if (&prtEmit->particle[i].isActive)
        {
            UpdateParticle(&prtEmit->particle[i]);
            DrawParticle(&prtEmit->particle[i]);
        }
    }
}
