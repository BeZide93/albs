#include "Library/EmitterComplexCalc.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/LiverCounterParts.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Effect/FieldCollisionData.hpp"
#include "Library/Effect/FieldConvergenceData.hpp"
#include "Library/Effect/FieldMagnetData.hpp"
#include "Library/Effect/FieldPosAddData.hpp"
#include "Library/Effect/FieldRandomData.hpp"
#include "Library/Effect/FieldSpinData.hpp"
#include "Library/Effect/ParticleRenderer.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/Effect/StripeHistory.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterCommands.hpp"
#include "Library/EmitterCompactCalc.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleEmission.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Library/S_00716270_970.hpp"
#include "Math/Angle.hpp"
#include "Math/InvertMatrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern sead::Vector3f* sSphereDivide64Tables[63];
extern s32 sSphereDirectionTables[4];

// Writes the vector with a length of 1, or the fallback if it has no length.
void nw::eft::normalizeOr(sead::Vector3f* out, sead::Vector3f* vector, sead::Vector3f* fallback)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 lengthSq = x * x + y * y + z * z;
    if (lengthSq != 0.0f) {
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
        out->x = x * inverseLength;
        out->y = y * inverseLength;
        out->z = z * inverseLength;
        return;
    }
    f32 x4 = fallback->x;
    f32 y2 = fallback->y;
    out->z = fallback->z;
    out->x = x4;
    out->y = y2;
}

// Takes a particle out of its emitter's list, frees its stripe and returns the next particle.
nw::eft::Particle* nw::eft::removeParticle(nw::eft::Particle* particle)
{
    nw::eft::Particle* next2;
    nw::eft::Particle* prev3;
    nw::eft::Particle* next3;
    nw::eft::Particle* prev;
    nw::eft::Particle* prev2;
    nw::eft::Particle* next = particle->mNext;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    if (particle->mType == cEffectParticleType_Child) {
        emitter->mChildNum--;
        prev = particle->mPrev;
        if (prev) {
            next2 = particle->mNext;
            if (next2) goto LF;
        }
        if (emitter->mChildren == particle) {
            emitter->mChildren = particle->mNext;
            next3 = particle->mNext;
            if (next3) goto L39;
            emitter->mLastChild = NULL;
            goto L45;
        }
        if (emitter->mLastChild != particle) goto L45;
        emitter->mLastChild = prev;
        prev2 = particle->mPrev;
        if (prev2) goto L43;
        emitter->mChildren = NULL;
        goto L45;
    }
    emitter->mParticleNum--;
    prev = particle->mPrev;
    if (prev) {
        next2 = particle->mNext;
        if (next2) goto LF;
    }
    if (emitter->mParticles == particle) {
        emitter->mParticles = particle->mNext;
        next3 = particle->mNext;
        if (next3) goto L39;
        emitter->mLastParticle = NULL;
        goto L45;
    }
    if (emitter->mLastParticle != particle) goto L45;
    emitter->mLastParticle = prev;
    prev2 = particle->mPrev;
    if (prev2) goto L43;
    emitter->mParticles = NULL;
    goto L45;
LF:;
    prev->mNext = next2;
    prev3 = particle->mPrev;
    next3 = particle->mNext;
    goto L25;
L43:;
    prev2->mNext = particle->mNext;
    goto L45;
L39:;
    prev3 = particle->mPrev;
L25:;
    next3->mPrev = prev3;
L45:;
    nw::eft::ParticleStripe* stripe = particle->mStripe;
    particle->mData = NULL;
    if (stripe) particle->mEmitter->mEmitterSet->mSystem->freeStripe(stripe);
    return next;
}

// Emits particles from the outline of a flat rectangle, as many as the emission rate asks for.
static u32 nextRandom(nw::eft::EmitterInstance* emitter)
{
    u32 random = emitter->mRandom;
    emitter->mRandom = random * 0x41C64E6D + 0x3039;
    return random;
}

// From -1 to 1.
static f32 nextRandomRatio(nw::eft::EmitterInstance* emitter)
{
    return (f32)nextRandom(emitter) * 2.3283064e-10f * 2.0f - 1.0f;
}

nw::eft::Particle* nw::eft::emitRectangle(nw::eft::EmitterInstance* emitter)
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
    f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.y;
    f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
    nw::eft::Particle* firstParticle = NULL;
    f32 directionX = 0.0f;
    f32 directionZ = 0.0f;
    for (s32 i = 0; i < emissionNum; ++i) {
        nw::eft::Particle* particle = sEmitterCalcSystem->allocParticle(emitter->mCalc->getParticleType());
        if (particle == NULL) continue;
        if (firstParticle == NULL) firstParticle = particle;
        particle->mData = data;
        particle->mStripe = NULL;

        bool isOnSideX = nextRandom(emitter) >= 0x7FFFFFFF;
        bool isNegative = nextRandom(emitter) >= 0x7FFFFFFF;
        f32 x = sizeX * nextRandomRatio(emitter);
        f32 z = sizeZ * nextRandomRatio(emitter);
        if (isOnSideX) {
            x = isNegative ? -sizeX : sizeX;
        } else {
            z = isNegative ? -sizeZ : sizeZ;
        }
        particle->mPosition.x = x;
        particle->mPosition.y = 0.0f;
        particle->mPosition.z = z;

        // The game sets no direction for a particle in the center: what is left in the registers then.
        if (x != 0.0f || z != 0.0f) {
            f32 inverseLength = 1.0f / __builtin_sqrtf(x * x + z * z);
            directionX = x * inverseLength;
            directionZ = z * inverseLength;
        }
        particle->mVelocity.x = directionX * outwardSpeed;
        particle->mVelocity.y = 0.0f;
        particle->mVelocity.z = directionZ * outwardSpeed;

        if (data->mHorizontalSpeed != 0.0f) {
            f32 horizontalX = x;
            f32 horizontalZ = z;
            if (x * x + z * z <= 1.1754944e-38f) {
                horizontalX = nextRandomRatio(emitter);
                horizontalZ = nextRandomRatio(emitter);
            }
            f32 lengthSq = horizontalX * horizontalX + horizontalZ * horizontalZ;
            if (lengthSq != 0.0f) {
                f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                particle->mVelocity.x += horizontalX * inverseLength * data->mHorizontalSpeed;
                particle->mVelocity.z += horizontalZ * inverseLength * data->mHorizontalSpeed;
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

// Lets the particle's alpha and size waver along a wave table.
void nw::eft::applyFluctuation(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    nw::eft::EmitterData* data = emitter->mData;
    s32 fluctuation = (s32)((u8*)data + data->mFluctuationOffset);
    f32 factor = 1.0f - sWaveTable[(particle->mRandom * field<s32>(fluctuation, 0x8) + toInt((f32)particle->mAge * field<f32>(fluctuation, 0x4)) & 0x7F)] * field<f32>(fluctuation, 0x0);
    if ((data->mFluctuationFlags & 2) != 0) particle->mFade = factor;
    if ((data->mFluctuationFlags & 4) != 0) particle->mScaleFactor = factor;
}

// Emits particles from inside a flat circle or a part of one; the caliber is the width of the ring that is left.
nw::eft::Particle* nw::eft::emitFillCircle(nw::eft::EmitterInstance* emitter)
{
    f32 normalizedX;
    f32 normalizedY;
    nw::eft::Particle* result;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    f32 rate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    s32 frame = emitter->mFrame;
    f32 x2 = emitter->mEmissionRest + rate;
    emitter->mEmissionRest = x2;
    if (frame == 0 && x2 < 1.0f && rate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 emitNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)emitNum;
    if (emitNum == 0) {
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
        s32 emittedNum = (s32)firstParticle;
        if (emitNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    if (!firstParticle) firstParticle = newParticle;
                    newParticle->mData = data;
                    s32 random2 = emitter->mRandom;
                    newParticle->mStripe = NULL;
                    s32 radiusRandom = random2 * 0x41C64E6D + 0x3039;
                    emitter->mRandom = radiusRandom;
                    s32 angle = radToAngle(x7 + (f32)(u32)random2 * 2.3283064e-10f * sweepAngle);
                    f32 innerRadius = 1.0f - data->mCaliber;
                    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                    f32 sinStep = sinCosSample->mSinStep;
                    f32 cos = sinCosSample->mCos;
                    f32 cosStep = sinCosSample->mCosStep;
                    f32 ratio = (f32)(u32)radiusRandom * 2.3283064e-10f;
                    f32 sin = sinCosSample->mSin;
                    emitter->mRandom = radiusRandom * 0x41C64E6D + 0x3039;
                    f32 angleFraction = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                    f32 radiusSq = ratio + innerRadius * innerRadius * (1.0f - ratio);
                    f32 horizontalSpeed = data->mHorizontalSpeed;
                    f32 radius = radiusSq <= 0.0f ? 0.0f : __builtin_sqrtf(radiusSq);
                    f32 offsetX = radius * (sin + sinStep * angleFraction);
                    f32 offsetZ = radius * (cos + cosStep * angleFraction);
                    f32 normalizedZ = 0.0f;
                    newParticle->mPosition.y = normalizedZ;
                    newParticle->mVelocity.y = normalizedZ;
                    f32 directionX = offsetX * radiusX;
                    newParticle->mPosition.x = directionX;
                    newParticle->mPosition.z = offsetZ * radiusZ;
                    newParticle->mVelocity.x = offsetX * outwardSpeed;
                    newParticle->mVelocity.z = offsetZ * outwardSpeed;
                    if (horizontalSpeed != normalizedZ) {
                        f32 directionZ = offsetZ * radiusZ;
                        if (directionX * directionX + normalizedZ * normalizedZ + directionZ * directionZ <= 1.1754944e-38f) {
                            s32 random3 = emitter->mRandom;
                            s32 nextRandom = random3 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            directionX = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                            directionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 directionY = normalizedZ;
                        f32 x19 = directionX * directionX + directionY * directionY + directionZ * directionZ;
                        if (x19 == normalizedZ) {
                            normalizedX = normalizedZ;
                            normalizedY = normalizedZ;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(x19);
                            normalizedX = directionX * inverseLength;
                            normalizedY = directionY * inverseLength;
                            normalizedZ = directionZ * inverseLength;
                        }
                        f32 horizontalSpeed2 = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + normalizedX * horizontalSpeed2;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + normalizedY * horizontalSpeed2;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + normalizedZ * horizontalSpeed2;
                    }
                    if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                        nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                    } else {
                        nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                    }
                }
                emittedNum++;
            } while (emittedNum < emitNum);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}

// Emits particles from inside a ball, or from a cap of it around a direction.
nw::eft::Particle* nw::eft::emitFillSphere(nw::eft::EmitterInstance* emitter)
{
    sead::Vector3f direction;
    sead::Matrix34f tilt;
    sead::Vector3f untilted;
    f32 x25;
    f32 sinStep;
    f32 sinAngle;
    f32 x10;
    f32 x12;
    f32 x24;
    f32 x23;
    f32 quatZ;
    f32 x21;
    nw::eft::Particle* result;
    f32 normalizedX;
    f32 normalizedY;
    f32 sweepAngle;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 frame = emitter->mFrame;
    f32 rate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    nw::eft::EmitterData* data = emitter->mData;
    f32 emissionSum = emitter->mEmissionRest + rate;
    emitter->mEmissionRest = emissionSum;
    if (frame == 0 && emissionSum < 1.0f && rate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 emitNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)emitNum;
    if (emitNum == 0) {
        result = NULL;
    } else {
        f32 outwardSpeedRatio = emitterSet->mOutwardSpeedRatio;
        f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x;
        f32 outwardSpeed = emitter->mOutwardSpeed;
        f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y;
        f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z;
        bool isCap = data->mHasVolumeLatitude;
        f32 scaleX = emitter->mVolumeScale.x;
        f32 scaleY = emitter->mVolumeScale.y;
        f32 scaleZ = emitter->mVolumeScale.z;
        if (isCap) x25 = 0.0f;
        if (isCap) {
            sweepAngle = x25;
        } else {
            sweepAngle = (f32)(u32)data->mSweepAngle * 1.4629181e-9f;
            if (!data->mHasRandomSweepStart) {
                x25 = (f32)data->mSweepStart * 1.4629181e-9f;
            } else {
                s32 random = emitter->mRandom;
                emitter->mRandom = random * 0x41C64E6D + 0x3039;
                x25 = (f32)(u32)random * 2.3283064e-10f * 3.1415927f * 2.0f;
            }
        }
        nw::eft::Particle* firstParticle = NULL;
        s32 emittedNum = (s32)firstParticle;
        if (emitNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    if (!firstParticle) firstParticle = newParticle;
                    bool hasVolumeLatitude = data->mHasVolumeLatitude;
                    newParticle->mData = data;
                    newParticle->mStripe = NULL;
                    s32 random2 = emitter->mRandom;
                    if (!hasVolumeLatitude) {
                        emitter->mRandom = random2 * 0x41C64E6D + 0x3039;
                        s32 angle = radToAngle(x25 + (f32)(u32)random2 * 2.3283064e-10f * sweepAngle);
                        nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                        sinStep = sinCosSample->mSinStep;
                        f32 angleFraction = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                        sinAngle = sinCosSample->mSin + sinStep * angleFraction;
                        x10 = sinCosSample->mCos + sinCosSample->mCosStep * angleFraction;
                    } else {
                        emitter->mRandom = random2 * 0x41C64E6D + 0x3039;
                        s32 capAngle = radToAngle((f32)(u32)random2 * 2.3283064e-10f * 3.1415927f * 2.0f);
                        nw::eft::SinCosSample* sinCosSample2 = &sEffectSinCosTable[((u32)capAngle >> 0x18)];
                        sinStep = sinCosSample2->mSinStep;
                        f32 x11 = (f32)(u32)(capAngle & 0xFFFFFF) * 5.9604645e-8f;
                        sinAngle = sinCosSample2->mSin + sinStep * x11;
                        x10 = sinCosSample2->mCos + sinCosSample2->mCosStep * x11;
                    }
                    if (!data->mHasVolumeLatitude) {
                        s32 random3 = emitter->mRandom;
                        emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
                        x12 = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                    } else {
                        s32 latitude = radToAngle(data->mVolumeLatitude);
                        s32 random4 = emitter->mRandom;
                        f32* latitudeCos = &sEffectSinCosTable[((u32)latitude >> 0x18)].mCos;
                        emitter->mRandom = random4 * 0x41C64E6D + 0x3039;
                        sinStep = (f32)(u32)(latitude & 0xFFFFFF) * 5.9604645e-8f;
                        x12 = 1.0f - (1.0f - (*latitudeCos + latitudeCos[1] * sinStep)) * ((f32)(u32)random4 * 2.3283064e-10f);
                    }
                    s32 random5 = emitter->mRandom;
                    f32 horizontalSq = 1.0f - x12 * x12;
                    if (!(horizontalSq <= 0.0f)) sinStep = __builtin_sqrtf(horizontalSq);
                    if (horizontalSq <= 0.0f) sinStep = 0.0f;
                    emitter->mRandom = random5 * 0x41C64E6D + 0x3039;
                    f32 radiusRandom = (f32)(u32)random5 * 2.3283064e-10f;
                    f32 caliber = data->mCaliber;
                    f32 directionX = sinStep * sinAngle;
                    f32 directionZ = sinStep * x10;
                    direction.x = directionX;
                    direction.z = directionZ;
                    direction.y = x12;
                    f32 radius = 1.0f + (radiusRandom <= 0.0f ? 0.0f : __builtin_sqrtf(radiusRandom)) * caliber - caliber;
                    if (data->mHasVolumeLatitude && (data->mVolumeLatitudeDirection.x != 0.0f || bits(data->mVolumeLatitudeDirection.y) != 0x3F800000 || data->mVolumeLatitudeDirection.z != 0.0f)) {
                        f32 x18 = data->mVolumeLatitudeDirection.x;
                        f32 y2 = data->mVolumeLatitudeDirection.y;
                        f32 z2 = data->mVolumeLatitudeDirection.z;
                        f32 dotPlusOne = 0.0f * x18 + 1.0f * y2 + 0.0f * z2 + 1.0f;
                        if (dotPlusOne > 1.1920929e-7f) {
                            f32 x20 = __builtin_sqrtf(dotPlusOne * 2.0f);
                            x21 = x20 * 0.5f;
                            f32 inverseRoot = 1.0f / x20;
                            x23 = (1.0f * z2 - 0.0f * y2) * inverseRoot;
                            x24 = (0.0f * x18 - 0.0f * z2) * inverseRoot;
                            quatZ = (0.0f * y2 - 1.0f * x18) * inverseRoot;
                        } else {
                            x24 = 0.0f;
                            x23 = 1.0f;
                            quatZ = x24;
                            x21 = x24;
                        }
                        tilt.m[0][3] = 0.0f;
                        tilt.m[1][3] = 0.0f;
                        tilt.m[2][3] = 0.0f;
                        f32 quatScale = 2.0f / (x23 * x23 + x24 * x24 + quatZ * quatZ + x21 * x21);
                        f32 x28 = x24 * (x24 * quatScale);
                        f32 x29 = quatZ * (quatZ * quatScale);
                        f32 x30 = x23 * (x23 * quatScale);
                        f32 x31 = x24 * (quatZ * quatScale);
                        f32 xw = x21 * (x23 * quatScale);
                        f32 yw = x21 * (x24 * quatScale);
                        f32 zw = x21 * (quatZ * quatScale);
                        f32 xy = x23 * (x24 * quatScale);
                        f32 xz = x23 * (quatZ * quatScale);
                        tilt.m[0][0] = 1.0f - (x28 + x29);
                        tilt.m[0][1] = xy - zw;
                        tilt.m[0][2] = xz + yw;
                        tilt.m[1][0] = xy + zw;
                        tilt.m[1][1] = 1.0f - (x30 + x29);
                        tilt.m[1][2] = x31 - xw;
                        tilt.m[2][0] = xz - yw;
                        tilt.m[2][1] = x31 + xw;
                        tilt.m[2][2] = 1.0f - (x30 + x28);
                        untilted.x = directionX;
                        untilted.y = x12;
                        untilted.z = directionZ;
                        nn::math::VEC3Transform(&direction, &tilt, &untilted);
                    }
                    f32 x41 = data->mHorizontalSpeed;
                    f32 horizontalX = direction.x * (sizeX * scaleX * radius);
                    newParticle->mPosition.x = horizontalX;
                    newParticle->mPosition.y = direction.y * (sizeY * scaleY * radius);
                    newParticle->mPosition.z = direction.z * (sizeZ * scaleZ * radius);
                    newParticle->mVelocity.x = direction.x * (outwardSpeed * outwardSpeedRatio);
                    newParticle->mVelocity.y = direction.y * (outwardSpeed * outwardSpeedRatio);
                    newParticle->mVelocity.z = direction.z * (outwardSpeed * outwardSpeedRatio);
                    if (x41 != 0.0f) {
                        f32 horizontalZ = newParticle->mPosition.z;
                        if (horizontalX * horizontalX + 0.0f * 0.0f + horizontalZ * horizontalZ <= 1.1754944e-38f) {
                            s32 random6 = emitter->mRandom;
                            s32 nextRandom = random6 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            horizontalX = (f32)(u32)random6 * 2.3283064e-10f * 2.0f - 1.0f;
                            horizontalZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 normalizedZ = 0.0f;
                        f32 lengthSq = horizontalX * horizontalX + 0.0f * 0.0f + horizontalZ * horizontalZ;
                        if (lengthSq == normalizedZ) {
                            normalizedX = normalizedZ;
                            normalizedY = normalizedZ;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                            normalizedX = horizontalX * inverseLength;
                            normalizedY = 0.0f * inverseLength;
                            normalizedZ = horizontalZ * inverseLength;
                        }
                        f32 horizontalSpeed = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + normalizedX * horizontalSpeed;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + normalizedY * horizontalSpeed;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + normalizedZ * horizontalSpeed;
                    }
                    if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                        nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                    } else {
                        nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                    }
                }
                emittedNum++;
            } while (emittedNum < emitNum);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}

// Turns the particle around an axis and pushes it away from it.
void* nw::eft::applyFieldSpin(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldSpinData* data)
{
    f32 y;
    f32 z;
    s32 rotation = data->mRotation;
    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)rotation >> 0x18)];
    f32 fraction = (f32)(u32)(rotation & 0xFFFFFF) * 5.9604645e-8f;
    s32 axis = data->mAxis;
    f32 sin = sinCosSample->mSin + sinCosSample->mSinStep * fraction;
    f32 x3 = sinCosSample->mCos + sinCosSample->mCosStep * fraction;
    if (axis == 0) {
        f32 diffusionVelocity = data->mDiffusionVelocity;
        y = particle->mPosition.y;
        z = particle->mPosition.z;
        f32 turnedY = y * x3 + z * sin;
        f32 turnedZ = z * x3 - y * sin;
        particle->mPosition.y = turnedY;
        particle->mPosition.z = turnedZ;
        if (diffusionVelocity != 0.0f) {
            f32 lengthSq = turnedY * turnedY + turnedZ * turnedZ;
            if (!(lengthSq <= 0.0f)) {
                f32 push = 1.0f / __builtin_sqrtf(lengthSq) * diffusionVelocity;
                particle->mPosition.y = turnedY + turnedY * push;
                particle->mPosition.z = turnedZ + turnedZ * push;
                return (u8*)data + 0xC;
            }
        }
    } else if (axis == 1) {
        f32 z2 = particle->mPosition.z;
        f32 x8 = particle->mPosition.x;
        f32 diffusionVelocity2 = data->mDiffusionVelocity;
        f32 turnedZ2 = z2 * x3 + x8 * sin;
        f32 turnedX = x8 * x3 - z2 * sin;
        particle->mPosition.z = turnedZ2;
        particle->mPosition.x = turnedX;
        if (diffusionVelocity2 != 0.0f) {
            f32 lengthSq2 = turnedZ2 * turnedZ2 + turnedX * turnedX;
            if (!(lengthSq2 <= 0.0f)) {
                f32 push2 = 1.0f / __builtin_sqrtf(lengthSq2) * diffusionVelocity2;
                particle->mPosition.z = turnedZ2 + turnedZ2 * push2;
                particle->mPosition.x = turnedX + turnedX * push2;
            }
        }
    } else if (axis == 2) {
        f32 diffusionVelocity3 = data->mDiffusionVelocity;
        f32 x13 = particle->mPosition.x;
        f32 y2 = particle->mPosition.y;
        f32 turnedX2 = x13 * x3 + y2 * sin;
        f32 turnedY2 = y2 * x3 - x13 * sin;
        particle->mPosition.x = turnedX2;
        particle->mPosition.y = turnedY2;
        if (diffusionVelocity3 != 0.0f) {
            f32 lengthSq3 = turnedX2 * turnedX2 + turnedY2 * turnedY2;
            if (!(lengthSq3 <= 0.0f)) {
                f32 push3 = 1.0f / __builtin_sqrtf(lengthSq3) * diffusionVelocity3;
                particle->mPosition.x = turnedX2 + turnedX2 * push3;
                particle->mPosition.y = turnedY2 + turnedY2 * push3;
            }
        }
    }
    return (u8*)data + 0xC;
}

// Pulls the particle to a point, which can follow the emitter.
void* nw::eft::applyFieldMagnet(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldMagnetData* data)
{
    sead::Matrix34f inverse;
    sead::Vector3f localEmitter;
    sead::Vector3f emitterPosition;
    f32 x;
    f32 y;
    f32 z;
    if (!data->mFollowsEmitter) {
        if ((data->mAxisFlags & 1) != 0) {
            x = particle->mVelocity.x;
            particle->mVelocity.x = x + (data->mPosition.x - particle->mPosition.x - x) * data->mPower;
        }
        if ((data->mAxisFlags & 2) != 0) {
            y = particle->mVelocity.y;
            particle->mVelocity.y = y + (data->mPosition.y - particle->mPosition.y - y) * data->mPower;
        }
        if ((data->mAxisFlags & 4) != 0) {
            z = particle->mVelocity.z;
            particle->mVelocity.z = z + (data->mPosition.z - particle->mPosition.z - z) * data->mPower;
        }
    } else {
        emitterPosition.x = emitter->mMatrixRT.m[0][3];
        emitterPosition.y = emitter->mMatrixRT.m[1][3];
        emitterPosition.z = emitter->mMatrixRT.m[2][3];
        if (emitter->mFollowType == 0) {
            nn::math::MTX34Inverse(&inverse, &emitter->mMatrixSRT);
        } else {
            nn::math::MTX34Inverse(&inverse, &particle->mOwnMatrixSRT);
        }
        nn::math::VEC3Transform(&localEmitter, &inverse, &emitterPosition);
        if ((data->mAxisFlags & 1) != 0) {
            f32 x14 = particle->mVelocity.x;
            particle->mVelocity.x = x14 + (localEmitter.x + data->mPosition.x - particle->mPosition.x - x14) * data->mPower;
        }
        if ((data->mAxisFlags & 2) != 0) {
            f32 y2 = particle->mVelocity.y;
            particle->mVelocity.y = y2 + (localEmitter.y + data->mPosition.y - particle->mPosition.y - y2) * data->mPower;
        }
        if ((data->mAxisFlags & 4) != 0) {
            f32 z2 = particle->mVelocity.z;
            particle->mVelocity.z = z2 + (localEmitter.z + data->mPosition.z - particle->mPosition.z - z2) * data->mPower;
        }
    }
    return (u8*)data + 0x18;
}

