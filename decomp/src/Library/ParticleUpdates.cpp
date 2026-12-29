#include "Library/ParticleUpdates.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/EmitterSimpleCalc.hpp"
#include "Library/FileBase.hpp"
#include "Library/LinearTextureFormat.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleGravity.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::eft::updateNoRotationNorColor(nw::eft::Particle* particle)
{

}

void nw::eft::updateColor(nw::eft::Particle* particle)
{
    nw::eft::calcColorAnimAfterStep(particle, 0);
}

void nw::eft::updateSubColor(nw::eft::Particle* particle)
{
    nw::eft::calcColorAnimAfterStep(particle, 1);
}

void nw::eft::updateRotation(nw::eft::Particle* particle)
{
    f32 x = particle->mRotation.y + particle->mAngularVelocity.y;
    f32 x2 = particle->mRotation.z + particle->mAngularVelocity.z;
    particle->mRotation.x += particle->mAngularVelocity.x;
    particle->mRotation.y = x;
    particle->mRotation.z = x2;
}

void nw::eft::updateTexturePattern(nw::eft::Particle* particle)
{
    s32 life;
    nw::eft::TextureAnim* textureAnim = &particle->mData->mTextureAnims[0];
    s16 frameInterval = textureAnim->mFrameInterval;
    s32 age = particle->mAge;
    s16 patternNum = particle->mData->mTextureAnims[0].mPatternNum;
    if (frameInterval == 0) {
        life = particle->mLife;
        age *= patternNum;
    } else {
        life = frameInterval;
    }
    s32 patternFrame = age / life;
    bool stopsAtEnd = textureAnim->mStopsAtEnd;
    if (!stopsAtEnd || (u32)patternNum > (u32)patternFrame) {
        if (frameInterval != 0 && !stopsAtEnd && textureAnim->mStartsRandomly) patternFrame += particle->mRandom;
        u8 columnNum = textureAnim->mColumnNum;
        u8 pattern = textureAnim->mPatterns[(u32)patternFrame % (u32)patternNum];
        f32 offsetY = textureAnim->mPatternSize.y * (f32)(s32)(pattern / columnNum);
        particle->mTextureOffset.x = textureAnim->mPatternSize.x * (f32)(s32)(pattern % columnNum);
        particle->mTextureOffset.y = offsetY;
    }
}

void nw::eft::updateNoTexture(nw::eft::Particle* particle)
{

}

void nw::eft::updateTextureScroll(nw::eft::Particle* particle)
{
    nw::eft::EmitterData* data = particle->mData;
    f32 x = particle->mTextureScroll.y + data->mTextureAnims[0].mScrollVelocity.y;
    f32 x2 = particle->mTextureScale.x + data->mTextureAnims[0].mScaleVelocity.x;
    f32 x3 = particle->mTextureScale.y + data->mTextureAnims[0].mScaleVelocity.y;
    f32 x4 = particle->mTextureRotation + data->mTextureAnims[0].mRotationVelocity;
    particle->mTextureScroll.x += data->mTextureAnims[0].mScrollVelocity.x;
    particle->mTextureScroll.y = x;
    particle->mTextureScale.x = x2;
    particle->mTextureScale.y = x3;
    particle->mTextureRotation = x4;
}

void nw::eft::updateNoVelocity(nw::eft::Particle* particle)
{

}

void nw::eft::updateTexturePatternAndScroll(nw::eft::Particle* particle)
{
    s32 life;
    nw::eft::EmitterData* data = particle->mData;
    s32 age = particle->mAge;
    s16 frameInterval = data->mTextureAnims[0].mFrameInterval;
    s16 patternNum = data->mTextureAnims[0].mPatternNum;
    if (frameInterval == 0) {
        life = particle->mLife;
        age *= patternNum;
    } else {
        life = frameInterval;
    }
    s32 patternFrame = age / life;
    bool stopsAtEnd = data->mTextureAnims[0].mStopsAtEnd;
    if (!stopsAtEnd || (u32)patternNum > (u32)patternFrame) {
        if (frameInterval != 0 && !stopsAtEnd && data->mTextureAnims[0].mStartsRandomly) patternFrame += particle->mRandom;
        u8 columnNum = data->mTextureAnims[0].mColumnNum;
        u8 pattern = data->mTextureAnims[0].mPatterns[(u32)patternFrame % (u32)patternNum];
        f32 offsetY = data->mTextureAnims[0].mPatternSize.y * (f32)(s32)(pattern / columnNum);
        particle->mTextureOffset.x = data->mTextureAnims[0].mPatternSize.x * (f32)(s32)(pattern % columnNum);
        particle->mTextureOffset.y = offsetY;
    }
    f32 x2 = particle->mTextureScroll.y + data->mTextureAnims[0].mScrollVelocity.y;
    f32 x3 = particle->mTextureScale.y + data->mTextureAnims[0].mScaleVelocity.y;
    f32 x4 = particle->mTextureRotation + data->mTextureAnims[0].mRotationVelocity;
    f32 x5 = particle->mTextureScale.x + data->mTextureAnims[0].mScaleVelocity.x;
    particle->mTextureScroll.x += data->mTextureAnims[0].mScrollVelocity.x;
    particle->mTextureRotation = x4;
    particle->mTextureScroll.y = x2;
    particle->mTextureScale.x = x5;
    particle->mTextureScale.y = x3;
}

