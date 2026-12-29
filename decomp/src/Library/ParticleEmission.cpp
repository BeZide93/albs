#include "Library/ParticleEmission.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/LiverCounterParts.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterCompactCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Angle.hpp"
#include "Math/InvertMatrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sZeroVector2Guard;
extern sead::Vector2f sZeroVector2;

// Gives a new particle everything its emitter's data asks for: place, speed, life, size, turn, color and picture.
void nw::eft::EmitterCalc::initializeParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    s32 bd0[35];
    f32 quatY;
    f32 quatX;
    f32 quatZ;
    f32 quatW;
    f32 startScaleX;
    f32 startScaleY;
    s32 v29;
    s32 j;
    sead::Vector2f* zeroVelocity;
    s32 v17;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    f32 directionSpeed = emitter->mDirectionSpeed * emitterSet->mDirectionSpeedRatio;
    f32 speedRatio = 1.0f - data->mRandomSpeedRatio * emitterSet->mRandomSpeedRatio * ((f32)(u32)random * 2.3283064e-10f);
    if (emitter->mFollowType == 0) {
        particle->mMatrixRT = &emitter->mMatrixRT;
        particle->mMatrixSRT = &emitter->mMatrixSRT;
    } else {
        nn::math::MTX34Copy(&particle->mOwnMatrixRT, &emitter->mMatrixRT);
        nn::math::MTX34Copy(&particle->mOwnMatrixSRT, &emitter->mMatrixSRT);
        particle->mMatrixRT = &particle->mOwnMatrixRT;
        particle->mMatrixSRT = &particle->mOwnMatrixSRT;
    }
    if (data->mRandomPositionRange != 0.0f) {
        sead::Vector3f* sRandomNormals2 = sRandomNormals;
        u16 positionRandomIndex = emitter->mPositionRandomIndex;
        emitter->mPositionRandomIndex = positionRandomIndex + 1;
        sead::Vector3f* randomNormal = &sRandomNormals2[(positionRandomIndex & ~0xFE00)];
        f32 randomPositionRange = data->mRandomPositionRange;
        f32 x11 = particle->mPosition.y + randomNormal->y * randomPositionRange;
        f32 x12 = particle->mPosition.z + randomNormal->z * randomPositionRange;
        particle->mPosition.x = particle->mPosition.x + randomNormal->x * randomPositionRange;
        particle->mPosition.y = x11;
        particle->mPosition.z = x12;
    }
    if (!emitterSet->mHasDirection) {
        f32 spreadAngle = data->mSpreadAngle;
        if (spreadAngle != 0.0f) {
            s32 random2 = emitter->mRandom;
            s32 nextRandom = random2 * 0x41C64E6D + 0x3039;
            emitter->mRandom = nextRandom;
            f32 minimumCos = 1.0f - spreadAngle * 0.011111111f;
            s32 angle = radToAngle((f32)(u32)random2 * 2.3283064e-10f * 2.0f * 3.1415927f);
            nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
            f32 x14 = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
            f32 angleSin = sinCosSample->mSin + sinCosSample->mSinStep * x14;
            f32 angleCos = sinCosSample->mCos + sinCosSample->mCosStep * x14;
            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
            f32 spreadY = minimumCos + (f32)(u32)nextRandom * 2.3283064e-10f * (1.0f - minimumCos);
            f32 x18 = 1.0f - spreadY * spreadY;
            f32 ringRadius = x18 <= 0.0f ? 0.0f : __builtin_sqrtf(x18);
            field<f32>(bd0, 0x20) = ringRadius * angleCos;
            field<f32>(bd0, 0x28) = ringRadius * angleSin;
            field<f32>(bd0, 0x24) = spreadY;
            f32 directionX = data->mDirection.x;
            f32 directionY = data->mDirection.y;
            f32 directionZ = data->mDirection.z;
            f32 x21 = 0.0f * directionX;
            f32 x22 = x21 + 1.0f * directionY + 0.0f * directionZ + 1.0f;
            if (x22 > 1.1920929e-7f) {
                f32 twiceHalfCos = __builtin_sqrtf(x22 * 2.0f);
                quatW = twiceHalfCos * 0.5f;
                f32 inverseTwiceHalfCos = 1.0f / twiceHalfCos;
                quatX = (1.0f * directionZ - 0.0f * directionY) * inverseTwiceHalfCos;
                quatY = (x21 - 0.0f * directionZ) * inverseTwiceHalfCos;
                quatZ = (0.0f * directionY - 1.0f * directionX) * inverseTwiceHalfCos;
            } else {
                quatY = 0.0f;
                quatX = 1.0f;
                quatZ = quatY;
                quatW = quatY;
            }
            field<f32>(bd0, 0x5C) = 0.0f;
            field<f32>(bd0, 0x6C) = 0.0f;
            field<f32>(bd0, 0x7C) = 0.0f;
            f32 quatFactor = 2.0f / (quatX * quatX + quatY * quatY + quatZ * quatZ + quatW * quatW);
            f32 quatYY = quatY * (quatY * quatFactor);
            f32 quatZZ = quatZ * (quatZ * quatFactor);
            f32 quatYZ = quatY * (quatZ * quatFactor);
            f32 quatXX = quatX * (quatX * quatFactor);
            f32 quatWY = quatW * (quatY * quatFactor);
            f32 quatWX = quatW * (quatX * quatFactor);
            f32 quatWZ = quatW * (quatZ * quatFactor);
            f32 quatXY = quatX * (quatY * quatFactor);
            f32 quatXZ = quatX * (quatZ * quatFactor);
            field<f32>(bd0, 0x50) = 1.0f - (quatYY + quatZZ);
            field<f32>(bd0, 0x54) = quatXY - quatWZ;
            field<f32>(bd0, 0x58) = quatXZ + quatWY;
            field<f32>(bd0, 0x68) = quatYZ - quatWX;
            field<f32>(bd0, 0x70) = quatXZ - quatWY;
            field<f32>(bd0, 0x74) = quatYZ + quatWX;
            field<f32>(bd0, 0x78) = 1.0f - (quatXX + quatYY);
            field<f32>(bd0, 0x80) = ringRadius * angleCos;
            field<f32>(bd0, 0x84) = spreadY;
            field<f32>(bd0, 0x88) = ringRadius * angleSin;
            field<f32>(bd0, 0x60) = quatXY + quatWZ;
            field<f32>(bd0, 0x64) = 1.0f - (quatXX + quatZZ);
            nn::math::VEC3Transform((sead::Vector3f*)((s32)bd0 + 32), (sead::Matrix34f*)((s32)bd0 + 0x50), (sead::Vector3f*)((s32)bd0 + 128));
            f32 y2 = particle->mVelocity.y;
            f32 z2 = particle->mVelocity.z;
            particle->mVelocity.x = (particle->mVelocity.x + field<f32>(bd0, 0x20) * directionSpeed) * speedRatio;
            particle->mVelocity.y = (y2 + field<f32>(bd0, 0x24) * directionSpeed) * speedRatio;
            particle->mVelocity.z = (z2 + field<f32>(bd0, 0x28) * directionSpeed) * speedRatio;
        } else {
            f32 x43 = (particle->mVelocity.y + data->mDirection.y * directionSpeed) * speedRatio;
            f32 x44 = (particle->mVelocity.z + data->mDirection.z * directionSpeed) * speedRatio;
            particle->mVelocity.x = (particle->mVelocity.x + data->mDirection.x * directionSpeed) * speedRatio;
            particle->mVelocity.y = x43;
            particle->mVelocity.z = x44;
        }
    } else {
        f32 x45 = (particle->mVelocity.y + emitterSet->mDirection.y * directionSpeed) * speedRatio;
        f32 x46 = (particle->mVelocity.z + emitterSet->mDirection.z * directionSpeed) * speedRatio;
        particle->mVelocity.x = (particle->mVelocity.x + emitterSet->mDirection.x * directionSpeed) * speedRatio;
        particle->mVelocity.y = x45;
        particle->mVelocity.z = x46;
    }
    sead::Vector3f* sRandomVectors2 = sRandomVectors;
    u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
    emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
    sead::Vector3f* randomVector = &sRandomVectors2[(velocityRandomIndex & ~0xFE00)];
    f32 x47 = data->mInheritedVelocityRatio;
    f32 x48 = particle->mVelocity.y + randomVector->y * data->mRandomVelocity.y;
    f32 x49 = particle->mVelocity.z + randomVector->z * data->mRandomVelocity.z;
    particle->mVelocity.x = particle->mVelocity.x + randomVector->x * data->mRandomVelocity.x;
    particle->mVelocity.y = x48;
    particle->mVelocity.z = x49;
    if (x47 != 0.0f) {
        field<s32>(bd0, 0x54) = bits(emitter->mMatrixRT.m[0][3]);
        field<s32>(bd0, 0x58) = bits(emitter->mMatrixRT.m[1][3]);
        field<s32>(bd0, 0x5C) = bits(emitter->mMatrixRT.m[2][3]);
        if (emitter->mFollowType == 0) {
            nn::math::MTX34Inverse((sead::Matrix34f*)bd0, &emitter->mMatrixSRT);
        } else {
            nn::math::MTX34Inverse((sead::Matrix34f*)bd0, &particle->mOwnMatrixSRT);
        }
        nn::math::VEC3Transform((sead::Vector3f*)((s32)bd0 + 0x3C), (sead::Matrix34f*)bd0, (sead::Vector3f*)((s32)bd0 + 0x54));
        if (emitter->mFollowType == 0) {
            nn::math::MTX34Inverse((sead::Matrix34f*)bd0, &emitter->mMatrixSRT);
        } else {
            nn::math::MTX34Inverse((sead::Matrix34f*)bd0, &particle->mOwnMatrixSRT);
        }
        nn::math::VEC3Transform((sead::Vector3f*)((s32)bd0 + 0x48), (sead::Matrix34f*)bd0, &emitter->mPrevPosition);
        f32 inheritedVelocityRatio = data->mInheritedVelocityRatio;
        f32 x74 = particle->mVelocity.x + (field<f32>(bd0, 0x3C) - field<f32>(bd0, 0x48)) * inheritedVelocityRatio;
        f32 x75 = particle->mVelocity.y + (field<f32>(bd0, 0x40) - field<f32>(bd0, 0x4C)) * inheritedVelocityRatio;
        particle->mVelocity.z = particle->mVelocity.z + (field<f32>(bd0, 0x44) - field<f32>(bd0, 0x50)) * inheritedVelocityRatio;
        particle->mVelocity.x = x74;
        particle->mVelocity.y = x75;
    }
    f32 addedY = emitterSet->mAddedVelocity.y;
    f32 addedZ = emitterSet->mAddedVelocity.z;
    f32 addedX = emitterSet->mAddedVelocity.x;
    f32 velocityZ = addedY * emitterSet->mMatrixRT.m[1][2] + addedZ * emitterSet->mMatrixRT.m[2][2] + (particle->mVelocity.z + addedX * emitterSet->mMatrixRT.m[0][2]);
    f32 velocityX = addedY * emitterSet->mMatrixRT.m[1][0] + addedZ * emitterSet->mMatrixRT.m[2][0] + (particle->mVelocity.x + addedX * emitterSet->mMatrixRT.m[0][0]);
    f32 velocityY = addedY * emitterSet->mMatrixRT.m[1][1] + addedZ * emitterSet->mMatrixRT.m[2][1] + (particle->mVelocity.y + addedX * emitterSet->mMatrixRT.m[0][1]);
    particle->mVelocity.z = velocityZ;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mAge = 0;
    particle->mDirection.z = velocityZ;
    particle->mDirection.x = velocityX;
    particle->mDirection.y = velocityY;
    s32 random3 = emitter->mRandom;
    s32 v13 = random3 * 0x41C64E6D + 0x3039;
    emitter->mRandom = v13;
    s32 particleLife = data->mParticleLife;
    particle->mRandom = random3;
    if (particleLife == 0x7FFFFFFF) {
        particle->mLife = 0x7FFFFFFF;
    } else {
        s32 randomParticleLife = data->mRandomParticleLife;
        emitter->mRandom = v13 * 0x41C64E6D + 0x3039;
        particle->mLife = toInt((emitter->mParticleLife - (f32)(v13 * (randomParticleLife >> 0x1F) + (randomParticleLife * 0 + (s32)(((s64)((u64)(u32)v13 * (u32)randomParticleLife)) >> 32)))) * emitter->mController->mLifeRatio);
    }
    s32 random4 = emitter->mRandom;
    emitter->mRandom = random4 * 0x41C64E6D + 0x3039;
    f32 randomScaleRatio = data->mRandomScaleRatio;
    f32 emissionScaleX = emitterSet->mEmissionScale.x;
    f32 emissionScaleY = emitterSet->mEmissionScale.y;
    s32 lastFrame = particle->mLife - 1;
    field<s32>(bd0, 0x4) = lastFrame;
    f32 randomScale = 1.0f - randomScaleRatio * ((f32)(u32)random4 * 2.3283064e-10f);
    if (lastFrame == 0) {
        nw::eft::AlphaAnim* alphaAnim = particle->mAlphaAnim;
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        alphaAnim->mEndFrame = 0x7FFFFFFF;
        alphaAnim->mStartFrame = -1;
        alphaAnim->mStartVelocity = 0.0f;
        alphaAnim->mEndVelocity = 0.0f;
        f32 peakAlpha = data->mPeakAlpha;
        scaleAnim->mStartFrame = -1;
        scaleAnim->mEndFrame = 0x7FFFFFFF;
        s32 sZeroVector2Guard2 = sZeroVector2Guard;
        particle->mAlpha = peakAlpha;
        if ((sZeroVector2Guard2 & 1) != 0) {
            zeroVelocity = &sZeroVector2;
            particle->mScaleAnim->mStartVelocity = *zeroVelocity;
            if ((sZeroVector2Guard & 1) != 0) goto L241;
        } else {
            s32 v15 = __cxa_guard_acquire(&sZeroVector2Guard);
            if (v15 == 0) {
                zeroVelocity = &sZeroVector2;
                particle->mScaleAnim->mStartVelocity = *zeroVelocity;
                if ((sZeroVector2Guard & 1) != 0) goto L241;
            } else {
                sZeroVector2.x = 0.0f;
                sZeroVector2.y = 0.0f;
                zeroVelocity = &sZeroVector2;
                particle->mScaleAnim->mStartVelocity = *zeroVelocity;
                if ((sZeroVector2Guard & 1) != 0) goto L241;
            }
        }
        v17 = __cxa_guard_acquire(&sZeroVector2Guard);
        if (v17 != 0) {
            zeroVelocity->x = 0.0f;
            zeroVelocity->y = 0.0f;
        }
    L241:;
        nw::eft::ScaleAnim* scaleAnim2 = particle->mScaleAnim;
        f32 y5 = zeroVelocity->y;
        scaleAnim2->mEndVelocity.x = zeroVelocity->x;
        scaleAnim2->mEndVelocity.y = y5;
        s32 anims = emitter->mAnims;
        if (anims != 0) {
            s32 anim = anims + 8;
            if (anims + 8 != 0) {
                s32 animNum = field<s32>(anims, 0x4);
                s32 i = 0;
                if (animNum != 0) {
                    while (field<s32>(anim, 0x8) != 0x11) {
                        i++;
                        if ((u32)animNum <= (u32)i) goto L263;
                        if (i != 0) anim += field<s32>(anim, 0x10);
                    }
                    f32 x90 = data->mPeakScale.y * emitter->mParticleScale.y * (emissionScaleY * randomScale);
                    particle->mScale.x = data->mPeakScale.x * emitter->mParticleScale.x * (emissionScaleX * randomScale);
                    particle->mScale.y = x90;
                    goto L2A9;
                }
            }
        }
    L263:;
        f32 x91 = data->mPeakScale.y * data->mParticleScale.y * (emissionScaleY * randomScale);
        particle->mScale.x = data->mPeakScale.x * data->mParticleScale.x * (emissionScaleX * randomScale);
        particle->mScale.y = x91;
    } else {
        s32 v21 = field<s32>(bd0, 0x4);
        nw::eft::AlphaAnim* alphaAnim2 = particle->mAlphaAnim;
        s32 v22 = (s32)(((s64)0x51EB851F * (data->mAlphaStartPercent * v21)) >> 32);
        s32 v23 = (s32)(((s64)0x51EB851F * (data->mAlphaEndPercent * v21)) >> 32);
        s32 alphaStartFrame = (v22 >> 5) - (v22 >> 0x1F);
        alphaAnim2->mStartFrame = alphaStartFrame;
        alphaAnim2->mEndFrame = (v23 >> 5) - (v23 >> 0x1F);
        if (v22 >> 5 == v22 >> 0x1F) {
            alphaAnim2->mStartVelocity = 0.0f;
        } else {
            alphaAnim2->mStartVelocity = data->mAlphaStartChange / (f32)alphaStartFrame;
        }
        nw::eft::AlphaAnim* alphaAnim3 = particle->mAlphaAnim;
        if (data->mAlphaEndPercent == 0x64) {
            alphaAnim3->mEndVelocity = 0.0f;
        } else {
            alphaAnim3->mEndVelocity = data->mAlphaEndChange / (f32)(field<s32>(bd0, 0x4) - alphaAnim3->mEndFrame);
        }
        f32 peakAlpha2 = data->mPeakAlpha;
        f32 startVelocity = particle->mAlphaAnim->mStartVelocity;
        s32 v25 = (s32)(((s64)0x51EB851F * (data->mScaleStartPercent * field<s32>(bd0, 0x4))) >> 32);
        s32 v26 = (s32)(((s64)0x51EB851F * (data->mScaleEndPercent * field<s32>(bd0, 0x4))) >> 32);
        nw::eft::ScaleAnim* scaleAnim3 = particle->mScaleAnim;
        s32 scaleEndFrame = (v26 >> 5) - (v26 >> 0x1F);
        scaleAnim3->mStartFrame = (v25 >> 5) - (v25 >> 0x1F);
        scaleAnim3->mEndFrame = scaleEndFrame;
        f32 startChangeY = data->mScaleStartChange.y;
        s32 v28 = field<s32>(bd0, 0x4) - scaleEndFrame;
        f32 startChangeX = data->mScaleStartChange.x;
        f32 endChangeX = data->mScaleEndChange.x;
        f32 peakScaleY = data->mPeakScale.y;
        f32 inverseEndLength = 1.0f / (f32)v28;
        f32 endVelocityY = data->mScaleEndChange.y * inverseEndLength;
        f32 inverseStartLength = 1.0f / (f32)scaleAnim3->mStartFrame;
        f32 peakScaleX = data->mPeakScale.x;
        particle->mAlpha = peakAlpha2 - startVelocity;
        s32 anims2 = emitter->mAnims;
        if (anims2 != 0) {
            v28 = anims2 + 8;
            startScaleX = peakScaleX - startChangeX * inverseStartLength;
            startScaleY = peakScaleY - startChangeY * inverseStartLength;
            if (anims2 + 8 == 0) goto L290;
        } else {
            startScaleX = peakScaleX - startChangeX * inverseStartLength;
            startScaleY = peakScaleY - startChangeY * inverseStartLength;
            if (anims2 == 0) goto L290;
        }
        v29 = field<s32>(anims2, 0x4);
        j = 0;
        if (v29 != 0) {
            while (field<s32>(v28, 0x8) != 0x11) {
                j++;
                if ((u32)v29 <= (u32)j) goto L290;
                if (j != 0) v28 += field<s32>(v28, 0x10);
            }
            f32 particleScaleY = emitter->mParticleScale.y;
            f32 particleScaleX = emitter->mParticleScale.x;
            nw::eft::ScaleAnim* scaleAnim5 = particle->mScaleAnim;
            scaleAnim3->mStartVelocity.x = particleScaleX * (startChangeX * inverseStartLength * (emissionScaleX * randomScale));
            scaleAnim5->mStartVelocity.y = particleScaleY * (startChangeY * inverseStartLength * (emissionScaleY * randomScale));
            scaleAnim5->mEndVelocity.x = particleScaleX * (endChangeX * inverseEndLength * (emissionScaleX * randomScale));
            scaleAnim5->mEndVelocity.y = particleScaleY * (endVelocityY * (emissionScaleY * randomScale));
            particle->mScale.x = particleScaleX * (startScaleX * (emissionScaleX * randomScale));
            particle->mScale.y = particleScaleY * (startScaleY * (emissionScaleY * randomScale));
            goto L2A9;
        }
    L290:;
        nw::eft::ScaleAnim* scaleAnim4 = particle->mScaleAnim;
        scaleAnim3->mStartVelocity.x = data->mParticleScale.x * (startChangeX * inverseStartLength * (emissionScaleX * randomScale));
        scaleAnim4->mStartVelocity.y = data->mParticleScale.y * (startChangeY * inverseStartLength * (emissionScaleY * randomScale));
        scaleAnim4->mEndVelocity.x = data->mParticleScale.x * (endChangeX * inverseEndLength * (emissionScaleX * randomScale));
        scaleAnim4->mEndVelocity.y = data->mParticleScale.y * (endVelocityY * (emissionScaleY * randomScale));
        f32 x100 = data->mParticleScale.y * (startScaleY * (emissionScaleY * randomScale));
        particle->mScale.x = data->mParticleScale.x * (startScaleX * (emissionScaleX * randomScale));
        particle->mScale.y = x100;
    }
