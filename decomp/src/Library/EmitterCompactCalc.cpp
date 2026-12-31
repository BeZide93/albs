#include "Library/EmitterCompactCalc.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

// Used while the emitter is hidden.
void nw::eft::EmitterCompactCalc::updateParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    f32 x2;
    f32 x = particle->mVelocity.x;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    particle->mPosition.x += x;
    f32 y = particle->mVelocity.y;
    particle->mPosition.y += y;
    f32 z = particle->mVelocity.z;
    particle->mPosition.z += z;
    nw::eft::EmitterData* data = particle->mData;
    if (!data->mIsGravityInWorld) {
        particle->mVelocity.x = x + data->mGravity.x;
        particle->mVelocity.y = y + data->mGravity.y;
        x2 = z + data->mGravity.z;
    } else {
        sead::Matrix34f* matrixRT = particle->mMatrixRT;
        particle->mVelocity.x = data->mGravity.y * matrixRT->m[1][0] + data->mGravity.z * matrixRT->m[2][0] + (x + data->mGravity.x * matrixRT->m[0][0]);
        particle->mVelocity.y = data->mGravity.y * matrixRT->m[1][1] + data->mGravity.z * matrixRT->m[2][1] + (y + data->mGravity.x * matrixRT->m[0][1]);
        x2 = data->mGravity.y * matrixRT->m[1][2] + data->mGravity.z * matrixRT->m[2][2] + (z + data->mGravity.x * matrixRT->m[0][2]);
    }
    particle->mVelocity.z = x2;
    particle->mVelocity.x *= data->mVelocityResistance;
    particle->mVelocity.y *= data->mVelocityResistance;
    particle->mVelocity.z *= data->mVelocityResistance;
    particle->mRotation.z += particle->mAngularVelocity.z;
    f32 rotationResistance = data->mRotationResistance;
    particle->mAngularVelocity.x *= rotationResistance;
    particle->mAngularVelocity.y *= rotationResistance;
    particle->mAngularVelocity.z *= rotationResistance;
    if (emitter->mHasAlphaAnim) {
        nw::eft::AlphaAnim* alphaAnim = particle->mAlphaAnim;
        s32 age = particle->mAge;
        if (age > alphaAnim->mStartFrame) {
            if (age > alphaAnim->mEndFrame) particle->mAlpha += alphaAnim->mEndVelocity;
        } else {
            particle->mAlpha += alphaAnim->mStartVelocity;
        }
    }
    if (emitter->mHasScaleAnim) {
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        s32 age2 = particle->mAge;
        if (age2 > scaleAnim->mStartFrame) {
            if (age2 > scaleAnim->mEndFrame) {
                particle->mScale.x += scaleAnim->mEndVelocity.x;
                particle->mScale.y += scaleAnim->mEndVelocity.y;
            }
        } else {
            particle->mScale.x += scaleAnim->mStartVelocity.x;
            particle->mScale.y += scaleAnim->mStartVelocity.y;
        }
    }
    f32 y2 = particle->mPosition.y;
    f32 z2 = particle->mPosition.z;
    f32 x3 = particle->mPosition.x;
    particle->mWorldPosition.x = matrixSRT->m[0][1] * y2 + matrixSRT->m[0][2] * z2 + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * x3);
    particle->mWorldPosition.y = matrixSRT->m[1][1] * y2 + matrixSRT->m[1][2] * z2 + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * x3);
    particle->mWorldPosition.z = matrixSRT->m[2][1] * y2 + matrixSRT->m[2][2] * z2 + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * x3);
    particle->mAge++;
}