void nw::eft::updateBothColors(nw::eft::Particle* particle)
{
    nw::eft::calcColorAnimAfterStep(particle, 0);
    nw::eft::calcColorAnimAfterStep(particle, 1);
}

void nw::eft::updateRotationAndColor(nw::eft::Particle* particle)
{
    f32 x = particle->mRotation.y + particle->mAngularVelocity.y;
    f32 x2 = particle->mRotation.z + particle->mAngularVelocity.z;
    particle->mRotation.x += particle->mAngularVelocity.x;
    particle->mRotation.y = x;
    particle->mRotation.z = x2;
    nw::eft::calcColorAnimAfterStep(particle, 0);
}

void nw::eft::updateRotationAndSubColor(nw::eft::Particle* particle)
{
    f32 x = particle->mRotation.y + particle->mAngularVelocity.y;
    f32 x2 = particle->mRotation.z + particle->mAngularVelocity.z;
    particle->mRotation.x += particle->mAngularVelocity.x;
    particle->mRotation.y = x;
    particle->mRotation.z = x2;
    nw::eft::calcColorAnimAfterStep(particle, 1);
}

void nw::eft::updateResistance(nw::eft::Particle* particle)
{
    f32 velocityResistance = particle->mData->mVelocityResistance;
    f32 x = particle->mVelocity.y * velocityResistance;
    f32 x2 = particle->mVelocity.z * velocityResistance;
    particle->mVelocity.x *= velocityResistance;
    particle->mVelocity.y = x;
    particle->mVelocity.z = x2;
}