L2A9:;
    s32 random5 = emitter->mRandom;
    s32 v30 = random5 * 0x41C64E6D + 0x3039;
    f32 rotationX = data->mParticleRotation.x + emitterSet->mParticleRotation.x + data->mRandomParticleRotation.x * ((f32)(u32)random5 * 2.3283064e-10f);
    s32 v31 = v30 * 0x41C64E6D + 0x3039;
    particle->mRotation.x = rotationX;
    s32 v32 = v31 * 0x41C64E6D + 0x3039;
    f32 rotationY = data->mParticleRotation.y + emitterSet->mParticleRotation.y + data->mRandomParticleRotation.y * ((f32)(u32)v30 * 2.3283064e-10f);
    particle->mRotation.y = rotationY;
    f32 rotationZ = data->mParticleRotation.z + emitterSet->mParticleRotation.z + data->mRandomParticleRotation.z * ((f32)(u32)v31 * 2.3283064e-10f);
    s32 v33 = v32 * 0x41C64E6D + 0x3039;
    particle->mRotation.z = rotationZ;
    s32 v34 = v33 * 0x41C64E6D + 0x3039;
    f32 angularVelocityX = data->mAngularVelocity.x + data->mRandomAngularVelocity.x * ((f32)(u32)v32 * 2.3283064e-10f);
    s32 v35 = v34 * 0x41C64E6D + 0x3039;
    particle->mAngularVelocity.x = angularVelocityX;
    f32 angularVelocityY = data->mAngularVelocity.y + data->mRandomAngularVelocity.y * ((f32)(u32)v33 * 2.3283064e-10f);
    particle->mAngularVelocity.y = angularVelocityY;
    emitter->mRandom = v35;
    bool isXDirectionRandom = data->mIsRotationDirectionRandom[0];
    f32 angularVelocityZ = data->mAngularVelocity.z + data->mRandomAngularVelocity.z * ((f32)(u32)v34 * 2.3283064e-10f);
    particle->mAngularVelocity.z = angularVelocityZ;
    if (isXDirectionRandom) {
        emitter->mRandom = v35 * 0x41C64E6D + 0x3039;
        if ((f32)(u32)v35 * 2.3283064e-10f > 0.5f) {
            particle->mRotation.x = -rotationX;
            particle->mAngularVelocity.x = -angularVelocityX;
        }
    }
    if (data->mIsRotationDirectionRandom[1]) {
        s32 random6 = emitter->mRandom;
        emitter->mRandom = random6 * 0x41C64E6D + 0x3039;
        if ((f32)(u32)random6 * 2.3283064e-10f > 0.5f) {
            particle->mRotation.y = -rotationY;
            particle->mAngularVelocity.y = -angularVelocityY;
        }
    }
    if (data->mIsRotationDirectionRandom[2]) {
        s32 random7 = emitter->mRandom;
        emitter->mRandom = random7 * 0x41C64E6D + 0x3039;
        if ((f32)(u32)random7 * 2.3283064e-10f > 0.5f) {
            particle->mRotation.z = -rotationZ;
            particle->mAngularVelocity.z = -angularVelocityZ;
        }
    }
    if (data->mColorTypes[0] == 1) {
        u32 random8 = particle->mRandom;
        s32 v37 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)random8)) >> 32) >> 1;
        s32 colorSource = (s32)((u8*)data + random8 * 16 - v37 * 48);
        f32 x108 = field<f32>(colorSource, 0x430);
        f32 x109 = field<f32>(colorSource, 0x434);
        particle->mColor.z = field<f32>(colorSource, 0x438);
        particle->mColor.x = x108;
        particle->mColor.y = x109;
    } else {
        copy<3>(&particle->mColor, (void*)data->mColors);
    }
    if (data->mColorTypes[1] == 1) {
        u32 random9 = particle->mRandom;
        s32 v39 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)random9)) >> 32) >> 1;
        s32 subColorSource = (s32)((u8*)data + random9 * 16 - v39 * 48);
        f32 x110 = field<f32>(subColorSource, 0x460);
        f32 x111 = field<f32>(subColorSource, 0x464);
        particle->mSubColor.z = field<f32>(subColorSource, 0x468);
        particle->mSubColor.x = x110;
        particle->mSubColor.y = x111;
    } else {
        copy<3>(&particle->mSubColor, &data->mColors[3]);
    }
    s32 random10 = emitter->mRandom;
    f32 randomScrollX = data->mTextureAnims[0].mRandomScroll.x;
    s32 v41 = random10 * 0x41C64E6D + 0x3039;
    particle->mTextureScroll.x = data->mTextureAnims[0].mScroll.x + randomScrollX - (f32)(u32)random10 * randomScrollX * 4.656613e-10f;
    f32 randomScrollY = data->mTextureAnims[0].mRandomScroll.y;
    s32 v42 = v41 * 0x41C64E6D + 0x3039;
    s32 v43 = v42 * 0x41C64E6D + 0x3039;
    particle->mTextureScroll.y = data->mTextureAnims[0].mScroll.y + randomScrollY - (f32)(u32)v41 * randomScrollY * 4.656613e-10f;
    f32 randomScaleX = data->mTextureAnims[0].mRandomScale.x;
    particle->mTextureScale.x = data->mTextureAnims[0].mScale.x + randomScaleX - (f32)(u32)v42 * randomScaleX * 4.656613e-10f;
    f32 randomScaleY = data->mTextureAnims[0].mRandomScale.y;
    s32 v44 = v43 * 0x41C64E6D + 0x3039;
    s32 v45 = v44 * 0x41C64E6D + 0x3039;
    s32 v46 = v45 * 0x41C64E6D + 0x3039;
    particle->mTextureScale.y = data->mTextureAnims[0].mScale.y + randomScaleY - (f32)(u32)v43 * randomScaleY * 4.656613e-10f;
    f32 randomRotation = data->mTextureAnims[0].mRandomRotation;
    particle->mTextureRotation = data->mTextureAnims[0].mRotation + randomRotation - (f32)(u32)v44 * randomRotation * 4.656613e-10f;
    f32 randomSubScrollX = data->mTextureAnims[1].mRandomScroll.x;
    particle->mSubTextureScroll.x = data->mTextureAnims[1].mScroll.x + randomSubScrollX - (f32)(u32)v45 * randomSubScrollX * 4.656613e-10f;
    f32 randomSubScrollY = data->mTextureAnims[1].mRandomScroll.y;
    s32 v47 = v46 * 0x41C64E6D + 0x3039;
    s32 v48 = v47 * 0x41C64E6D + 0x3039;
    particle->mSubTextureScroll.y = data->mTextureAnims[1].mScroll.y + randomSubScrollY - (f32)(u32)v46 * randomSubScrollY * 4.656613e-10f;
    f32 randomSubScaleX = data->mTextureAnims[1].mRandomScale.x;
    particle->mSubTextureScale.x = data->mTextureAnims[1].mScale.x + randomSubScaleX - (f32)(u32)v47 * randomSubScaleX * 4.656613e-10f;
    f32 randomSubScaleY = data->mTextureAnims[1].mRandomScale.y;
    s32 v49 = v48 * 0x41C64E6D + 0x3039;
    s32 v50 = v49 * 0x41C64E6D + 0x3039;
    particle->mSubTextureScale.y = data->mTextureAnims[1].mScale.y + randomSubScaleY - (f32)(u32)v48 * randomSubScaleY * 4.656613e-10f;
    emitter->mRandom = v50;
    f32 randomRotation2 = data->mTextureAnims[1].mRandomRotation;
    u8 randomPatternNum = data->mTextureAnims[0].mRandomPatternNum;
    particle->mSubTextureRotation = data->mTextureAnims[1].mRotation + randomRotation2 - (f32)(u32)v49 * randomRotation2 * 4.656613e-10f;
    if (randomPatternNum <= 1) {
        particle->mTextureOffset.x = 0.0f;
        particle->mTextureOffset.y = 0.0f;
    } else {
        emitter->mRandom = v50 * 0x41C64E6D + 0x3039;
        s32 pattern = v50 * (randomPatternNum >> 0x1F) + (randomPatternNum * 0 + (s32)(((s64)((u64)(u32)v50 * (u32)randomPatternNum)) >> 32));
        u8 columnNum = data->mTextureAnims[0].mColumnNum;
        f32 x116 = data->mTextureAnims[0].mPatternSize.y * (f32)(pattern / columnNum);
        particle->mTextureOffset.x = data->mTextureAnims[0].mPatternSize.x * (f32)(pattern % columnNum);
        particle->mTextureOffset.y = x116;
    }
    u8 randomPatternNum2 = data->mTextureAnims[1].mRandomPatternNum;
    if (randomPatternNum2 <= 1) {
        particle->mSubTextureOffset.x = 0.0f;
        particle->mSubTextureOffset.y = 0.0f;
    } else {
        s32 random11 = emitter->mRandom;
        emitter->mRandom = random11 * 0x41C64E6D + 0x3039;
        s32 subPattern = random11 * (randomPatternNum2 >> 0x1F) + (randomPatternNum2 * 0 + (s32)(((s64)((u64)(u32)random11 * (u32)randomPatternNum2)) >> 32));
        u8 columnNum2 = data->mTextureAnims[1].mColumnNum;
        f32 x117 = data->mTextureAnims[1].mPatternSize.y * (f32)(subPattern / columnNum2);
        particle->mSubTextureOffset.x = data->mTextureAnims[1].mPatternSize.x * (f32)(subPattern % columnNum2);
        particle->mSubTextureOffset.y = x117;
    }
    if (data->mBillboardType == 5) particle->mStripe = sEmitterCalcSystem->allocStripe(emitter, particle);
    particle->mEmitter = emitter;
    particle->mChildEmitCounter = 1000000.0f;
    particle->mFade = 1.0f;
    particle->mScaleFactor = 1.0f;
    if ((s32)(emitter->mData->mFlags & 0x400) == 0) {
        nw::eft::Particle* particles = emitter->mParticles;
        if (!particles) {
            emitter->mParticles = particle;
            particle->mPrev = NULL;
            particle->mNext = NULL;
        } else {
            particles->mPrev = particle;
            emitter->mParticles = particle;
            particle->mPrev = NULL;
            particle->mNext = particles;
        }
        if (!emitter->mLastParticle) emitter->mLastParticle = particle;
    } else {
        nw::eft::Particle* lastParticle = emitter->mLastParticle;
        if (!lastParticle) {
            emitter->mLastParticle = particle;
            particle->mPrev = NULL;
            particle->mNext = NULL;
        } else {
            lastParticle->mNext = particle;
            emitter->mLastParticle = particle;
            particle->mPrev = lastParticle;
            particle->mNext = NULL;
        }
        if (!emitter->mParticles) emitter->mParticles = particle;
    }
    emitter->mParticleNum++;
}