// Moves the particle by a fixed step, in the emitter's directions or the world's.
void* nw::eft::applyFieldPosAdd(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldPosAddData* data)
{
    f32 x = data->mAdd.x;
    f32 x2 = particle->mPosition.x;
    f32 y = particle->mPosition.y;
    f32 z = particle->mPosition.z;
    if (!data->mIsWorld) {
        f32 newY = y + data->mAdd.y;
        f32 newZ = z + data->mAdd.z;
        particle->mPosition.x = x2 + x;
        particle->mPosition.y = newY;
        particle->mPosition.z = newZ;
    } else {
        sead::Matrix34f* matrixRT = particle->mMatrixRT;
        f32 y2 = data->mAdd.y;
        f32 z2 = data->mAdd.z;
        f32 newWorldY = y + x * matrixRT->m[0][1] + (matrixRT->m[1][1] * y2 + z2 * matrixRT->m[2][1]);
        f32 newWorldZ = z + x * matrixRT->m[0][2] + (matrixRT->m[1][2] * y2 + z2 * matrixRT->m[2][2]);
        particle->mPosition.x = x2 + x * matrixRT->m[0][0] + (matrixRT->m[1][0] * y2 + z2 * matrixRT->m[2][0]);
        particle->mPosition.y = newWorldY;
        particle->mPosition.z = newWorldZ;
    }
    return (u8*)data + 0x10;
}

// Adds a random velocity every few frames.
void* nw::eft::applyFieldRandom(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldRandomData* data)
{
    if (particle->mAge % data->mInterval == 0) {
        sead::Vector3f* sRandomVectors2 = sRandomVectors;
        u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
        emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
        sead::Vector3f* randomVector = &sRandomVectors2[(velocityRandomIndex & ~0xFE00)];
        f32 newY = particle->mVelocity.y + randomVector->y * data->mVelocity.y;
        f32 newZ = particle->mVelocity.z + randomVector->z * data->mVelocity.z;
        particle->mVelocity.x = particle->mVelocity.x + randomVector->x * data->mVelocity.x;
        particle->mVelocity.y = newY;
        particle->mVelocity.z = newZ;
    }
    return (u8*)data + 0x10;
}

// Emits particles at even distances along a line.
nw::eft::Particle* nw::eft::emitLineSameDivide(nw::eft::EmitterInstance* emitter)
{
    f32 normalizedX;
    f32 normalizedY;
    f32 normalizedZ;
    nw::eft::Particle* result;
    f32 ratioStep;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    f32 rate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    s32 frame = emitter->mFrame;
    f32 x2 = emitter->mEmissionRest + rate;
    emitter->mEmissionRest = x2;
    if (frame == 0 && x2 < 1.0f && rate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 emitNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)emitNum;
    if (emitNum == 0) {
        result = NULL;
    } else {
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        f32 ratio = 0.0f;
        f32 length = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.x;
        f32 centerOffset = data->mLineCenter * length;
        if (emitNum == 1) {
            ratio = 0.5f;
            ratioStep = 0.0f;
        } else {
            ratioStep = 1.0f / (f32)(emitNum - 1);
        }
        nw::eft::Particle* firstParticle = NULL;
        s32 emittedNum = (s32)firstParticle;
        if (emitNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    f32 offset = ratio * length;
                    ratio += ratioStep;
                    f32 horizontalSpeed = data->mHorizontalSpeed;
                    newParticle->mData = data;
                    newParticle->mStripe = NULL;
                    newParticle->mVelocity.z = outwardSpeed;
                    newParticle->mPosition.x = 0.0f;
                    if (!firstParticle) firstParticle = newParticle;
                    newParticle->mPosition.y = 0.0f;
                    newParticle->mVelocity.x = 0.0f;
                    newParticle->mVelocity.y = 0.0f;
                    newParticle->mPosition.z = offset - (length + centerOffset) * 0.5f;
                    if (horizontalSpeed != 0.0f) {
                        f32 directionX = 0.0f;
                        f32 directionZ = newParticle->mPosition.z;
                        if (0.0f + directionZ * directionZ <= 1.1754944e-38f) {
                            s32 random = emitter->mRandom;
                            s32 nextRandom = random * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            directionX = (f32)(u32)random * 2.3283064e-10f * 2.0f - 1.0f;
                            directionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 x10 = directionZ;
                        f32 lengthSq = directionX * directionX + 0.0f * 0.0f + x10 * x10;
                        if (lengthSq != 0.0f) {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                            normalizedX = directionX * inverseLength;
                            normalizedY = 0.0f * inverseLength;
                            normalizedZ = x10 * inverseLength;
                        } else {
                            normalizedX = 0.0f;
                            normalizedY = 0.0f;
                            normalizedZ = 0.0f;
                        }
                        f32 horizontalSpeed2 = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + normalizedX * horizontalSpeed2;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + normalizedY * horizontalSpeed2;
                        newParticle->mVelocity.z = newParticle->mVelocity.z + normalizedZ * horizontalSpeed2;
                    }
                    if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                        nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                    } else {
                        nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                    }
                }
                emittedNum++;
            } while (emittedNum < emitNum);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}

// Stops the particle at a floor or lets it bounce off it.
void* nw::eft::applyFieldCollision(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldCollisionData* data)
{
    s32 b70[20];
    f32 y;
    f32 x;
    s32 life;
    f32 height = data->mHeight;
    if (data->mIsWorld == 0) {
        u16 type = data->mType;
        if (type != 0) {
            if (type != 1 || !(particle->mPosition.y < height)) return (u8*)data + 0xC;
            f32 bounceRatio = data->mBounceRatio;
            y = particle->mVelocity.y;
            particle->mPosition.y = height;
            particle->mVelocity.y = -(y * bounceRatio);
            return (u8*)data + 0xC;
        }
        if (!(particle->mPosition.y < height)) return (u8*)data + 0xC;
        life = particle->mLife;
        particle->mPosition.y = height;
    } else {
        sead::Matrix34f* emitterMatrix = emitter->mFollowType == 0 ? &emitter->mMatrixSRT : &particle->mOwnMatrixSRT;
        nn::math::VEC3Transform((sead::Vector3f*)((s32)b70 + 64), emitterMatrix, &particle->mPosition);
        u16 type2 = data->mType;
        if (type2 != 0) {
            if (type2 != 1 || !(field<f32>(b70, 0x44) < height)) return (u8*)data + 0xC;
            field<f32>(b70, 0x44) = height + 0.0001f;
            f32 x5 = particle->mVelocity.x;
            f32 y2 = particle->mVelocity.y;
            f32 z = particle->mVelocity.z;
            f32 worldX = emitterMatrix->m[0][0] * x5 + emitterMatrix->m[0][1] * y2 + emitterMatrix->m[0][2] * z;
            f32 worldZ = emitterMatrix->m[2][0] * x5 + emitterMatrix->m[2][1] * y2 + emitterMatrix->m[2][2] * z;
            f32 worldY = -((emitterMatrix->m[1][0] * x5 + emitterMatrix->m[1][1] * y2 + emitterMatrix->m[1][2] * z) * data->mBounceRatio);
            nn::math::MTX34Inverse((sead::Matrix34f*)b70, emitterMatrix);
            nn::math::VEC3Transform(&particle->mPosition, (sead::Matrix34f*)b70, (sead::Vector3f*)((s32)b70 + 64));
            particle->mVelocity.x = field<f32>(b70, 0x0) * worldX + field<f32>(b70, 0x4) * worldY + field<f32>(b70, 0x8) * worldZ;
            particle->mVelocity.y = field<f32>(b70, 0x10) * worldX + field<f32>(b70, 0x14) * worldY + field<f32>(b70, 0x18) * worldZ;
            particle->mVelocity.z = field<f32>(b70, 0x20) * worldX + field<f32>(b70, 0x24) * worldY + field<f32>(b70, 0x28) * worldZ;
            return (u8*)data + 0xC;
        }
        if (!(field<f32>(b70, 0x44) < height)) return (u8*)data + 0xC;
        field<f32>(b70, 0x44) = height;
        life = particle->mLife;
    }
    particle->mAge = life;
    return (u8*)data + 0xC;
}

// Moves the particle a part of the way to a point.
void* nw::eft::applyFieldConvergence(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle, nw::eft::FieldConvergenceData* data)
{
    sead::Vector3f localEmitter;
    sead::Vector3f emitterPosition;
    sead::Matrix34f inverse;
    f32 x;
    f32 y;
    f32 z;
    if (data->mType == 0) {
        f32 rate = data->mRate;
        x = particle->mPosition.x;
        y = particle->mPosition.y;
        z = particle->mPosition.z;
        f32 newZ = z + (data->mPosition.z - z) * rate;
        f32 newY = y + (data->mPosition.y - y) * rate;
        particle->mPosition.x = x + (data->mPosition.x - x) * rate;
        particle->mPosition.y = newY;
        particle->mPosition.z = newZ;
    } else {
        emitterPosition.x = emitter->mMatrixRT.m[0][3];
        emitterPosition.y = emitter->mMatrixRT.m[1][3];
        emitterPosition.z = emitter->mMatrixRT.m[2][3];
        if (emitter->mFollowType == 0) {
            nn::math::MTX34Inverse(&inverse, &emitter->mMatrixSRT);
        } else {
            nn::math::MTX34Inverse(&inverse, &particle->mOwnMatrixSRT);
        }
        nn::math::VEC3Transform(&localEmitter, &inverse, &emitterPosition);
        f32 rate2 = data->mRate;
        f32 y2 = data->mPosition.y;
        f32 z2 = data->mPosition.z;
        f32 x16 = particle->mPosition.x;
        f32 y3 = particle->mPosition.y;
        f32 z3 = particle->mPosition.z;
        particle->mPosition.x = x16 + (localEmitter.x + data->mPosition.x - x16) * rate2;
        particle->mPosition.y = y3 + (localEmitter.y + y2 - y3) * rate2;
        particle->mPosition.z = z3 + (localEmitter.z + z2 - z3) * rate2;
    }
    return (u8*)data + 0x14;
}

// Emits a particle from each point of a table of evenly spread directions on a sphere.
nw::eft::Particle* nw::eft::emitSphereSameDivide64(nw::eft::EmitterInstance* emitter)
{
    sead::Vector3f direction;
    sead::Matrix34f tilt;
    sead::Vector3f untilted;
    bool hasVolumeLatitude;
    f32 z;
    f32 quatY;
    f32 quatX;
    f32 quatZ;
    f32 quatW;
    f32 offsetX;
    f32 x31;
    f32 normalizedX;
    f32 normalizedY;
    nw::eft::Particle* result;
    f32 y;
    nw::eft::EmitterCalc* calc;
    EffectParticleType particleType;
    nw::eft::Particle* newParticle;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    s32 frame = emitter->mFrame;
    f32 rate = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    nw::eft::EmitterData* data = emitter->mData;
    f32 x2 = emitter->mEmissionRest + rate;
    emitter->mEmissionRest = x2;
    if (frame == 0 && x2 < 1.0f && rate != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 emitNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)emitNum;
    if (emitNum == 0) {
        result = NULL;
    } else {
        s32 nextDirection = sSphereDirectionTables[data->mSphereTableIndex];
        nw::eft::Particle* firstParticle = NULL;
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        s32 pointIndex = (s32)firstParticle;
        f32 sizeX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 sizeY = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
        f32 sizeZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
        if (emitNum > 0) {
            do {
                direction.x = field<f32>(nextDirection, 0x0);
                direction.y = field<f32>(nextDirection, 0x4);
                f32 x7 = field<f32>(nextDirection, 0x8);
                nextDirection += 0xC;
                direction.z = x7;
                y = direction.y;
                if (data->mHasVolumeLatitude) {
                    f32 volumeLatitude = data->mVolumeLatitude;
                    if (volumeLatitude <= 3.1414928f) {
                        s32 latitude = radToAngle(volumeLatitude);
                        nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)latitude >> 0x18)];
                        if (!(y > sinCosSample->mCos + sinCosSample->mCosStep * ((f32)(u32)(latitude & 0xFFFFFF) * 5.9604645e-8f))) goto L135;
                    }
                }
                calc = emitter->mCalc;
                particleType = calc->getParticleType();
                newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (!firstParticle) firstParticle = newParticle;
                if (!newParticle) break;
                hasVolumeLatitude = data->mHasVolumeLatitude;
                newParticle->mData = data;
                newParticle->mStripe = NULL;
                if (hasVolumeLatitude && (data->mVolumeLatitudeDirection.x != 0.0f || bits(data->mVolumeLatitudeDirection.y) != 0x3F800000 || data->mVolumeLatitudeDirection.z != 0.0f)) {
                    f32 x8 = data->mVolumeLatitudeDirection.x;
                    f32 y2 = data->mVolumeLatitudeDirection.y;
                    z = data->mVolumeLatitudeDirection.z;
                    f32 dotPlusOne = 0.0f * x8 + 1.0f * y2 + 0.0f * z + 1.0f;
                    if (dotPlusOne > 1.1920929e-7f) {
                        f32 x10 = __builtin_sqrtf(dotPlusOne * 2.0f);
                        f32 inverseRoot = 1.0f / x10;
                        quatW = x10 * 0.5f;
                        quatX = (1.0f * z - 0.0f * y2) * inverseRoot;
                        quatY = (0.0f * x8 - 0.0f * z) * inverseRoot;
                        quatZ = (0.0f * y2 - 1.0f * x8) * inverseRoot;
                    } else {
                        quatY = 0.0f;
                        quatX = 1.0f;
                        quatZ = quatY;
                        quatW = quatY;
                    }
                    tilt.m[0][3] = 0.0f;
                    tilt.m[1][3] = 0.0f;
                    tilt.m[2][3] = 0.0f;
                    f32 quatScale = 2.0f / (quatX * quatX + quatY * quatY + quatZ * quatZ + quatW * quatW);
                    f32 yy = quatY * (quatY * quatScale);
                    f32 zz = quatZ * (quatZ * quatScale);
                    f32 yz = quatY * (quatZ * quatScale);
                    f32 xx = quatX * (quatX * quatScale);
                    f32 yw = quatW * (quatY * quatScale);
                    f32 xw = quatW * (quatX * quatScale);
                    f32 x23 = quatW * (quatZ * quatScale);
                    f32 x24 = quatX * (quatY * quatScale);
                    f32 x25 = quatX * (quatZ * quatScale);
                    tilt.m[0][0] = 1.0f - (yy + zz);
                    tilt.m[0][1] = x24 - x23;
                    tilt.m[0][2] = x25 + yw;
                    tilt.m[1][0] = x24 + x23;
                    tilt.m[1][1] = 1.0f - (xx + zz);
                    tilt.m[1][2] = yz - xw;
                    tilt.m[2][0] = x25 - yw;
                    tilt.m[2][1] = yz + xw;
                    tilt.m[2][2] = 1.0f - (xx + yy);
                    f32 y3 = direction.y;
                    f32 z2 = direction.z;
                    untilted.x = direction.x;
                    untilted.y = y3;
                    untilted.z = z2;
                    nn::math::VEC3Transform(&direction, &tilt, &untilted);
                }
                offsetX = direction.x * sizeX;
                x31 = data->mHorizontalSpeed;
                newParticle->mPosition.x = offsetX;
                newParticle->mPosition.y = direction.y * sizeY;
                newParticle->mPosition.z = direction.z * sizeZ;
                newParticle->mVelocity.x = direction.x * outwardSpeed;
                newParticle->mVelocity.y = direction.y * outwardSpeed;
                newParticle->mVelocity.z = direction.z * outwardSpeed;
                if (x31 != 0.0f) {
                    f32 offsetZ = newParticle->mPosition.z;
                    if (offsetX * offsetX + 0.0f * 0.0f + offsetZ * offsetZ <= 1.1754944e-38f) {
                        s32 random = emitter->mRandom;
                        s32 nextRandom = random * 0x41C64E6D + 0x3039;
                        offsetX = (f32)(u32)random * 2.3283064e-10f * 2.0f - 1.0f;
                        offsetZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                    }
                    f32 x32 = offsetX;
                    f32 x33 = offsetZ;
                    f32 normalizedZ = 0.0f;
                    f32 lengthSq = x32 * x32 + 0.0f * 0.0f + x33 * x33;
                    if (lengthSq == normalizedZ) {
                        normalizedX = normalizedZ;
                        normalizedY = normalizedZ;
                    } else {
                        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSq);
                        normalizedX = x32 * inverseLength;
                        normalizedY = 0.0f * inverseLength;
                        normalizedZ = x33 * inverseLength;
                    }
                    f32 horizontalSpeed = data->mHorizontalSpeed;
                    newParticle->mVelocity.x = newParticle->mVelocity.x + normalizedX * horizontalSpeed;
                    newParticle->mVelocity.y = newParticle->mVelocity.y + normalizedY * horizontalSpeed;
                    newParticle->mVelocity.z = newParticle->mVelocity.z + normalizedZ * horizontalSpeed;
                }
                if ((s32)(emitter->mData->mFlags & 0x400000) == 0) {
                    nw::eft::EmitterCalc::initializeParticle(emitter, newParticle);
                } else {
                    nw::eft::EmitterCalc::initializeCompactParticle(emitter, newParticle);
                }
            L135:;
                pointIndex++;
            } while (emitNum > pointIndex);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}

// One step of a child particle that isn't drawn.
void nw::eft::calcChildParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    f32 rotationY;
    f32 rotationZ;
    s32 interval;
    f32 newVelocityZ;
    f32 velocityX = particle->mVelocity.x;
    f32 oldX = particle->mPosition.x;
    sead::Matrix34f* matrixRT = particle->mMatrixRT;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    nw::eft::EmitterData* data = particle->mData;
    f32 oldY = particle->mPosition.y;
    f32 oldZ = particle->mPosition.z;
    particle->mPosition.x = oldX + velocityX;
    f32 velocityY = particle->mVelocity.y;
    particle->mPosition.y = oldY + velocityY;
    f32 velocityZ = particle->mVelocity.z;
    particle->mPosition.z = oldZ + velocityZ;
    if ((emitter->mChildUpdateFlags & 1) != 0) {
        particle->mVelocity.x = velocityX * data->mChildAirResistance;
        particle->mVelocity.y = velocityY * data->mChildAirResistance;
        particle->mVelocity.z = velocityZ * data->mChildAirResistance;
    }
    if ((emitter->mChildUpdateFlags & 2) != 0) {
        if (!data->mIsGravityInWorld) {
            particle->mVelocity.x += data->mChildGravity.x;
            particle->mVelocity.y += data->mChildGravity.y;
            newVelocityZ = particle->mVelocity.z + data->mChildGravity.z;
        } else {
            particle->mVelocity.x = data->mChildGravity.y * matrixRT->m[1][0] + data->mChildGravity.z * matrixRT->m[2][0] + (particle->mVelocity.x + data->mChildGravity.x * matrixRT->m[0][0]);
            particle->mVelocity.y = data->mChildGravity.y * matrixRT->m[1][1] + data->mChildGravity.z * matrixRT->m[2][1] + (particle->mVelocity.y + data->mChildGravity.x * matrixRT->m[0][1]);
            newVelocityZ = data->mChildGravity.y * matrixRT->m[1][2] + data->mChildGravity.z * matrixRT->m[2][2] + (particle->mVelocity.z + data->mChildGravity.x * matrixRT->m[0][2]);
        }
        particle->mVelocity.z = newVelocityZ;
    }
    s32 age = particle->mAge;
    if (age >= data->mChildFadeInFrames) {
        if (age >= data->mChildFadeOutStartFrame) particle->mAlpha += particle->mAlphaAnim->mEndVelocity;
    } else {
        particle->mAlpha += particle->mAlphaAnim->mStartVelocity;
    }
    if ((emitter->mChildUpdateFlags & 64) == 0) {
        if ((emitter->mChildUpdateFlags & 4) == 0) goto L84;
    } else if (data->mChildScaleStartFrame > age) {
        if ((emitter->mChildUpdateFlags & 4) == 0) goto L84;
    } else {
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        particle->mScale.x += scaleAnim->mStartVelocity.x;
        particle->mScale.y += scaleAnim->mStartVelocity.y;
        if ((emitter->mChildUpdateFlags & 4) == 0) goto L84;
    }
    rotationY = particle->mRotation.y + particle->mAngularVelocity.y;
    rotationZ = particle->mRotation.z + particle->mAngularVelocity.z;
    particle->mRotation.x += particle->mAngularVelocity.x;
    particle->mRotation.y = rotationY;
    particle->mRotation.z = rotationZ;
L84:;
    if ((emitter->mChildUpdateFlags & 8) != 0) {
        f32 childRotationDamping = data->mChildRotationDamping;
        particle->mAngularVelocity.x *= childRotationDamping;
        particle->mAngularVelocity.y *= childRotationDamping;
        particle->mAngularVelocity.z *= childRotationDamping;
    }
    if ((emitter->mChildUpdateFlags & 0x2000) != 0) {
        s32 age2 = particle->mAge;
        s16 childPatternInterval = data->mChildPatternInterval;
        if (childPatternInterval == 0) {
            age2 *= data->mChildPatternNum;
            interval = particle->mLife;
        } else {
            interval = childPatternInterval;
        }
        s32 patternIndex = age2 / interval;
        bool isChildPatternClamped = data->mIsChildPatternClamped;
        if (!isChildPatternClamped || (u32)data->mChildPatternNum > (u32)patternIndex) {
            if (childPatternInterval != 0 && !isChildPatternClamped && (s32)(data->mChildFlags & 0x4000) != 0) patternIndex += particle->mRandom;
            u8 childPatternColumns = data->mChildPatternColumns;
            u8 pattern = data->mChildPatterns[(u32)patternIndex % (u32)data->mChildPatternNum];
            f32 x6 = data->mChildPatternSize.y * (f32)(s32)(pattern / childPatternColumns);
            particle->mTextureOffset.x = data->mChildPatternSize.x * (f32)(s32)(pattern % childPatternColumns);
            particle->mTextureOffset.y = x6;
        }
    }
    if ((s32)(data->mChildFlags & 0x800) != 0) {
        nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
        if ((data->mFieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, particle, fieldData);
        if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)fieldData);
        if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)fieldData);
        if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)fieldData);
        if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)fieldData);
        if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)fieldData);
    }
    f32 newX = particle->mPosition.x;
    f32 newY = particle->mPosition.y;
    f32 newZ = particle->mPosition.z;
    particle->mWorldPosition.x = particle->mOwnMatrixSRT.m[0][1] * newY + particle->mOwnMatrixSRT.m[0][2] * newZ + (particle->mOwnMatrixSRT.m[0][3] + particle->mOwnMatrixSRT.m[0][0] * newX);
    particle->mWorldPosition.y = particle->mOwnMatrixSRT.m[1][1] * newY + particle->mOwnMatrixSRT.m[1][2] * newZ + (particle->mOwnMatrixSRT.m[1][3] + particle->mOwnMatrixSRT.m[1][0] * newX);
    particle->mWorldPosition.z = particle->mOwnMatrixSRT.m[2][1] * newY + particle->mOwnMatrixSRT.m[2][2] * newZ + (particle->mOwnMatrixSRT.m[2][3] + particle->mOwnMatrixSRT.m[2][0] * newX);
    if ((emitter->mChildUpdateFlags & 16) != 0) {
        if (__builtin_fabsf(newX - oldX) > 0.0001f || __builtin_fabsf(newY - oldY) > 0.0001f || __builtin_fabsf(newZ - oldZ) > 0.0001f) {
            f32 x32 = particle->mDirection.x;
            f32 y4 = particle->mDirection.y;
            f32 z4 = particle->mDirection.z;
            particle->mDirection.x = newX - oldX - x32 + x32;
            particle->mDirection.y = newY - oldY - y4 + y4;
            particle->mDirection.z = newZ - oldZ - z4 + z4;
        }
        f32 x33 = particle->mDirection.x;
        f32 y5 = particle->mDirection.y;
        f32 z5 = particle->mDirection.z;
        particle->mWorldDirection.x = matrixSRT->m[0][0] * x33 + matrixSRT->m[0][1] * y5 + matrixSRT->m[0][2] * z5;
        particle->mWorldDirection.y = matrixSRT->m[1][0] * x33 + matrixSRT->m[1][1] * y5 + matrixSRT->m[1][2] * z5;
        particle->mWorldDirection.z = matrixSRT->m[2][0] * x33 + matrixSRT->m[2][1] * y5 + matrixSRT->m[2][2] * z5;
    }
    particle->mAge++;
}

// One step of a particle that isn't drawn.
static void addTo(sead::Vector2f& vector, const sead::Vector2f& other)
{
    vector.x += other.x;
    vector.y += other.y;
}

static sead::Vector3f transform(const sead::Matrix34f& matrix, const sead::Vector3f& v)
{
    sead::Vector3f result = {
        matrix.m[0][0] * v.x + matrix.m[0][3] + (matrix.m[0][1] * v.y + matrix.m[0][2] * v.z),
        matrix.m[1][0] * v.x + matrix.m[1][3] + (matrix.m[1][1] * v.y + matrix.m[1][2] * v.z),
        matrix.m[2][0] * v.x + matrix.m[2][3] + (matrix.m[2][1] * v.y + matrix.m[2][2] * v.z),
    };
    return result;
}

static sead::Vector3f rotate(const sead::Matrix34f& matrix, const sead::Vector3f& v)
{
    sead::Vector3f result = {
        matrix.m[0][0] * v.x + matrix.m[0][1] * v.y + matrix.m[0][2] * v.z,
        matrix.m[1][0] * v.x + matrix.m[1][1] * v.y + matrix.m[1][2] * v.z,
        matrix.m[2][0] * v.x + matrix.m[2][1] * v.y + matrix.m[2][2] * v.z,
    };
    return result;
}