void nw::eft::updateFollowedPosition(nw::eft::Particle* particle)
{
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    f32 m = emitter->mMatrixSRT.m[1][3];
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

void nw::eft::updateGravityAndResistance(nw::eft::Particle* particle)
{
    f32 velocityResistance = particle->mData->mVelocityResistance;
    f32 x = particle->mVelocity.y * velocityResistance;
    f32 x2 = particle->mVelocity.z * velocityResistance;
    particle->mVelocity.x *= velocityResistance;
    particle->mVelocity.y = x;
    particle->mVelocity.z = x2;
    nw::eft::addGravity(particle);
}

void nw::eft::updateGravityAndFollowedPosition(nw::eft::Particle* particle)
{
    nw::eft::addGravity(particle);
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    f32 m = emitter->mMatrixSRT.m[1][3];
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

void nw::eft::updateResistanceAndFollowedPosition(nw::eft::Particle* particle)
{
    f32 velocityResistance = particle->mData->mVelocityResistance;
    f32 x = particle->mVelocity.y * velocityResistance;
    f32 x2 = particle->mVelocity.z * velocityResistance;
    particle->mVelocity.x *= velocityResistance;
    particle->mVelocity.y = x;
    particle->mVelocity.z = x2;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    f32 m = emitter->mMatrixSRT.m[1][3];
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

void nw::eft::updateGravityResistanceAndFollowedPosition(nw::eft::Particle* particle)
{
    f32 x;
    nw::eft::addGravity(particle);
    f32 velocityResistance = particle->mData->mVelocityResistance;
    f32 x5 = particle->mVelocity.y * velocityResistance;
    f32 x6 = particle->mVelocity.z * velocityResistance;
    particle->mVelocity.x *= velocityResistance;
    particle->mVelocity.y = x5;
    particle->mVelocity.z = x6;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    f32 m = emitter->mMatrixSRT.m[1][3];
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

// Emits particles from the surface of a box: a random number picks the pair of sides, another one of the two.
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

nw::eft::Particle* nw::eft::emitBox(nw::eft::EmitterInstance* emitter)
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

        u32 side = nextRandom(emitter);
        bool isNegative = nextRandom(emitter) >= 0x7FFFFFFF;
        f32 x = sizeX * nextRandomRatio(emitter);
        f32 y = sizeY * nextRandomRatio(emitter);
        f32 z = sizeZ * nextRandomRatio(emitter);
        if (side < 0x55555555) {
            z = isNegative ? -sizeZ : sizeZ;
        } else if (side < 0xAAAAAAAA) {
            y = isNegative ? -sizeY : sizeY;
        } else {
            x = isNegative ? -sizeX : sizeX;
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

nw::eft::Particle* nw::eft::emitLine(nw::eft::EmitterInstance* emitter)
{
    f32 z;
    nw::eft::Particle* particle;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    f32 emission = emitter->mEmissionRate * emitter->mController->mEmissionRatio;
    s32 frame = emitter->mFrame;
    f32 x2 = emitter->mEmissionRest + emission;
    emitter->mEmissionRest = x2;
    if (frame == 0 && x2 < 1.0f && emission != 0.0f) emitter->mEmissionRest = 1.0f;
    f32 emissionRest = emitter->mEmissionRest;
    s32 emissionNum = !data->mEmitsByDistance ? toInt(emissionRest) : 1;
    emitter->mEmissionRest = emissionRest - (f32)emissionNum;
    if (emissionNum == 0) {
        particle = NULL;
    } else {
        nw::eft::Particle* firstParticle = NULL;
        f32 outwardSpeed = emitter->mOutwardSpeed * emitterSet->mOutwardSpeedRatio;
        s32 i = (s32)firstParticle;
        f32 lineLength = data->mVolumeSize.z * emitterSet->mVolumeScale.z * emitter->mVolumeScale.x;
        f32 centerOffset = data->mLineCenter * lineLength;
        if (emissionNum > 0) {
            do {
                nw::eft::EmitterCalc* calc = emitter->mCalc;
                EffectParticleType particleType = calc->getParticleType();
                nw::eft::Particle* newParticle = sEmitterCalcSystem->allocParticle(particleType);
                if (newParticle) {
                    if (!firstParticle) firstParticle = newParticle;
                    s32 random = emitter->mRandom;
                    f32 x6 = 0.0f;
                    f32 horizontalSpeed = data->mHorizontalSpeed;
                    newParticle->mData = data;
                    newParticle->mStripe = NULL;
                    newParticle->mVelocity.z = outwardSpeed;
                    newParticle->mPosition.x = x6;
                    newParticle->mPosition.y = x6;
                    newParticle->mVelocity.x = x6;
                    newParticle->mVelocity.y = x6;
                    emitter->mRandom = random * 0x41C64E6D + 0x3039;
                    newParticle->mPosition.z = (f32)(u32)random * 2.3283064e-10f * lineLength - (lineLength + centerOffset) * 0.5f;
                    if (horizontalSpeed != x6) {
                        f32 horizontalX = newParticle->mPosition.x;
                        f32 x8 = x6;
                        z = newParticle->mPosition.z;
                        if (horizontalX * horizontalX + x8 * x8 + z * z <= 1.1754944e-38f) {
                            s32 random2 = emitter->mRandom;
                            s32 random3 = random2 * 0x41C64E6D + 0x3039;
                            emitter->mRandom = random3 * 0x41C64E6D + 0x3039;
                            horizontalX = (f32)(u32)random2 * 2.3283064e-10f * 2.0f - 1.0f;
                            z = (f32)(u32)random3 * 2.3283064e-10f * 2.0f - 1.0f;
                        }
                        f32 directionY = x6;
                        f32 directionZ = x6;
                        f32 lengthSquared = horizontalX * horizontalX + x8 * x8 + z * z;
                        if (lengthSquared != x6) {
                            f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
                            x6 = horizontalX * inverseLength;
                            directionY = x8 * inverseLength;
                            directionZ = z * inverseLength;
                        }
                        f32 horizontalSpeed2 = data->mHorizontalSpeed;
                        newParticle->mVelocity.x = newParticle->mVelocity.x + x6 * horizontalSpeed2;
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
            } while (i < emissionNum);
        }
        emitter->mAnimFlags |= 8;
        particle = firstParticle;
    }
    return particle;
}

bool convertLinearTexture(LinearTextureFormat format, u32 width, u32 height, void* source, void* destination)
{
    s32 blockFormat[2];
    s32 isConverted;
    if (format != (LinearTextureFormat)-1 && source && destination && (nn::gd::convertLinearTexture(format, width, height, source, destination, (s32*)blockFormat) & (s32)0x80000000) == 0) {
        isConverted = 1;
    } else {
        isConverted = 0;
    }
    return isConverted;
}

LinearTextureFormat nw::eft::getLinearTextureFormat(s32 format)
{
    s32 linearFormat = -1;
    if (format == 1) {
        linearFormat = 0x65;
    } else if (format == 2) {
        linearFormat = 0x64;
    }
    return (LinearTextureFormat)linearFormat;
}
