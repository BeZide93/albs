#include "Actor/Npc/NpcHinox.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Angle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::eft::Particle* nw::eft::EmitterCalc::emitFillCylinder(nw::eft::EmitterInstance* emitter)
{
    f32 directionX;
    f32 directionY;
    nw::eft::Particle* result;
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
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 sweepAngle = (f32)(u32)data->mSweepAngle * 1.4629181e-9f;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 halfHeight = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
        f32 startAngle = (f32)data->mSweepStart * 1.4629181e-9f;
        if (data->mHasRandomSweepStart) {
            s32 random = emitter->mRandom;
            emitter->mRandom = random * 0x41C64E6D + 0x3039;
            startAngle = (f32)(u32)random * 2.3283064e-10f * 3.1415927f * 2.0f;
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
                    s32 depthRandom = random2 * 0x41C64E6D + 0x3039;
                    emitter->mRandom = depthRandom;
                    s32 angle = radToAngle(startAngle + (f32)(u32)random2 * 2.3283064e-10f * sweepAngle);
                    f32 hollowRatio = 1.0f - data->mCaliber;
                    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                    f32 sinStep = sinCosSample->mSinStep;
                    f32 cosStep = sinCosSample->mCosStep;
                    f32 randomRatio = (f32)(u32)depthRandom * 2.3283064e-10f;
                    f32 sin = sinCosSample->mSin;
                    f32 cos = sinCosSample->mCos;
                    s32 heightRandom = depthRandom * 0x41C64E6D + 0x3039;
                    emitter->mRandom = heightRandom;
                    f32 x11 = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                    f32 squaredDepth = randomRatio + hollowRatio * hollowRatio * (1.0f - randomRatio);
                    f32 angleSin = sin + sinStep * x11;
                    f32 angleCos = cos + cosStep * x11;
                    if (!(squaredDepth <= 0.0f)) x11 = __builtin_sqrtf(squaredDepth);
                    f32 horizontalSpeed = data->mHorizontalSpeed;
                    f32 depth = squaredDepth <= 0.0f ? 0.0f : x11;
                    newParticle->mVelocity.x = angleSin * outwardSpeed;
                    newParticle->mVelocity.z = angleCos * outwardSpeed;
                    f32 directionZ = 0.0f;
                    emitter->mRandom = heightRandom * 0x41C64E6D + 0x3039;
                    newParticle->mVelocity.y = directionZ;
                    f32 positionX = angleSin * depth * radiusX;
                    newParticle->mPosition.z = angleCos * depth * radiusZ;
                    newParticle->mPosition.x = positionX;
                    newParticle->mPosition.y = ((f32)(u32)heightRandom * 2.3283064e-10f * 2.0f - 1.0f) * halfHeight;
                    if (horizontalSpeed != directionZ) {
                        f32 positionZ = newParticle->mPosition.z;
                        if (positionX * positionX + directionZ * directionZ + positionZ * positionZ <= 1.1754944e-38f) {
                            s32 random3 = emitter->mRandom;
                            s32 nextRandom = random3 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            positionX = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                            positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 positionY = directionZ;
                        f32 x19 = positionX;
                        f32 squaredLength = positionX * positionX + positionY * positionY + positionZ * positionZ;
                        if (squaredLength == directionZ) {
                            directionX = directionZ;
                            directionY = directionZ;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                            directionX = x19 * inverseLength;
                            directionY = positionY * inverseLength;
                            directionZ = positionZ * inverseLength;
                        }
                        f32 horizontalSpeed2 = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + directionX * horizontalSpeed2;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + directionY * horizontalSpeed2;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + directionZ * horizontalSpeed2;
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