nw::eft::Particle* nw::eft::EmitterCalc::emitPoint(nw::eft::EmitterInstance* emitter)
{
    f32 directionX;
    f32 directionY;
    nw::eft::Particle* result;
    f32 y;
    f32 z;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    f32 emissionRate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    s32 frame = emitter->mFrame;
    f32 x2 = emitter->mEmissionRest + emissionRate;
    emitter->mEmissionRest = x2;
    if (frame == 0 && x2 < 1.0f && emissionRate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 particleNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)particleNum;
    if (particleNum == 0) {
        result = NULL;
    } else {
        nw::eft::Particle* firstParticle = NULL;
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        s32 i = (s32)firstParticle;
        if (particleNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    if (!firstParticle) firstParticle = newParticle;
                    newParticle->mData = data;
                    s32 zeroVector3Guard = sZeroVector3Guard;
                    newParticle->mStripe = NULL;
                    if ((zeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
                        sZeroVector3.x = 0.0f;
                        sZeroVector3.y = 0.0f;
                        sZeroVector3.z = 0.0f;
                    }
                    y = sZeroVector3.y;
                    z = sZeroVector3.z;
                    newParticle->mPosition.x = sZeroVector3.x;
                    newParticle->mPosition.y = y;
                    newParticle->mPosition.z = z;
                    f32 directionZ = 0.0f;
                    u16 positionRandomIndex = emitter->mPositionRandomIndex;
                    sead::Vector3f* sRandomNormals2 = sRandomNormals;
                    emitter->mPositionRandomIndex = positionRandomIndex + 1;
                    sead::Vector3f* randomNormal = &sRandomNormals2[(positionRandomIndex & ~0xFE00)];
                    f32 x5 = data->mHorizontalSpeed;
                    f32 velocityY = randomNormal->y * outwardSpeed;
                    f32 z2 = randomNormal->z;
                    newParticle->mVelocity.x = randomNormal->x * outwardSpeed;
                    newParticle->mVelocity.y = velocityY;
                    newParticle->mVelocity.z = z2 * outwardSpeed;
                    if (x5 != directionZ) {
                        f32 positionX = newParticle->mPosition.x;
                        f32 positionZ = newParticle->mPosition.z;
                        f32 positionY = directionZ;
                        if (positionX * positionX + directionZ * directionZ + positionZ * positionZ <= 1.1754944e-38f) {
                            s32 random = emitter->mRandom;
                            s32 nextRandom = random * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            positionX = (f32)(u32)random * 2.3283064e-10f * 2.0f - 1.0f;
                            positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 x9 = positionZ;
                        f32 squaredLength = positionX * positionX + positionY * positionY + x9 * x9;
                        if (squaredLength == directionZ) {
                            directionX = directionZ;
                            directionY = directionZ;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                            directionX = positionX * inverseLength;
                            directionY = positionY * inverseLength;
                            directionZ = x9 * inverseLength;
                        }
                        f32 horizontalSpeed = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + directionX * horizontalSpeed;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + directionY * horizontalSpeed;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + directionZ * horizontalSpeed;
                    }
                    if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                        nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                    } else {
                        nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                    }
                }
                i++;
            } while (i < particleNum);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}

void nw::eft::EmitterCalc::addParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    if ((s32)(emitter->mData->mFlags & 0x400) == 0) {
        nw::eft::Particle* particles = emitter->mParticles;
        if (!particles) {
            emitter->mParticles = particle;
            particle->mPrev = NULL;
            particle->mNext = NULL;
        } else {
            particles->mPrev = particle;
            particle->mNext = emitter->mParticles;
            emitter->mParticles = particle;
            particle->mPrev = NULL;
        }
        if (!emitter->mLastParticle) emitter->mLastParticle = particle;
    } else {
        nw::eft::Particle* lastParticle = emitter->mLastParticle;
        if (!lastParticle) {
            emitter->mLastParticle = particle;
            particle->mPrev = NULL;
        } else {
            lastParticle->mNext = particle;
            particle->mPrev = emitter->mLastParticle;
            emitter->mLastParticle = particle;
        }
        particle->mNext = NULL;
        if (!emitter->mParticles) emitter->mParticles = particle;
    }
    emitter->mParticleNum++;
}

