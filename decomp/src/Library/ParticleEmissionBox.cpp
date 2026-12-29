#include "Library/ParticleEmissionBox.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

static u32 nextRandom(nw::eft::EmitterInstance* emitter)
{
    u32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    return random;
}

// From 0 to 1.
static f32 nextRandomF32(nw::eft::EmitterInstance* emitter)
{
    return (f32)nextRandom(emitter) * 2.3283064e-10f;
}

// From -1 to 1.
static f32 nextRandomRatio(nw::eft::EmitterInstance* emitter)
{
    return (f32)nextRandom(emitter) * 2.3283064e-10f * 2.0f - 1.0f;
}

nw::eft::Particle* nw::eft::EmitterCalc::emitFillBox(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;

    f32 rate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    emitter->mEmissionRest += rate;
    if (emitter->mFrame == 0 && emitter->mEmissionRest < 1.0f && rate != 0.0f) emitter->mEmissionRest = 1.0f;
    s32 emissionNum = data->mEmitsByDistance ? 1 : toInt(emitter->mEmissionRest);
    emitter->mEmissionRest -= (f32)emissionNum;
    if (emissionNum == 0) return NULL;

    f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
    f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
    f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
    f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
    nw::eft::Particle* firstParticle = NULL;
    f32 directionX = 0.0f;
    f32 directionY = 0.0f;
    f32 directionZ = 0.0f;
    for (s32 i = 0; i < emissionNum; ++i) {
        nw::eft::Particle* particle = sEmitterCalcSystem->allocParticle(emitter->mCalc->getParticleType());
        if (particle == NULL) continue;
        if (firstParticle == NULL) firstParticle = particle;
        particle->mData = data;
        particle->mStripe = NULL;

        // How much of each half is left out in the middle.
        f32 hollow = 1.0f - data->mCaliber;
        if (hollow == 1.0f) hollow = 0.999f;
        f32 x;
        f32 y;
        f32 z;
        if (hollow == 0.0f) {
            x = nextRandomRatio(emitter) * sizeX;
            y = nextRandomRatio(emitter) * sizeY;
            z = nextRandomRatio(emitter) * sizeZ;
        } else {
            // A corner of the box around the hollow consists of three slabs, taken as often as they are big.
            const f32 thickness = 1.0f - hollow;
            const f32 slab = (1.0f - hollow * hollow * hollow) * nextRandomF32(emitter);
            if (slab < thickness) {
                x = nextRandomF32(emitter);
                y = hollow + nextRandomF32(emitter) * thickness;
                z = nextRandomF32(emitter);
            } else if (slab < thickness + thickness * hollow) {
                x = hollow + nextRandomF32(emitter) * thickness;
                y = nextRandomF32(emitter) * hollow;
                z = nextRandomF32(emitter);
            } else {
                x = nextRandomF32(emitter) * hollow;
                y = nextRandomF32(emitter) * hollow;
                z = hollow + nextRandomF32(emitter) * thickness;
            }
            if (nextRandomF32(emitter) < 0.5f) x = -x;
            if (nextRandomF32(emitter) < 0.5f) y = -y;
            if (nextRandomF32(emitter) < 0.5f) z = -z;
            x *= sizeX;
            y *= sizeY;
            z *= sizeZ;
        }
        particle->mPosition.x = x;
        particle->mPosition.y = y;
        particle->mPosition.z = z;

        // The game sets no direction for a particle in the center: what is left in the registers then.
        if (x != 0.0f || y != 0.0f || z != 0.0f) {
            f32 inverseLength = 1.0f / __builtin_sqrtf(x * x + y * y + z * z);
            directionX = x * inverseLength;
            directionY = y * inverseLength;
            directionZ = z * inverseLength;
        }
        particle->mVelocity.x = directionX * outwardSpeed;
        particle->mVelocity.y = directionY * outwardSpeed;
        particle->mVelocity.z = directionZ * outwardSpeed;

        if (data->mHorizontalSpeed != 0.0f) {
            sead::Vector3f horizontal;
            horizontal.x = x;
            horizontal.y = 0.0f;
            horizontal.z = z;
            if (x * x + z * z <= 1.1754944e-38f) {
                horizontal.x = nextRandomRatio(emitter);
                horizontal.z = nextRandomRatio(emitter);
            }
            f32 lengthSq = horizontal.x * horizontal.x + horizontal.z * horizontal.z;
            if (lengthSq != 0.0f) {
                f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                particle->mVelocity.x += horizontal.x * inverseLength * data->mHorizontalSpeed;
                particle->mVelocity.y += horizontal.y * inverseLength * data->mHorizontalSpeed;
                particle->mVelocity.z += horizontal.z * inverseLength * data->mHorizontalSpeed;
            }
        }

        if ((emitter->mData->mFlags & 0x400000) != 0) {
            nw::eft::EmitterCalc::initializeCompactParticle(emitter, particle);
        } else {
            nw::eft::EmitterCalc::initializeParticle(emitter, particle);
        }
    }
    emitter->mAnimFlags |= 8;
    return firstParticle;
}