void nw::eft::calcParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    nw::eft::EmitterData* data = emitter->mData;
    const sead::Matrix34f& matrix = *particle->mMatrixSRT;
    const sead::Vector3f oldPosition = particle->mPosition;
    particle->mPosition.x += particle->mVelocity.x;
    particle->mPosition.y += particle->mVelocity.y;
    particle->mPosition.z += particle->mVelocity.z;

    if (emitter->mHasAlphaAnim) {
        nw::eft::AlphaAnim* anim = particle->mAlphaAnim;
        if (particle->mAge <= anim->mStartFrame) {
            particle->mAlpha += anim->mStartVelocity;
        } else if (particle->mAge > anim->mEndFrame) {
            particle->mAlpha += anim->mEndVelocity;
        }
    }
    if (emitter->mHasScaleAnim) {
        nw::eft::ScaleAnim* anim = particle->mScaleAnim;
        if (particle->mAge <= anim->mStartFrame) {
            addTo(particle->mScale, anim->mStartVelocity);
        } else if (particle->mAge > anim->mEndFrame) {
            addTo(particle->mScale, anim->mEndVelocity);
        }
    }
    ((void (*)(nw::eft::Particle*))sVelocityUpdateFunctions[emitter->mVelocityUpdate])(particle);
    ((void (*)(nw::eft::Particle*))sRotationColorUpdateFunctions[emitter->mRotationColorUpdate])(particle);
    f32 rotationResistance = particle->mData->mRotationResistance;
    particle->mAngularVelocity.x *= rotationResistance;
    particle->mAngularVelocity.y *= rotationResistance;
    particle->mAngularVelocity.z *= rotationResistance;
    ((void (*)(nw::eft::Particle*))sTextureUpdateFunctions[emitter->mTextureUpdate])(particle);

    s32 updateFlags = emitter->mUpdateFlags;
    if ((updateFlags & 0x400) != 0) {
        const nw::eft::TextureAnim& anim = data->mTextureAnims[0];
        addTo(particle->mTextureScroll, anim.mScrollVelocity);
        addTo(particle->mTextureScale, anim.mScaleVelocity);
        particle->mTextureRotation += anim.mRotationVelocity;
    }
    if ((updateFlags & 0x10000) != 0) {
        const nw::eft::TextureAnim& anim = data->mTextureAnims[1];
        if ((updateFlags & 0x4000) != 0) {
            // Without an interval of its own, the pattern runs once in the particle's life.
            u32 frame = anim.mFrameInterval == 0 ? (u32)(particle->mAge * anim.mPatternNum) / (u32)particle->mLife
                                                 : (u32)particle->mAge / (u32)(s32)anim.mFrameInterval;
            if (!anim.mStopsAtEnd || frame < (u32)(s32)anim.mPatternNum) {
                if (anim.mFrameInterval != 0 && !anim.mStopsAtEnd && anim.mStartsRandomly) frame += particle->mRandom;
                s32 pattern = anim.mPatterns[frame % (u32)(s32)anim.mPatternNum];
                particle->mSubTextureOffset.x = anim.mPatternSize.x * (f32)(pattern % anim.mColumnNum);
                particle->mSubTextureOffset.y = anim.mPatternSize.y * (f32)(pattern / anim.mColumnNum);
            }
        }
        if ((updateFlags & 0x800) != 0) {
            addTo(particle->mSubTextureScale, anim.mScaleVelocity);
            particle->mSubTextureRotation += anim.mRotationVelocity;
            addTo(particle->mSubTextureScroll, anim.mScrollVelocity);
        }
    }

    if ((data->mFluctuationFlags & 1) != 0) nw::eft::applyFluctuation(emitter, particle);
    if (data->mFieldFlags != 0) {
        // The data of the fields that are on, one after the other.
        void* field = (u8*)data + data->mFieldOffset;
        if ((data->mFieldFlags & 0x1) != 0) field = nw::eft::applyFieldRandom(emitter, particle, (nw::eft::FieldRandomData*)field);
        if ((data->mFieldFlags & 0x2) != 0) field = nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)field);
        if ((data->mFieldFlags & 0x4) != 0) field = nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)field);
        if ((data->mFieldFlags & 0x8) != 0) field = nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)field);
        if ((data->mFieldFlags & 0x10) != 0) field = nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)field);
        if ((data->mFieldFlags & 0x20) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)field);
    }

    const sead::Vector3f& position = particle->mPosition;
    sead::Vector3f& direction = particle->mDirection;
    f32 moveX = position.x - oldPosition.x;
    f32 moveY = position.y - oldPosition.y;
    f32 moveZ = position.z - oldPosition.z;
    if (__builtin_fabsf(moveX) > 0.0001f || __builtin_fabsf(moveY) > 0.0001f || __builtin_fabsf(moveZ) > 0.0001f) {
        direction.x += moveX - direction.x;
        direction.y += moveY - direction.y;
        direction.z += moveZ - direction.z;
    }

    particle->mWorldPosition = transform(matrix, position);
    if ((emitter->mUpdateFlags & 0x10) != 0) particle->mWorldDirection = rotate(matrix, direction);
    ++particle->mAge;
}

// Draws what is left in the batch and puts the registers back; returns the end of the commands.
u32* nw::eft::ParticleRenderer::endDraw()
{
    mDrawnParticleNum = sDrawnParticleNum;
    nw::eft::ParticleCommands* commands = sCommands;
    if (!mIsHidden) {
        s32 restNum = sBatchNum;
        if (restNum != 0) {
            nw::eft::ParticleBuffers* buffers = sParticleBuffers;
            buffers->mPartialBatchCommands.mCommands[4] = restNum * 6;
            memcpy(commands, buffers->mPartialBatchCommands.mCommands, buffers->mPartialBatchCommands.mCommandNum << 2);
            sCommands = (nw::eft::ParticleCommands*)((u8*)commands + buffers->mPartialBatchCommands.mCommandNum * 4);
            mDrawnParticleNum += sBatchNum;
            sBatchNum = 0;
        }
        nw::eft::ParticleBuffers* buffers2 = sParticleBuffers;
        nw::eft::ParticleCommands* endCommands = sCommands;
        memcpy(endCommands, buffers2->mEndCommands.mCommands, buffers2->mEndCommands.mCommandNum << 2);
        commands = (nw::eft::ParticleCommands*)((u8*)endCommands + buffers2->mEndCommands.mCommandNum * 4);
    }
    return (u32*)commands;
}

void nw::eft::drawParticle()
{
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::addParticleToBatch();
}

// One step of a child particle, with its values written into the command list on the way.
void nw::eft::calcAndWriteChildParticle(nw::eft::Particle* particle)
{
    s32 childUpdateFlags3;
    f32 x13;
    f32 x14;
    s32 interval;
    s32 index = sBatchNum;
    nw::eft::ParticleCommands* commands = sCommands;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    commands->mIndexHeader = 0xF02C0;
    commands->mFirstRegister = index * 0xA + 1 | (s32)0x80000000;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    nw::eft::EmitterData* data = particle->mData;
    f32 velocityX = particle->mVelocity.x;
    f32 velocityY = particle->mVelocity.y;
    f32 velocityZ = particle->mVelocity.z;
    s32 childUpdateFlags = emitter->mChildUpdateFlags;
    s32 dataHeader = (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000 | 0xF02C1;
    f32 movedZ = particle->mPosition.z + velocityZ;
    f32 movedY = particle->mPosition.y + velocityY;
    particle->mPosition.x += velocityX;
    particle->mPosition.y = movedY;
    particle->mPosition.z = movedZ;
    commands->mDataHeader = dataHeader;
    if ((childUpdateFlags & 1) != 0) {
        f32 childAirResistance = data->mChildAirResistance;
        particle->mVelocity.x = velocityX * childAirResistance;
        particle->mVelocity.y = velocityY * childAirResistance;
        particle->mVelocity.z = velocityZ * childAirResistance;
    }
    if ((childUpdateFlags & 2) != 0) {
        if (!particle->mData->mIsGravityInWorld) {
            f32 x4 = particle->mVelocity.y + data->mChildGravity.y;
            f32 x5 = particle->mVelocity.z + data->mChildGravity.z;
            particle->mVelocity.x += data->mChildGravity.x;
            particle->mVelocity.y = x4;
            particle->mVelocity.z = x5;
        } else {
            sead::Matrix34f* matrixRT = particle->mMatrixRT;
            f32 y2 = data->mChildGravity.y;
            f32 z2 = data->mChildGravity.z;
            f32 x6 = data->mChildGravity.x;
            f32 x7 = y2 * matrixRT->m[1][1] + z2 * matrixRT->m[2][1] + (particle->mVelocity.y + x6 * matrixRT->m[0][1]);
            f32 x8 = y2 * matrixRT->m[1][2] + z2 * matrixRT->m[2][2] + (particle->mVelocity.z + x6 * matrixRT->m[0][2]);
            particle->mVelocity.x = y2 * matrixRT->m[1][0] + z2 * matrixRT->m[2][0] + (particle->mVelocity.x + x6 * matrixRT->m[0][0]);
            particle->mVelocity.y = x7;
            particle->mVelocity.z = x8;
        }
    }
    s32 age = particle->mAge;
    if (age >= data->mChildFadeInFrames) {
        if (age >= data->mChildFadeOutStartFrame) particle->mAlpha += particle->mAlphaAnim->mEndVelocity;
    } else {
        particle->mAlpha += particle->mAlphaAnim->mStartVelocity;
    }
    commands->mAlpha = particle->mAlpha * particle->mFade;
    f32 textureRotation = particle->mTextureRotation;
    s32 childUpdateFlags2 = emitter->mChildUpdateFlags;
    commands->mSubTextureRotation = particle->mSubTextureRotation;
    commands->mTextureRotation = textureRotation;
    if ((childUpdateFlags2 & 64) == 0) {
        childUpdateFlags3 = emitter->mChildUpdateFlags;
        f32 x9 = particle->mScale.x * sParticleScale.x;
        commands->mScaleY = particle->mScale.y * sParticleScale.y;
        commands->mScaleX = x9;
        if ((childUpdateFlags3 & 4) == 0) goto L9F;
    } else if (data->mChildScaleStartFrame > particle->mAge) {
        childUpdateFlags3 = emitter->mChildUpdateFlags;
        f32 x10 = particle->mScale.x * sParticleScale.x;
        commands->mScaleY = particle->mScale.y * sParticleScale.y;
        commands->mScaleX = x10;
        if ((childUpdateFlags3 & 4) == 0) goto L9F;
    } else {
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        f32 x11 = particle->mScale.y + scaleAnim->mStartVelocity.y;
        particle->mScale.x += scaleAnim->mStartVelocity.x;
        particle->mScale.y = x11;
        childUpdateFlags3 = emitter->mChildUpdateFlags;
        f32 x12 = particle->mScale.x * sParticleScale.x;
        commands->mScaleY = particle->mScale.y * sParticleScale.y;
        commands->mScaleX = x12;
        if ((childUpdateFlags3 & 4) == 0) goto L9F;
    }
    x13 = particle->mRotation.y + particle->mAngularVelocity.y;
    x14 = particle->mRotation.z + particle->mAngularVelocity.z;
    particle->mRotation.x += particle->mAngularVelocity.x;
    particle->mRotation.y = x13;
    particle->mRotation.z = x14;
L9F:;
    if ((childUpdateFlags3 & 8) != 0) {
        f32 childRotationDamping = data->mChildRotationDamping;
        f32 x15 = particle->mAngularVelocity.y * childRotationDamping;
        f32 x16 = particle->mAngularVelocity.x * childRotationDamping;
        particle->mAngularVelocity.z *= childRotationDamping;
        particle->mAngularVelocity.y = x15;
        particle->mAngularVelocity.x = x16;
    }
    f32 y3 = particle->mRotation.y;
    f32 z3 = particle->mRotation.z;
    s32 childUpdateFlags4 = emitter->mChildUpdateFlags;
    commands->mRotationX = particle->mRotation.x;
    commands->mRotationY = y3;
    commands->mRotationZ = z3;
    s32 colors = (s32)((u8*)particle + sVertexColorIndex * 16);
    commands->mColorB = field<f32>(colors, 0xB8);
    commands->mColorG = field<f32>(colors, 0xB4);
    commands->mColorR = field<f32>(colors, 0xB0);
    if ((childUpdateFlags4 & 0x2000) != 0) {
        s32 age2 = particle->mAge;
        s16 childPatternInterval = data->mChildPatternInterval;
        if (childPatternInterval == 0) {
            age2 *= data->mChildPatternNum;
            interval = particle->mLife;
        } else {
            interval = childPatternInterval;
        }
        s32 patternIndex = age2 / interval;
        bool isChildPatternClamped = data->mIsChildPatternClamped;
        if (!isChildPatternClamped || (u32)data->mChildPatternNum > (u32)patternIndex) {
            if (childPatternInterval != 0 && !isChildPatternClamped && (s32)(data->mChildFlags & 0x4000) != 0) patternIndex += particle->mRandom;
            u8 childPatternColumns = data->mChildPatternColumns;
            u8 pattern = data->mChildPatterns[(u32)patternIndex % (u32)data->mChildPatternNum];
            f32 x17 = data->mChildPatternSize.y * (f32)(s32)(pattern / childPatternColumns);
            particle->mTextureOffset.x = data->mChildPatternSize.x * (f32)(s32)(pattern % childPatternColumns);
            particle->mTextureOffset.y = x17;
        }
    }
    f32 y4 = particle->mTextureScale.y;
    commands->mTextureScaleX = particle->mTextureScale.x;
    commands->mTextureScaleY = y4;
    commands->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    commands->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    if ((s32)(data->mChildFlags & 0x800) != 0) {
        nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
        if ((data->mFieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, particle, fieldData);
        if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)fieldData);
        if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)fieldData);
        if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)fieldData);
        if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)fieldData);
        if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)fieldData);
    }
    f32 positionY = particle->mPosition.y;
    f32 positionZ = particle->mPosition.z;
    f32 positionX = particle->mPosition.x;
    nw::eft::ParticleCommands* commands2 = sCommands;
    s32 updatesDirection = emitter->mChildUpdateFlags & 16;
    f32 worldX = particle->mOwnMatrixSRT.m[0][1] * positionY + particle->mOwnMatrixSRT.m[0][2] * positionZ + (particle->mOwnMatrixSRT.m[0][3] + particle->mOwnMatrixSRT.m[0][0] * positionX);
    f32 worldY = particle->mOwnMatrixSRT.m[1][1] * positionY + particle->mOwnMatrixSRT.m[1][2] * positionZ + (particle->mOwnMatrixSRT.m[1][3] + particle->mOwnMatrixSRT.m[1][0] * positionX);
    commands2->mPositionZ = particle->mOwnMatrixSRT.m[2][1] * positionY + particle->mOwnMatrixSRT.m[2][2] * positionZ + (particle->mOwnMatrixSRT.m[2][3] + particle->mOwnMatrixSRT.m[2][0] * positionX);
    commands2->mPositionY = worldY;
    commands2->mPositionX = worldX;
    commands2->mDirectionW = 0;
    if (updatesDirection != 0) {
        f32 velocityX2 = particle->mVelocity.x;
        f32 velocityY2 = particle->mVelocity.y;
        f32 velocityZ2 = particle->mVelocity.z;
        if (__builtin_fabsf(velocityX2) > 0.0001f || __builtin_fabsf(velocityY2) > 0.0001f || __builtin_fabsf(velocityZ2) > 0.0001f) {
            f32 z6 = particle->mDirection.z;
            f32 x46 = particle->mDirection.x;
            f32 y7 = particle->mDirection.y;
            particle->mDirection.x = velocityX2 - x46 + x46;
            particle->mDirection.y = velocityY2 - y7 + y7;
            particle->mDirection.z = velocityZ2 - z6 + z6;
        }
        f32 x47 = particle->mDirection.x;
        f32 y8 = particle->mDirection.y;
        f32 z7 = particle->mDirection.z;
        f32 worldDirectionX = matrixSRT->m[0][0] * x47 + matrixSRT->m[0][1] * y8 + matrixSRT->m[0][2] * z7;
        f32 worldDirectionY = matrixSRT->m[1][0] * x47 + matrixSRT->m[1][1] * y8 + matrixSRT->m[1][2] * z7;
        f32 worldDirectionZ = matrixSRT->m[2][0] * x47 + matrixSRT->m[2][1] * y8 + matrixSRT->m[2][2] * z7;
        particle->mWorldDirection.x = worldDirectionX;
        particle->mWorldDirection.y = worldDirectionY;
        particle->mWorldDirection.z = worldDirectionZ;
        commands2->mDirectionZ = worldDirectionZ;
        commands2->mDirectionY = worldDirectionY;
        commands2->mDirectionX = worldDirectionX;
    }
    particle->mAge++;
}