void nw::eft::EmitterCompactCalc::updateAndDrawParticle(nw::eft::Particle* particle)
{
    f32 z;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    s32 sBatchNum2 = sBatchNum;
    sCommands2->mIndexHeader = 0xF02C0;
    sCommands2->mFirstRegister = sBatchNum2 * 0xA + 1 | (s32)0x80000000;
    f32 y = particle->mPosition.y;
    f32 y2 = particle->mVelocity.y;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    sCommands2->mDataHeader = 0xF02C1 | (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000;
    f32 positionX = particle->mPosition.x + particle->mVelocity.x;
    f32 positionZ = particle->mPosition.z + particle->mVelocity.z;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    f32 worldY = matrixSRT->m[1][1] * (y + y2) + matrixSRT->m[1][2] * positionZ + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * positionX);
    f32 worldZ = matrixSRT->m[2][1] * (y + y2) + matrixSRT->m[2][2] * positionZ + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * positionX);
    sCommands2->mPositionX = matrixSRT->m[0][1] * (y + y2) + matrixSRT->m[0][2] * positionZ + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * positionX);
    sCommands2->mPositionZ = worldZ;
    sCommands2->mPositionY = worldY;
    sCommands2->mDirectionW = 0;
    bool hasAlphaAnim = emitter->mHasAlphaAnim;
    particle->mPosition.x = positionX;
    particle->mPosition.y = y + y2;
    particle->mPosition.z = positionZ;
    if (hasAlphaAnim) {
        nw::eft::AlphaAnim* alphaAnim = particle->mAlphaAnim;
        s32 age = particle->mAge;
        if (age > alphaAnim->mStartFrame) {
            if (age > alphaAnim->mEndFrame) particle->mAlpha += alphaAnim->mEndVelocity;
        } else {
            particle->mAlpha += alphaAnim->mStartVelocity;
        }
    }
    sCommands2->mAlpha = particle->mAlpha;
    nw::eft::EmitterInstance* emitter2 = particle->mEmitter;
    f32 subTextureRotation = particle->mSubTextureRotation;
    f32 textureRotation = particle->mTextureRotation;
    s32 colorBase = (s32)((u8*)particle + sVertexColorIndex * 16);
    sCommands2->mColorB = field<f32>(colorBase, 0xB8);
    sCommands2->mColorG = field<f32>(colorBase, 0xB4);
    sCommands2->mColorR = field<f32>(colorBase, 0xB0);
    sCommands2->mSubTextureRotation = subTextureRotation;
    sCommands2->mTextureRotation = textureRotation;
    if (emitter2->mHasScaleAnim) {
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        s32 age2 = particle->mAge;
        if (age2 > scaleAnim->mStartFrame) {
            if (age2 > scaleAnim->mEndFrame) {
                f32 x5 = particle->mScale.y + scaleAnim->mEndVelocity.y;
                particle->mScale.x += scaleAnim->mEndVelocity.x;
                particle->mScale.y = x5;
            }
        } else {
            f32 x6 = particle->mScale.y + scaleAnim->mStartVelocity.y;
            particle->mScale.x += scaleAnim->mStartVelocity.x;
            particle->mScale.y = x6;
        }
    }
    f32 x7 = particle->mTextureScale.x;
    f32 y3 = particle->mTextureScale.y;
    f32 x8 = particle->mScale.x * sParticleScale.x;
    sCommands2->mScaleY = particle->mScale.y * sParticleScale.y;
    sCommands2->mScaleX = x8;
    sCommands2->mTextureScaleX = x7;
    sCommands2->mTextureScaleY = y3;
    sCommands2->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    sCommands2->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    f32 rotationX = particle->mRotation.x;
    f32 y4 = particle->mRotation.y;
    f32 rotationZ = particle->mRotation.z + particle->mAngularVelocity.z;
    nw::eft::EmitterData* data = particle->mData;
    particle->mRotation.z = rotationZ;
    sCommands2->mRotationZ = rotationZ;
    sCommands2->mRotationY = y4;
    sCommands2->mRotationX = rotationX;
    if (!data->mIsGravityInWorld) {
        f32 x11 = particle->mVelocity.y + data->mGravity.y;
        f32 x12 = particle->mVelocity.z + data->mGravity.z;
        particle->mVelocity.x += data->mGravity.x;
        particle->mVelocity.y = x11;
        particle->mVelocity.z = x12;
    } else {
        f32 y5 = data->mGravity.y;
        sead::Matrix34f* matrixRT = particle->mMatrixRT;
        z = data->mGravity.z;
        f32 x13 = data->mGravity.x;
        f32 x14 = y5 * matrixRT->m[1][2] + z * matrixRT->m[2][2] + (particle->mVelocity.z + x13 * matrixRT->m[0][2]);
        f32 x15 = y5 * matrixRT->m[1][1] + z * matrixRT->m[2][1] + (particle->mVelocity.y + x13 * matrixRT->m[0][1]);
        particle->mVelocity.x = y5 * matrixRT->m[1][0] + z * matrixRT->m[2][0] + (particle->mVelocity.x + x13 * matrixRT->m[0][0]);
        particle->mVelocity.y = x15;
        particle->mVelocity.z = x14;
    }
    f32 velocityResistance = data->mVelocityResistance;
    f32 x16 = particle->mVelocity.y * velocityResistance;
    f32 x17 = particle->mVelocity.z * velocityResistance;
    s32 newAge = particle->mAge + 1;
    particle->mVelocity.x *= velocityResistance;
    particle->mVelocity.y = x16;
    particle->mVelocity.z = x17;
    particle->mAge = newAge;
}

