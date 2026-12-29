#include "Actor/Npc/NpcHinox.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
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

extern sead::Vector3f* sSphereDivideTables[8];

nw::eft::Particle* nw::eft::EmitterCalc::emitCircleSameDivide(nw::eft::EmitterInstance* emitter)
{
    f32 directionX;
    s32 v3;
    s32 angleStep;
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
        s32 sweepStart = data->mSweepStart;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.y;
        if (data->mHasRandomSweepStart) {
            sweepStart = emitter->mRandom;
            emitter->mRandom = sweepStart * 0x41C64E6D + 0x3039;
        }
        if (particleNum <= 1) {
            v3 = 0;
        } else {
            s32 sweepAngle = data->mSweepAngle;
            if (sweepAngle != -1) {
                angleStep = (u32)sweepAngle / (u32)(particleNum - 1);
                goto L46;
            }
            v3 = (u32)sweepAngle / (u32)particleNum;
        }
        angleStep = v3;
    L46:;
        nw::eft::Particle* firstParticle = NULL;
        s32 i = (s32)firstParticle;
        if (particleNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    s32 v7 = sweepStart;
                    f32 volumeAngleRandom = data->mVolumeAngleRandom;
                    if (!firstParticle) firstParticle = newParticle;
                    newParticle->mStripe = NULL;
                    newParticle->mData = data;
                    f32 startAngle = (f32)v7 * 1.4629181e-9f;
                    if (volumeAngleRandom != 0.0f) {
                        s32 random = emitter->mRandom;
                        f32 volumeAngleRandom2 = data->mVolumeAngleRandom;
                        emitter->mRandom = random * 0x41C64E6D + 0x3039;
                        startAngle = startAngle + volumeAngleRandom2 * ((f32)(u32)random * 2.3283064e-10f - 0.5f) * 0.011111111f * 3.1415927f;
                    }
                    s32 angle = radToAngle(startAngle);
                    f32 x7 = 0.0f;
                    sweepStart += angleStep;
                    f32 x8 = data->mHorizontalSpeed;
                    nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)angle >> 0x18)];
                    f32 sinStep = sinCosSample->mSinStep;
                    f32 cos = sinCosSample->mCos;
                    f32 cosStep = sinCosSample->mCosStep;
                    f32 fraction = (f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f;
                    f32 sin = sinCosSample->mSin;
                    newParticle->mPosition.y = x7;
                    newParticle->mVelocity.y = x7;
                    f32 angleSin = sin + sinStep * fraction;
                    f32 angleCos = cos + cosStep * fraction;
                    f32 positionX = angleSin * radiusX;
                    newParticle->mPosition.x = positionX;
                    newParticle->mPosition.z = angleCos * radiusZ;
                    newParticle->mVelocity.x = angleSin * outwardSpeed;
                    newParticle->mVelocity.z = angleCos * outwardSpeed;
                    if (x8 != x7) {
                        f32 positionZ = angleCos * radiusZ;
                        if (positionX * positionX + x7 * x7 + positionZ * positionZ <= 1.1754944e-38f) {
                            s32 random2 = emitter->mRandom;
                            s32 nextRandom = random2 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                            positionX = (f32)(u32)random2 * 2.3283064e-10f * 2.0f - 1.0f;
                            positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 positionY = x7;
                        f32 x15 = positionZ;
                        f32 directionZ = x7;
                        f32 squaredLength = positionX * positionX + positionY * positionY + x15 * x15;
                        if (squaredLength == x7) {
                            directionX = x7;
                        } else {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                            directionX = positionX * inverseLength;
                            x7 = positionY * inverseLength;
                            directionZ = x15 * inverseLength;
                        }
                        f32 horizontalSpeed = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + directionX * horizontalSpeed;
                        newParticle->mVelocity.y = newParticle->mVelocity.y + x7 * horizontalSpeed;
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

nw::eft::Particle* nw::eft::EmitterCalc::emitSphereSameDivide(nw::eft::EmitterInstance* emitter)
{
    sead::Vector3f normal;
    sead::Matrix34f rotation;
    sead::Vector3f unrotatedNormal;
    bool hasVolumeLatitude;
    f32 quatW;
    f32 quatX;
    f32 quatZ;
    f32 quatY;
    f32 directionZ;
    f32 positionX;
    f32 x31;
    f32 directionX;
    f32 directionY;
    nw::eft::Particle* result;
    f32 z;
    nw::eft::EmitterCalc* calc;
    EffectParticleType particleType;
    nw::eft::Particle* newParticle;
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
        sead::Vector3f* nextNormal = sSphereDivideTables[data->mSphereTableIndex];
        nw::eft::Particle* firstParticle = NULL;
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        s32 i = (s32)firstParticle;
        f32 radiusX = data->mVolumeSize.x * emitterSet->mVolumeScale.x * emitter->mVolumeScale.x;
        f32 radiusY = data->mVolumeSize.y * emitterSet->mVolumeScale.y * emitter->mVolumeScale.y;
        f32 radiusZ = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.z;
        if (particleNum > 0) {
            do {
                normal.x = nextNormal->x;
                f32 normalY = nextNormal->y;
                normal.y = normalY;
                z = nextNormal->z;
                nextNormal = (sead::Vector3f*)((u8*)nextNormal + 0xC);
                normal.z = z;
                if (data->mHasVolumeLatitude) {
                    f32 volumeLatitude = data->mVolumeLatitude;
                    if (volumeLatitude <= 3.1414928f) {
                        s32 latitude = radToAngle(volumeLatitude);
                        nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)latitude >> 0x18)];
                        if (!(normalY > sinCosSample->mCos + sinCosSample->mCosStep * ((f32)(u32)(latitude & 0xFFFFFF) * 5.9604645e-8f))) goto L132;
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
                    f32 axisX = data->mVolumeLatitudeDirection.x;
                    f32 axisY = data->mVolumeLatitudeDirection.y;
                    f32 axisZ = data->mVolumeLatitudeDirection.z;
                    f32 cosPlusOne = 0.0f * axisX + 1.0f * axisY + 0.0f * axisZ + 1.0f;
                    if (cosPlusOne > 1.1920929e-7f) {
                        f32 x9 = __builtin_sqrtf(cosPlusOne * 2.0f);
                        f32 inverseTwiceHalfCos = 1.0f / x9;
                        quatW = x9 * 0.5f;
                        quatX = (1.0f * axisZ - 0.0f * axisY) * inverseTwiceHalfCos;
                        quatY = (0.0f * axisX - 0.0f * axisZ) * inverseTwiceHalfCos;
                        quatZ = (0.0f * axisY - 1.0f * axisX) * inverseTwiceHalfCos;
                    } else {
                        quatW = 0.0f;
                        quatX = 1.0f;
                        quatZ = 0.0f;
                        quatY = quatW;
                    }
                    rotation.m[0][3] = 0.0f;
                    rotation.m[1][3] = 0.0f;
                    rotation.m[2][3] = 0.0f;
                    f32 quatFactor = 2.0f / (quatX * quatX + quatY * quatY + quatZ * quatZ + quatW * quatW);
                    f32 quatYY = quatY * (quatY * quatFactor);
                    f32 quatZZ = quatZ * (quatZ * quatFactor);
                    f32 x18 = quatY * (quatZ * quatFactor);
                    f32 quatXX = quatX * (quatX * quatFactor);
                    f32 quatWY = quatW * (quatY * quatFactor);
                    f32 quatWX = quatW * (quatX * quatFactor);
                    f32 x22 = quatW * (quatZ * quatFactor);
                    f32 x23 = quatX * (quatY * quatFactor);
                    f32 x24 = quatX * (quatZ * quatFactor);
                    rotation.m[0][0] = 1.0f - (quatYY + quatZZ);
                    rotation.m[0][1] = x23 - x22;
                    rotation.m[0][2] = x24 + quatWY;
                    rotation.m[1][0] = x23 + x22;
                    rotation.m[1][1] = 1.0f - (quatXX + quatZZ);
                    rotation.m[1][2] = x18 - quatWX;
                    rotation.m[2][0] = x24 - quatWY;
                    rotation.m[2][1] = x18 + quatWX;
                    rotation.m[2][2] = 1.0f - (quatXX + quatYY);
                    f32 y3 = normal.y;
                    f32 z3 = normal.z;
                    unrotatedNormal.x = normal.x;
                    unrotatedNormal.y = y3;
                    unrotatedNormal.z = z3;
                    nn::math::VEC3Transform(&normal, &rotation, &unrotatedNormal);
                }
                directionZ = 0.0f;
                positionX = normal.x * radiusX;
                x31 = data->mHorizontalSpeed;
                newParticle->mPosition.x = positionX;
                newParticle->mPosition.y = normal.y * radiusY;
                newParticle->mPosition.z = normal.z * radiusZ;
                newParticle->mVelocity.x = normal.x * outwardSpeed;
                newParticle->mVelocity.y = normal.y * outwardSpeed;
                newParticle->mVelocity.z = normal.z * outwardSpeed;
                if (x31 != directionZ) {
                    f32 positionZ = newParticle->mPosition.z;
                    if (positionX * positionX + directionZ * directionZ + positionZ * positionZ <= 1.1754944e-38f) {
                        s32 random = emitter->mRandom;
                        s32 nextRandom = random * 0x41C64E6D + 0x3039;
                        positionX = (f32)(u32)random * 2.3283064e-10f * 2.0f - 1.0f;
                        positionZ = (f32)(u32)nextRandom * 2.3283064e-10f * 2.0f - 1.0f;
                        emitter->mRandom = nextRandom * 0x41C64E6D + 0x3039;
                    }
                    f32 x32 = positionX;
                    f32 positionY = directionZ;
                    f32 squaredLength = positionX * positionX + positionY * positionY + positionZ * positionZ;
                    if (squaredLength == directionZ) {
                        directionX = directionZ;
                        directionY = directionZ;
                    } else {
                        f32 inverseLength = 1.0f / __builtin_sqrtf(squaredLength);
                        directionX = x32 * inverseLength;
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
            L132:;
                i++;
            } while (particleNum > i);
        }
        emitter->mAnimFlags |= 8;
        result = firstParticle;
    }
    return result;
}