// One step of a particle, with its values written into the command list on the way.
void nw::eft::calcAndWriteParticle(nw::eft::Particle* particle)
{
    f32 m;
    nw::eft::ParticleCommands* commands = sCommands;
    s32 index = sBatchNum;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    commands->mIndexHeader = 0xF02C0;
    commands->mFirstRegister = index * 0xA + 1 | (s32)0x80000000;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    nw::eft::EmitterData* data = particle->mData;
    s32 followType = emitter->mFollowType;
    commands->mDataHeader = 0xF02C1 | (sParticleRegisterNum << 2 << 0x14) + (s32)(s32)0xFFF00000;
    if (followType == 2) {
        m = emitter->mMatrixSRT.m[2][3];
        f32 m2 = emitter->mMatrixSRT.m[0][3];
        f32 m3 = emitter->mMatrixRT.m[0][3];
        f32 m4 = emitter->mMatrixRT.m[2][3];
        f32 m5 = emitter->mMatrixRT.m[1][3];
        particle->mOwnMatrixSRT.m[1][3] = emitter->mMatrixSRT.m[1][3];
        particle->mOwnMatrixSRT.m[2][3] = m;
        particle->mOwnMatrixSRT.m[0][3] = m2;
        particle->mOwnMatrixRT.m[0][3] = m3;
        particle->mOwnMatrixRT.m[2][3] = m4;
        particle->mOwnMatrixRT.m[1][3] = m5;
    }
    nw::eft::EmitterData* data2 = particle->mData;
    f32 velocityX = particle->mVelocity.x;
    f32 velocityY = particle->mVelocity.y;
    f32 velocityZ = particle->mVelocity.z;
    f32 velocityResistance = data2->mVelocityResistance;
    f32 oldX = particle->mPosition.x;
    f32 oldY = particle->mPosition.y;
    f32 oldZ = particle->mPosition.z;
    bool isGravityInWorld = data2->mIsGravityInWorld;
    particle->mVelocity.x = velocityX * velocityResistance;
    particle->mVelocity.y = velocityY * velocityResistance;
    particle->mVelocity.z = velocityZ * velocityResistance;
    particle->mPosition.x = oldX + velocityX;
    particle->mPosition.y = oldY + velocityY;
    particle->mPosition.z = oldZ + velocityZ;
    if (!isGravityInWorld) {
        f32 x3 = velocityZ * velocityResistance + data2->mGravity.z;
        f32 x4 = velocityY * velocityResistance + data2->mGravity.y;
        particle->mVelocity.x = velocityX * velocityResistance + data2->mGravity.x;
        particle->mVelocity.y = x4;
        particle->mVelocity.z = x3;
    } else {
        sead::Matrix34f* matrixRT = particle->mMatrixRT;
        f32 y3 = data2->mGravity.y;
        f32 z3 = data2->mGravity.z;
        f32 x5 = data2->mGravity.x;
        f32 x6 = y3 * matrixRT->m[1][2] + z3 * matrixRT->m[2][2] + (velocityZ * velocityResistance + x5 * matrixRT->m[0][2]);
        f32 x7 = y3 * matrixRT->m[1][1] + z3 * matrixRT->m[2][1] + (velocityY * velocityResistance + x5 * matrixRT->m[0][1]);
        particle->mVelocity.x = y3 * matrixRT->m[1][0] + z3 * matrixRT->m[2][0] + (velocityX * velocityResistance + x5 * matrixRT->m[0][0]);
        particle->mVelocity.y = x7;
        particle->mVelocity.z = x6;
    }
    if ((data->mFluctuationFlags & 1) != 0) nw::eft::applyFluctuation(emitter, particle);
    if (particle->mEmitter->mHasAlphaAnim) {
        nw::eft::AlphaAnim* alphaAnim = particle->mAlphaAnim;
        s32 age = particle->mAge;
        if (age > alphaAnim->mStartFrame) {
            if (age > alphaAnim->mEndFrame) particle->mAlpha += alphaAnim->mEndVelocity;
        } else {
            particle->mAlpha += alphaAnim->mStartVelocity;
        }
    }
    nw::eft::ParticleCommands* commands2 = sCommands;
    commands2->mAlpha = particle->mAlpha * particle->mFade;
    if (particle->mEmitter->mHasScaleAnim) {
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        s32 age2 = particle->mAge;
        if (age2 > scaleAnim->mStartFrame) {
            if (age2 > scaleAnim->mEndFrame) {
                f32 x12 = particle->mScale.y + scaleAnim->mEndVelocity.y;
                particle->mScale.x += scaleAnim->mEndVelocity.x;
                particle->mScale.y = x12;
            }
        } else {
            f32 x13 = particle->mScale.y + scaleAnim->mStartVelocity.y;
            particle->mScale.x += scaleAnim->mStartVelocity.x;
            particle->mScale.y = x13;
        }
    }
    f32 speedScaleY = data->mSpeedScaleY;
    f32 scaleFactor = particle->mScaleFactor;
    f32 x14 = particle->mScale.y * sParticleScale.y * scaleFactor;
    f32 x15 = particle->mScale.x * sParticleScale.x * scaleFactor;
    if (speedScaleY > 0.0f) {
        f32 x16 = particle->mVelocity.x;
        f32 y4 = particle->mVelocity.y;
        f32 z4 = particle->mVelocity.z;
        f32 y5 = particle->mDirection.y;
        f32 z5 = particle->mDirection.z;
        f32 x17 = particle->mDirection.x;
        x14 = x14 + (__builtin_sqrtf(x16 * x16 + y4 * y4 + z4 * z4) + __builtin_sqrtf(x17 * x17 + y5 * y5 + z5 * z5)) * speedScaleY;
    }
    f32 z6 = particle->mAngularVelocity.z;
    f32 y6 = particle->mAngularVelocity.y;
    f32 z7 = particle->mRotation.z;
    f32 x18 = particle->mRotation.x;
    f32 y7 = particle->mRotation.y;
    f32* p = &particle->mData->mTextureAnims[1].mRandomScroll.y;
    s32 updateFlags = data->mUpdateFlags;
    f32 x19 = particle->mAngularVelocity.x;
    commands2->mScaleY = x14;
    commands2->mScaleX = x15;
    f32 rotationResistance = p[78];
    particle->mRotation.z = z7 + z6;
    particle->mRotation.y = y7 + y6;
    particle->mRotation.x = x18 + x19;
    commands2->mRotationX = x18 + x19;
    commands2->mRotationZ = z7 + z6;
    commands2->mRotationY = y7 + y6;
    s32 colorIndex = sVertexColorIndex;
    particle->mAngularVelocity.z = z6 * rotationResistance;
    particle->mAngularVelocity.x = x19 * rotationResistance;
    particle->mAngularVelocity.y = y6 * rotationResistance;
    if ((sColorUpdateFlags[colorIndex] & updateFlags) != 0) nw::eft::calcColorAnim(particle, colorIndex);
    nw::eft::ParticleCommands* commands3 = sCommands;
    s32 colors = (s32)((u8*)particle + sVertexColorIndex * 16);
    s32 hasPattern = data->mUpdateFlags & 0x2000;
    commands3->mColorB = field<f32>(colors, 0xB8);
    commands3->mColorG = field<f32>(colors, 0xB4);
    commands3->mColorR = field<f32>(colors, 0xB0);
    if (hasPattern != 0) nw::eft::calcTexturePattern(&particle->mTextureOffset.x, &particle->mTextureOffset.y, particle, &particle->mData->mTextureAnims[0]);
    if ((data->mUpdateFlags & 0x400) != 0) {
        nw::eft::EmitterData* data3 = particle->mData;
        f32 x28 = particle->mTextureScroll.x + data3->mTextureAnims[0].mScrollVelocity.x;
        f32 x29 = particle->mTextureScroll.y + data3->mTextureAnims[0].mScrollVelocity.y;
        f32 x30 = particle->mTextureScale.x + data3->mTextureAnims[0].mScaleVelocity.x;
        f32 x31 = particle->mTextureScale.y + data3->mTextureAnims[0].mScaleVelocity.y;
        particle->mTextureRotation += data3->mTextureAnims[0].mRotationVelocity;
        particle->mTextureScroll.x = x28;
        particle->mTextureScroll.y = x29;
        particle->mTextureScale.x = x30;
        particle->mTextureScale.y = x31;
    }
    nw::eft::ParticleCommands* commands4 = sCommands;
    f32 y8 = particle->mTextureScale.y;
    f32 x32 = particle->mTextureScale.x;
    commands4->mTextureRotation = particle->mTextureRotation;
    commands4->mTextureScaleY = y8;
    commands4->mTextureScaleX = x32;
    commands4->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    commands4->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    if ((data->mUpdateFlags & 0x4000) != 0) nw::eft::calcTexturePattern(&particle->mSubTextureOffset.x, &particle->mSubTextureOffset.y, particle, &particle->mData->mTextureAnims[1]);
    if ((data->mUpdateFlags & 0x800) != 0) {
        f32 x37 = particle->mSubTextureScroll.y + data->mTextureAnims[1].mScrollVelocity.y;
        f32 x38 = particle->mSubTextureRotation + data->mTextureAnims[1].mRotationVelocity;
        f32 x39 = particle->mSubTextureScale.x + data->mTextureAnims[1].mScaleVelocity.x;
        f32 x40 = particle->mSubTextureScale.y + data->mTextureAnims[1].mScaleVelocity.y;
        particle->mSubTextureScroll.x += data->mTextureAnims[1].mScrollVelocity.x;
        particle->mSubTextureScroll.y = x37;
        particle->mSubTextureRotation = x38;
        particle->mSubTextureScale.x = x39;
        particle->mSubTextureScale.y = x40;
    }
    nw::eft::ParticleCommands* commands5 = sCommands;
    f32 y9 = particle->mSubTextureScale.y;
    f32 x41 = particle->mSubTextureScale.x;
    commands5->mSubTextureRotation = particle->mSubTextureRotation;
    commands5->mSubTextureScaleY = y9;
    commands5->mSubTextureScaleX = x41;
    commands5->mSubTextureOffsetY = particle->mSubTextureOffset.y - particle->mSubTextureScroll.y;
    commands5->mSubTextureOffsetX = particle->mSubTextureOffset.x + particle->mSubTextureScroll.x;
    u16 fieldFlags = data->mFieldFlags;
    if (fieldFlags != 0) {
        nw::eft::FieldRandomData* fieldData = (nw::eft::FieldRandomData*)((u8*)data + data->mFieldOffset);
        if ((fieldFlags & 1) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldRandom(emitter, particle, fieldData);
        if ((data->mFieldFlags & 2) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldMagnet(emitter, particle, (nw::eft::FieldMagnetData*)fieldData);
        if ((data->mFieldFlags & 4) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldSpin(emitter, particle, (nw::eft::FieldSpinData*)fieldData);
        if ((data->mFieldFlags & 8) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldCollision(emitter, particle, (nw::eft::FieldCollisionData*)fieldData);
        if ((data->mFieldFlags & 16) != 0) fieldData = (nw::eft::FieldRandomData*)nw::eft::applyFieldConvergence(emitter, particle, (nw::eft::FieldConvergenceData*)fieldData);
        if ((data->mFieldFlags & 32) != 0) nw::eft::applyFieldPosAdd(emitter, particle, (nw::eft::FieldPosAddData*)fieldData);
    }
    f32 newZ = particle->mPosition.z;
    f32 newX = particle->mPosition.x;
    f32 newY = particle->mPosition.y;
    if (__builtin_fabsf(newX - oldX) > 0.0001f || __builtin_fabsf(newY - oldY) > 0.0001f || __builtin_fabsf(newZ - oldZ) > 0.0001f) {
        f32 z9 = particle->mDirection.z;
        f32 x67 = particle->mDirection.x;
        f32 y11 = particle->mDirection.y;
        particle->mDirection.x = newX - oldX - x67 + x67;
        particle->mDirection.y = newY - oldY - y11 + y11;
        particle->mDirection.z = newZ - oldZ - z9 + z9;
    }
    nw::eft::ParticleCommands* commands6 = sCommands;
    f32 worldX = matrixSRT->m[0][1] * newY + matrixSRT->m[0][2] * newZ + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * newX);
    f32 worldY = matrixSRT->m[1][1] * newY + matrixSRT->m[1][2] * newZ + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * newX);
    commands6->mPositionZ = matrixSRT->m[2][1] * newY + matrixSRT->m[2][2] * newZ + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * newX);
    commands6->mPositionY = worldY;
    commands6->mPositionX = worldX;
    commands6->mDirectionW = 0;
    if (emitter->mUpdatesDirection) {
        f32 x70 = particle->mDirection.x;
        f32 y12 = particle->mDirection.y;
        f32 z10 = particle->mDirection.z;
        f32 worldDirectionX = matrixSRT->m[0][0] * x70 + matrixSRT->m[0][1] * y12 + matrixSRT->m[0][2] * z10;
        f32 worldDirectionY = matrixSRT->m[1][0] * x70 + matrixSRT->m[1][1] * y12 + matrixSRT->m[1][2] * z10;
        f32 worldDirectionZ = matrixSRT->m[2][0] * x70 + matrixSRT->m[2][1] * y12 + matrixSRT->m[2][2] * z10;
        particle->mWorldDirection.x = worldDirectionX;
        particle->mWorldDirection.y = worldDirectionY;
        particle->mWorldDirection.z = worldDirectionZ;
        commands6->mDirectionZ = worldDirectionZ;
        commands6->mDirectionY = worldDirectionY;
        commands6->mDirectionX = worldDirectionX;
    }
    particle->mAge++;
}

void nw::eft::drawParticleWithDirection(nw::eft::Particle* particle)
{
    f32 x;
    f32 y = particle->mWorldDirection.y;
    f32 z = particle->mWorldDirection.z;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionX = particle->mWorldDirection.x;
    sCommands2->mDirectionY = y;
    sCommands2->mDirectionZ = z;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::addParticleToBatch();
}

void nw::eft::ParticleRenderer::resetCounts()
{
    mDrawnParticleNum = 0;
    unk8 = 0;
    mStripeVertexNum = 0;
    mStripeNum = 0;
}

void nw::eft::drawParticleWithDirectionMatrix(nw::eft::Particle* particle)
{
    f32 x = particle->mWorldDirection.x;
    f32 y = particle->mWorldDirection.y;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionZ = particle->mWorldDirection.z;
    sCommands2->mDirectionY = y;
    sCommands2->mDirectionX = x;
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::addParticleToBatch();
}

// Writes a child particle that stands still into the command list.
void nw::eft::writeChildParticle(nw::eft::Particle* particle)
{
    s32 index = sBatchNum;
    nw::eft::ParticleCommands* commands = sCommands;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    commands->mFirstRegister = index * 0xA + 1 | (s32)0x80000000;
    commands->mIndexHeader = 0xF02C0;
    commands->mDataHeader = (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000 | 0xF02C1;
    commands->mAlpha = particle->mAlpha * particle->mFade;
    f32 textureRotation = particle->mTextureRotation;
    f32 z = particle->mRotation.z;
    f32 y = particle->mRotation.y;
    f32 x = particle->mRotation.x;
    f32 y2 = particle->mTextureScale.y;
    f32 x2 = particle->mScale.x;
    f32 y3 = particle->mScale.y;
    commands->mSubTextureRotation = particle->mSubTextureRotation;
    f32 x3 = particle->mTextureScale.x;
    commands->mTextureRotation = textureRotation;
    f32 scaleX = x2 * sParticleScale.x;
    commands->mScaleY = y3 * sParticleScale.y;
    commands->mScaleX = scaleX;
    commands->mRotationZ = z;
    commands->mRotationY = y;
    commands->mRotationX = x;
    s32 colors = (s32)((u8*)particle + sVertexColorIndex * 16);
    commands->mColorB = field<f32>(colors, 0xB8);
    commands->mColorG = field<f32>(colors, 0xB4);
    commands->mColorR = field<f32>(colors, 0xB0);
    commands->mTextureScaleY = y2;
    commands->mTextureScaleX = x3;
    commands->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    commands->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    f32 positionZ = particle->mPosition.z;
    s32 updatesDirection = emitter->mChildUpdateFlags & 16;
    f32 positionX = particle->mPosition.x;
    f32 positionY = particle->mPosition.y;
    f32 worldY = particle->mOwnMatrixSRT.m[1][1] * positionY + particle->mOwnMatrixSRT.m[1][2] * positionZ + (particle->mOwnMatrixSRT.m[1][3] + particle->mOwnMatrixSRT.m[1][0] * positionX);
    f32 worldX = particle->mOwnMatrixSRT.m[0][1] * positionY + particle->mOwnMatrixSRT.m[0][2] * positionZ + (particle->mOwnMatrixSRT.m[0][3] + particle->mOwnMatrixSRT.m[0][0] * positionX);
    commands->mPositionZ = particle->mOwnMatrixSRT.m[2][1] * positionY + particle->mOwnMatrixSRT.m[2][2] * positionZ + (particle->mOwnMatrixSRT.m[2][3] + particle->mOwnMatrixSRT.m[2][0] * positionX);
    commands->mPositionY = worldY;
    commands->mPositionX = worldX;
    commands->mDirectionW = 0;
    if (updatesDirection != 0) {
        f32 z3 = particle->mWorldDirection.z;
        f32 y5 = particle->mWorldDirection.y;
        commands->mDirectionX = particle->mWorldDirection.x;
        commands->mDirectionZ = z3;
        commands->mDirectionY = y5;
    }
}

// Writes a particle that stands still into the command list.
void nw::eft::writeParticle(nw::eft::Particle* particle)
{
    f32 m;
    f32 y;
    f32 z;
    nw::eft::ParticleCommands* commands = sCommands;
    s32 index = sBatchNum;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    commands->mFirstRegister = index * 0xA + 1 | (s32)0x80000000;
    commands->mIndexHeader = 0xF02C0;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    nw::eft::EmitterData* data = particle->mData;
    s32 followType = emitter->mFollowType;
    commands->mDataHeader = 0xF02C0 | 0xF02C0 >> 0x13 | (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000;
    if (followType == 2) {
        m = emitter->mMatrixSRT.m[1][3];
        f32 m2 = emitter->mMatrixSRT.m[2][3];
        f32 m3 = emitter->mMatrixRT.m[0][3];
        f32 m4 = emitter->mMatrixRT.m[1][3];
        f32 m5 = emitter->mMatrixRT.m[2][3];
        particle->mOwnMatrixSRT.m[0][3] = emitter->mMatrixSRT.m[0][3];
        particle->mOwnMatrixSRT.m[1][3] = m;
        particle->mOwnMatrixSRT.m[2][3] = m2;
        particle->mOwnMatrixRT.m[0][3] = m3;
        particle->mOwnMatrixRT.m[1][3] = m4;
        particle->mOwnMatrixRT.m[2][3] = m5;
    }
    commands->mAlpha = particle->mAlpha * particle->mFade;
    f32 textureRotation = particle->mTextureRotation;
    commands->mSubTextureRotation = particle->mSubTextureRotation;
    commands->mTextureRotation = textureRotation;
    f32 speedScaleY = data->mSpeedScaleY;
    f32 scaleFactor = particle->mScaleFactor;
    f32 scaleX = particle->mScale.x * sParticleScale.x * scaleFactor;
    f32 scaleY = particle->mScale.y * sParticleScale.y * scaleFactor;
    if (speedScaleY > 0.0f) {
        f32 x3 = particle->mVelocity.x;
        y = particle->mVelocity.y;
        z = particle->mVelocity.z;
        f32 y2 = particle->mDirection.y;
        f32 z2 = particle->mDirection.z;
        f32 x4 = particle->mDirection.x;
        scaleY = scaleY + (__builtin_sqrtf(x3 * x3 + y * y + z * z) + __builtin_sqrtf(x4 * x4 + y2 * y2 + z2 * z2)) * speedScaleY;
    }
    f32 y3 = particle->mRotation.y;
    f32 x5 = particle->mRotation.x;
    f32 y4 = particle->mTextureScale.y;
    commands->mRotationZ = particle->mRotation.z;
    commands->mScaleY = scaleY;
    commands->mScaleX = scaleX;
    f32 x6 = particle->mTextureScale.x;
    commands->mRotationY = y3;
    commands->mRotationX = x5;
    s32 colors = (s32)((u8*)particle + sVertexColorIndex * 16);
    commands->mColorB = field<f32>(colors, 0xB8);
    commands->mColorG = field<f32>(colors, 0xB4);
    commands->mColorR = field<f32>(colors, 0xB0);
    commands->mTextureScaleY = y4;
    commands->mTextureScaleX = x6;
    commands->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    commands->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    f32 y5 = particle->mSubTextureScale.y;
    commands->mSubTextureScaleX = particle->mSubTextureScale.x;
    commands->mSubTextureScaleY = y5;
    commands->mSubTextureOffsetY = particle->mSubTextureOffset.y - particle->mSubTextureScroll.y;
    commands->mSubTextureOffsetX = particle->mSubTextureOffset.x + particle->mSubTextureScroll.x;
    f32 positionY = particle->mPosition.y;
    f32 positionZ = particle->mPosition.z;
    f32 x7 = particle->mPosition.x;
    f32 worldX = matrixSRT->m[0][1] * positionY + matrixSRT->m[0][2] * positionZ + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * x7);
    f32 worldY = matrixSRT->m[1][1] * positionY + matrixSRT->m[1][2] * positionZ + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * x7);
    commands->mPositionZ = matrixSRT->m[2][1] * positionY + matrixSRT->m[2][2] * positionZ + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * x7);
    commands->mPositionY = worldY;
    commands->mPositionX = worldX;
    commands->mDirectionW = 0;
    if (emitter->mUpdatesDirection) {
        f32 z4 = particle->mWorldDirection.z;
        f32 y7 = particle->mWorldDirection.y;
        commands->mDirectionX = particle->mWorldDirection.x;
        commands->mDirectionZ = z4;
        commands->mDirectionY = y7;
    }
}

void nw::eft::drawParticleWithRotationMatrix(nw::eft::Particle* particle)
{
    sCommands->mRotationW = 0.0f;
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::addParticleToBatch();
}

void nw::eft::drawParticleWithDirectionRotation(nw::eft::Particle* particle)
{
    f32 x;
    f32 y = particle->mWorldDirection.y;
    f32 z = particle->mWorldDirection.z;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionX = particle->mWorldDirection.x;
    sCommands2->mRotationW = 0.0f;
    sCommands2->mDirectionY = y;
    sCommands2->mDirectionZ = z;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::addParticleToBatch();
}