nw::eft::Particle* nw::eft::EmitterCalc::emitCylinder(nw::eft::EmitterInstance* emitter)
{
    f32 directionX;
    f32 x19;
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
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 halfHeight = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
        f32 sweepAngle = (f32)(u32)data->mSweepAngle * 1.4629181e-9f;
        f32 x8 = (f32)data->mSweepStart * 1.4629181e-9f;
        if (data->mHasRandomSweepStart) {
            s32 random = emitter->mRandom;
            emitter->mRandom = random * 0x41C64E6D + 0x3039;
            x8 = (f32)(u32)random * 2.3283064e-10f * 3.1415927f * 2.0f;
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
                    s32 heightRandom = random2 * 0x41C64E6D + 0x3039;
                    emitter->mRandom = heightRandom;
                    s32 angle = radToAngle(x8 + (f32)(u32)random2 * 2.3283064e-10f * sweepAngle);
                    f32 x9 = data->mHorizontalSpeed;
                    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                    f32 sin = sinCosSample->mSin;
                    f32 sinStep = sinCosSample->mSinStep;
                    f32 cos = sinCosSample->mCos;
                    f32 cosStep = sinCosSample->mCosStep;
                    newParticle->mVelocity.y = 0.0f;
                    emitter->mRandom = heightRandom * 0x41C64E6D + 0x3039;
                    f32 fraction = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                    f32 angleSin = sin + sinStep * fraction;
                    f32 angleCos = cos + cosStep * fraction;
                    f32 x13 = angleSin * radiusX;
                    newParticle->mPosition.x = x13;
                    newParticle->mPosition.z = angleCos * radiusZ;
                    newParticle->mPosition.y = ((f32)(u32)heightRandom * 2.3283064e-10f * 2.0f - 1.0f) * halfHeight;
                    newParticle->mVelocity.x = angleSin * outwardSpeed;
                    newParticle->mVelocity.z = angleCos * outwardSpeed;
                    if (x9 != 0.0f) {
                        f32 directionZ = 0.0f;
                        f32 positionZ = angleCos * radiusZ;
                        if (x13 * x13 + directionZ * directionZ + positionZ * positionZ <= 1.1754944e-38f) {
                            s32 random3 = emitter->mRandom;
                            s32 nextRandom = random3 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            x13 = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                            positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 positionY = directionZ;
                        f32 squaredLength = x13 * x13 + positionY * positionY + positionZ * positionZ;
                        if (squaredLength == directionZ) {
                            directionX = directionZ;
                            x19 = directionZ;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                            directionX = x13 * inverseLength;
                            x19 = positionY * inverseLength;
                            directionZ = positionZ * inverseLength;
                        }
                        f32 horizontalSpeed = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + directionX * horizontalSpeed;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + x19 * horizontalSpeed;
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

nw::eft::Particle* nw::eft::EmitterCalc::removeParticle(nw::eft::Particle* particle)
{
    return nw::eft::removeParticle(particle);
}