// Used while effects stand still: writes the commands again without moving the particle on.
void nw::eft::EmitterCompactCalc::drawParticle(nw::eft::Particle* particle)
{
    s32 sBatchNum2 = sBatchNum;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    f32 x = particle->mPosition.x;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    f32 y = particle->mPosition.y;
    f32 z = particle->mPosition.z;
    sCommands2->mIndexHeader = 0xF02C0;
    sCommands2->mFirstRegister = sBatchNum2 * 0xA + 1 | (s32)0x80000000;
    sCommands2->mDataHeader = (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000 | (0xF02C0 | 0xF02C0 >> 0x13);
    f32 worldX = matrixSRT->m[0][1] * y + matrixSRT->m[0][2] * z + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * x);
    f32 worldY = matrixSRT->m[1][1] * y + matrixSRT->m[1][2] * z + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * x);
    sCommands2->mPositionZ = matrixSRT->m[2][1] * y + matrixSRT->m[2][2] * z + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * x);
    sCommands2->mPositionY = worldY;
    sCommands2->mPositionX = worldX;
    sCommands2->mDirectionW = 0;
    sCommands2->mAlpha = particle->mAlpha;
    f32 subTextureRotation = particle->mSubTextureRotation;
    f32 textureRotation = particle->mTextureRotation;
    f32 x4 = particle->mScale.x;
    s32 colorBase = (s32)((u8*)particle + sVertexColorIndex * 16);
    f32 y2 = particle->mScale.y;
    f32 y3 = particle->mTextureScale.y;
    f32 x5 = particle->mTextureScale.x;
    sCommands2->mColorB = field<f32>(colorBase, 0xB8);
    sCommands2->mColorG = field<f32>(colorBase, 0xB4);
    sCommands2->mColorR = field<f32>(colorBase, 0xB0);
    sCommands2->mSubTextureRotation = subTextureRotation;
    sCommands2->mTextureRotation = textureRotation;
    f32 scaleX = x4 * sParticleScale.x;
    sCommands2->mScaleY = y2 * sParticleScale.y;
    sCommands2->mScaleX = scaleX;
    sCommands2->mTextureScaleY = y3;
    sCommands2->mTextureScaleX = x5;
    sCommands2->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    sCommands2->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    f32 z2 = particle->mRotation.z;
    f32 y4 = particle->mRotation.y;
    sCommands2->mRotationX = particle->mRotation.x;
    sCommands2->mRotationZ = z2;
    sCommands2->mRotationY = y4;
}