// Draws the stripe behind each particle.
u32* nw::eft::ParticleRenderer::drawStripes(u32* commands, nw::eft::EmitterInstance* emitter)
{
    s32 args[4];
    s32 color[8];
    f32 x;
    mStripeVertexNum = 0;
    mStripeNum = 0;
    emitter->mStripeVertexNum = 0;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    if (!mIsHidden) {
        nw::eft::Particle* current = emitter->mParticles;
        if (current) {
            nw::eft::ParticleStripe* stripe = current->mStripe;
            if (stripe && stripe->mData) {
                sCommands = (nw::eft::ParticleCommands*)commands;
                sBatchNum = 0;
                s32 vertexNum = 0;
                f32 vertexColorIndex = flt(emitter->mCommands.mVertexColorIndex);
                f32 constantColorIndex = flt(emitter->mCommands.mConstantColorIndex);
                u32* next = emitter->mShaderPrograms[0]->writeCommands(commands);
                u32* next2 = next;
                sCommands = (nw::eft::ParticleCommands*)next;
                if (next2) {
                    u32* stateCommands = emitter->mCommands.mStateCommands[0];
                    s32 stateCommandSizes = emitter->mCommands.mStateCommandSizes[0];
                    if (stateCommandSizes != 0 && stateCommands) {
                        memcpy(next2, stateCommands, stateCommandSizes << 2);
                        next2 = &next2[stateCommandSizes];
                    }
                }
                sCommands = (nw::eft::ParticleCommands*)next2;
                void* drawCallback = emitter->mEmitterSet->mSystem->getDrawCallback(emitter);
                if (drawCallback) {
                    field<s32>(args, 0x0) = (s32)emitter;
                    field<s32>(args, 0x4) = (s32)sCommands;
                    sCommands = (nw::eft::ParticleCommands*)((s32 (*)(s32))emitter->mEmitterSet->mSystem->getDrawCallback(emitter))((s32)args);
                }
                nw::eft::ParticleCommands* stripeStart = NULL;
                nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
                s32 blue = bits(emitterSet->mColor.z);
                s32 alpha = bits(emitterSet->mAlpha);
                s32 red = bits(emitterSet->mColor.x);
                s32 green = bits(emitterSet->mColor.y);
                field<s32>(color, 0x8) = blue;
                field<s32>(color, 0xC) = alpha;
                field<s32>(color, 0x0) = red;
                field<s32>(color, 0x4) = green;
                f32 colorScale = emitter->mData->mColorScale;
                field<f32>(color, 0x0) = flt(red) * colorScale;
                field<f32>(color, 0x4) = flt(green) * colorScale;
                field<f32>(color, 0x8) = flt(blue) * emitter->mData->mColorScale;
                do {
                    nw::eft::ParticleStripe* currentStripe = current->mStripe;
                    if (!currentStripe) break;
                    nw::eft::EmitterData* data = currentStripe->mData;
                    u16 stripeOffset = data->mStripeOffset;
                    currentStripe->mVertexNum = 0;
                    if (current->mLife != 0 && current->mStripe->mData) {
                        mStripeNum++;
                        unk8++;
                        mDrawnParticleNum++;
                        nw::eft::ParticleStripe* stripe3 = current->mStripe;
                        s32 divisionNum = field<s32>(data, stripeOffset + 0x1C);
                        s32 divisionMax = divisionNum;
                        s32 historyNum = stripe3->mHistoryNum;
                        if (divisionNum > historyNum) divisionNum = historyNum;
                        if (divisionNum > 1 && (u32)((divisionNum << 1) - 2) >= 4 && divisionNum >= 3) {
                            s32 v8 = field<s32>(data, stripeOffset + 0xC);
                            field<s32>(color, 0x10) = divisionNum - 2;
                            f32 step = 1.0f / (f32)(divisionNum - 2);
                            f32 textureStep = v8 != 1 || stripe3->mCounter >= divisionMax ? step : 1.0f / (f32)(divisionMax - 2);
                            s32 alphas = (s32)((u8*)data + stripeOffset + 0x14);
                            f32 startAlpha = field<f32>(alphas, 0x0);
                            f32 endAlpha = field<f32>(alphas, 0x4);
                            stripe3->mFirstVertex = vertexNum;
                            s32 i = 0;
                            field<s32>(color, 0x14) = divisionNum - 1;
                            if (divisionNum - 1 > 0) {
                                field<s32>(color, 0x18) = historyNum - 2;
                                do {
                                    f32 rate = (f32)i * step;
                                    f32 textureRate = (f32)i * textureStep;
                                    s32 historyIndex = current->mStripe->mRear - toInt(rate * (f32)field<s32>(color, 0x18) + 0.5f) - 1;
                                    nw::eft::Particle* particle = currentStripe->mParticle;
                                    f32 stripeAlpha = field<f32>(data, stripeOffset + 0x14) + (endAlpha - startAlpha) * rate;
                                    if (historyIndex < 0) historyIndex = historyIndex + field<s32>(data, stripeOffset + 0x10);
                                    nw::eft::EmitterInstance* emitter2 = particle->mEmitter;
                                    f32 alpha2 = particle->mAlpha;
                                    f32 alpha3 = emitter2->mEmitterSet->mAlpha;
                                    f32 x21 = stripeAlpha * emitter2->mFade;
                                    if (!stripeStart) stripeStart = sCommands;
                                    nw::eft::ParticleCommands* pointCommands = sCommands;
                                    field<s32>(args, 0xC) = (s32)pointCommands;
                                    nw::eft::StripeVertexCommands* afterVertices = writeStripeVertices((nw::eft::StripeVertexCommands*)pointCommands, currentStripe, historyIndex, alpha2 * alpha3 * x21, textureRate);
                                    sCommands = (nw::eft::ParticleCommands*)afterVertices;
                                    vertexNum += 2;
                                    currentStripe->mVertexNum += 2;
                                    s32 newBatchNum = sBatchNum + 2;
                                    sBatchNum = newBatchNum;
                                    if (newBatchNum == 0x12) {
                                        field<s32>(color, 0x1C) = (s32)afterVertices;
                                        field<f32>(args, 0x0) = vertexColorIndex;
                                        field<f32>(args, 0x4) = constantColorIndex;
                                        field<s32>(args, 0x8) = 0;
                                        u32* p3 = writeStripeParams((u32*)afterVertices, current, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                                        sCommands = (nw::eft::ParticleCommands*)p3;
                                        field<s32>(args, 0x0) = (s32)p3;
                                        nw::eft::ParticleBuffers* sParticleBuffers2 = sParticleBuffers;
                                        memcpy(p3, sParticleBuffers2->mStripeCommands.mCommands, sParticleBuffers2->mStripeCommands.mCommandNum << 2);
                                        void* p4 = (void*)(field<s32>(args, 0x0) + (sParticleBuffers2->mStripeCommands.mCommandNum << 2));
                                        sCommands = (nw::eft::ParticleCommands*)p4;
                                        if (field<s32>(data, stripeOffset + 0x4) == 1 && field<s32>(data, stripeOffset) != 0) {
                                            s32 v16 = field<s32>(color, 0x1C) - (s32)stripeStart >> 2;
                                            field<s32>(args, 0x0) = v16;
                                            memcpy(p4, stripeStart, v16 << 2);
                                            u32* p5 = (u32*)((u8*)sCommands + field<s32>(args, 0x0) * 4);
                                            sCommands = (nw::eft::ParticleCommands*)p5;
                                            field<f32>(args, 0x0) = vertexColorIndex;
                                            field<f32>(args, 0x4) = constantColorIndex;
                                            field<s32>(args, 0x8) = 1;
                                            u32* p6 = writeStripeParams(p5, current, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                                            sCommands = (nw::eft::ParticleCommands*)p6;
                                            field<s32>(args, 0x0) = (s32)p6;
                                            nw::eft::CommandBuffer* commandBuffer = &sParticleBuffers->mStripeCommands;
                                            memcpy((void*)field<s32>(args, 0x0), commandBuffer->mCommands, commandBuffer->mCommandNum << 2);
                                            sCommands = (nw::eft::ParticleCommands*)(field<s32>(args, 0x0) + (commandBuffer->mCommandNum << 2));
                                            vertexNum += sBatchNum;
                                        }
                                        sBatchNum = 0;
                                        stripeStart = sCommands;
                                        memcpy(stripeStart, (void*)field<s32>(args, 0xC), 0x90);
                                        nw::eft::ParticleCommands* sCommands5 = sCommands;
                                        s32 v24 = field<s32>(color, 0x10);
                                        sCommands5->mFirstRegister = (sBatchNum << 2) + 1 | (s32)0x80000000;
                                        sBatchNum = 0;
                                        sCommands = (nw::eft::ParticleCommands*)&sCommands5->mMatrix[5];
                                        if (i != v24) {
                                            vertexNum += 2;
                                            sBatchNum = 2;
                                        }
                                    }
                                    i++;
                                } while (i < field<s32>(color, 0x14));
                            }
                            if (sBatchNum != 0 && (u32)vertexNum >= 3) {
                                nw::eft::ParticleCommands* sCommands6 = sCommands;
                                field<f32>(args, 0x0) = vertexColorIndex;
                                field<f32>(args, 0x4) = constantColorIndex;
                                field<s32>(args, 0x8) = 0;
                                u32* p7 = writeStripeParams((u32*)sCommands6, current, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                                sCommands = (nw::eft::ParticleCommands*)p7;
                                nw::eft::ParticleBuffers* sParticleBuffers3 = sParticleBuffers;
                                sParticleBuffers3->mPartialStripeCommands.mCommands[4] = sBatchNum;
                                memcpy(p7, sParticleBuffers3->mPartialStripeCommands.mCommands, sParticleBuffers3->mPartialStripeCommands.mCommandNum << 2);
                                u32* p8 = &p7[sParticleBuffers3->mPartialStripeCommands.mCommandNum];
                                sCommands = (nw::eft::ParticleCommands*)p8;
                                if (field<s32>(data, stripeOffset + 0x4) == 1 && field<s32>(data, stripeOffset) != 0) {
                                    s32 v28 = (s32)((u8*)sCommands6 + -(s32)stripeStart) >> 2;
                                    memcpy(p8, stripeStart, v28 << 2);
                                    u32* p9 = (u32*)((u8*)sCommands + v28 * 4);
                                    sCommands = (nw::eft::ParticleCommands*)p9;
                                    field<f32>(args, 0x0) = vertexColorIndex;
                                    field<f32>(args, 0x4) = constantColorIndex;
                                    field<s32>(args, 0x8) = 1;
                                    u32* p10 = writeStripeParams(p9, current, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                                    sCommands = (nw::eft::ParticleCommands*)p10;
                                    nw::eft::ParticleBuffers* sParticleBuffers4 = sParticleBuffers;
                                    sParticleBuffers4->mPartialStripeCommands.mCommands[4] = sBatchNum;
                                    memcpy(p10, sParticleBuffers4->mPartialStripeCommands.mCommands, sParticleBuffers4->mPartialStripeCommands.mCommandNum << 2);
                                    sCommands = (nw::eft::ParticleCommands*)&p10[sParticleBuffers4->mPartialStripeCommands.mCommandNum];
                                    vertexNum += sBatchNum;
                                }
                                stripeStart = NULL;
                                sBatchNum = 0;
                            }
                        }
                    }
                    current = current->mNext;
                } while (current);
                emitter->mStripeVertexNum = vertexNum;
                mStripeVertexNum = vertexNum;
                nw::eft::ParticleCommands* sCommands7 = sCommands;
                nw::eft::ParticleBuffers* sParticleBuffers5 = sParticleBuffers;
                memcpy(sCommands7, sParticleBuffers5->mStripeEndCommands.mCommands, sParticleBuffers5->mStripeEndCommands.mCommandNum << 2);
                sCommands2 = (nw::eft::ParticleCommands*)((u8*)sCommands7 + sParticleBuffers5->mStripeEndCommands.mCommandNum * 4);
            }
        }
    }
    return (u32*)sCommands2;
}

void nw::eft::drawParticleWithDirectionRotationMatrix(nw::eft::Particle* particle)
{
    f32 x;
    f32 y = particle->mWorldDirection.y;
    f32 z = particle->mWorldDirection.z;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionX = particle->mWorldDirection.x;
    sCommands2->mDirectionZ = z;
    sCommands2->mDirectionY = y;
    sCommands2->mRotationW = 0.0f;
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::addParticleToBatch();
}

void nw::eft::drawPrimitiveWithDirection(nw::eft::Particle* particle)
{
    f32 x = particle->mWorldDirection.x;
    f32 y = particle->mWorldDirection.y;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionZ = particle->mWorldDirection.z;
    sCommands2->mDirectionY = y;
    sCommands2->mDirectionX = x;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::writePrimitive(particle);
}

void nw::eft::drawPrimitiveWithDirectionMatrix(nw::eft::Particle* particle)
{
    f32 x = particle->mWorldDirection.x;
    f32 y = particle->mWorldDirection.y;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mDirectionZ = particle->mWorldDirection.z;
    sCommands2->mDirectionY = y;
    sCommands2->mDirectionX = x;
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::writePrimitive(particle);
}

// Writes the two edges of a stripe at one point of its history.
nw::eft::StripeVertexCommands* nw::eft::ParticleRenderer::writeStripeVertices(nw::eft::StripeVertexCommands* commands, nw::eft::ParticleStripe* stripe, s32 historyIndex, f32 alpha, f32 textureRate)
{
    nw::eft::StripeVertexCommands* out = commands;
    if (stripe) {
        s32 firstRegister = (sBatchNum << 2) + 1 | (s32)0x80000000;
        out->mDataHeader = 0x1FF02C1;
        out->mFirstRegister = firstRegister;
        out->mIndexHeader = 0xF02C0;
        f32 vertexAlpha = stripe->mParticle->mEmitter->mColor.a * alpha;
        s32 history = (s32)((u8*)stripe + historyIndex * 88);
        out->mAlpha0 = vertexAlpha;
        f32 positionZ = field<f32>(history, 0x14);
        out->mPositionZ0 = positionZ;
        f32 positionY = field<f32>(history, 0x10);
        out->mPositionY0 = positionY;
        f32 positionX = field<f32>(history, 0xC);
        out->mPositionX0 = positionX;
        out->mDirectionW0 = 0;
        f32 directionZ = field<f32>(history, 0x60);
        out->mDirectionZ0 = directionZ;
        f32 directionY = field<f32>(history, 0x5C);
        out->mDirectionY0 = directionY;
        f32 directionX = field<f32>(history, 0x58);
        out->mDirectionX0 = directionX;
        out->mWidth0 = field<f32>(history, 0x18);
        f32 sideZ = field<f32>(history, 0x54);
        out->mSideZ0 = sideZ;
        f32 sideY = field<f32>(history, 0x50);
        out->mSideY0 = sideY;
        f32 sideX = field<f32>(history, 0x4C);
        out->mSideX0 = sideX;
        f32 subTextureV = stripe->mParticle->mSubTextureOffset.y + textureRate * stripe->mData->mTextureAnims[1].mPatternSize.y;
        out->mSubTextureV0 = subTextureV;
        out->mSubTextureU0 = flt(toUInt((f32)(u32)bits(stripe->mData->mTextureAnims[1].mPatternSize.x) + stripe->mParticle->mSubTextureOffset.x));
        f32 textureV = stripe->mParticle->mTextureOffset.y + textureRate * stripe->mData->mTextureAnims[0].mPatternSize.y;
        out->mTextureV0 = textureV;
        out->mTextureU0 = flt(toUInt((f32)(u32)bits(stripe->mData->mTextureAnims[0].mPatternSize.x) + stripe->mParticle->mTextureOffset.x));
        out->mAlpha1 = vertexAlpha;
        out->mPositionZ1 = positionZ;
        out->mPositionY1 = positionY;
        out->mPositionX1 = positionX;
        out->mDirectionW1 = 0;
        out->mDirectionZ1 = directionZ;
        out->mDirectionY1 = directionY;
        out->mDirectionX1 = directionX;
        s32 lastWords = (s32)((u8*)out + 0x88);
        out->mWidth1 = -field<f32>(history, 0x18);
        out->mSubTextureV1 = subTextureV;
        out->mSideZ1 = sideZ;
        out->mSideY1 = sideY;
        out->mSideX1 = sideX;
        out->mSubTextureU1 = stripe->mParticle->mSubTextureOffset.x;
        out->mTextureV1 = textureV;
        out = (nw::eft::StripeVertexCommands*)((u8*)out + 0x90);
        field<s32>(lastWords, 0x0) = bits(stripe->mParticle->mTextureOffset.x);
        field<s32>(lastWords, 0x4) = 0;
    }
    return out;
}

// Draws one stripe that goes through all particles of the emitter.
u32* nw::eft::ParticleRenderer::drawConnectedStripe(u32* commands, nw::eft::EmitterInstance* emitter)
{
    s32 args[34];
    s32 color[13];
    f32 x16;
    f32 x17;
    f32 x18;
    f32 x19;
    f32 x20;
    f32 x21;
    f32 x22;
    f32 x23;
    f32 x24;
    sead::Vector3f* toPosition;
    s32 v18;
    f32 m;
    f32 m8;
    f32 m9;
    s32 emissionTimes;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    if (emitter->mParticleNum != 0 && emitter->mParticles) {
        mStripeVertexNum = 0;
        mStripeNum = 0;
        emitter->mStripeVertexNum = 0;
        if (!mIsHidden) {
            sBatchNum = 0;
            sCommands = (nw::eft::ParticleCommands*)commands;
            nw::eft::Particle* firstParticle = emitter->mParticles;
            s32 particleNum = emitter->mParticleNum;
            nw::eft::EmitterData* data = firstParticle->mData;
            u16 stripeOffset = data->mStripeOffset;
            field<s32>(args, 0x8) = (s32)commands;
            s32 connection = field<s32>(data, stripeOffset + 0x8);
            field<s32>(color, 0x24) = connection;
            if ((u32)particleNum >= 2) {
                field<s32>(args, 0x28) = 0;
                field<s32>(args, 0x50) = particleNum;
                field<s32>(args, 0x20) = (s32)emitter->mLastParticle;
                s32 vertexMax = particleNum << 1;
                if (connection == 1 || field<s32>(color, 0x24) == 2) {
                    field<s32>(args, 0x28) = 1;
                    vertexMax += 2;
                    field<s32>(args, 0x50) = particleNum + 1;
                }
                if (vertexMax != 0) {
                    f32 textureStart = 0.0f;
                    s32 lastPoint = field<s32>(args, 0x50) - 1;
                    field<s32>(args, 0x70) = lastPoint;
                    s32 v4 = field<s32>(color, 0x24);
                    f32 textureStep = 1.0f / (f32)lastPoint;
                    f32 step = textureStep;
                    if (field<s32>(data, stripeOffset + 0xC) == 1) {
                        nw::eft::EmitterData* data2 = emitter->mData;
                        s32 particleLife = data2->mParticleLife;
                        if (emitter->mFrame < particleLife) {
                            s32 emissionEndFrame = data2->mEmissionEndFrame;
                            if (emissionEndFrame != 0x7FFFFFFF) {
                                s32 emissionFrames = emissionEndFrame - data2->mEmissionStartFrame;
                                if (particleLife > emissionFrames) {
                                    s32 interval = data2->mInterval;
                                    emissionTimes = (emissionFrames + interval) / (interval + 1);
                                    goto L62;
                                }
                            }
                            emissionTimes = particleLife / (data2->mInterval + 1) + 1;
                        L62:;
                            f32 emissionRate = data2->mEmissionRate;
                            if (v4 != 0) particleNum++;
                            s32 particleMax = toInt(emissionRate) * emissionTimes;
                            s32 v8 = particleNum - 1;
                            if (v4 != 0) particleMax++;
                            textureStep = 1.0f / (f32)(particleMax - 1);
                            textureStart = 1.0f - textureStep * (f32)v8;
                        }
                    }
                    s32 alphas = (s32)((u8*)data + stripeOffset + 0x14);
                    nw::eft::Particle* particle = firstParticle;
                    f32 x4 = field<f32>(alphas, 0x0);
                    f32 endAlpha = field<f32>(alphas, 0x4);
                    field<s32>(color, 0x30) = (s32)firstParticle;
                    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
                    s32 vertexNum = 0;
                    field<f32>(color, 0x2C) = flt((s32)firstParticle->mNext);
                    field<s32>(args, 0x4C) = vertexNum;
                    s32 x6 = bits(emitterSet->mColor.x);
                    s32 y = bits(emitterSet->mColor.y);
                    s32 blue = bits(emitterSet->mColor.z);
                    field<s32>(color, 0xC) = bits(emitterSet->mAlpha);
                    field<s32>(color, 0x0) = x6;
                    field<s32>(color, 0x4) = y;
                    field<s32>(color, 0x8) = blue;
                    f32 colorScale = emitter->mData->mColorScale;
                    field<f32>(color, 0x0) = flt(x6) * colorScale;
                    field<f32>(color, 0x4) = flt(y) * colorScale;
                    field<f32>(color, 0x8) = flt(blue) * emitter->mData->mColorScale;
                    nw::eft::ShaderProgram* shaderPrograms = emitter->mShaderPrograms[0];
                    field<s32>(args, 0x5C) = emitter->mCommands.mVertexColorIndex;
                    field<s32>(args, 0x58) = emitter->mCommands.mConstantColorIndex;
                    u32* next = shaderPrograms->writeCommands((u32*)field<s32>(args, 0x8));
                    u32* next2 = next;
                    sCommands = (nw::eft::ParticleCommands*)next;
                    if (next2) {
                        u32* stateCommands = emitter->mCommands.mStateCommands[0];
                        s32 stateCommandSizes = emitter->mCommands.mStateCommandSizes[0];
                        if (stateCommandSizes != 0 && stateCommands) {
                            memcpy(next2, stateCommands, stateCommandSizes << 2);
                            next2 = &next2[stateCommandSizes];
                        }
                    }
                    sCommands = (nw::eft::ParticleCommands*)next2;
                    if (emitter->mEmitterSet->mSystem->getDrawCallback(emitter)) {
                        field<s32>(args, 0x0) = (s32)emitter;
                        field<s32>(args, 0x4) = (s32)sCommands;
                        sCommands = (nw::eft::ParticleCommands*)((s32 (*)(s32))emitter->mEmitterSet->mSystem->getDrawCallback(emitter))((s32)args);
                    }
                    s32 i = 0;
                    if (field<s32>(args, 0x50) > 0) {
                        f32 x28 = textureStart;
                        f32 x29 = textureStep;
                        field<s32>(args, 0x48) = field<s32>(args, 0x28) - 1;
                        for (;;) {
                            field<s32>(args, 0x4C) = (s32)sCommands;
                            do {
                                s32 v15 = field<s32>(color, 0x24);
                                f32 rate = (f32)i * step;
                                f32 x31 = rate * (f32)field<s32>(args, 0x70);
                                f32 textureRate = 1.0f - (f32)i * x29 - x28;
                                f32 fraction = x31 - (f32)toInt(x31 + 0.5f);
                                if (fraction < 0.0f) fraction = 0.0f;
                                if (v15 == 1) {
                                    s32 lastParticle = field<s32>(args, 0x20);
                                    if (i == 0) {
                                        x19 = field<f32>(lastParticle, 0x34);
                                        x16 = particle->mWorldPosition.z;
                                        x20 = field<f32>(lastParticle, 0x2C);
                                        x21 = field<f32>(lastParticle, 0x30);
                                        toPosition = &particle->mWorldPosition;
                                    } else {
                                        if ((u32)(s32)particle != (u32)lastParticle) goto L105;
                                        x19 = field<f32>(lastParticle, 0x34);
                                        x20 = field<f32>(lastParticle, 0x2C);
                                        x21 = field<f32>(lastParticle, 0x30);
                                        s32 v17 = field<s32>(color, 0x30);
                                        x16 = field<f32>(v17, 0x34);
                                        toPosition = (sead::Vector3f*)(v17 + 0x2C);
                                    }
                                    x17 = toPosition->x;
                                    x18 = toPosition->y;
                                    goto L11F;
                                }
                                if (v15 == 2 && i == 0) {
                                    x16 = particle->mWorldPosition.z;
                                    x20 = emitter->mMatrixSRT.m[0][3];
                                    x21 = emitter->mMatrixSRT.m[1][3];
                                    x19 = emitter->mMatrixSRT.m[2][3];
                                    x17 = particle->mWorldPosition.x;
                                    x18 = particle->mWorldPosition.y;
                                    goto L11F;
                                }
                            L105:;
                                v18 = field<s32>(color, 0x2C);
                                if (v18 == 0) {
                                    f32 x34 = x17 - x20;
                                    f32 x35 = x18 - x21;
                                    f32 x36 = x16 - x19;
                                    x19 = particle->mWorldPosition.z;
                                    x20 = particle->mWorldPosition.x;
                                    x21 = particle->mWorldPosition.y;
                                    x17 += x34;
                                    x18 += x35;
                                    x16 += x36;
                                } else {
                                    x16 = field<f32>(v18, 0x34);
                                    x17 = field<f32>(v18, 0x2C);
                                    x18 = field<f32>(v18, 0x30);
                                    x19 = particle->mWorldPosition.z;
                                    x20 = particle->mWorldPosition.x;
                                    x21 = particle->mWorldPosition.y;
                                }
                            L11F:;
                                s32 directionInterpolation = field<s32>(data, stripeOffset + 0x24);
                                f32 directionX = x17 - x20;
                                f32 directionY = x18 - x21;
                                f32 directionZ = x16 - x19;
                                m = x20 + directionX * fraction;
                                f32 pointY = x21 + directionY * fraction;
                                f32 pointZ = x19 + directionZ * fraction;
                                f32 stripeAlpha = (field<f32>(data, stripeOffset + 0x14) + (endAlpha - x4) * rate) * particle->mAlpha;
                                if (directionInterpolation != 0x3F800000) {
                                    if (i == 0) {
                                        x24 = directionX;
                                        x22 = directionY;
                                        x23 = directionZ;
                                    } else {
                                        x24 = x24 + (directionX - x24) * flt(directionInterpolation);
                                        x22 = x22 + (directionY - x22) * flt(directionInterpolation);
                                        x23 = x23 + (directionZ - x23) * flt(directionInterpolation);
                                        f32 x43 = x24;
                                        f32 x44 = x22;
                                        f32 x45 = x23;
                                        f32 smoothLength = __builtin_sqrtf(x24 * x24 + x22 * x22 + x23 * x23);
                                        if (smoothLength > 0.0f) {
                                            f32 x47 = 1.0f / smoothLength;
                                            x24 = x43 * x47;
                                            x22 = x44 * x47;
                                            x23 = x45 * x47;
                                        }
                                        directionX = x24;
                                        directionY = x22;
                                        directionZ = x23;
                                    }
                                }
                                s32 sBatchNum2 = sBatchNum;
                                nw::eft::ParticleCommands* sCommands3 = sCommands;
                                field<s32>(args, 0x60) = (s32)sCommands3;
                                sCommands3->mIndexHeader = 0xF02C0;
                                sCommands3->mDataHeader = 0x1FF02C1;
                                sCommands3->mFirstRegister = (sBatchNum2 << 2) + 1 | (s32)0x80000000;
                                nw::eft::EmitterInstance* emitter2 = particle->mEmitter;
                                f32 vertexAlpha = emitter2->mColor.a * emitter2->mEmitterSet->mAlpha * stripeAlpha;
                                sCommands3->mAlpha = vertexAlpha;
                                sCommands3->mPositionW = vertexAlpha;
                                sCommands3->mColorB = pointZ;
                                sCommands3->mColorG = pointY;
                                sCommands3->mColorR = m;
                                sCommands3->mPositionZ = pointZ;
                                sCommands3->mPositionY = pointY;
                                sCommands3->mPositionX = m;
                                sCommands3->mSubTextureRotation = 0.0f;
                                sCommands3->mTextureRotation = directionZ;
                                sCommands3->mScaleY = directionY;
                                sCommands3->mScaleX = directionX;
                                sCommands3->mDirectionW = 0;
                                sCommands3->mDirectionZ = directionZ;
                                sCommands3->mDirectionY = directionY;
                                sCommands3->mDirectionX = directionX;
                                s32 stripeType = field<s32>(data, stripeOffset);
                                if (stripeType == 0) {
                                    f32 x49 = particle->mScale.x;
                                    f32 x50 = emitter->mEmitterSet->mParticleScale.x;
                                    sCommands3->mTextureScaleY = -(x49 * x50);
                                    sCommands3->mTextureScaleX = 0.0f;
                                    sCommands3->mTextureOffsetY = 0.0f;
                                    sCommands3->mTextureOffsetX = 0.0f;
                                    sCommands3->mRotationW = x49 * x50;
                                    sCommands3->mRotationZ = 0.0f;
                                    sCommands3->mRotationY = 0.0f;
                                    sCommands3->mRotationX = 0.0f;
                                } else if (stripeType == 2) {
                                    f32 x51 = particle->mScale.x;
                                    f32 x52 = emitter->mEmitterSet->mParticleScale.x;
                                    sCommands3->mTextureScaleY = -(x51 * x52);
                                    sCommands3->mRotationW = x51 * x52;
                                    if (emitter->mFollowType == 0) {
                                        f32 m2 = emitter->mMatrixSRT.m[2][1];
                                        sCommands3->mTextureScaleX = m2;
                                        f32 m3 = emitter->mMatrixSRT.m[1][1];
                                        sCommands3->mTextureOffsetY = m3;
                                        f32 m4 = emitter->mMatrixSRT.m[0][1];
                                        sCommands3->mTextureOffsetX = m4;
                                        sCommands3->mRotationZ = m2;
                                        sCommands3->mRotationY = m3;
                                        sCommands3->mRotationX = m4;
                                    } else {
                                        f32 m5 = particle->mOwnMatrixSRT.m[2][1];
                                        sCommands3->mTextureScaleX = m5;
                                        f32 m6 = particle->mOwnMatrixSRT.m[1][1];
                                        sCommands3->mTextureOffsetY = m6;
                                        f32 m7 = particle->mOwnMatrixSRT.m[0][1];
                                        sCommands3->mTextureOffsetX = m7;
                                        sCommands3->mRotationZ = m5;
                                        sCommands3->mRotationY = m6;
                                        sCommands3->mRotationX = m7;
                                    }
                                } else if (stripeType == 1) {
                                    f32 x53 = directionZ;
                                    f32 x54 = directionY;
                                    s32 v21 = emitter->mFollowType;
                                    if (v21 == 0) {
                                        m8 = emitter->mMatrixSRT.m[1][1];
                                        m = emitter->mMatrixSRT.m[0][1];
                                    } else {
                                        m8 = particle->mOwnMatrixSRT.m[1][1];
                                    }
                                    f32 x55 = m8 * x53;
                                    if (v21 != 0) {
                                        m = particle->mOwnMatrixSRT.m[0][1];
                                        m9 = particle->mOwnMatrixSRT.m[2][1];
                                    } else {
                                        m9 = emitter->mMatrixSRT.m[2][1];
                                    }
                                    f32 sideX = x55 - m9 * x54;
                                    f32 sideZ = m * x54 - m8 * directionX;
                                    f32 sideY = m9 * directionX - m * x53;
                                    f32 x59 = sideX * sideX;
                                    if (__builtin_sqrtf(sideX * sideX + sideY * sideY + sideZ * sideZ) > 0.0f) {
                                        f32 x60 = 1.0f / __builtin_sqrtf(x59 + sideY * sideY + sideZ * sideZ);
                                        sideX *= x60;
                                        sideY *= x60;
                                        sideZ *= x60;
                                    }
                                    f32 x61 = particle->mScale.x;
                                    f32 x62 = emitter->mEmitterSet->mParticleScale.x;
                                    sCommands3->mTextureScaleY = -(x61 * x62);
                                    sCommands3->mTextureScaleX = sideZ;
                                    sCommands3->mRotationW = x61 * x62;
                                    sCommands3->mRotationZ = sideZ;
                                    sCommands3->mTextureOffsetY = sideY;
                                    sCommands3->mTextureOffsetX = sideX;
                                    sCommands3->mRotationY = sideY;
                                    sCommands3->mRotationX = sideX;
                                }
                                s32 v22 = sBatchNum2 + 2;
                                s32 v23 = 0x12;
                                vertexNum += 2;
                                f32 subTextureV = 1.0f - textureRate * emitter->mData->mTextureAnims[1].mPatternSize.y;
                                sCommands3->mSubTextureScaleY = subTextureV;
                                sCommands3->mSubTextureScaleX = emitter->mData->mTextureAnims[1].mPatternSize.x;
                                f32 textureV = 1.0f - textureRate * emitter->mData->mTextureAnims[0].mPatternSize.y;
                                sCommands3->mSubTextureOffsetY = textureV;
                                sCommands3->mSubTextureOffsetX = emitter->mData->mTextureAnims[0].mPatternSize.x;
                                sCommands3->mMatrix[0] = subTextureV;
                                sCommands3->mMatrix[1] = 0.0f;
                                sCommands3->mMatrix[2] = textureV;
                                sCommands3->mMatrix[3] = 0.0f;
                                sCommands3->mMatrix[4] = 0.0f;
                                sCommands = (nw::eft::ParticleCommands*)&sCommands3->mMatrix[5];
                                sBatchNum = sBatchNum2 + 2;
                                if (v22 == v23) {
                                    s32 v24 = field<s32>(args, 0x58);
                                    s32 v25 = field<s32>(args, 0x5C);
                                    field<s32>(args, 0x8) = 0;
                                    field<s32>(args, 0x4) = v24;
                                    field<s32>(args, 0x0) = v25;
                                    u32* p3 = writeConnectedStripeParams((u32*)&sCommands3->mMatrix[5], particle, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                                    sCommands = (nw::eft::ParticleCommands*)p3;
                                    nw::eft::ParticleBuffers* sParticleBuffers2 = sParticleBuffers;
                                    memcpy(p3, sParticleBuffers2->mStripeCommands.mCommands, sParticleBuffers2->mStripeCommands.mCommandNum << 2);
                                    u32* p4 = &p3[sParticleBuffers2->mStripeCommands.mCommandNum];
                                    sCommands = (nw::eft::ParticleCommands*)p4;
                                    if (field<s32>(data, stripeOffset + 0x4) == 1 && field<s32>(data, stripeOffset) != 0) {
                                        memcpy(p4, (void*)field<s32>(args, 0x4C), 0x510);
                                        s32 v31 = field<s32>(args, 0x58);
                                        s32 v32 = field<s32>(args, 0x5C);
                                        u32* p5 = (u32*)((u8*)sCommands + 0x510);
                                        sCommands = (nw::eft::ParticleCommands*)p5;
                                        field<s32>(args, 0x8) = 1;
                                        field<s32>(args, 0x4) = v31;
                                        field<s32>(args, 0x0) = v32;
                                        u32* p6 = writeConnectedStripeParams(p5, particle, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                                        sCommands = (nw::eft::ParticleCommands*)p6;
                                        nw::eft::ParticleBuffers* sParticleBuffers3 = sParticleBuffers;
                                        field<s32>(args, 0x0) = (s32)p6;
                                        memcpy(p6, sParticleBuffers3->mStripeCommands.mCommands, sParticleBuffers3->mStripeCommands.mCommandNum << 2);
                                        sCommands = (nw::eft::ParticleCommands*)(field<s32>(args, 0x0) + (sParticleBuffers3->mStripeCommands.mCommandNum << 2));
                                        vertexNum += sBatchNum;
                                    }
                                    sBatchNum = 0;
                                    nw::eft::ParticleCommands* sCommands4 = sCommands;
                                    field<s32>(args, 0x4C) = (s32)sCommands4;
                                    memcpy(sCommands4, (void*)field<s32>(args, 0x60), 0x90);
                                    s32 sBatchNum3 = sBatchNum;
                                    nw::eft::ParticleCommands* sCommands5 = sCommands;
                                    v22 = i;
                                    v23 = field<s32>(args, 0x70);
                                    sCommands5->mFirstRegister = (sBatchNum3 << 2) + 1 | (s32)0x80000000;
                                    sCommands = (nw::eft::ParticleCommands*)&sCommands5->mMatrix[5];
                                    if (v22 != v23) {
                                        vertexNum += 2;
                                        sBatchNum = sBatchNum3 + 2;
                                    }
                                }
                                if ((field<s32>(args, 0x48) | i) != 0) {
                                    s32 v38 = field<s32>(color, 0x2C);
                                    if (v38 != 0) {
                                        particle = (nw::eft::Particle*)v38;
                                        field<f32>(color, 0x2C) = field<f32>(v38, 0x140);
                                    }
                                    s32 drawnParticleNum = mDrawnParticleNum;
                                    s32 v39 = unk8 + 1;
                                    mStripeNum++;
                                    unk8 = v39;
                                    mDrawnParticleNum = drawnParticleNum + 1;
                                }
                                i++;
                                if (i >= field<s32>(args, 0x50)) goto L256;
                            } while (field<s32>(args, 0x4C) != 0);
                        }
                    }
                L256:;
                    if (sBatchNum != 0 && (u32)vertexNum >= 3) {
                        s32 v40 = field<s32>(args, 0x58);
                        s32 v41 = field<s32>(args, 0x5C);
                        nw::eft::ParticleCommands* sCommands6 = sCommands;
                        field<s32>(args, 0x8) = 0;
                        field<s32>(args, 0x14) = (s32)sCommands6;
                        field<s32>(args, 0x4) = v40;
                        field<s32>(args, 0x0) = v41;
                        u32* p7 = writeConnectedStripeParams((u32*)sCommands6, particle, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                        sCommands = (nw::eft::ParticleCommands*)p7;
                        nw::eft::ParticleBuffers* sParticleBuffers4 = sParticleBuffers;
                        sParticleBuffers4->mPartialStripeCommands.mCommands[4] = sBatchNum;
                        memcpy(p7, sParticleBuffers4->mPartialStripeCommands.mCommands, sParticleBuffers4->mPartialStripeCommands.mCommandNum << 2);
                        u32* p8 = &p7[sParticleBuffers4->mPartialStripeCommands.mCommandNum];
                        sCommands = (nw::eft::ParticleCommands*)p8;
                        if (field<s32>(data, stripeOffset + 0x4) == 1 && field<s32>(data, stripeOffset) != 0) {
                            s32 v45 = field<s32>(args, 0x14) - field<s32>(args, 0x4C) >> 2;
                            memcpy(p8, (void*)field<s32>(args, 0x4C), v45 << 2);
                            u32* p9 = (u32*)((u8*)sCommands + v45 * 4);
                            s32 v48 = field<s32>(args, 0x58);
                            s32 v49 = field<s32>(args, 0x5C);
                            sCommands = (nw::eft::ParticleCommands*)p9;
                            field<s32>(args, 0x0) = v49;
                            field<s32>(args, 0x4) = v48;
                            field<s32>(args, 0x8) = 1;
                            u32* p10 = writeConnectedStripeParams(p9, particle, (sead::Color4f*)color, field<s32>(args, 0x0), field<s32>(args, 0x4), field<s32>(args, 0x8));
                            sCommands = (nw::eft::ParticleCommands*)p10;
                            nw::eft::ParticleBuffers* sParticleBuffers5 = sParticleBuffers;
                            sParticleBuffers5->mPartialStripeCommands.mCommands[4] = sBatchNum;
                            memcpy(p10, sParticleBuffers5->mPartialStripeCommands.mCommands, sParticleBuffers5->mPartialStripeCommands.mCommandNum << 2);
                            sCommands = (nw::eft::ParticleCommands*)&p10[sParticleBuffers5->mPartialStripeCommands.mCommandNum];
                            vertexNum += sBatchNum;
                        }
                        sBatchNum = 0;
                    }
                    emitter->mStripeVertexNum = vertexNum;
                    mStripeVertexNum = vertexNum;
                    nw::eft::ParticleCommands* sCommands7 = sCommands;
                    nw::eft::ParticleBuffers* sParticleBuffers6 = sParticleBuffers;
                    memcpy(sCommands7, sParticleBuffers6->mStripeEndCommands.mCommands, sParticleBuffers6->mStripeEndCommands.mCommandNum << 2);
                    return (u32*)((u8*)sCommands7 + sParticleBuffers6->mStripeEndCommands.mCommandNum * 4);
                }
            }
            return commands;
        }
    }
    return (u32*)sCommands2;
}

u32* nw::eft::ParticleRenderer::writeStripeParams(u32* commands, nw::eft::Particle* particle, sead::Color4f* color, s32 vertexColorIndex, s32 constantColorIndex, s32 isCross)
{
    u32* out = commands;
    if (particle) {
        nw::eft::ParticleStripe* stripe = particle->mStripe;
        if (stripe && stripe->mData) {
            nw::eft::EmitterInstance* emitter = particle->mEmitter;
            s32 constantColor = (s32)((u8*)particle + constantColorIndex * 16 + 0xB0);
            s32 vertexColor = (s32)((u8*)particle + vertexColorIndex * 16);
            f32 r = color->r;
            f32 g = color->g;
            f32 b = color->b;
            f32 constantB = field<f32>(constantColor, 0x8) * emitter->mSubColor.z * b;
            f32 vertexB = field<f32>(vertexColor, 0xB8) * emitter->mColor.b * b;
            f32 constantG = field<f32>(constantColor, 0x4) * emitter->mSubColor.y * g;
            f32 constantR = field<f32>(constantColor, 0x0) * emitter->mSubColor.x * r;
            f32 vertexR = field<f32>(vertexColor, 0xB0) * emitter->mColor.r * r;
            f32 vertexG = field<f32>(vertexColor, 0xB4) * emitter->mColor.g * g;
            u32* out2 = emitter->mCommands.writeConstantColor(out, (u8)toUInt(constantR * 255.0f), (u8)toUInt(constantG * 255.0f), (u8)toUInt(constantB * 255.0f), (u8)toUInt(emitter->mFade * 255.0f), 0);
            out2[3] = 0x23F02C1;
            *out2 = (s32)(s32)0x8000004C;
            out2[1] = 0xF02C0;
            (f32&)out2[4] = field<f32>(particle->mStripe->mData, 0x334);
            if (isCross == 0) {
                s32 x7 = bits(particle->mScale.x);
                out2[6] = 0x3F800000;
                out2[2] = x7;
                out2[5] = 0;
            } else {
                out2[2] = 0x3F800000;
                out2[5] = 0x3F800000;
                out2[6] = 0;
            }
            (f32&)out2[7] = particle->mSubTextureOffset.y - particle->mSubTextureScroll.y;
            (f32&)out2[8] = particle->mSubTextureOffset.x + particle->mSubTextureScroll.x;
            (f32&)out2[9] = particle->mTextureOffset.y - particle->mTextureScroll.y;
            (f32&)out2[10] = particle->mTextureOffset.x + particle->mTextureScroll.x;
            out2[11] = 0;
            out2[12] = bits(particle->mTextureRotation);
            out2[13] = bits(particle->mTextureScale.y);
            out2[14] = bits(particle->mTextureScale.x);
            out2[15] = 0;
            out2[16] = bits(particle->mSubTextureRotation);
            out2[17] = bits(particle->mSubTextureScale.y);
            out2[18] = bits(particle->mSubTextureScale.x);
            out2[19] = bits(particle->mEmitter->mFade);
            (f32&)out2[20] = vertexB;
            (f32&)out2[21] = vertexG;
            (f32&)out2[22] = vertexR;
            out2[23] = bits(particle->mEmitter->mFade);
            (f32&)out2[24] = constantB;
            (f32&)out2[25] = constantG;
            (f32&)out2[26] = constantR;
            out2[27] = bits(particle->mEmitter->mMatrixSRT.m[0][3]);
            out2[28] = bits(particle->mEmitter->mMatrixSRT.m[0][2]);
            out2[29] = bits(particle->mEmitter->mMatrixSRT.m[0][1]);
            out2[30] = bits(particle->mEmitter->mMatrixSRT.m[0][0]);
            out2[31] = bits(particle->mEmitter->mMatrixSRT.m[1][3]);
            out2[32] = bits(particle->mEmitter->mMatrixSRT.m[1][2]);
            out2[33] = bits(particle->mEmitter->mMatrixSRT.m[1][1]);
            out2[34] = bits(particle->mEmitter->mMatrixSRT.m[1][0]);
            out2[35] = bits(particle->mEmitter->mMatrixSRT.m[2][3]);
            out2[36] = bits(particle->mEmitter->mMatrixSRT.m[2][2]);
            out2[37] = bits(particle->mEmitter->mMatrixSRT.m[2][1]);
            out = &out2[40];
            out2[38] = bits(particle->mEmitter->mMatrixSRT.m[2][0]);
            out2[39] = 0;
        }
    }
    return out;
}

void nw::eft::drawPrimitiveWithRotation(nw::eft::Particle* particle)
{
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    sCommands2->mRotationW = 0.0f;
    sCommands2->mMatrix[0] = 0.0f;
    sCommands = (nw::eft::ParticleCommands*)&sCommands2->mMatrix[1];
    nw::eft::writePrimitive(particle);
}

void nw::eft::drawPrimitiveWithRotationMatrix(nw::eft::Particle* particle)
{
    sCommands->mRotationW = 0.0f;
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::writePrimitive(particle);
}

u32* nw::eft::ParticleRenderer::writeConnectedStripeParams(u32* commands, nw::eft::Particle* particle, sead::Color4f* color, s32 vertexColorIndex, s32 constantColorIndex, s32 isCross)
{
    u32* out = commands;
    if (particle) {
        nw::eft::EmitterInstance* emitter = particle->mEmitter;
        if (emitter) {
            s32 constantColor = (s32)((u8*)particle + constantColorIndex * 16);
            f32 b = color->b;
            s32 vertexColor = (s32)((u8*)particle + vertexColorIndex * 16 + 0xB0);
            f32 r = color->r;
            f32 g = color->g;
            f32 constantB = field<f32>(constantColor, 0xB8) * emitter->mSubColor.z * b;
            f32 constantR = field<f32>(constantColor, 0xB0) * emitter->mSubColor.x * r;
            f32 constantG = field<f32>(constantColor, 0xB4) * emitter->mSubColor.y * g;
            f32 vertexR = field<f32>(vertexColor, 0x0) * emitter->mColor.r * r;
            f32 vertexB = field<f32>(vertexColor, 0x8) * emitter->mColor.b * b;
            f32 vertexG = field<f32>(vertexColor, 0x4) * emitter->mColor.g * g;
            u32* out2 = emitter->mCommands.writeConstantColor(out, (u8)toUInt(constantR * 255.0f), (u8)toUInt(constantG * 255.0f), (u8)toUInt(constantB * 255.0f), (u8)toUInt(emitter->mFade * 255.0f), 0);
            out2[3] = 0x23F02C1;
            *out2 = (s32)(s32)0x8000004C;
            out2[1] = 0xF02C0;
            if (isCross == 0) {
                out2[2] = 0x3F800000;
                (f32&)out2[4] = field<f32>(emitter->mData, 0x334);
                out2[6] = 0x3F800000;
                out2[5] = 0;
            } else {
                nw::eft::EmitterData* data = particle->mEmitter->mData;
                out2[2] = 0x3F800000;
                out2[4] = field<s32>(data, 0x334);
                out2[5] = 0x3F800000;
                out2[6] = 0;
            }
            nw::eft::EmitterData* data2 = emitter->mData;
            (f32&)out2[7] = data2->mTextureAnims[1].mScroll.y - (f32)emitter->mFrame * data2->mTextureAnims[1].mScrollVelocity.y;
            nw::eft::EmitterData* data3 = emitter->mData;
            (f32&)out2[8] = data3->mTextureAnims[1].mScroll.x + (f32)emitter->mFrame * data3->mTextureAnims[1].mScrollVelocity.x;
            nw::eft::EmitterData* data4 = emitter->mData;
            (f32&)out2[9] = data4->mTextureAnims[0].mScroll.y - (f32)emitter->mFrame * data4->mTextureAnims[0].mScrollVelocity.y;
            nw::eft::EmitterData* data5 = emitter->mData;
            (f32&)out2[10] = data5->mTextureAnims[0].mScroll.x + (f32)emitter->mFrame * data5->mTextureAnims[0].mScrollVelocity.x;
            out2[11] = 0;
            (f32&)out2[12] = (f32)emitter->mFrame * emitter->mData->mTextureAnims[0].mRotationVelocity;
            f32* p3 = &emitter->mData->mTextureAnims[1].mRandomScroll.y;
            (f32&)out2[13] = p3[4] + (f32)emitter->mFrame * p3[2];
            nw::eft::EmitterData* data6 = emitter->mData;
            (f32&)out2[14] = data6->mTextureAnims[0].mScale.x + (f32)emitter->mFrame * data6->mTextureAnims[0].mScaleVelocity.x;
            out2[15] = 0;
            (f32&)out2[16] = (f32)emitter->mFrame * emitter->mData->mTextureAnims[1].mRotationVelocity;
            f32* p4 = &emitter->mData->mTextureAnims[1].mRandomScroll.y;
            (f32&)out2[17] = p4[4] + (f32)emitter->mFrame * p4[2];
            f32* p5 = &emitter->mData->mTextureAnims[1].mRandomScroll.y;
            (f32&)out2[18] = p5[3] + (f32)emitter->mFrame * p5[1];
            out2[19] = bits(emitter->mFade);
            (f32&)out2[20] = vertexB;
            (f32&)out2[21] = vertexG;
            (f32&)out2[22] = vertexR;
            out2[23] = bits(emitter->mFade);
            (f32&)out2[24] = constantB;
            (f32&)out2[25] = constantG;
            (f32&)out2[26] = constantR;
            out2[27] = bits(emitter->mMatrixSRT.m[0][3]);
            out2[28] = bits(emitter->mMatrixSRT.m[0][2]);
            out2[29] = bits(emitter->mMatrixSRT.m[0][1]);
            out2[30] = bits(emitter->mMatrixSRT.m[0][0]);
            out2[31] = bits(emitter->mMatrixSRT.m[1][3]);
            out2[32] = bits(emitter->mMatrixSRT.m[1][2]);
            out2[33] = bits(emitter->mMatrixSRT.m[1][1]);
            out2[34] = bits(emitter->mMatrixSRT.m[1][0]);
            out2[35] = bits(emitter->mMatrixSRT.m[2][3]);
            out2[36] = bits(emitter->mMatrixSRT.m[2][2]);
            out2[37] = bits(emitter->mMatrixSRT.m[2][1]);
            out = &out2[40];
            out2[38] = bits(emitter->mMatrixSRT.m[2][0]);
            out2[39] = 0;
        }
    }
    return out;
}

// Adds the particle's place to its stripe and emits children when it is time.
void nw::eft::updateStripeAndChildren(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    sead::Vector3f side;
    sead::Vector3f step;
    f32 m;
    sead::Vector3f* vector3f2;
    sead::Vector3f* direction;
    sead::Vector3f* vector3f3;
    f32 y;
    f32 z;
    nw::eft::EmitterData* data = emitter->mData;
    s32 age = particle->mAge - 1;
    if (data->mBillboardType == 5) {
        nw::eft::ParticleStripe* stripe = particle->mStripe;
        s32 stripeData = (s32)((u8*)data + data->mStripeOffset);
        if (stripe) {
            s32 rear = stripe->mRear;
            nw::eft::StripeHistory* history = &stripe->mHistory[rear];
            if ((data->mStripeFlags & 1) == 0) {
                f32 interpolation = field<f32>(stripeData, 0x20);
                if (age <= 2 || field<s32>(stripeData, 0x10) <= 3 || interpolation >= 1.0f || rear == stripe->mFront) {
                    f32 x11 = particle->mWorldPosition.x;
                    f32 y6 = particle->mWorldPosition.y;
                    f32 z3 = particle->mWorldPosition.z;
                    history->mPosition.x = x11;
                    history->mPosition.y = y6;
                    history->mPosition.z = z3;
                    stripe->mSecondSmoothedPosition.x = x11;
                    stripe->mSecondSmoothedPosition.y = y6;
                    stripe->mSecondSmoothedPosition.z = z3;
                    stripe->mSmoothedPosition.x = x11;
                    stripe->mSmoothedPosition.y = y6;
                    stripe->mSmoothedPosition.z = z3;
                } else {
                    s32 lastIndex = rear - 1;
                    f32 x2 = particle->mWorldPosition.x;
                    y = particle->mWorldPosition.y;
                    if (lastIndex < 0) lastIndex = field<s32>(stripeData, 0x10) - 1;
                    s32 beforeLastIndex = lastIndex - 1;
                    s32 v5 = lastIndex * 0xB;
                    f32 x3 = stripe->mSmoothedPosition.x;
                    f32 y2 = stripe->mSmoothedPosition.y;
                    f32 x4 = particle->mWorldPosition.z - stripe->mSmoothedPosition.z;
                    if (beforeLastIndex < 0) beforeLastIndex = field<s32>(stripeData, 0x10) - 1;
                    nw::eft::StripeHistory* beforeLast = &stripe->mHistory[beforeLastIndex];
                    s32 last = (s32)((u8*)stripe + v5 * 8 + 0xC);
                    stripe->mSmoothedPosition.x = x3 + (x2 - x3) * interpolation;
                    stripe->mSmoothedPosition.y = y2 + (y - y2) * interpolation;
                    stripe->mSmoothedPosition.z = stripe->mSmoothedPosition.z + x4 * interpolation;
                    f32 x5 = stripe->mSecondSmoothedPosition.x;
                    f32 y3 = stripe->mSecondSmoothedPosition.y;
                    z = stripe->mSecondSmoothedPosition.z;
                    f32 x6 = y3 + (stripe->mSmoothedPosition.y - y3) * interpolation;
                    f32 x7 = z + (stripe->mSmoothedPosition.z - z) * interpolation;
                    stripe->mSecondSmoothedPosition.x = x5 + (stripe->mSmoothedPosition.x - x5) * interpolation;
                    stripe->mSecondSmoothedPosition.y = x6;
                    stripe->mSecondSmoothedPosition.z = x7;
                    f32 y4 = stripe->mSecondSmoothedPosition.y;
                    f32 z2 = stripe->mSecondSmoothedPosition.z;
                    beforeLast->mPosition.x = stripe->mSecondSmoothedPosition.x;
                    beforeLast->mPosition.y = y4;
                    beforeLast->mPosition.z = z2;
                    f32 x8 = stripe->mSecondSmoothedPosition.x;
                    f32 y5 = stripe->mSecondSmoothedPosition.y;
                    f32 x9 = y5 + (particle->mWorldPosition.y - y5) * 0.7f;
                    f32 x10 = stripe->mSecondSmoothedPosition.z + (particle->mWorldPosition.z - stripe->mSecondSmoothedPosition.z) * 0.7f;
                    field<f32>(last, 0x0) = x8 + (particle->mWorldPosition.x - x8) * 0.7f;
                    field<f32>(last, 0x4) = x9;
                    field<f32>(last, 0x8) = x10;
                    history->mPosition = particle->mWorldPosition;
                }
                m = emitter->mMatrixSRT.m[0][1];
                f32 m2 = emitter->mMatrixSRT.m[0][2];
                f32 m3 = emitter->mMatrixSRT.m[0][3];
                f32 m4 = emitter->mMatrixSRT.m[1][0];
                f32 m5 = emitter->mMatrixSRT.m[1][1];
                f32 m6 = emitter->mMatrixSRT.m[1][2];
                f32 m7 = emitter->mMatrixSRT.m[1][3];
                history->mEmitterMatrix.m[0][0] = emitter->mMatrixSRT.m[0][0];
                history->mEmitterMatrix.m[0][1] = m;
                history->mEmitterMatrix.m[0][2] = m2;
                history->mEmitterMatrix.m[0][3] = m3;
                history->mEmitterMatrix.m[1][0] = m4;
                history->mEmitterMatrix.m[1][1] = m5;
                history->mEmitterMatrix.m[1][2] = m6;
                history->mEmitterMatrix.m[1][3] = m7;
                copy<4>((void*)history->mEmitterMatrix.m[2], (void*)emitter->mMatrixSRT.m[2]);
            } else {
                history->mPosition = particle->mPosition;
                if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
                    sIdentityMtx34.m[0][0] = 1.0f;
                    sIdentityMtx34.m[0][1] = 0.0f;
                    sIdentityMtx34.m[0][2] = 0.0f;
                    sIdentityMtx34.m[0][3] = 0.0f;
                    sIdentityMtx34.m[1][0] = 0.0f;
                    sIdentityMtx34.m[1][1] = 1.0f;
                    sIdentityMtx34.m[1][2] = 0.0f;
                    sIdentityMtx34.m[1][3] = 0.0f;
                    sIdentityMtx34.m[2][0] = 0.0f;
                    sIdentityMtx34.m[2][1] = 0.0f;
                    sIdentityMtx34.m[2][2] = 1.0f;
                    sIdentityMtx34.m[2][3] = 0.0f;
                }
                nn::math::MTX34Copy(&history->mEmitterMatrix, &sIdentityMtx34);
            }
            history->mScale = particle->mScale.x * emitter->mEmitterSet->mParticleScale.x;
            s32 rear2 = stripe->mRear;
            if (rear2 != stripe->mFront) {
                s32 previousIndex = rear2 - 1;
                f32 x20 = history->mPosition.x;
                if (previousIndex < 0) previousIndex = field<s32>(stripeData, 0x10) - 1;
                nw::eft::StripeHistory* previous = &stripe->mHistory[previousIndex];
                if (age >= 2) {
                    f32 x21 = history->mPosition.y - previous->mPosition.y;
                    f32 x22 = history->mPosition.z - previous->mPosition.z;
                    step.x = x20 - previous->mPosition.x;
                    step.y = x21;
                    step.z = x22;
                    nw::eft::normalizeOr(&step, &step, &step);
                    direction = &stripe->mDirection;
                    vector3f2 = direction;
                    f32 directionInterpolation = field<f32>(stripeData, 0x24);
                    vector3f3 = vector3f2;
                    f32 x28 = (step.y - direction->y) * directionInterpolation;
                    f32 x29 = (step.z - direction->z) * directionInterpolation;
                    direction->x = direction->x + (step.x - direction->x) * directionInterpolation;
                    direction->y += x28;
                    direction->z += x29;
                } else {
                    f32 x30 = history->mPosition.z - previous->mPosition.z;
                    f32 x31 = history->mPosition.y - previous->mPosition.y;
                    vector3f2 = &stripe->mDirection;
                    stripe->mDirection.x = x20 - previous->mPosition.x;
                    stripe->mDirection.y = x31;
                    stripe->mDirection.z = x30;
                    direction = vector3f2;
                    vector3f3 = direction;
                }
                nw::eft::normalizeOr(direction, vector3f3, vector3f2);
                history->mDirection = stripe->mDirection;
                if (field<s32>(stripeData, 0x0) == 2) {
                    f32 m8 = history->mEmitterMatrix.m[1][1];
                    f32 m9 = history->mEmitterMatrix.m[2][1];
                    history->mSide.x = history->mEmitterMatrix.m[0][1];
                    history->mSide.y = m8;
                    history->mSide.z = m9;
                } else {
                    f32 m10 = history->mEmitterMatrix.m[0][1];
                    f32 y7 = stripe->mDirection.y;
                    f32 z4 = stripe->mDirection.z;
                    f32 m11 = history->mEmitterMatrix.m[1][1];
                    f32 m12 = history->mEmitterMatrix.m[2][1];
                    f32 x36 = stripe->mDirection.x;
                    side.x = m11 * z4 - m12 * y7;
                    side.y = m12 * x36 - m10 * z4;
                    side.z = m10 * y7 - m11 * x36;
                    nw::eft::normalizeOr(&side, &side, &side);
                    history->mSide = side;
                }
            }
            s32 newRear = stripe->mRear + 1;
            stripe->mRear = newRear;
            if (newRear >= field<s32>(stripeData, 0x10)) stripe->mRear = 0;
            s32 front = stripe->mFront;
            if (stripe->mRear == front) {
                stripe->mFront = front + 1;
                if (front + 1 >= field<s32>(stripeData, 0x10)) stripe->mFront = 0;
            }
            s32 newHistoryNum = stripe->mHistoryNum + 1;
            stripe->mHistoryNum = newHistoryNum;
            s32 historyMax = field<s32>(stripeData, 0x10);
            if (newHistoryNum > historyMax) newHistoryNum = historyMax;
            stripe->mHistoryNum = newHistoryNum;
            f32 m13 = emitter->mMatrixSRT.m[0][1];
            f32 m14 = emitter->mMatrixSRT.m[0][2];
            f32 m15 = emitter->mMatrixSRT.m[0][3];
            f32 m16 = emitter->mMatrixSRT.m[1][0];
            f32 m17 = emitter->mMatrixSRT.m[1][1];
            f32 m18 = emitter->mMatrixSRT.m[1][2];
            f32 m19 = emitter->mMatrixSRT.m[1][3];
            stripe->mEmitterMatrixSRT.m[0][0] = emitter->mMatrixSRT.m[0][0];
            stripe->mEmitterMatrixSRT.m[0][1] = m13;
            stripe->mEmitterMatrixSRT.m[0][2] = m14;
            stripe->mEmitterMatrixSRT.m[0][3] = m15;
            stripe->mEmitterMatrixSRT.m[1][0] = m16;
            stripe->mEmitterMatrixSRT.m[1][1] = m17;
            stripe->mEmitterMatrixSRT.m[1][2] = m18;
            stripe->mEmitterMatrixSRT.m[1][3] = m19;
            copy<4>((void*)stripe->mEmitterMatrixSRT.m[2], (void*)emitter->mMatrixSRT.m[2]);
            stripe->mCounter++;
        }
    }
    if ((s32)(data->mChildFlags & 1) != 0) {
        if (age == 0) particle->mChildEmitCounter = 2147483648.0f;
        s32 startAgeProduct = (s32)(((s64)0x51EB851F * ((particle->mLife - 1) * data->mChildStartPercent)) >> 32);
        if (age >= (startAgeProduct >> 5) - (startAgeProduct >> 0x1F)) {
            s32 childInterval = data->mChildInterval;
            f32 childEmitCounter = particle->mChildEmitCounter;
            if (childEmitCounter >= (f32)childInterval || (childInterval == 0 && data->mChildLife == 1)) {
                particle->mChildEmitCounter = 0.0f;
                nw::eft::emitChildParticles(emitter, particle);
                return;
            }
            particle->mChildEmitCounter = childEmitCounter + 1.0f;
        }
    }
}

void nw::eft::EmitterComplexCalc::calcEmitter(nw::eft::EmitterInstance* emitter)
{
    EmitterSimpleCalc::calcEmitter(emitter);
}

u32* nw::eft::EmitterComplexCalc::calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped)
{
    u32* out;
    f32 x;
    emitter->mDrawnParticleNum = 0;
    nw::eft::Particle* current = emitter->mParticles;
    mRenderer.resetCounts();
    nw::eft::EmitterData* data = emitter->mData;
    if (!current) {
        out = commands;
    } else {
        s32 drawKind = mRenderer.beginDraw(commands, emitter, 0);
        if (isStopped != 0) {
            while (drawKind >= 0) {
                nw::eft::writeParticle(current);
                ((void (*)(s32))sDrawParticleFunctions[drawKind])((s32)current);
                emitter->mDrawnParticleNum++;
                current = current->mNext;
                if (!current) break;
            }
        } else {
            do {
                if (current->mAge < current->mLife) {
                    if (drawKind < 0) {
                        nw::eft::calcParticle(emitter, current);
                    } else {
                        nw::eft::calcAndWriteParticle(current);
                        ((void (*)(s32))sDrawParticleFunctions[drawKind])((s32)current);
                    }
                    nw::eft::updateStripeAndChildren(emitter, current);
                    emitter->mDrawnParticleNum++;
                    current = current->mNext;
                } else {
                    nw::eft::ParticleStripe* stripe = current->mStripe;
                    nw::eft::Particle* next = current->mNext;
                    if (stripe) {
                        nw::eft::EmitterData* data2 = current->mData;
                        s32 front = stripe->mFront;
                        s32 stripeData = (s32)((u8*)data2 + data2->mStripeOffset);
                        if (front != stripe->mRear) {
                            stripe->mFront = front + 1;
                            if (field<s32>(stripeData, 0x10) <= front + 1) stripe->mFront = 0;
                            stripe->mHistoryNum--;
                            nw::eft::EmitterInstance* emitter2 = current->mEmitter;
                            f32 m = emitter2->mMatrixSRT.m[0][1];
                            f32 m2 = emitter2->mMatrixSRT.m[0][2];
                            f32 m3 = emitter2->mMatrixSRT.m[0][3];
                            f32 m4 = emitter2->mMatrixSRT.m[1][0];
                            f32 m5 = emitter2->mMatrixSRT.m[1][1];
                            f32 m6 = emitter2->mMatrixSRT.m[1][2];
                            f32 m7 = emitter2->mMatrixSRT.m[1][3];
                            stripe->mEmitterMatrixSRT.m[0][0] = emitter2->mMatrixSRT.m[0][0];
                            stripe->mEmitterMatrixSRT.m[0][1] = m;
                            stripe->mEmitterMatrixSRT.m[0][2] = m2;
                            stripe->mEmitterMatrixSRT.m[0][3] = m3;
                            stripe->mEmitterMatrixSRT.m[1][0] = m4;
                            stripe->mEmitterMatrixSRT.m[1][1] = m5;
                            stripe->mEmitterMatrixSRT.m[1][2] = m6;
                            stripe->mEmitterMatrixSRT.m[1][3] = m7;
                            f32 m8 = emitter2->mMatrixSRT.m[2][1];
                            f32 m9 = emitter2->mMatrixSRT.m[2][2];
                            f32 m10 = emitter2->mMatrixSRT.m[2][3];
                            stripe->mEmitterMatrixSRT.m[2][0] = emitter2->mMatrixSRT.m[2][0];
                            stripe->mEmitterMatrixSRT.m[2][1] = m8;
                            stripe->mEmitterMatrixSRT.m[2][2] = m9;
                            stripe->mEmitterMatrixSRT.m[2][3] = m10;
                            current->mTextureScroll.x += data2->mTextureAnims[0].mScrollVelocity.x;
                            current->mTextureScroll.y += data2->mTextureAnims[0].mScrollVelocity.y;
                            current->mTextureScale.x += data2->mTextureAnims[0].mScaleVelocity.x;
                            current->mTextureScale.y += data2->mTextureAnims[0].mScaleVelocity.y;
                            current->mTextureRotation += data2->mTextureAnims[0].mRotationVelocity;
                            current->mSubTextureScroll.x += data2->mTextureAnims[1].mScrollVelocity.x;
                            current->mSubTextureScroll.y += data2->mTextureAnims[1].mScrollVelocity.y;
                            current->mSubTextureScale.x += data2->mTextureAnims[1].mScaleVelocity.x;
                            current->mSubTextureScale.y += data2->mTextureAnims[1].mScaleVelocity.y;
                            current->mSubTextureRotation += data2->mTextureAnims[1].mRotationVelocity;
                            stripe->mCounter++;
                            goto L6C;
                        }
                    }
                    nw::eft::removeParticle(current);
                L6C:;
                    current = next;
                }
            } while (current);
        }
        out = mRenderer.endDraw();
        if (emitter->mParticleNum != 0) {
            if (data->mBillboardType == 5) out = mRenderer.drawStripes(out, emitter);
            if (data->mBillboardType == 6) return mRenderer.drawConnectedStripe(out, emitter);
        }
    }
    return out;
}

u32* nw::eft::EmitterComplexCalc::calcChildParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped)
{
    nw::eft::EmitterData* data = emitter->mData;
    s32 type = data->mType;
    emitter->mDrawnChildNum = 0;
    nw::eft::EmitterData* emitterData = type == 1 ? data : NULL;
    mRenderer.resetCounts();
    if (emitter->mChildNum == 0) return commands;
    nw::eft::Particle* current = emitter->mChildren;
    s32 drawKind = mRenderer.beginDraw(commands, emitter, 1);
    if (isStopped == 0) {
        while (current) {
            if (current->mAge < current->mLife) {
                if ((s32)(emitterData->mChildFlags & 64) != 0) {
                    f32 m = emitter->mMatrixSRT.m[0][1];
                    f32 m2 = emitter->mMatrixSRT.m[0][2];
                    f32 m3 = emitter->mMatrixSRT.m[0][3];
                    f32 m4 = emitter->mMatrixSRT.m[1][0];
                    f32 m5 = emitter->mMatrixSRT.m[1][1];
                    f32 m6 = emitter->mMatrixSRT.m[1][2];
                    f32 m7 = emitter->mMatrixSRT.m[1][3];
                    current->mOwnMatrixSRT.m[0][0] = emitter->mMatrixSRT.m[0][0];
                    current->mOwnMatrixSRT.m[0][1] = m;
                    current->mOwnMatrixSRT.m[0][2] = m2;
                    current->mOwnMatrixSRT.m[0][3] = m3;
                    current->mOwnMatrixSRT.m[1][0] = m4;
                    current->mOwnMatrixSRT.m[1][1] = m5;
                    current->mOwnMatrixSRT.m[1][2] = m6;
                    current->mOwnMatrixSRT.m[1][3] = m7;
                    copy<4>((void*)current->mOwnMatrixSRT.m[2], (void*)emitter->mMatrixSRT.m[2]);
                    f32 m8 = emitter->mMatrixRT.m[0][1];
                    f32 m9 = emitter->mMatrixRT.m[0][2];
                    f32 m10 = emitter->mMatrixRT.m[0][3];
                    f32 m11 = emitter->mMatrixRT.m[1][0];
                    f32 m12 = emitter->mMatrixRT.m[1][1];
                    f32 m13 = emitter->mMatrixRT.m[1][2];
                    f32 m14 = emitter->mMatrixRT.m[1][3];
                    current->mOwnMatrixRT.m[0][0] = emitter->mMatrixRT.m[0][0];
                    current->mOwnMatrixRT.m[0][1] = m8;
                    current->mOwnMatrixRT.m[0][2] = m9;
                    current->mOwnMatrixRT.m[0][3] = m10;
                    current->mOwnMatrixRT.m[1][0] = m11;
                    current->mOwnMatrixRT.m[1][1] = m12;
                    current->mOwnMatrixRT.m[1][2] = m13;
                    current->mOwnMatrixRT.m[1][3] = m14;
                    copy<4>((void*)current->mOwnMatrixRT.m[2], (void*)emitter->mMatrixRT.m[2]);
                }
                if (drawKind < 0) {
                    nw::eft::calcChildParticle(emitter, current);
                } else {
                    nw::eft::calcAndWriteChildParticle(current);
                    ((void (*)(s32))sDrawParticleFunctions[drawKind])((s32)current);
                }
                emitter->mDrawnChildNum++;
                current = current->mNext;
            } else {
                current->mData = NULL;
                nw::eft::Particle* next = current->mNext;
                if (emitter->mChildren != current) {
                    if (next) next->mPrev = current->mPrev;
                    current->mPrev->mNext = current->mNext;
                } else {
                    emitter->mChildren = next;
                    if (next) next->mPrev = NULL;
                }
                current = current->mNext;
                emitter->mChildNum--;
            }
        }
    } else {
        while (current && drawKind >= 0) {
            nw::eft::writeChildParticle(current);
            ((void (*)(s32))sDrawParticleFunctions[drawKind])((s32)current);
            emitter->mDrawnChildNum++;
            current = current->mNext;
        }
    }
    return mRenderer.endDraw();
}

// Emits the children of one particle.
void nw::eft::emitChildParticles(nw::eft::EmitterInstance* emitter, nw::eft::Particle* parent)
{
    f32 y;
    u16* randomState;
    f32 z;
    f32 x;
    sead::Matrix34f* matrixSRT;
    f32 m;
    u32 childFlags2;
    f32 childAlpha;
    nw::eft::EmitterData* data = emitter->mData;
    for (s32 emittedNum = 0; data->mChildEmissionNum > emittedNum; emittedNum++) {
        nw::eft::Particle* child = sEmitterCalcSystem->allocParticle(cEffectParticleType_Child);
        if (child) {
            u32 childFlags = data->mChildFlags;
            s32 childLife = data->mChildLife;
            child->mStripe = NULL;
            child->mLife = childLife;
            child->mEmitter = emitter;
            child->mData = data;
            if ((s32)(childFlags & 32) == 0) {
                if ((sZeroVector3Guard & 1) != 0) {
                    child->mVelocity = *&sZeroVector3;
                    childFlags2 = data->mChildFlags;
                    if ((s32)(childFlags2 & 4) == 0) goto L4D_1;
                } else if (__cxa_guard_acquire(&sZeroVector3Guard) == 0) {
                    child->mVelocity = *&sZeroVector3;
                    childFlags2 = data->mChildFlags;
                    if ((s32)(childFlags2 & 4) == 0) goto L4D_1;
                } else {
                    sZeroVector3.x = 0.0f;
                    sZeroVector3.y = 0.0f;
                    sZeroVector3.z = 0.0f;
                    child->mVelocity = *&sZeroVector3;
                    childFlags2 = data->mChildFlags;
                    if ((s32)(childFlags2 & 4) == 0) goto L4D_1;
                }
            } else {
                f32 childVelocityInheritance = data->mChildVelocityInheritance;
                child->mVelocity.x = parent->mDirection.x * childVelocityInheritance;
                child->mVelocity.y = parent->mDirection.y * childVelocityInheritance;
                child->mVelocity.z = parent->mDirection.z * childVelocityInheritance;
                childFlags2 = data->mChildFlags;
                if ((s32)(childFlags2 & 4) == 0) goto L4D_1;
            }
            childAlpha = parent->mAlpha * parent->mFade;
            goto L4E;
        L4D_1:;
            childAlpha = data->mChildAlpha;
        L4E:;
            if ((s32)(childFlags2 & 8) == 0) {
                f32 x5 = data->mChildScale.x;
                y = data->mChildScale.y;
                f32 childRandomScale = data->mChildRandomScale;
                randomState = &emitter->mVelocityRandomIndex;
                s32 random = emitter->mRandom;
                emitter->mRandom = random * 0x41C64E6D + 0x3039;
                f32 scaleRatio = 1.0f - childRandomScale * ((f32)(u32)random * 2.3283064e-10f);
                child->mScale.x = x5 * scaleRatio;
                child->mScale.y = y * scaleRatio;
            } else {
                s32 random2 = emitter->mRandom;
                f32 childRandomScale2 = data->mChildRandomScale;
                f32 childScaleInheritance = data->mChildScaleInheritance;
                emitter->mRandom = random2 * 0x41C64E6D + 0x3039;
                randomState = &emitter->mVelocityRandomIndex;
                f32 scaleRatio2 = 1.0f - childRandomScale2 * ((f32)(u32)random2 * 2.3283064e-10f);
                child->mScale.x = parent->mScale.x * childScaleInheritance * (parent->mScaleFactor * scaleRatio2) * emitter->mParticleScale.x;
                child->mScale.y = parent->mScale.y * childScaleInheritance * (parent->mScaleFactor * scaleRatio2) * emitter->mParticleScale.y;
            }
            if ((s32)(data->mChildFlags & 16) == 0) {
                s32 v3 = field<s32>(randomState, 0x4);
                f32 x8 = data->mChildRotation.x;
                f32 x9 = data->mChildRandomRotation.x;
                f32 y2 = data->mChildRotation.y;
                f32 y3 = data->mChildRandomRotation.y;
                z = data->mChildRotation.z;
                f32 z2 = data->mChildRandomRotation.z;
                field<s32>(randomState, 0x4) = v3 * 0x41C64E6D + 0x3039;
                child->mRotation.x = x8 + x9 * ((f32)(u32)v3 * 2.3283064e-10f);
                s32 v4 = field<s32>(randomState, 0x4);
                field<s32>(randomState, 0x4) = v4 * 0x41C64E6D + 0x3039;
                child->mRotation.y = y2 + y3 * ((f32)(u32)v4 * 2.3283064e-10f);
                s32 v5 = field<s32>(randomState, 0x4);
                field<s32>(randomState, 0x4) = v5 * 0x41C64E6D + 0x3039;
                child->mRotation.z = z + z2 * ((f32)(u32)v5 * 2.3283064e-10f);
                if ((s32)(data->mChildFlags & 2) != 0) goto LCA;
            } else {
                s32 childRotationType = data->mChildRotationType;
                if (childRotationType == 1) {
                    child->mRotation.x = parent->mRotation.x;
                    child->mRotation.y = 0.0f;
                } else {
                    if (childRotationType != 2) {
                        if (childRotationType != 3) {
                            child->mRotation = parent->mRotation;
                            if ((s32)(data->mChildFlags & 2) == 0) goto LD6;
                            goto LCA;
                        }
                        child->mRotation.x = 0.0f;
                        child->mRotation.y = 0.0f;
                        child->mRotation.z = parent->mRotation.z;
                        if ((s32)(data->mChildFlags & 2) == 0) goto LD6;
                        goto LCA;
                    }
                    child->mRotation.x = 0.0f;
                    child->mRotation.y = parent->mRotation.y;
                }
                child->mRotation.z = 0.0f;
                if ((s32)(data->mChildFlags & 2) != 0) goto LCA;
            }
        LD6:;
            child->mColor = data->mChildColor;
            field<f32>(child, 0xBC) = 1.0f;
            goto LDB;
        LCA:;
            copy<4>(&child->mColor, &parent->mColor);
        LDB:;
            if ((s32)(data->mChildFlags & 0x8000) == 0) {
                child->mSubColor = data->mChildSubColor;
                field<f32>(child, 0xCC) = 1.0f;
            } else {
                copy<4>(&child->mSubColor, &parent->mSubColor);
            }
            s32 random3 = emitter->mRandom;
            f32 x10 = data->mChildAngularVelocity.x;
            f32 x11 = data->mChildRandomAngularVelocity.x;
            u32 childFlags3 = data->mChildFlags;
            f32 y4 = data->mChildAngularVelocity.y;
            f32 y5 = data->mChildRandomAngularVelocity.y;
            f32 z3 = data->mChildAngularVelocity.z;
            f32 z4 = data->mChildRandomAngularVelocity.z;
            emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
            child->mAngularVelocity.x = x10 + x11 * ((f32)(u32)random3 * 2.3283064e-10f);
            s32 random4 = emitter->mRandom;
            emitter->mRandom = random4 * 0x41C64E6D + 0x3039;
            child->mAngularVelocity.y = y4 + y5 * ((f32)(u32)random4 * 2.3283064e-10f);
            s32 random5 = emitter->mRandom;
            emitter->mRandom = random5 * 0x41C64E6D + 0x3039;
            child->mAngularVelocity.z = z3 + z4 * ((f32)(u32)random5 * 2.3283064e-10f);
            bool hasRandomChildRotationSignX = data->mHasRandomChildRotationSignX;
            if ((s32)(childFlags3 & 16) == 0) {
                if (hasRandomChildRotationSignX) {
                    s32 random6 = emitter->mRandom;
                    emitter->mRandom = random6 * 0x41C64E6D + 0x3039;
                    if ((f32)(u32)random6 * 2.3283064e-10f > 0.5f) {
                        f32 x12 = -child->mAngularVelocity.x;
                        child->mRotation.x = -child->mRotation.x;
                        child->mAngularVelocity.x = x12;
                    }
                }
                if (data->mHasRandomChildRotationSignY) {
                    s32 random7 = emitter->mRandom;
                    emitter->mRandom = random7 * 0x41C64E6D + 0x3039;
                    if ((f32)(u32)random7 * 2.3283064e-10f > 0.5f) {
                        f32 x13 = -child->mAngularVelocity.y;
                        child->mRotation.y = -child->mRotation.y;
                        child->mAngularVelocity.y = x13;
                    }
                }
                if (data->mHasRandomChildRotationSignZ) {
                    s32 random8 = emitter->mRandom;
                    emitter->mRandom = random8 * 0x41C64E6D + 0x3039;
                    if ((f32)(u32)random8 * 2.3283064e-10f > 0.5f) {
                        f32 x14 = -child->mAngularVelocity.z;
                        child->mRotation.z = -child->mRotation.z;
                        child->mAngularVelocity.z = x14;
                    }
                }
            } else {
                if (hasRandomChildRotationSignX) {
                    s32 random9 = emitter->mRandom;
                    emitter->mRandom = random9 * 0x41C64E6D + 0x3039;
                    if ((f32)(u32)random9 * 2.3283064e-10f > 0.5f) child->mAngularVelocity.x = -child->mAngularVelocity.x;
                }
                if (data->mHasRandomChildRotationSignY) {
                    s32 random10 = emitter->mRandom;
                    emitter->mRandom = random10 * 0x41C64E6D + 0x3039;
                    if ((f32)(u32)random10 * 2.3283064e-10f > 0.5f) child->mAngularVelocity.y = -child->mAngularVelocity.y;
                }
                if (data->mHasRandomChildRotationSignZ) {
                    s32 random11 = emitter->mRandom;
                    emitter->mRandom = random11 * 0x41C64E6D + 0x3039;
                    if ((f32)(u32)random11 * 2.3283064e-10f > 0.5f) child->mAngularVelocity.z = -child->mAngularVelocity.z;
                }
            }
            s32 childFadeInFrames = data->mChildFadeInFrames;
            child->mTextureScroll.x = 0.0f;
            child->mTextureScroll.y = 0.0f;
            child->mTextureRotation = 0.0f;
            child->mTextureScale.x = 1.0f;
            child->mTextureScale.y = 1.0f;
            if (childFadeInFrames == 0) {
                child->mAlphaAnim->mStartVelocity = 0.0f;
                child->mAlpha = childAlpha;
            } else {
                f32 childStartAlpha = data->mChildStartAlpha;
                child->mAlphaAnim->mStartVelocity = (childAlpha - childStartAlpha) / (f32)childFadeInFrames;
                child->mAlpha = childStartAlpha;
            }
            f32 x15 = 0.0f;
            f32 fadeFrames = (f32)(child->mLife - data->mChildFadeOutStartFrame);
            if (fadeFrames != 0.0f) x15 = 1.0f / fadeFrames;
            s32 childScaleStartFrame = data->mChildScaleStartFrame;
            f32 scaleRate = 0.0f;
            child->mAlphaAnim->mEndVelocity = (data->mChildEndAlpha - childAlpha) * x15;
            f32 scaleFrames = (f32)(child->mLife - childScaleStartFrame);
            if (scaleFrames != scaleRate) scaleRate = 1.0f / scaleFrames;
            f32 scaleStepY = (data->mChildEndScale.y - 1.0f) * scaleRate;
            child->mScaleAnim->mStartVelocity.x = child->mScale.x * ((data->mChildEndScale.x - 1.0f) * scaleRate);
            child->mScaleAnim->mStartVelocity.y = child->mScale.y * scaleStepY;
            child->mFade = 1.0f;
            child->mScaleFactor = 1.0f;
            u16 childRandomPatternNum = data->mChildRandomPatternNum;
            if (childRandomPatternNum <= 1) {
                child->mTextureOffset.x = 0.0f;
                child->mTextureOffset.y = 0.0f;
            } else {
                s32 random12 = emitter->mRandom;
                s32 pattern = random12 * (childRandomPatternNum >> 0x1F) + (childRandomPatternNum * 0 + (s32)(((s64)((u64)(u32)random12 * (u32)childRandomPatternNum)) >> 32));
                emitter->mRandom = random12 * 0x41C64E6D + 0x3039;
                u8 childPatternColumns = data->mChildPatternColumns;
                f32 offsetY = data->mChildPatternSize.y * (f32)(pattern / childPatternColumns);
                child->mTextureOffset.x = data->mChildPatternSize.x * (f32)(pattern % childPatternColumns);
                child->mTextureOffset.y = offsetY;
            }
            sead::Vector3f* sRandomNormals2 = sRandomNormals;
            u16 positionRandomIndex = emitter->mPositionRandomIndex;
            emitter->mPositionRandomIndex = positionRandomIndex + 1;
            sead::Vector3f* randomNormal = &sRandomNormals2[(positionRandomIndex & ~0xFE00)];
            sead::Vector3f* sRandomVectors2 = sRandomVectors;
            u16 velocityRandomIndex = emitter->mVelocityRandomIndex;
            f32 normalX = randomNormal->x;
            f32 normalY = randomNormal->y;
            f32 normalZ = randomNormal->z;
            emitter->mVelocityRandomIndex = velocityRandomIndex + 1;
            f32 childOutwardSpeed = data->mChildOutwardSpeed;
            f32 childRandomOffset = data->mChildRandomOffset;
            sead::Vector3f* randomVector = &sRandomVectors2[(velocityRandomIndex & ~0xFE00)];
            f32 velocityY = normalY * childOutwardSpeed + randomVector->y * data->mChildRandomVelocity.y;
            f32 velocityZ = normalZ * childOutwardSpeed + randomVector->z * data->mChildRandomVelocity.z;
            f32 newVelocityX = normalX * childOutwardSpeed + randomVector->x * data->mChildRandomVelocity.x + child->mVelocity.x;
            child->mVelocity.x = newVelocityX;
            f32 newVelocityY = velocityY + child->mVelocity.y;
            child->mVelocity.y = newVelocityY;
            f32 newVelocityZ = velocityZ + child->mVelocity.z;
            child->mVelocity.z = newVelocityZ;
            child->mDirection.x = newVelocityX;
            child->mDirection.y = newVelocityY;
            child->mDirection.z = newVelocityZ;
            child->mPosition.x = parent->mPosition.x + normalX * childRandomOffset - newVelocityX;
            child->mPosition.y = parent->mPosition.y + normalY * childRandomOffset - newVelocityY;
            child->mPosition.z = parent->mPosition.z + normalZ * childRandomOffset - newVelocityZ;
            child->mAge = 0;
            sead::Random* random13 = nw::eft::getRandom();
            u32 x27 = random13->mX;
            u32 childFlags4 = data->mChildFlags;
            random13->mX = random13->mY;
            s32 v7 = x27 ^ x27 << 0xB;
            random13->mY = random13->mZ;
            u32 w = random13->mW;
            random13->mZ = w;
            s32 newRandom = w ^ w >> 0x13 ^ (v7 ^ (u32)v7 >> 8);
            random13->mW = newRandom;
            child->mRandom = newRandom;
            if ((s32)(childFlags4 & 64) == 0) {
                if (emitter->mFollowType == 0) {
                    m = emitter->mMatrixRT.m[0][1];
                    f32 m2 = emitter->mMatrixRT.m[0][2];
                    f32 m3 = emitter->mMatrixRT.m[0][3];
                    f32 m4 = emitter->mMatrixRT.m[1][0];
                    f32 m5 = emitter->mMatrixRT.m[1][1];
                    f32 m6 = emitter->mMatrixRT.m[1][2];
                    f32 m7 = emitter->mMatrixRT.m[1][3];
                    child->mOwnMatrixRT.m[0][0] = emitter->mMatrixRT.m[0][0];
                    child->mOwnMatrixRT.m[0][1] = m;
                    child->mOwnMatrixRT.m[0][2] = m2;
                    child->mOwnMatrixRT.m[0][3] = m3;
                    child->mOwnMatrixRT.m[1][0] = m4;
                    child->mOwnMatrixRT.m[1][1] = m5;
                    child->mOwnMatrixRT.m[1][2] = m6;
                    child->mOwnMatrixRT.m[1][3] = m7;
                    copy<4>((void*)child->mOwnMatrixRT.m[2], (void*)emitter->mMatrixRT.m[2]);
                    f32 m8 = emitter->mMatrixSRT.m[0][1];
                    f32 m9 = emitter->mMatrixSRT.m[0][2];
                    f32 m10 = emitter->mMatrixSRT.m[0][3];
                    f32 m11 = emitter->mMatrixSRT.m[1][0];
                    f32 m12 = emitter->mMatrixSRT.m[1][1];
                    f32 m13 = emitter->mMatrixSRT.m[1][2];
                    f32 m14 = emitter->mMatrixSRT.m[1][3];
                    child->mOwnMatrixSRT.m[0][0] = emitter->mMatrixSRT.m[0][0];
                    child->mOwnMatrixSRT.m[0][1] = m8;
                    child->mOwnMatrixSRT.m[0][2] = m9;
                    child->mOwnMatrixSRT.m[0][3] = m10;
                    child->mOwnMatrixSRT.m[1][0] = m11;
                    child->mOwnMatrixSRT.m[1][1] = m12;
                    child->mOwnMatrixSRT.m[1][2] = m13;
                    child->mOwnMatrixSRT.m[1][3] = m14;
                    copy<4>((void*)child->mOwnMatrixSRT.m[2], (void*)emitter->mMatrixSRT.m[2]);
                    child->mMatrixRT = &emitter->mMatrixRT;
                    matrixSRT = &emitter->mMatrixSRT;
                } else {
                    f32 m15 = parent->mOwnMatrixRT.m[0][1];
                    f32 m16 = parent->mOwnMatrixRT.m[0][2];
                    f32 m17 = parent->mOwnMatrixRT.m[0][3];
                    f32 m18 = parent->mOwnMatrixRT.m[1][0];
                    f32 m19 = parent->mOwnMatrixRT.m[1][1];
                    f32 m20 = parent->mOwnMatrixRT.m[1][2];
                    f32 m21 = parent->mOwnMatrixRT.m[1][3];
                    child->mOwnMatrixRT.m[0][0] = parent->mOwnMatrixRT.m[0][0];
                    child->mOwnMatrixRT.m[0][1] = m15;
                    child->mOwnMatrixRT.m[0][2] = m16;
                    child->mOwnMatrixRT.m[0][3] = m17;
                    child->mOwnMatrixRT.m[1][0] = m18;
                    child->mOwnMatrixRT.m[1][1] = m19;
                    child->mOwnMatrixRT.m[1][2] = m20;
                    child->mOwnMatrixRT.m[1][3] = m21;
                    copy<4>((void*)child->mOwnMatrixRT.m[2], (void*)parent->mOwnMatrixRT.m[2]);
                    f32 m22 = parent->mOwnMatrixSRT.m[0][1];
                    f32 m23 = parent->mOwnMatrixSRT.m[0][2];
                    f32 m24 = parent->mOwnMatrixSRT.m[0][3];
                    f32 m25 = parent->mOwnMatrixSRT.m[1][0];
                    f32 m26 = parent->mOwnMatrixSRT.m[1][1];
                    f32 m27 = parent->mOwnMatrixSRT.m[1][2];
                    f32 m28 = parent->mOwnMatrixSRT.m[1][3];
                    child->mOwnMatrixSRT.m[0][0] = parent->mOwnMatrixSRT.m[0][0];
                    child->mOwnMatrixSRT.m[0][1] = m22;
                    child->mOwnMatrixSRT.m[0][2] = m23;
                    child->mOwnMatrixSRT.m[0][3] = m24;
                    child->mOwnMatrixSRT.m[1][0] = m25;
                    child->mOwnMatrixSRT.m[1][1] = m26;
                    child->mOwnMatrixSRT.m[1][2] = m27;
                    child->mOwnMatrixSRT.m[1][3] = m28;
                    copy<4>((void*)child->mOwnMatrixSRT.m[2], (void*)parent->mOwnMatrixSRT.m[2]);
                    child->mMatrixRT = &parent->mOwnMatrixRT;
                    matrixSRT = &parent->mOwnMatrixSRT;
                }
                child->mMatrixSRT = matrixSRT;
            } else {
                child->mMatrixRT = &emitter->mMatrixRT;
                child->mMatrixSRT = &emitter->mMatrixSRT;
            }
            s32 random14 = emitter->mRandom;
            emitter->mRandom = random14 * 0x41C64E6D + 0x3039;
            child->mRandom = random14;
            nw::eft::Particle* children = emitter->mChildren;
            if (!children) {
                emitter->mChildren = child;
                child->mNext = NULL;
            } else {
                children->mPrev = child;
                child->mNext = emitter->mChildren;
                emitter->mChildren = child;
            }
            child->mPrev = NULL;
            if (!emitter->mLastChild) emitter->mLastChild = child;
            emitter->mChildNum++;
        }
    }
}

void nw::eft::EmitterComplexCalc::calcParticlesUndrawn(nw::eft::EmitterInstance* emitter)
{
    s32* p;
    f32 m;
    f32 x;
    nw::eft::EmitterData* data = emitter->mData;
    emitter->mDrawnParticleNum = 0;
    nw::eft::Particle* current = emitter->mParticles;
    s32 isBackward = 0;
    if ((s32)(data->mFlags & 0x400) != 0) {
        current = emitter->mLastParticle;
        isBackward = 1;
    }
    if (current) {
        if (isBackward != 0) {
            do {
                if (current->mLife > current->mAge) {
                    nw::eft::calcParticle(emitter, current);
                    nw::eft::updateStripeAndChildren(emitter, current);
                    p = (s32*)(emitter->mDrawnParticleNum + 1);
                    emitter->mDrawnParticleNum = (s32)p;
                    current = current->mPrev;
                } else {
                    nw::eft::ParticleStripe* stripe = current->mStripe;
                    nw::eft::Particle* prev = current->mPrev;
                    if (stripe) {
                        nw::eft::EmitterData* data2 = current->mData;
                        s32 front = stripe->mFront;
                        s32 stripeData = (s32)((u8*)data2 + data2->mStripeOffset);
                        if (front != stripe->mRear) {
                            stripe->mFront = front + 1;
                            if (field<s32>(stripeData, 0x10) <= front + 1) stripe->mFront = 0;
                            stripe->mHistoryNum--;
                            nw::eft::EmitterInstance* emitter2 = current->mEmitter;
                            m = emitter2->mMatrixSRT.m[0][1];
                            f32 m2 = emitter2->mMatrixSRT.m[0][2];
                            f32 m3 = emitter2->mMatrixSRT.m[0][3];
                            f32 m4 = emitter2->mMatrixSRT.m[1][0];
                            f32 m5 = emitter2->mMatrixSRT.m[1][1];
                            f32 m6 = emitter2->mMatrixSRT.m[1][2];
                            f32 m7 = emitter2->mMatrixSRT.m[1][3];
                            p = &stripe->mCounter;
                            stripe->mEmitterMatrixSRT.m[0][0] = emitter2->mMatrixSRT.m[0][0];
                            stripe->mEmitterMatrixSRT.m[0][1] = m;
                            stripe->mEmitterMatrixSRT.m[0][2] = m2;
                            stripe->mEmitterMatrixSRT.m[0][3] = m3;
                            stripe->mEmitterMatrixSRT.m[1][0] = m4;
                            stripe->mEmitterMatrixSRT.m[1][1] = m5;
                            stripe->mEmitterMatrixSRT.m[1][2] = m6;
                            stripe->mEmitterMatrixSRT.m[1][3] = m7;
                            f32 m8 = emitter2->mMatrixSRT.m[2][1];
                            f32 m9 = emitter2->mMatrixSRT.m[2][2];
                            f32 m10 = emitter2->mMatrixSRT.m[2][3];
                            stripe->mEmitterMatrixSRT.m[2][0] = emitter2->mMatrixSRT.m[2][0];
                            stripe->mEmitterMatrixSRT.m[2][1] = m8;
                            stripe->mEmitterMatrixSRT.m[2][2] = m9;
                            stripe->mEmitterMatrixSRT.m[2][3] = m10;
                            current->mTextureScroll.x += data2->mTextureAnims[0].mScrollVelocity.x;
                            current->mTextureScroll.y += data2->mTextureAnims[0].mScrollVelocity.y;
                            current->mTextureScale.x += data2->mTextureAnims[0].mScaleVelocity.x;
                            current->mTextureScale.y += data2->mTextureAnims[0].mScaleVelocity.y;
                            current->mTextureRotation += data2->mTextureAnims[0].mRotationVelocity;
                            current->mSubTextureScroll.x += data2->mTextureAnims[1].mScrollVelocity.x;
                            current->mSubTextureScroll.y += data2->mTextureAnims[1].mScrollVelocity.y;
                            current->mSubTextureScale.x += data2->mTextureAnims[1].mScaleVelocity.x;
                            current->mSubTextureScale.y += data2->mTextureAnims[1].mScaleVelocity.y;
                            current->mSubTextureRotation += data2->mTextureAnims[1].mRotationVelocity;
                            (*p)++;
                            goto LC7;
                        }
                    }
                    nw::eft::removeParticle(current);
                LC7:;
                    current = prev;
                }
            } while (current);
            return;
        }
        do {
            if (current->mAge < current->mLife) {
                nw::eft::calcParticle(emitter, current);
                nw::eft::updateStripeAndChildren(emitter, current);
                isBackward = emitter->mDrawnParticleNum + 1;
                emitter->mDrawnParticleNum = isBackward;
                current = current->mNext;
            } else {
                nw::eft::ParticleStripe* stripe2 = current->mStripe;
                nw::eft::Particle* next = current->mNext;
                if (stripe2) {
                    nw::eft::EmitterData* data3 = current->mData;
                    s32 front2 = stripe2->mFront;
                    s32 v12 = (s32)((u8*)data3 + data3->mStripeOffset);
                    if (front2 != stripe2->mRear) {
                        stripe2->mFront = front2 + 1;
                        if (field<s32>(v12, 0x10) <= front2 + 1) stripe2->mFront = 0;
                        stripe2->mHistoryNum--;
                        nw::eft::EmitterInstance* emitter3 = current->mEmitter;
                        f32 m11 = emitter3->mMatrixSRT.m[0][1];
                        f32 m12 = emitter3->mMatrixSRT.m[0][2];
                        f32 m13 = emitter3->mMatrixSRT.m[0][3];
                        f32 m14 = emitter3->mMatrixSRT.m[1][0];
                        f32 m15 = emitter3->mMatrixSRT.m[1][1];
                        f32 m16 = emitter3->mMatrixSRT.m[1][2];
                        f32 m17 = emitter3->mMatrixSRT.m[1][3];
                        isBackward = (s32)&stripe2->mCounter;
                        stripe2->mEmitterMatrixSRT.m[0][0] = emitter3->mMatrixSRT.m[0][0];
                        stripe2->mEmitterMatrixSRT.m[0][1] = m11;
                        stripe2->mEmitterMatrixSRT.m[0][2] = m12;
                        stripe2->mEmitterMatrixSRT.m[0][3] = m13;
                        stripe2->mEmitterMatrixSRT.m[1][0] = m14;
                        stripe2->mEmitterMatrixSRT.m[1][1] = m15;
                        stripe2->mEmitterMatrixSRT.m[1][2] = m16;
                        stripe2->mEmitterMatrixSRT.m[1][3] = m17;
                        f32 m18 = emitter3->mMatrixSRT.m[2][1];
                        f32 m19 = emitter3->mMatrixSRT.m[2][2];
                        f32 m20 = emitter3->mMatrixSRT.m[2][3];
                        stripe2->mEmitterMatrixSRT.m[2][0] = emitter3->mMatrixSRT.m[2][0];
                        stripe2->mEmitterMatrixSRT.m[2][1] = m18;
                        stripe2->mEmitterMatrixSRT.m[2][2] = m19;
                        stripe2->mEmitterMatrixSRT.m[2][3] = m20;
                        current->mTextureScroll.x += data3->mTextureAnims[0].mScrollVelocity.x;
                        current->mTextureScroll.y += data3->mTextureAnims[0].mScrollVelocity.y;
                        current->mTextureScale.x += data3->mTextureAnims[0].mScaleVelocity.x;
                        current->mTextureScale.y += data3->mTextureAnims[0].mScaleVelocity.y;
                        current->mTextureRotation += data3->mTextureAnims[0].mRotationVelocity;
                        current->mSubTextureScroll.x += data3->mTextureAnims[1].mScrollVelocity.x;
                        current->mSubTextureScroll.y += data3->mTextureAnims[1].mScrollVelocity.y;
                        current->mSubTextureScale.x += data3->mTextureAnims[1].mScaleVelocity.x;
                        current->mSubTextureScale.y += data3->mTextureAnims[1].mScaleVelocity.y;
                        current->mSubTextureRotation += data3->mTextureAnims[1].mRotationVelocity;
                        field<s32>(isBackward, 0x0)++;
                        goto L64;
                    }
                }
                nw::eft::removeParticle(current);
            L64:;
                current = next;
            }
        } while (current);
    }
}

void nw::eft::EmitterComplexCalc::calcChildParticlesUndrawn(nw::eft::EmitterInstance* emitter)
{
    nw::eft::EmitterData* r6;
    nw::eft::EmitterData* data = emitter->mData;
    s32 v = data->mType;
    if (v == 1) r6 = data;
    s32 childNum = emitter->mChildNum;
    if (v != 1) r6 = NULL;
    emitter->mDrawnChildNum = 0;
    if (childNum != 0) {
        nw::eft::Particle* current = emitter->mChildren;
        while (current) {
            if (current->mLife > current->mAge) {
                if ((s32)(r6->mChildFlags & 64) != 0) {
                    f32 m = emitter->mMatrixSRT.m[0][1];
                    f32 m2 = emitter->mMatrixSRT.m[0][2];
                    f32 m3 = emitter->mMatrixSRT.m[0][3];
                    f32 m4 = emitter->mMatrixSRT.m[1][0];
                    f32 m5 = emitter->mMatrixSRT.m[1][1];
                    f32 m6 = emitter->mMatrixSRT.m[1][2];
                    f32 m7 = emitter->mMatrixSRT.m[1][3];
                    current->mOwnMatrixSRT.m[0][0] = emitter->mMatrixSRT.m[0][0];
                    current->mOwnMatrixSRT.m[0][1] = m;
                    current->mOwnMatrixSRT.m[0][2] = m2;
                    current->mOwnMatrixSRT.m[0][3] = m3;
                    current->mOwnMatrixSRT.m[1][0] = m4;
                    current->mOwnMatrixSRT.m[1][1] = m5;
                    current->mOwnMatrixSRT.m[1][2] = m6;
                    current->mOwnMatrixSRT.m[1][3] = m7;
                    copy<4>((void*)current->mOwnMatrixSRT.m[2], (void*)emitter->mMatrixSRT.m[2]);
                    f32 m8 = emitter->mMatrixRT.m[0][1];
                    f32 m9 = emitter->mMatrixRT.m[0][2];
                    f32 m10 = emitter->mMatrixRT.m[0][3];
                    f32 m11 = emitter->mMatrixRT.m[1][0];
                    f32 m12 = emitter->mMatrixRT.m[1][1];
                    f32 m13 = emitter->mMatrixRT.m[1][2];
                    f32 m14 = emitter->mMatrixRT.m[1][3];
                    current->mOwnMatrixRT.m[0][0] = emitter->mMatrixRT.m[0][0];
                    current->mOwnMatrixRT.m[0][1] = m8;
                    current->mOwnMatrixRT.m[0][2] = m9;
                    current->mOwnMatrixRT.m[0][3] = m10;
                    current->mOwnMatrixRT.m[1][0] = m11;
                    current->mOwnMatrixRT.m[1][1] = m12;
                    current->mOwnMatrixRT.m[1][2] = m13;
                    current->mOwnMatrixRT.m[1][3] = m14;
                    copy<4>((void*)current->mOwnMatrixRT.m[2], (void*)emitter->mMatrixRT.m[2]);
                }
                nw::eft::calcChildParticle(emitter, current);
                emitter->mDrawnChildNum++;
                current = current->mNext;
            } else {
                current->mData = NULL;
                nw::eft::Particle* next = current->mNext;
                if (emitter->mChildren != current) {
                    if (next) next->mPrev = current->mPrev;
                    current->mPrev->mNext = current->mNext;
                } else {
                    emitter->mChildren = next;
                    if (next) next->mPrev = NULL;
                }
                current = current->mNext;
                emitter->mChildNum--;
            }
        }
    }
}

// Like calcColorAnim, for a particle whose age already went up in this frame.
void nw::eft::calcColorAnimAfterStep(nw::eft::Particle* particle, s32 colorIndex)
{
    nw::eft::EmitterData* data = particle->mData;
    s32 life = particle->mLife;
    s32 period = life / data->mColorRepeatNums[colorIndex];
    s32 isColorStartRandom = data->mIsColorStartRandom[colorIndex];
    if (period == 0) period = life;
    s32 age = particle->mAge - 1;
    if (isColorStartRandom != 0) age = age + (particle->mRandom >> 6);
    s32 frame = age % period;
    s32 v4 = colorIndex * 3;
    s32 startB = (0x430 | 0x430 >> 7) + (v4 << 4);
    s32 v6 = (s32)(((s64)0x51EB851F * (data->mColorStartPercents[colorIndex] * period)) >> 32);
    s32 startR = (v4 << 4) + 0x430;
    s32 colors = (s32)((u8*)particle + colorIndex * 16);
    s32 startFrame = (v6 >> 5) - (v6 >> 0x1F);
    s32 startG = (0x430 | 0x430 >> 8) + (v4 << 4);
    if (frame < startFrame) {
        field<s32>(colors, 0xB0) = field<s32>(data, startR);
        field<s32>(colors, 0xB4) = field<s32>(particle->mData, startG);
        field<s32>(colors, 0xB8) = field<s32>(particle->mData, startB);
        return;
    }
    s32 v11 = 0x440 | 0x440 >> 4;
    s32 v12 = colorIndex * 3;
    s32 peakB = v11 + (v12 << 4) + 4;
    s32 v14 = (s32)(((s64)0x51EB851F * (data->mColorPeakPercents[colorIndex] * period)) >> 32);
    s32 peakG = v11 + (v12 << 4);
    s32 peakR = (v12 << 4) + 0x440;
    s32 peakFrame = (v14 >> 5) - (v14 >> 0x1F);
    if (frame < peakFrame) {
        f32 x5 = field<f32>(data, startR);
        f32 rate = (f32)(frame - startFrame) / (f32)(peakFrame - startFrame);
        f32 x7 = field<f32>(data, peakG) - field<f32>(data, startG);
        f32 x8 = field<f32>(data, peakB) - field<f32>(data, startB);
        field<f32>(colors, 0xB0) = x5 + (field<f32>(data, peakR) - x5) * rate;
        field<f32>(colors, 0xB4) = field<f32>(particle->mData, startG) + x7 * rate;
        field<f32>(colors, 0xB8) = field<f32>(particle->mData, startB) + x8 * rate;
        return;
    }
    s32 v18 = colorIndex * 3;
    s32 v19 = (s32)(((s64)0x51EB851F * (data->mColorEndPercents[colorIndex] * period)) >> 32);
    s32 endR = (v18 << 4) + 0x450;
    s32 endG = (0x450 | 0x51EB851F >> 0x1A) + (v18 << 4);
    s32 endB = (0x450 | 0x450 >> 7) + (v18 << 4);
    s32 endFrame = (v19 >> 5) - (v19 >> 0x1F);
    if (frame >= endFrame) {
        field<s32>(colors, 0xB0) = field<s32>(data, endR);
        field<s32>(colors, 0xB4) = field<s32>(particle->mData, endG);
        field<s32>(colors, 0xB8) = field<s32>(particle->mData, endB);
        return;
    }
    f32 x = field<f32>(data, peakR);
    f32 rate2 = (f32)(frame - peakFrame) / (f32)(endFrame - peakFrame);
    f32 x3 = field<f32>(data, endG) - field<f32>(data, peakG);
    f32 x4 = field<f32>(data, endB) - field<f32>(data, peakB);
    field<f32>(colors, 0xB0) = x + (field<f32>(data, endR) - x) * rate2;
    field<f32>(colors, 0xB4) = field<f32>(particle->mData, peakG) + x3 * rate2;
    field<f32>(colors, 0xB8) = field<f32>(particle->mData, peakB) + x4 * rate2;
}

void nw::eft::drawParticleWithMatrix(nw::eft::Particle* particle)
{
    nw::eft::writeEmitterMatrix(particle);
    nw::eft::addParticleToBatch();
}

// Counts a particle; 8 of them are drawn together.
void nw::eft::addParticleToBatch()
{
    s32 newBatchNum = sBatchNum + 1;
    sBatchNum = newBatchNum;
    if (newBatchNum == 8) {
        nw::eft::ParticleCommands* commands = sCommands;
        nw::eft::ParticleBuffers* buffers = sParticleBuffers;
        memcpy(commands, buffers->mBatchCommands.mCommands, buffers->mBatchCommands.mCommandNum << 2);
        sCommands = (nw::eft::ParticleCommands*)((u8*)commands + buffers->mBatchCommands.mCommandNum * 4);
        s32 sDrawnParticleNum2 = sDrawnParticleNum;
        s32 sBatchNum2 = sBatchNum;
        sBatchNum = 0;
        sDrawnParticleNum = sDrawnParticleNum2 + sBatchNum2;
    }
}

void nw::eft::writeEmitterMatrix(nw::eft::Particle* particle)
{
    sead::Matrix34f* matrixRT = particle->mMatrixRT;
    nw::eft::ParticleCommands* commands = sCommands;
    commands->mMatrix[0] = matrixRT->m[0][3];
    sead::Matrix34f* matrixRT2 = particle->mMatrixRT;
    commands->mMatrix[1] = matrixRT->m[0][2];
    commands->mMatrix[2] = matrixRT->m[0][1];
    sead::Matrix34f* matrixRT3 = particle->mMatrixRT;
    commands->mMatrix[3] = matrixRT->m[0][0];
    sead::Matrix34f* matrixRT4 = particle->mMatrixRT;
    commands->mMatrix[4] = matrixRT->m[1][3];
    commands->mMatrix[5] = matrixRT->m[1][2];
    commands->mMatrix[6] = matrixRT->m[1][1];
    commands->mMatrix[7] = matrixRT->m[1][0];
    commands->mMatrix[8] = matrixRT2->m[2][3];
    commands->mMatrix[9] = matrixRT2->m[2][2];
    commands->mMatrix[10] = matrixRT3->m[2][1];
    commands->mMatrix[11] = matrixRT4->m[2][0];
    commands->unkAC = 0;
    sCommands = (nw::eft::ParticleCommands*)((u8*)commands + 0xB0);
}

// Sets one of the particle's two colors from an animation of three colors.
void nw::eft::calcColorAnim(nw::eft::Particle* particle, s32 colorIndex)
{
    f32 blue;
    nw::eft::EmitterData* data = particle->mData;
    s32 life = particle->mLife;
    s32 period = life / data->mColorRepeatNums[colorIndex];
    s32 isColorStartRandom = data->mIsColorStartRandom[colorIndex];
    if (period == 0) period = life;
    s32 age = particle->mAge;
    if (isColorStartRandom != 0) age = age + (particle->mRandom >> 6);
    s32 frame = age % period;
    s32 v3 = colorIndex * 3;
    s32 startB = (0x430 | 0x430 >> 7) + (v3 << 4);
    s32 v5 = (s32)(((s64)0x51EB851F * (data->mColorStartPercents[colorIndex] * period)) >> 32);
    s32 startR = (v3 << 4) + 0x430;
    s32 colors = (s32)((u8*)particle + colorIndex * 16);
    s32 startFrame = (v5 >> 5) - (v5 >> 0x1F);
    s32 startG = (0x430 | 0x430 >> 8) + (v3 << 4);
    if (frame < startFrame) {
        field<s32>(colors, 0xB0) = field<s32>(data, startR);
        field<s32>(colors, 0xB4) = field<s32>(particle->mData, startG);
        field<s32>(colors, 0xB8) = field<s32>(particle->mData, startB);
        return;
    }
    s32 v10 = 0x440 | 0x440 >> 4;
    s32 v11 = colorIndex * 3;
    s32 peakB = v10 + (v11 << 4) + 4;
    s32 v13 = (s32)(((s64)0x51EB851F * (data->mColorPeakPercents[colorIndex] * period)) >> 32);
    s32 peakG = v10 + (v11 << 4);
    s32 peakR = (v11 << 4) + 0x440;
    s32 peakFrame = (v13 >> 5) - (v13 >> 0x1F);
    if (frame >= peakFrame) {
        s32 v17 = colorIndex * 3;
        s32 v18 = (s32)(((s64)0x51EB851F * (data->mColorEndPercents[colorIndex] * period)) >> 32);
        s32 endR = (v17 << 4) + 0x450;
        s32 endG = (0x450 | 0x51EB851F >> 0x1A) + (v17 << 4);
        s32 endB = (0x450 | 0x450 >> 7) + (v17 << 4);
        s32 endFrame = (v18 >> 5) - (v18 >> 0x1F);
        if (frame >= endFrame) {
            field<s32>(colors, 0xB0) = field<s32>(data, endR);
            field<s32>(colors, 0xB4) = field<s32>(particle->mData, endG);
            field<s32>(colors, 0xB8) = field<s32>(particle->mData, endB);
            return;
        }
        f32 x = field<f32>(data, peakR);
        f32 x2 = (f32)(frame - peakFrame) / (f32)(endFrame - peakFrame);
        f32 x3 = field<f32>(data, endG) - field<f32>(data, peakG);
        f32 x4 = field<f32>(data, endB) - field<f32>(data, peakB);
        field<f32>(colors, 0xB0) = x + (field<f32>(data, endR) - x) * x2;
        field<f32>(colors, 0xB4) = field<f32>(particle->mData, peakG) + x3 * x2;
        blue = field<f32>(particle->mData, peakB) + x4 * x2;
    } else {
        f32 x6 = field<f32>(data, startR);
        f32 rate = (f32)(frame - startFrame) / (f32)(peakFrame - startFrame);
        f32 x8 = field<f32>(data, peakG) - field<f32>(data, startG);
        f32 x9 = field<f32>(data, peakB) - field<f32>(data, startB);
        field<f32>(colors, 0xB0) = x6 + (field<f32>(data, peakR) - x6) * rate;
        field<f32>(colors, 0xB4) = field<f32>(particle->mData, startG) + x8 * rate;
        blue = field<f32>(particle->mData, startB) + x9 * rate;
    }
    field<f32>(colors, 0xB8) = blue;
}

void nw::eft::writePrimitive(nw::eft::Particle* particle)
{
    sBatchNum = 0;
    nw::eft::ParticleCommands* out = sCommands;
    s32 isChild = sIsDrawingChildren;
    nw::eft::EmitterCommands* emitterCommands = &particle->mEmitter->mCommands;
    if (out) {
        u32* commands = emitterCommands->mCommands[isChild];
        s32 commandSize = emitterCommands->mCommandSizes[isChild];
        if (commandSize != 0 && commands) {
            memcpy(out, commands, commandSize << 2);
            out = (nw::eft::ParticleCommands*)((u8*)out + commandSize * 4);
        }
    }
    sCommands = out;
    sDrawnParticleNum++;
}

u32* nw::eft::ShaderProgram::writeCommands(u32* commands)
{
    u32* out = commands;
    u32* commands2 = mCommands;
    if (commands2) {
        s32 commandNum = mCommandNum;
        if (commandNum != 0) {
            memcpy(out, commands2, commandNum << 2);
            out = &out[mCommandNum];
        }
    }
    return out;
}

void nw::eft::System::freeStripe(nw::eft::ParticleStripe* stripe)
{
    s32 groupId = stripe->mGroupId;
    stripe->mData = NULL;
    s32 group = (s32)((u8*)this + groupId * 4);
    nw::eft::ParticleStripe* next = stripe->mNext;
    if ((u32)field<s32>(group, 0x340) != (u32)(s32)stripe) {
        if (next) next->mPrev = stripe->mPrev;
        stripe->mPrev->mNext = stripe->mNext;
        return;
    }
    field<s32>(group, 0x340) = (s32)next;
    if (next) next->mPrev = NULL;
}

EffectParticleType nw::eft::EmitterComplexCalc::getParticleType()
{
    return cEffectParticleType_Complex;
}