// The shorter form for simple particles: no random place, no spread of the direction, no stripe and one texture without patterns.
void nw::eft::EmitterCalc::initializeCompactParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    f32 y;
    sead::Vector2f* zeroVelocity;
    nw::eft::EmitterData* data = emitter->mData;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    f32 randomSpeedRatio = data->mRandomSpeedRatio * emitterSet->mRandomSpeedRatio;
    s32 followType = emitter->mFollowType;
    f32 directionSpeed = data->mDirectionSpeed * emitterSet->mDirectionSpeedRatio;
    particle->mType = cEffectParticleType_Compact;
    particle->mEmitter = emitter;
    f32 speedRatio = 1.0f - randomSpeedRatio * ((f32)(u32)random * 2.3283064e-10f);
    if (followType == 0) {
        particle->mMatrixRT = &emitter->mMatrixRT;
        particle->mMatrixSRT = &emitter->mMatrixSRT;
    } else {
        nn::math::MTX34Copy(&particle->mOwnMatrixRT, &emitter->mMatrixRT);
        nn::math::MTX34Copy(&particle->mOwnMatrixSRT, &emitter->mMatrixSRT);
        particle->mMatrixRT = &particle->mOwnMatrixRT;
        particle->mMatrixSRT = &particle->mOwnMatrixSRT;
    }
    if (!emitterSet->mHasDirection) {
        f32 x12 = (particle->mVelocity.y + data->mDirection.y * directionSpeed) * speedRatio;
        f32 x13 = (particle->mVelocity.z + data->mDirection.z * directionSpeed) * speedRatio;
        particle->mVelocity.x = (particle->mVelocity.x + data->mDirection.x * directionSpeed) * speedRatio;
        particle->mVelocity.y = x12;
        particle->mVelocity.z = x13;
    } else {
        f32 x14 = (particle->mVelocity.y + emitterSet->mDirection.y * directionSpeed) * speedRatio;
        f32 x15 = (particle->mVelocity.z + emitterSet->mDirection.z * directionSpeed) * speedRatio;
        particle->mVelocity.x = (particle->mVelocity.x + emitterSet->mDirection.x * directionSpeed) * speedRatio;
        particle->mVelocity.y = x14;
        particle->mVelocity.z = x15;
    }
    sead::Vector3f* sRandomVectors2 = sRandomVectors;
    u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
    emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
    sead::Vector3f* randomVector = &sRandomVectors2[(velocityRandomIndex & ~0xFE00)];
    f32 velocityX = particle->mVelocity.x + randomVector->x * data->mRandomVelocity.x;
    f32 velocityY = particle->mVelocity.y + randomVector->y * data->mRandomVelocity.y;
    f32 x18 = particle->mVelocity.z + randomVector->z * data->mRandomVelocity.z;
    f32 inheritedVelocityRatio = data->mInheritedVelocityRatio;
    particle->mVelocity.x = velocityX;
    particle->mVelocity.y = velocityY;
    particle->mVelocity.z = x18;
    if (inheritedVelocityRatio != 0.0f) {
        velocityY = velocityY + velocityY * inheritedVelocityRatio;
        x18 = x18 + x18 * inheritedVelocityRatio;
        particle->mVelocity.x = velocityX + velocityX * inheritedVelocityRatio;
        particle->mVelocity.y = velocityY;
        particle->mVelocity.z = x18;
    }
    y = emitterSet->mAddedVelocity.y;
    f32 addedZ = emitterSet->mAddedVelocity.z;
    f32 addedX = emitterSet->mAddedVelocity.x;
    f32 x20 = x18 + addedX * emitterSet->mMatrixRT.m[0][2];
    f32 x21 = y * emitterSet->mMatrixRT.m[1][2] + addedZ * emitterSet->mMatrixRT.m[2][2];
    f32 x22 = velocityY + addedX * emitterSet->mMatrixRT.m[0][1];
    f32 x23 = y * emitterSet->mMatrixRT.m[1][1] + addedZ * emitterSet->mMatrixRT.m[2][1];
    f32 x24 = particle->mVelocity.x + addedX * emitterSet->mMatrixRT.m[0][0];
    f32 x25 = y * emitterSet->mMatrixRT.m[1][0] + addedZ * emitterSet->mMatrixRT.m[2][0];
    particle->mAge = 0;
    particle->mVelocity.z = x21 + x20;
    particle->mVelocity.x = x25 + x24;
    particle->mVelocity.y = x23 + x22;
    particle->mDirection.z = x21 + x20;
    particle->mDirection.x = x25 + x24;
    particle->mDirection.y = x23 + x22;
    sead::Random* random2 = nw::eft::getRandom();
    u32 stateX = random2->mX;
    u32 y2 = random2->mY;
    u32 z2 = random2->mZ;
    u32 w = random2->mW;
    s32 v3 = stateX ^ stateX << 0xB;
    s32 randomValue = v3 ^ (u32)v3 >> 8 ^ (w ^ w >> 0x13);
    random2->mW = randomValue;
    random2->mZ = w;
    random2->mX = y2;
    random2->mY = z2;
    s32 particleLife = data->mParticleLife;
    particle->mRandom = randomValue;
    if (particleLife == 0x7FFFFFFF) {
        particle->mLife = 0x7FFFFFFF;
    } else {
        s32 random3 = emitter->mRandom;
        s32 randomParticleLife = data->mRandomParticleLife;
        emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
        particle->mLife = toInt((emitter->mParticleLife - (f32)(random3 * (randomParticleLife >> 0x1F) + (randomParticleLife * 0 + (s32)(((s64)((u64)(u32)random3 * (u32)randomParticleLife)) >> 32)))) * emitter->mController->mLifeRatio);
    }
    s32 random4 = emitter->mRandom;
    emitter->mRandom = random4 * 0x41C64E6D + 0x3039;
    s32 lastFrame = particle->mLife - 1;
    f32 randomScale = 1.0f - data->mRandomScaleRatio * ((f32)(u32)random4 * 2.3283064e-10f);
    f32 scaleX = emitterSet->mEmissionScale.x * randomScale;
    f32 scaleY = emitterSet->mEmissionScale.y * randomScale;
    if (lastFrame == 0) {
        nw::eft::AlphaAnim* alphaAnim = particle->mAlphaAnim;
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        alphaAnim->mStartFrame = -1;
        alphaAnim->mEndFrame = 0x7FFFFFFF;
        alphaAnim->mStartVelocity = 0.0f;
        alphaAnim->mEndVelocity = 0.0f;
        f32 peakAlpha = data->mPeakAlpha;
        scaleAnim->mStartFrame = -1;
        scaleAnim->mEndFrame = 0x7FFFFFFF;
        s32 sZeroVector2Guard2 = sZeroVector2Guard;
        particle->mAlpha = peakAlpha;
        if ((sZeroVector2Guard2 & 1) != 0) {
            zeroVelocity = &sZeroVector2;
            particle->mScaleAnim->mStartVelocity = *zeroVelocity;
            if ((sZeroVector2Guard & 1) != 0) goto L243;
        } else if (__cxa_guard_acquire(&sZeroVector2Guard) == 0) {
            zeroVelocity = &sZeroVector2;
            particle->mScaleAnim->mStartVelocity = *zeroVelocity;
            if ((sZeroVector2Guard & 1) != 0) goto L243;
        } else {
            sZeroVector2.x = 0.0f;
            sZeroVector2.y = 0.0f;
            zeroVelocity = &sZeroVector2;
            particle->mScaleAnim->mStartVelocity = *zeroVelocity;
            if ((sZeroVector2Guard & 1) != 0) goto L243;
        }
        if (__cxa_guard_acquire(&sZeroVector2Guard) != 0) {
            zeroVelocity->x = 0.0f;
            zeroVelocity->y = 0.0f;
        }
    L243:;
        nw::eft::ScaleAnim* scaleAnim2 = particle->mScaleAnim;
        f32 y3 = zeroVelocity->y;
        scaleAnim2->mEndVelocity.x = zeroVelocity->x;
        scaleAnim2->mEndVelocity.y = y3;
        f32 x38 = data->mPeakScale.y * data->mParticleScale.y * scaleY;
        particle->mScale.x = data->mPeakScale.x * data->mParticleScale.x * scaleX;
        particle->mScale.y = x38;
    } else {
        nw::eft::AlphaAnim* alphaAnim2 = particle->mAlphaAnim;
        s32 v8 = (s32)(((s64)0x51EB851F * (data->mAlphaEndPercent * lastFrame)) >> 32);
        s32 v9 = (s32)(((s64)0x51EB851F * (data->mAlphaStartPercent * lastFrame)) >> 32);
        s32 alphaStartFrame = (v9 >> 5) - (v9 >> 0x1F);
        alphaAnim2->mStartFrame = alphaStartFrame;
        alphaAnim2->mEndFrame = (v8 >> 5) - (v8 >> 0x1F);
        if (v9 >> 5 == v9 >> 0x1F) {
            alphaAnim2->mStartVelocity = 0.0f;
        } else {
            alphaAnim2->mStartVelocity = data->mAlphaStartChange / (f32)alphaStartFrame;
        }
        nw::eft::AlphaAnim* alphaAnim3 = particle->mAlphaAnim;
        if (data->mAlphaEndPercent == 0x64) {
            alphaAnim3->mEndVelocity = 0.0f;
        } else {
            alphaAnim3->mEndVelocity = data->mAlphaEndChange / (f32)(lastFrame - alphaAnim3->mEndFrame);
        }
        s32 v11 = (s32)(((s64)0x51EB851F * (data->mScaleStartPercent * lastFrame)) >> 32);
        s32 v12 = (s32)(((s64)0x51EB851F * (data->mScaleEndPercent * lastFrame)) >> 32);
        nw::eft::ScaleAnim* scaleAnim3 = particle->mScaleAnim;
        f32 startVelocity = particle->mAlphaAnim->mStartVelocity;
        f32 peakAlpha2 = data->mPeakAlpha;
        scaleAnim3->mStartFrame = 0;
        nw::eft::ScaleAnim* scaleAnim4 = particle->mScaleAnim;
        scaleAnim3->mEndFrame = 0;
        s32 scaleEndFrame = (v12 >> 5) - (v12 >> 0x1F);
        scaleAnim3->mStartFrame = (v11 >> 5) - (v11 >> 0x1F);
        scaleAnim3->mEndFrame = scaleEndFrame;
        f32 inverseStartLength = 1.0f / (f32)scaleAnim4->mStartFrame;
        f32 startChangeX = data->mScaleStartChange.x * inverseStartLength;
        f32 startChangeY = data->mScaleStartChange.y * inverseStartLength;
        f32 inverseEndLength = 1.0f / (f32)(lastFrame - scaleEndFrame);
        f32 peakScaleX = data->mPeakScale.x;
        f32 endChangeY = data->mScaleEndChange.y * inverseEndLength;
        f32 startScaleY = data->mPeakScale.y - startChangeY;
        f32 endChangeX = data->mScaleEndChange.x * inverseEndLength * scaleX;
        scaleAnim4->mStartVelocity.x = data->mParticleScale.x * (startChangeX * scaleX);
        particle->mScaleAnim->mStartVelocity.y = data->mParticleScale.y * (startChangeY * scaleY);
        particle->mScaleAnim->mEndVelocity.x = data->mParticleScale.x * endChangeX;
        particle->mScaleAnim->mEndVelocity.y = data->mParticleScale.y * (endChangeY * scaleY);
        f32 x47 = data->mParticleScale.x;
        f32 y4 = data->mParticleScale.y;
        particle->mAlpha = peakAlpha2 - startVelocity;
        particle->mScale.x = x47 * ((peakScaleX - startChangeX) * scaleX);
        particle->mScale.y = y4 * (startScaleY * scaleY);
    }
    s32 random5 = emitter->mRandom;
    s32 v14 = random5 * 0x41C64E6D + 0x3039;
    s32 v15 = v14 * 0x41C64E6D + 0x3039;
    f32 rotationX = data->mParticleRotation.x + emitterSet->mParticleRotation.x + data->mRandomParticleRotation.x * ((f32)(u32)random5 * 2.3283064e-10f);
    particle->mRotation.x = rotationX;
    f32 rotationY = data->mParticleRotation.y + emitterSet->mParticleRotation.y + data->mRandomParticleRotation.y * ((f32)(u32)v14 * 2.3283064e-10f);
    s32 v16 = v15 * 0x41C64E6D + 0x3039;
    particle->mRotation.y = rotationY;
    s32 v17 = v16 * 0x41C64E6D + 0x3039;
    f32 rotationZ = data->mParticleRotation.z + emitterSet->mParticleRotation.z + data->mRandomParticleRotation.z * ((f32)(u32)v15 * 2.3283064e-10f);
    particle->mRotation.z = rotationZ;
    f32 angularVelocityX = data->mAngularVelocity.x + data->mRandomAngularVelocity.x * ((f32)(u32)v16 * 2.3283064e-10f);
    s32 v18 = v17 * 0x41C64E6D + 0x3039;
    particle->mAngularVelocity.x = angularVelocityX;
    s32 nextRandom = v18 * 0x41C64E6D + 0x3039;
    f32 angularVelocityY = data->mAngularVelocity.y + data->mRandomAngularVelocity.y * ((f32)(u32)v17 * 2.3283064e-10f);
    particle->mAngularVelocity.y = angularVelocityY;
    emitter->mRandom = nextRandom;
    bool isXDirectionRandom = data->mIsRotationDirectionRandom[0];
    f32 angularVelocityZ = data->mAngularVelocity.z + data->mRandomAngularVelocity.z * ((f32)(u32)v18 * 2.3283064e-10f);
    particle->mAngularVelocity.z = angularVelocityZ;
    if (isXDirectionRandom) {
        emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
        if ((f32)(u32)nextRandom * 2.3283064e-10f > 0.5f) {
            particle->mRotation.x = -rotationX;
            particle->mAngularVelocity.x = -angularVelocityX;
        }
    }
    if (data->mIsRotationDirectionRandom[1]) {
        s32 random6 = emitter->mRandom;
        emitter->mRandom = random6 * 0x41C64E6D + 0x3039;
        if ((f32)(u32)random6 * 2.3283064e-10f > 0.5f) {
            particle->mRotation.y = -rotationY;
            particle->mAngularVelocity.y = -angularVelocityY;
        }
    }
    if (data->mIsRotationDirectionRandom[2]) {
        s32 random7 = emitter->mRandom;
        emitter->mRandom = random7 * 0x41C64E6D + 0x3039;
        if ((f32)(u32)random7 * 2.3283064e-10f > 0.5f) {
            particle->mRotation.z = -rotationZ;
            particle->mAngularVelocity.z = -angularVelocityZ;
        }
    }
    if (data->mColorTypes[0] == 1) {
        u32 random8 = particle->mRandom;
        s32 v21 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)random8)) >> 32) >> 1;
        s32 colorSource = (s32)((u8*)data + random8 * 16 - v21 * 48);
        f32 x54 = field<f32>(colorSource, 0x430);
        f32 x55 = field<f32>(colorSource, 0x434);
        particle->mColor.z = field<f32>(colorSource, 0x438);
        particle->mColor.x = x54;
        particle->mColor.y = x55;
    } else {
        copy<3>(&particle->mColor, (void*)data->mColors);
    }
    if (data->mColorTypes[1] == 1) {
        u32 random9 = particle->mRandom;
        s32 v23 = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)random9)) >> 32) >> 1;
        s32 subColorSource = (s32)((u8*)data + random9 * 16 - v23 * 48);
        f32 x56 = field<f32>(subColorSource, 0x460);
        f32 x57 = field<f32>(subColorSource, 0x464);
        particle->mSubColor.z = field<f32>(subColorSource, 0x468);
        particle->mSubColor.x = x56;
        particle->mSubColor.y = x57;
    } else {
        copy<3>(&particle->mSubColor, &data->mColors[3]);
    }
    s32 random10 = emitter->mRandom;
    f32 randomScrollX = data->mTextureAnims[0].mRandomScroll.x;
    s32 v25 = random10 * 0x41C64E6D + 0x3039;
    s32 v26 = v25 * 0x41C64E6D + 0x3039;
    s32 v27 = v26 * 0x41C64E6D + 0x3039;
    particle->mTextureScroll.x = data->mTextureAnims[0].mScroll.x + randomScrollX - (f32)(u32)random10 * randomScrollX * 4.656613e-10f;
    f32 randomScrollY = data->mTextureAnims[0].mRandomScroll.y;
    particle->mTextureScroll.y = data->mTextureAnims[0].mScroll.y + randomScrollY - (f32)(u32)v25 * randomScrollY * 4.656613e-10f;
    f32 randomScaleX = data->mTextureAnims[0].mRandomScale.x;
    s32 v28 = v27 * 0x41C64E6D + 0x3039;
    particle->mTextureScale.x = data->mTextureAnims[0].mScale.x + randomScaleX - (f32)(u32)v26 * randomScaleX * 4.656613e-10f;
    f32 randomScaleY = data->mTextureAnims[0].mRandomScale.y;
    particle->mTextureScale.y = data->mTextureAnims[0].mScale.y + randomScaleY - (f32)(u32)v27 * randomScaleY * 4.656613e-10f;
    emitter->mRandom = v28 * 0x41C64E6D + 0x3039;
    f32 randomRotation = data->mTextureAnims[0].mRandomRotation;
    f32 rotation = data->mTextureAnims[0].mRotation;
    particle->mTextureOffset = data->mTextureAnims[0].mScrollVelocity;
    particle->mFade = 1.0f;
    particle->mScaleFactor = 1.0f;
    particle->mTextureRotation = rotation + randomRotation - (f32)(u32)v28 * randomRotation * 4.656613e-10f;
    nw::eft::EmitterCalc::addParticle(emitter, particle);
}