void nw::eft::EmitterCompactCalc::calcEmitter(nw::eft::EmitterInstance* emitter)
{
    s32 isEmitting;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    f32 fadeSpeed = emitter->mData->mFadeSpeed;
    f32 fade = emitter->mFade;
    if (emitterSet->mIsFading == 0) {
        f32 newFade = fade + fadeSpeed;
        isEmitting = 1;
        emitter->mFade = newFade;
        if (newFade > 1.0f) newFade = 1.0f;
        emitter->mFade = newFade;
    } else {
        isEmitting = !data->mStopsEmittingInFade ? 1 : 0;
        emitter->mFade = fade - fadeSpeed;
        if (fade - fadeSpeed <= 0.0f) {
            sEmitterCalcSystem->killEmitter(emitter);
            return;
        }
    }
    nn::math::MTX34Mult(&emitter->mMatrixRT, &emitterSet->mMatrixRT, &emitter->mLocalMatrixRT);
    nn::math::MTX34Mult(&emitter->mMatrixSRT, &emitter->mEmitterSet->mMatrixSRT, &emitter->mLocalMatrixSRT);
    s32 emissionFrame = emitter->mFrame - emitterSet->mStartFrame;
    if (data->mEmissionEndFrame <= emissionFrame || isEmitting == 0) {
        if (!emitter->mParticles && !emitter->mChildren) {
            sEmitterCalcSystem->killEmitter(emitter);
            return;
        }
    } else if (data->mEmissionStartFrame <= emissionFrame) {
        if (!data->mEmitsByDistance) {
            s32 interval = emitter->mInterval;
            s32 emitsNow = 0;
            f32 intervalRatio = emitter->mController->mIntervalRatio;
            if ((emitter->mAnimFlags & 8) == 0) emitsNow = 1;
            s32 emissionInterval = interval * toInt(intervalRatio);
            if (emissionInterval != 0) {
                s32 intervalTimer = emitter->mIntervalTimer;
                if (emissionInterval <= intervalTimer) {
                    emitter->mIntervalTimer = 0;
                } else {
                    emitter->mIntervalTimer = intervalTimer + 1;
                    if (emitsNow == 0) goto L91;
                }
            }
            if (emitterSet->mEmissionPointNum > 0) {
                s32 i = 0;
                do {
                    nw::eft::Particle* particles = emitter->mParticles;
                    ((void (*)(s32))sEmitFunctions[data->mVolumeType])((s32)emitter);
                    nw::eft::Particle* particles2 = emitter->mParticles;
                    if (particles2 != particles) {
                        s32 v11 = i * 3;
                        do {
                            sead::Vector3f* emissionPoints = emitterSet->mEmissionPoints;
                            particles2->mPosition.x = field<f32>(emissionPoints, v11 * 4) + particles2->mPosition.x;
                            particles2->mPosition.y = field<f32>(emissionPoints, v11 * 4 + 0x4) + particles2->mPosition.y;
                            particles2->mPosition.z = field<f32>(emissionPoints, v11 * 4 + 0x8) + particles2->mPosition.z;
                            particles2 = particles2->mNext;
                        } while (particles2 != particles);
                    }
                    i++;
                } while (emitterSet->mEmissionPointNum > i);
            } else {
                ((void (*)(s32))sEmitFunctions[data->mVolumeType])((s32)emitter);
            }
            if (emitter->mData->mResetsMatrixAfterEmission) {
                emitter->initMatrix();
                nn::math::MTX34Copy(&emitter->mMatrixRT, &emitter->mEmitterSet->mMatrixRT);
                nn::math::MTX34Copy(&emitter->mMatrixSRT, &emitter->mEmitterSet->mMatrixSRT);
            }
        L91:;
            s32 random = emitter->mRandom;
            s32 randomInterval = data->mRandomInterval;
            emitter->mRandom = random * 0x41C64E6D + 0x3039;
            emitter->mInterval = random * (randomInterval >> 0x1F) + (randomInterval * 0 + (s32)(((s64)((u64)(u32)random * (u32)randomInterval)) >> 32)) + data->mInterval;
        } else {
            emitByDistance(data, emitter);
        }
    }
    s32 v20 = emitter->mAnimFlags | 16;
    emitter->mFrame++;
    emitter->mAnimFlags = v20;
    f32 m = emitter->mMatrixRT.m[1][3];
    f32 m2 = emitter->mMatrixRT.m[2][3];
    emitter->mPrevPosition.x = emitter->mMatrixRT.m[0][3];
    emitter->mPrevPosition.y = m;
    emitter->mPrevPosition.z = m2;
}

u32* nw::eft::EmitterCompactCalc::calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped)
{
    nw::eft::Particle* particles = emitter->mParticles;
    emitter->mDrawnParticleNum = 0;
    if (!particles) return commands;
    s32 drawFunctionIndex = mRenderer.beginDraw(commands, emitter, 0);
    if (isStopped == 0) {
        do {
            if (particles->mAge < particles->mLife) {
                if (drawFunctionIndex < 0) {
                    nw::eft::EmitterCompactCalc::updateParticle(emitter, particles);
                } else {
                    nw::eft::EmitterCompactCalc::updateAndDrawParticle(particles);
                    ((void (*)(s32))sDrawParticleFunctions[drawFunctionIndex])((s32)particles);
                }
                emitter->mDrawnParticleNum++;
                particles = particles->mNext;
            } else {
                nw::eft::Particle* next = particles->mNext;
                nw::eft::removeParticle(particles);
                particles = next;
            }
        } while (particles);
    } else {
        while (drawFunctionIndex >= 0) {
            nw::eft::EmitterCompactCalc::drawParticle(particles);
            ((void (*)(s32))sDrawParticleFunctions[drawFunctionIndex])((s32)particles);
            emitter->mDrawnParticleNum++;
            particles = particles->mNext;
            if (!particles) break;
        }
    }
    return mRenderer.endDraw();
}

void nw::eft::EmitterCompactCalc::calcParticlesUndrawn(nw::eft::EmitterInstance* emitter)
{
    nw::eft::Particle* particles = emitter->mParticles;
    emitter->mDrawnParticleNum = 0;
    while (particles) {
        if (particles->mLife > particles->mAge) {
            nw::eft::EmitterCompactCalc::updateParticle(emitter, particles);
            emitter->mDrawnParticleNum++;
            particles = particles->mNext;
        } else {
            nw::eft::Particle* next = particles->mNext;
            nw::eft::removeParticle(particles);
            particles = next;
        }
    }
}

EffectParticleType nw::eft::EmitterCompactCalc::getParticleType()
{
    return cEffectParticleType_Compact;
}