nw::eft::Particle* nw::eft::EmitterCalc::emitCircle(nw::eft::EmitterInstance* emitter)
{
    f32 directionX;
    f32 directionY;
    nw::eft::Particle* result;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 frame = emitter->mFrame;
    f32 emissionRate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    nw::eft::EmitterData* data = emitter->mData;
    f32 x2 = emitter->mEmissionRest + emissionRate;
    emitter->mEmissionRest = x2;
    if (frame == 0 && x2 < 1.0f && emissionRate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 particleNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)particleNum;
    if (particleNum == 0) {
        result = NULL;
    } else {
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 sweepAngle = (f32)(u32)data->mSweepAngle * 1.4629181e-9f;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.y;
        f32 x7 = (f32)data->mSweepStart * 1.4629181e-9f;
        if (data->mHasRandomSweepStart) {
            s32 random = emitter->mRandom;
            emitter->mRandom = random * 0x41C64E6D + 0x3039;
            x7 = (f32)(u32)random * 2.3283064e-10f * 3.1415927f * 2.0f;
        }
        nw::eft::Particle* firstParticle = NULL;
        s32 i = (s32)firstParticle;
        if (particleNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    if (!firstParticle) firstParticle = newParticle;
                    newParticle->mData = data;
                    s32 random2 = emitter->mRandom;
                    newParticle->mStripe = NULL;
                    emitter->mRandom = random2 * 0x41C64E6D + 0x3039;
                    s32 angle = radToAngle(x7 + (f32)(u32)random2 * 2.3283064e-10f * sweepAngle);
                    f32 x8 = 0.0f;
                    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                    f32 x9 = data->mHorizontalSpeed;
                    f32 sinStep = sinCosSample->mSinStep;
                    f32 cos = sinCosSample->mCos;
                    f32 cosStep = sinCosSample->mCosStep;
                    f32 fraction = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                    f32 sin = sinCosSample->mSin;
                    newParticle->mPosition.y = x8;
                    f32 angleSin = sin + sinStep * fraction;
                    f32 angleCos = cos + cosStep * fraction;
                    f32 positionX = angleSin * radiusX;
                    newParticle->mPosition.x = positionX;
                    newParticle->mPosition.z = angleCos * radiusZ;
                    newParticle->mVelocity.z = angleCos * outwardSpeed;
                    newParticle->mVelocity.x = angleSin * outwardSpeed;
                    newParticle->mVelocity.y = x8;
                    if (x9 != x8) {
                        f32 positionY = x8;
                        f32 positionZ = newParticle->mPosition.z;
                        if (positionX * positionX + positionY * positionY + positionZ * positionZ <= 1.1754944e-38f) {
                            s32 random3 = emitter->mRandom;
                            s32 nextRandom = random3 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            positionX = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                            positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 squaredLength = positionX * positionX + positionY * positionY + positionZ * positionZ;
                        if (squaredLength == x8) {
                            directionX = x8;
                            directionY = x8;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                            directionX = positionX * inverseLength;
                            directionY = positionY * inverseLength;
                            x8 = positionZ * inverseLength;
                        }
                        f32 horizontalSpeed = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + directionX * horizontalSpeed;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + directionY * horizontalSpeed;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + x8 * horizontalSpeed;
                    }
                    if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                        nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                    } else {
                        nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                    }
                }
                i++;
            } while (i < particleNum);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}

nw::eft::Particle* nw::eft::EmitterCalc::emitSphere(nw::eft::EmitterInstance* emitter)
{
    sead::Vector3f normal;
    sead::Matrix34f rotation;
    sead::Vector3f unrotatedNormal;
    f32 x10;
    f32 angleCos;
    f32 x13;
    f32 quatY;
    f32 quatX;
    f32 quatZ;
    f32 quatW;
    nw::eft::Particle* result;
    f32 directionX;
    f32 directionY;
    f32 startAngle;
    f32 sweepAngle;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 frame = emitter->mFrame;
    f32 emissionRate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    nw::eft::EmitterData* data = emitter->mData;
    f32 emissionTotal = emitter->mEmissionRest + emissionRate;
    emitter->mEmissionRest = emissionTotal;
    if (frame == 0 && emissionTotal < 1.0f && emissionRate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 particleNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)particleNum;
    if (particleNum == 0) {
        result = NULL;
    } else {
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 radiusY = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
        if (data->mHasVolumeLatitude) {
            startAngle = 0.0f;
            sweepAngle = startAngle;
        } else {
            sweepAngle = (f32)(u32)data->mSweepAngle * 1.4629181e-9f;
            if (!data->mHasRandomSweepStart) {
                startAngle = (f32)data->mSweepStart * 1.4629181e-9f;
            } else {
                s32 random = emitter->mRandom;
                emitter->mRandom = random * 0x41C64E6D + 0x3039;
                startAngle = (f32)(u32)random * 2.3283064e-10f * 3.1415927f * 2.0f;
            }
        }
        nw::eft::Particle* firstParticle = NULL;
        s32 i = (s32)firstParticle;
        if (particleNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    if (!firstParticle) firstParticle = newParticle;
                    bool hasVolumeLatitude = data->mHasVolumeLatitude;
                    newParticle->mStripe = NULL;
                    newParticle->mData = data;
                    s32 random2 = emitter->mRandom;
                    if (!hasVolumeLatitude) {
                        emitter->mRandom = random2 * 0x41C64E6D + 0x3039;
                        s32 angle = radToAngle(startAngle + (f32)(u32)random2 * 2.3283064e-10f * sweepAngle);
                        nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                        f32 fraction = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                        x10 = sinCosSample->mSin + sinCosSample->mSinStep * fraction;
                        angleCos = sinCosSample->mCos + sinCosSample->mCosStep * fraction;
                    } else {
                        emitter->mRandom = random2 * 0x41C64E6D + 0x3039;
                        s32 fullAngle = radToAngle((f32)(u32)random2 * 2.3283064e-10f * 3.1415927f * 2.0f);
                        nw::eft::SinCosSample* sinCosSample2 = &sEffectSinCosTable[((u32)fullAngle >> 0x18)];
                        f32 x12 = (f32)(u32)(fullAngle & 0xFFFFFF) * 5.9604645e-8f;
                        x10 = sinCosSample2->mSin + sinCosSample2->mSinStep * x12;
                        angleCos = sinCosSample2->mCos + sinCosSample2->mCosStep * x12;
                    }
                    if (!data->mHasVolumeLatitude) {
                        s32 random3 = emitter->mRandom;
                        emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
                        x13 = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                    } else {
                        s32 latitude = radToAngle(data->mVolumeLatitude);
                        s32 random4 = emitter->mRandom;
                        nw::eft::SinCosSample* sinCosSample3 = &sEffectSinCosTable[((u32)latitude >> 0x18)];
                        emitter->mRandom = random4 * 0x41C64E6D + 0x3039;
                        x13 = 1.0f - (1.0f - (sinCosSample3->mCos + sinCosSample3->mCosStep * ((f32)(u32)(latitude & 0xFFFFFF) * 5.9604645e-8f))) * ((f32)(u32)random4 * 2.3283064e-10f);
                    }
                    f32 squaredRingRadius = 1.0f - x13 * x13;
                    f32 ringRadius = squaredRingRadius <= 0.0f ? 0.0f : __builtin_sqrtf(squaredRingRadius);
                    f32 normalX = ringRadius * x10;
                    f32 normalZ = ringRadius * angleCos;
                    normal.x = normalX;
                    normal.z = normalZ;
                    normal.y = x13;
                    if (data->mHasVolumeLatitude && (data->mVolumeLatitudeDirection.x != 0.0f || bits(data->mVolumeLatitudeDirection.y) != 0x3F800000 || data->mVolumeLatitudeDirection.z != 0.0f)) {
                        f32 axisX = data->mVolumeLatitudeDirection.x;
                        f32 axisY = data->mVolumeLatitudeDirection.y;
                        f32 axisZ = data->mVolumeLatitudeDirection.z;
                        f32 cosPlusOne = 0.0f * axisX + 1.0f * axisY + 0.0f * axisZ + 1.0f;
                        if (cosPlusOne > 1.1920929e-7f) {
                            f32 twiceHalfCos = __builtin_sqrtf(cosPlusOne * 2.0f);
                            quatW = twiceHalfCos * 0.5f;
                            f32 inverseTwiceHalfCos = 1.0f / twiceHalfCos;
                            quatX = (1.0f * axisZ - 0.0f * axisY) * inverseTwiceHalfCos;
                            quatY = (0.0f * axisX - 0.0f * axisZ) * inverseTwiceHalfCos;
                            quatZ = (0.0f * axisY - 1.0f * axisX) * inverseTwiceHalfCos;
                        } else {
                            quatY = 0.0f;
                            quatX = 1.0f;
                            quatZ = quatY;
                            quatW = quatY;
                        }
                        rotation.m[0][3] = 0.0f;
                        rotation.m[1][3] = 0.0f;
                        rotation.m[2][3] = 0.0f;
                        f32 x26 = 2.0f / (quatX * quatX + quatY * quatY + quatZ * quatZ + quatW * quatW);
                        f32 quatYY = quatY * (quatY * x26);
                        f32 x28 = quatZ * (quatZ * x26);
                        f32 x29 = quatX * (quatX * x26);
                        f32 x30 = quatW * (quatX * x26);
                        f32 x31 = quatW * (quatY * x26);
                        f32 quatYZ = quatY * (quatZ * x26);
                        f32 quatXY = quatX * (quatY * x26);
                        f32 quatWZ = quatW * (quatZ * x26);
                        f32 quatXZ = quatX * (quatZ * x26);
                        rotation.m[0][0] = 1.0f - (quatYY + x28);
                        rotation.m[0][1] = quatXY - quatWZ;
                        rotation.m[0][2] = quatXZ + x31;
                        rotation.m[1][2] = quatYZ - x30;
                        rotation.m[2][0] = quatXZ - x31;
                        rotation.m[2][1] = quatYZ + x30;
                        rotation.m[2][2] = 1.0f - (x29 + quatYY);
                        unrotatedNormal.x = normalX;
                        unrotatedNormal.y = x13;
                        unrotatedNormal.z = normalZ;
                        rotation.m[1][0] = quatXY + quatWZ;
                        rotation.m[1][1] = 1.0f - (x29 + x28);
                        nn::math::VEC3Transform(&normal, &rotation, &unrotatedNormal);
                    }
                    f32 directionZ = 0.0f;
                    f32 positionX = normal.x * radiusX;
                    f32 x42 = data->mHorizontalSpeed;
                    newParticle->mPosition.x = positionX;
                    newParticle->mPosition.y = normal.y * radiusY;
                    newParticle->mPosition.z = normal.z * radiusZ;
                    newParticle->mVelocity.x = normal.x * outwardSpeed;
                    newParticle->mVelocity.y = normal.y * outwardSpeed;
                    newParticle->mVelocity.z = normal.z * outwardSpeed;
                    if (x42 != directionZ) {
                        f32 positionZ = newParticle->mPosition.z;
                        f32 positionY = directionZ;
                        if (positionX * positionX + directionZ * directionZ + positionZ * positionZ <= 1.1754944e-38f) {
                            s32 random5 = emitter->mRandom;
                            s32 nextRandom = random5 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            positionX = (f32)(u32)random5 * 2.3283064e-10f * 2.0f - 1.0f;
                            positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 squaredLength = positionX * positionX + positionY * positionY + positionZ * positionZ;
                        if (squaredLength == directionZ) {
                            directionX = directionZ;
                            directionY = directionZ;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                            directionX = positionX * inverseLength;
                            directionY = positionY * inverseLength;
                            directionZ = positionZ * inverseLength;
                        }
                        f32 horizontalSpeed = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + directionX * horizontalSpeed;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + directionY * horizontalSpeed;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + directionZ * horizontalSpeed;
                    }
                    if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                        nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                    } else {
                        nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                    }
                }
                i++;
            } while (i < particleNum);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}
