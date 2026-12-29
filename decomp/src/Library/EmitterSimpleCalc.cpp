#include "Library/EmitterSimpleCalc.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Effect/EmitterAnimKey.hpp"
#include "Library/Effect/ParticleRenderer.hpp"
#include "Library/Effect/SinCosSample.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterCommands.hpp"
#include "Library/EmitterCompactCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Math/Angle.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006B4D78[];
extern s32 sConstantColorIndex;

// Used while the emitter is hidden; updateAndDrawParticle does the same and writes the commands too.
void nw::eft::EmitterSimpleCalc::updateParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    s32 life;
    nw::eft::EmitterData* data = emitter->mData;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    f32 velocityY = particle->mVelocity.y;
    f32 velocityZ = particle->mVelocity.z;
    f32 velocityX = particle->mVelocity.x;
    if (emitter->mUpdatesDirection) {
        if (__builtin_fabsf(velocityX) > 0.0001f || __builtin_fabsf(velocityY) > 0.0001f || __builtin_fabsf(velocityZ) > 0.0001f) {
            f32 x2 = particle->mDirection.x;
            f32 y2 = particle->mDirection.y;
            f32 z2 = particle->mDirection.z;
            particle->mDirection.x = velocityX - x2 + x2;
            particle->mDirection.y = velocityY - y2 + y2;
            particle->mDirection.z = velocityZ - z2 + z2;
        }
        f32 x3 = particle->mDirection.x;
        f32 y3 = particle->mDirection.y;
        f32 z3 = particle->mDirection.z;
        particle->mWorldDirection.x = matrixSRT->m[0][0] * x3 + matrixSRT->m[0][1] * y3 + matrixSRT->m[0][2] * z3;
        particle->mWorldDirection.y = matrixSRT->m[1][0] * x3 + matrixSRT->m[1][1] * y3 + matrixSRT->m[1][2] * z3;
        particle->mWorldDirection.z = matrixSRT->m[2][0] * x3 + matrixSRT->m[2][1] * y3 + matrixSRT->m[2][2] * z3;
    }
    particle->mPosition.x += velocityX;
    particle->mPosition.y += velocityY;
    particle->mPosition.z += velocityZ;
    ((void (*)(s32))sVelocityUpdateFunctions[emitter->mVelocityUpdate])((s32)particle);
    ((void (*)(s32))sRotationColorUpdateFunctions[emitter->mRotationColorUpdate])((s32)particle);
    f32 rotationResistance = particle->mData->mRotationResistance;
    particle->mAngularVelocity.x *= rotationResistance;
    particle->mAngularVelocity.y *= rotationResistance;
    particle->mAngularVelocity.z *= rotationResistance;
    ((void (*)(s32))sTextureUpdateFunctions[emitter->mTextureUpdate])((s32)particle);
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
    s32 updateFlags = emitter->mUpdateFlags;
    if ((updateFlags & 0x10000) != 0) {
        if ((updateFlags & 0x4000) != 0) {
            s32 age3 = particle->mAge;
            s16 frameInterval = data->mTextureAnims[1].mFrameInterval;
            if (frameInterval == 0) {
                age3 *= data->mTextureAnims[1].mPatternNum;
                life = particle->mLife;
            } else {
                life = frameInterval;
            }
            s32 patternFrame = age3 / life;
            bool stopsAtEnd = data->mTextureAnims[1].mStopsAtEnd;
            if (!stopsAtEnd || (u32)data->mTextureAnims[1].mPatternNum > (u32)patternFrame) {
                if (frameInterval != 0 && !stopsAtEnd && data->mTextureAnims[1].mStartsRandomly) patternFrame += particle->mRandom;
                u8 columnNum = data->mTextureAnims[1].mColumnNum;
                u8 pattern = data->mTextureAnims[1].mPatterns[(u32)patternFrame % (u32)data->mTextureAnims[1].mPatternNum];
                particle->mSubTextureOffset.x = data->mTextureAnims[1].mPatternSize.x * (f32)(s32)(pattern % columnNum);
                particle->mSubTextureOffset.y = data->mTextureAnims[1].mPatternSize.y * (f32)(s32)(pattern / columnNum);
            }
        }
        if ((emitter->mUpdateFlags & 0x800) != 0) {
            particle->mSubTextureScroll.x += data->mTextureAnims[1].mScrollVelocity.x;
            particle->mSubTextureScroll.y += data->mTextureAnims[1].mScrollVelocity.y;
            particle->mSubTextureScale.x += data->mTextureAnims[1].mScaleVelocity.x;
            particle->mSubTextureScale.y += data->mTextureAnims[1].mScaleVelocity.y;
            particle->mSubTextureRotation += data->mTextureAnims[1].mRotationVelocity;
        }
    }
    f32 positionY = particle->mPosition.y;
    f32 positionZ = particle->mPosition.z;
    f32 positionX = particle->mPosition.x;
    particle->mWorldPosition.x = matrixSRT->m[0][1] * positionY + matrixSRT->m[0][2] * positionZ + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * positionX);
    particle->mWorldPosition.y = matrixSRT->m[1][1] * positionY + matrixSRT->m[1][2] * positionZ + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * positionX);
    particle->mWorldPosition.z = matrixSRT->m[2][1] * positionY + matrixSRT->m[2][2] * positionZ + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * positionX);
    particle->mAge++;
}

void nw::eft::EmitterSimpleCalc::updateAndDrawParticle(nw::eft::Particle* particle)
{
    f32 m;
    f32 wrappedScrollX;
    f32 wrappedScrollY;
    f32 wrappedSubScrollX;
    f32 wrappedSubScrollY;
    f32 x52;
    s32 sBatchNum2 = sBatchNum;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    sCommands2->mFirstRegister = sBatchNum2 * 0xA + 1 | (s32)0x80000000;
    sCommands2->mIndexHeader = 0xF02C0;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    nw::eft::EmitterData* data = particle->mData;
    s32 v = emitter->mFollowType;
    sCommands2->mDataHeader = 0xF02C0 | 0xF02C0 >> 0x13 | (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000;
    if (v == 2) {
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
    if (emitter->mUpdatesDirection) {
        f32 velocityZ = particle->mVelocity.z;
        f32 velocityX = particle->mVelocity.x;
        f32 velocityY = particle->mVelocity.y;
        if (__builtin_fabsf(velocityX) > 0.0001f || __builtin_fabsf(velocityY) > 0.0001f || __builtin_fabsf(velocityZ) > 0.0001f) {
            f32 x2 = particle->mDirection.x;
            f32 y2 = particle->mDirection.y;
            f32 z2 = particle->mDirection.z;
            particle->mDirection.z = velocityZ - z2 + z2;
            particle->mDirection.x = velocityX - x2 + x2;
            particle->mDirection.y = velocityY - y2 + y2;
        }
        f32 x3 = particle->mDirection.x;
        f32 y3 = particle->mDirection.y;
        f32 z3 = particle->mDirection.z;
        f32 worldDirectionX = matrixSRT->m[0][0] * x3 + matrixSRT->m[0][1] * y3 + matrixSRT->m[0][2] * z3;
        f32 worldDirectionY = matrixSRT->m[1][0] * x3 + matrixSRT->m[1][1] * y3 + matrixSRT->m[1][2] * z3;
        f32 worldDirectionZ = matrixSRT->m[2][0] * x3 + matrixSRT->m[2][1] * y3 + matrixSRT->m[2][2] * z3;
        particle->mWorldDirection.z = worldDirectionZ;
        particle->mWorldDirection.x = worldDirectionX;
        particle->mWorldDirection.y = worldDirectionY;
        sCommands2->mDirectionZ = worldDirectionZ;
        sCommands2->mDirectionY = worldDirectionY;
        sCommands2->mDirectionX = worldDirectionX;
    }
    f32 positionY = particle->mPosition.y + particle->mVelocity.y;
    f32 positionX = particle->mPosition.x + particle->mVelocity.x;
    f32 positionZ = particle->mPosition.z + particle->mVelocity.z;
    f32 x10 = matrixSRT->m[0][3] + matrixSRT->m[0][0] * positionX;
    f32 x11 = matrixSRT->m[0][1] * positionY + matrixSRT->m[0][2] * positionZ;
    f32 x12 = matrixSRT->m[2][3] + matrixSRT->m[2][0] * positionX;
    f32 x13 = matrixSRT->m[2][1] * positionY + matrixSRT->m[2][2] * positionZ;
    f32 x14 = matrixSRT->m[1][3] + matrixSRT->m[1][0] * positionX;
    f32 x15 = matrixSRT->m[1][1] * positionY + matrixSRT->m[1][2] * positionZ;
    nw::eft::EmitterInstance* emitter2 = particle->mEmitter;
    particle->mPosition.z = positionZ;
    particle->mPosition.x = positionX;
    particle->mPosition.y = positionY;
    sCommands2->mPositionZ = x13 + x12;
    sCommands2->mPositionY = x15 + x14;
    sCommands2->mPositionX = x11 + x10;
    sCommands2->mDirectionW = 0;
    if (emitter2->mHasAlphaAnim) {
        nw::eft::AlphaAnim* alphaAnim = particle->mAlphaAnim;
        s32 age = particle->mAge;
        if (age > alphaAnim->mStartFrame) {
            if (age > alphaAnim->mEndFrame) particle->mAlpha += alphaAnim->mEndVelocity;
        } else {
            particle->mAlpha += alphaAnim->mStartVelocity;
        }
    }
    sCommands2->mAlpha = particle->mAlpha * particle->mFade;
    s32 sVertexColorIndex2 = sVertexColorIndex;
    if ((data->mUpdateFlags & sColorUpdateFlags[sVertexColorIndex2]) != 0) nw::eft::calcColorAnim(particle, sVertexColorIndex2);
    nw::eft::ParticleCommands* sCommands3 = sCommands;
    nw::eft::EmitterInstance* emitter3 = particle->mEmitter;
    s32 colorBase = (s32)((u8*)particle + sVertexColorIndex * 16);
    sCommands3->mColorB = field<f32>(colorBase, 0xB8);
    sCommands3->mColorG = field<f32>(colorBase, 0xB4);
    sCommands3->mColorR = field<f32>(colorBase, 0xB0);
    if (emitter3->mHasScaleAnim) {
        nw::eft::ScaleAnim* scaleAnim = particle->mScaleAnim;
        s32 age2 = particle->mAge;
        if (age2 > scaleAnim->mStartFrame) {
            if (age2 > scaleAnim->mEndFrame) {
                f32 x20 = particle->mScale.y + scaleAnim->mEndVelocity.y;
                particle->mScale.x += scaleAnim->mEndVelocity.x;
                particle->mScale.y = x20;
            }
        } else {
            f32 x21 = particle->mScale.y + scaleAnim->mStartVelocity.y;
            particle->mScale.x += scaleAnim->mStartVelocity.x;
            particle->mScale.y = x21;
        }
    }
    f32 speedScaleY = data->mSpeedScaleY;
    f32 scaleFactor = particle->mScaleFactor;
    f32 scaleY = particle->mScale.y * sParticleScale.y * scaleFactor;
    f32 scaleX = particle->mScale.x * sParticleScale.x * scaleFactor;
    if (speedScaleY > 0.0f) {
        f32 x24 = particle->mVelocity.x;
        f32 y4 = particle->mVelocity.y;
        f32 z4 = particle->mVelocity.z;
        f32 y5 = particle->mDirection.y;
        f32 z5 = particle->mDirection.z;
        f32 x25 = particle->mDirection.x;
        scaleY = scaleY + (__builtin_sqrtf(x24 * x24 + y4 * y4 + z4 * z4) + __builtin_sqrtf(x25 * x25 + y5 * y5 + z5 * z5)) * speedScaleY;
    }
    s32 v5 = data->mUpdateFlags & 0x2000;
    sCommands3->mScaleY = scaleY;
    sCommands3->mScaleX = scaleX;
    if (v5 != 0) nw::eft::calcTexturePattern(&particle->mTextureOffset.x, &particle->mTextureOffset.y, particle, &particle->mData->mTextureAnims[0]);
    if ((data->mUpdateFlags & 0x400) != 0) {
        f32 scrollX = particle->mTextureScroll.x + data->mTextureAnims[0].mScrollVelocity.x;
        particle->mTextureScroll.x = scrollX;
        if (scrollX > 1000.0f) {
            wrappedScrollX = scrollX - 1000.0f;
        } else {
            if (scrollX >= -1000.0f) goto L10A;
            wrappedScrollX = scrollX + 1000.0f;
        }
        particle->mTextureScroll.x = wrappedScrollX;
    L10A:;
        f32 scrollY = particle->mTextureScroll.y + data->mTextureAnims[0].mScrollVelocity.y;
        particle->mTextureScroll.y = scrollY;
        if (scrollY > 1000.0f) {
            wrappedScrollY = scrollY - 1000.0f;
        } else {
            if (scrollY >= -1000.0f) goto L117;
            wrappedScrollY = scrollY + 1000.0f;
        }
        particle->mTextureScroll.y = wrappedScrollY;
    L117:;
        nw::eft::EmitterData* data2 = particle->mData;
        f32 x34 = particle->mTextureScale.y + data2->mTextureAnims[0].mScaleVelocity.y;
        f32 x35 = particle->mTextureRotation + data2->mTextureAnims[0].mRotationVelocity;
        particle->mTextureScale.x += data2->mTextureAnims[0].mScaleVelocity.x;
        particle->mTextureScale.y = x34;
        particle->mTextureRotation = x35;
    }
    nw::eft::ParticleCommands* sCommands4 = sCommands;
    f32 y6 = particle->mTextureScale.y;
    f32 x36 = particle->mTextureScale.x;
    sCommands4->mTextureRotation = particle->mTextureRotation;
    sCommands4->mTextureScaleY = y6;
    sCommands4->mTextureScaleX = x36;
    sCommands4->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    sCommands4->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    if ((data->mUpdateFlags & 0x4000) != 0) nw::eft::calcTexturePattern(&particle->mSubTextureOffset.x, &particle->mSubTextureOffset.y, particle, &particle->mData->mTextureAnims[1]);
    if ((data->mUpdateFlags & 0x800) != 0) {
        f32 subScrollX = particle->mSubTextureScroll.x + data->mTextureAnims[1].mScrollVelocity.x;
        particle->mSubTextureScroll.x = subScrollX;
        if (subScrollX > 1000.0f) {
            wrappedSubScrollX = subScrollX - 1000.0f;
        } else {
            if (subScrollX >= -1000.0f) goto L14B;
            wrappedSubScrollX = subScrollX + 1000.0f;
        }
        particle->mSubTextureScroll.x = wrappedSubScrollX;
    L14B:;
        f32 subScrollY = particle->mSubTextureScroll.y + data->mTextureAnims[1].mScrollVelocity.y;
        particle->mSubTextureScroll.y = subScrollY;
        if (subScrollY > 1000.0f) {
            wrappedSubScrollY = subScrollY - 1000.0f;
        } else {
            if (subScrollY >= -1000.0f) goto L158;
            wrappedSubScrollY = subScrollY + 1000.0f;
        }
        particle->mSubTextureScroll.y = wrappedSubScrollY;
    L158:;
        f32 x45 = particle->mSubTextureScale.y + data->mTextureAnims[1].mScaleVelocity.y;
        f32 x46 = particle->mSubTextureScale.x + data->mTextureAnims[1].mScaleVelocity.x;
        particle->mSubTextureRotation += data->mTextureAnims[1].mRotationVelocity;
        particle->mSubTextureScale.x = x46;
        particle->mSubTextureScale.y = x45;
    }
    nw::eft::ParticleCommands* sCommands5 = sCommands;
    f32 y7 = particle->mSubTextureScale.y;
    f32 x47 = particle->mSubTextureScale.x;
    sCommands5->mSubTextureRotation = particle->mSubTextureRotation;
    sCommands5->mSubTextureScaleY = y7;
    sCommands5->mSubTextureScaleX = x47;
    sCommands5->mSubTextureOffsetY = particle->mSubTextureOffset.y - particle->mSubTextureScroll.y;
    sCommands5->mSubTextureOffsetX = particle->mSubTextureOffset.x + particle->mSubTextureScroll.x;
    f32 angularVelocityZ = particle->mAngularVelocity.z;
    f32 angularVelocityY = particle->mAngularVelocity.y;
    f32 angularVelocityX = particle->mAngularVelocity.x;
    nw::eft::EmitterData* data3 = particle->mData;
    f32 rotationZ = particle->mRotation.z + angularVelocityZ;
    f32 rotationY = particle->mRotation.y + angularVelocityY;
    f32 rotationX = particle->mRotation.x + angularVelocityX;
    f32 rotationResistance = data3->mRotationResistance;
    particle->mRotation.z = rotationZ;
    particle->mRotation.y = rotationY;
    particle->mRotation.x = rotationX;
    sCommands5->mRotationZ = rotationZ;
    sCommands5->mRotationY = rotationY;
    sCommands5->mRotationX = rotationX;
    bool isGravityInWorld = data3->mIsGravityInWorld;
    particle->mAngularVelocity.z = angularVelocityZ * rotationResistance;
    particle->mAngularVelocity.y = angularVelocityY * rotationResistance;
    particle->mAngularVelocity.x = angularVelocityX * rotationResistance;
    if (!isGravityInWorld) {
        x52 = particle->mVelocity.y + data3->mGravity.y;
        f32 x53 = particle->mVelocity.z + data3->mGravity.z;
        particle->mVelocity.x += data3->mGravity.x;
        particle->mVelocity.y = x52;
        particle->mVelocity.z = x53;
    } else {
        f32 y9 = data3->mGravity.y;
        sead::Matrix34f* matrixRT = particle->mMatrixRT;
        f32 z7 = data3->mGravity.z;
        f32 x54 = data3->mGravity.x;
        x52 = y9 * matrixRT->m[1][1] + z7 * matrixRT->m[2][1] + (particle->mVelocity.y + x54 * matrixRT->m[0][1]);
        f32 x55 = y9 * matrixRT->m[1][2] + z7 * matrixRT->m[2][2] + (particle->mVelocity.z + x54 * matrixRT->m[0][2]);
        particle->mVelocity.x = y9 * matrixRT->m[1][0] + z7 * matrixRT->m[2][0] + (particle->mVelocity.x + x54 * matrixRT->m[0][0]);
        particle->mVelocity.y = x52;
        particle->mVelocity.z = x55;
    }
    f32 velocityResistance = data3->mVelocityResistance;
    f32 z8 = particle->mVelocity.z;
    s32 v10 = particle->mAge + 1;
    particle->mVelocity.x *= velocityResistance;
    particle->mVelocity.y = x52 * velocityResistance;
    particle->mVelocity.z = z8 * velocityResistance;
    particle->mAge = v10;
}

// Returns which of sDrawParticleFunctions ends each particle, or -1 if nothing is drawn.
s32 nw::eft::ParticleRenderer::beginDraw(u32* commands, nw::eft::EmitterInstance* emitter, s32 isChild)
{
    s32 b78[15];
    f32 centerX;
    f32 centerY;
    f32 subPatternHeight;
    f32 patternWidth;
    f32 patternHeight;
    s32 red;
    s32 green;
    s32 blue;
    u32* stateStart;
    f32 x;
    s32 isHidden;
    f32 a;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    sCommands = (nw::eft::ParticleCommands*)commands;
    if (!emitterSet->mIsHidden) {
        s32 visibilityFlags = emitter->mController->mVisibilityFlags;
        if (visibilityFlags != 0 && (emitter->mData->mDrawsParent | isChild) != 0) {
            isHidden = 0;
            goto L15;
        }
    }
    isHidden = 1;
L15:;
    mIsHidden = isHidden;
    if (isHidden == 0) {
        mIsStripe = emitter->mCommands.mIsStripe;
        sBatchNum = 0;
        sIsDrawingChildren = isChild;
        if (isChild == 1) {
            stateStart = emitter->mShaderPrograms[1]->writeCommands(commands);
            sCommands = (nw::eft::ParticleCommands*)stateStart;
        } else {
            stateStart = emitter->mShaderPrograms[0]->writeCommands(commands);
            sCommands = (nw::eft::ParticleCommands*)stateStart;
        }
        u32* current = stateStart;
        if (current) {
            u32** p3 = &emitter->mCommands.mCommands[isChild];
            u32* stateCommands = p3[6];
            u32* stateCommandNum = p3[8];
            if (stateCommandNum && stateCommands) {
                memcpy(current, stateCommands, (s32)stateCommandNum << 2);
                current = &current[(s32)stateCommandNum];
            }
        }
        sCommands = (nw::eft::ParticleCommands*)current;
        void* drawCallback = emitter->mEmitterSet->mSystem->getDrawCallback(emitter);
        if (drawCallback) {
            b78[0] = (s32)emitter;
            b78[1] = (s32)sCommands;
            sCommands = (nw::eft::ParticleCommands*)((s32 (*)(s32))emitter->mEmitterSet->mSystem->getDrawCallback(emitter))((s32)b78);
        }
        f32 subPatternWidth = 0.0f;
        nw::eft::EmitterSet* emitterSet2 = emitter->mEmitterSet;
        f32 x18 = subPatternWidth;
        mHasPrimitive = emitter->mCommands.mHasPrimitive[isChild];
        f32 setRed = emitterSet2->mColor.x;
        f32 y = emitterSet2->mColor.y;
        f32 z = emitterSet2->mColor.z;
        f32 alpha = emitterSet2->mAlpha;
        f32 g = emitter->mColor.g;
        f32 b = emitter->mColor.b;
        (f32&)b78[4] = emitter->mColor.r;
        (f32&)b78[5] = g;
        (f32&)b78[6] = b;
        f32 x20 = 1.0f;
        f32 y2 = emitter->mSubColor.y;
        f32 z2 = emitter->mSubColor.z;
        (f32&)b78[7] = emitter->mSubColor.x;
        (f32&)b78[8] = y2;
        (f32&)b78[9] = z2;
        f32 x21 = emitter->mFade * emitter->mColor.a;
        if (isChild == 1) {
            nw::eft::EmitterData* data = emitter->mData;
            s32 childConstantColorIndex = emitter->mCommands.mChildConstantColorIndex;
            centerX = data->mChildRotationCenter.x;
            centerY = data->mChildRotationCenter.y;
            s32 v8 = childConstantColorIndex * 3;
            patternWidth = data->mChildPatternSize.x;
            patternHeight = data->mChildPatternSize.y;
            s32 v9 = (s32)&b78[v8 + 4];
            sVertexColorIndex = emitter->mCommands.mChildVertexColorIndex;
            sConstantColorIndex = childConstantColorIndex;
            f32 x24 = setRed * field<f32>(v9, 0x0);
            f32 x25 = y * field<f32>(v9, 0x4);
            f32 x26 = z * field<f32>(v9, 0x8);
            subPatternHeight = subPatternWidth;
            nw::eft::Particle* children = emitter->mChildren;
            if ((s32)(data->mChildFlags & 0x8000) == 0) {
                f32 x27 = data->mChildSubColor.x * x24;
                f32 x28 = data->mChildSubColor.y * x25;
                if (x27 > 1.0f) x27 = x20;
                if (x28 > 1.0f) x28 = x20;
                red = (u8)toUInt(x27 * 255.0f);
                f32 x29 = data->mChildSubColor.z * x26;
                green = (u8)toUInt(x28 * 255.0f);
                if (x29 > 1.0f) x29 = x20;
                blue = (u8)toUInt(x29 * 255.0f);
                if (x21 > 1.0f) goto LE1;
            } else if (!children) {
                s32 v13 = (s32)((u8*)data + v8 * 16 + 0x400);
                f32 x30 = field<f32>(v13, 0x30) * x24;
                f32 x31 = field<f32>(v13, 0x34) * x25;
                if (x30 > 1.0f) x30 = x20;
                if (x31 > 1.0f) x31 = x20;
                red = (u8)toUInt(x30 * 255.0f);
                f32 x32 = field<f32>(v13, 0x38) * x26;
                green = (u8)toUInt(x31 * 255.0f);
                if (x32 > 1.0f) x32 = x20;
                blue = (u8)toUInt(x32 * 255.0f);
                if (x21 > 1.0f) goto LE1;
            } else {
                s32 v14 = (s32)((u8*)children + childConstantColorIndex * 16);
                f32 x33 = field<f32>(v14, 0xB0) * x24;
                f32 x34 = field<f32>(v14, 0xB4) * x25;
                if (x33 > 1.0f) x33 = x20;
                if (x34 > 1.0f) x34 = x20;
                red = (u8)toUInt(x33 * 255.0f);
                f32 x35 = field<f32>(v14, 0xB8) * x26;
                green = (u8)toUInt(x34 * 255.0f);
                x21 = children->mAlpha * x21;
                if (x35 > 1.0f) x35 = x20;
                blue = (u8)toUInt(x35 * 255.0f);
                if (x21 > 1.0f) goto LE1;
            }
        } else {
            nw::eft::EmitterData* data2 = emitter->mData;
            s32 constantColorIndex = emitter->mCommands.mConstantColorIndex;
            nw::eft::Particle* particles = emitter->mParticles;
            subPatternWidth = data2->mTextureAnims[1].mPatternSize.x;
            subPatternHeight = data2->mTextureAnims[1].mPatternSize.y;
            patternWidth = data2->mTextureAnims[0].mPatternSize.x;
            patternHeight = data2->mTextureAnims[0].mPatternSize.y;
            x18 = field<f32>(data2, 0x334);
            centerX = data2->mRotationCenter.x;
            centerY = data2->mRotationCenter.y;
            s32 v15 = (s32)&b78[constantColorIndex * 3 + 4];
            (f32&)sVertexColorIndex = flt(emitter->mCommands.mVertexColorIndex);
            sConstantColorIndex = constantColorIndex;
            s32 v16 = (s32)((u8*)particles + constantColorIndex * 16);
            f32 x36 = y * field<f32>(v15, 0x4);
            f32 x37 = z * field<f32>(v15, 0x8);
            f32 x38 = field<f32>(v16, 0xB0) * (setRed * field<f32>(v15, 0x0));
            f32 x39 = field<f32>(v16, 0xB4);
            if (x38 > 1.0f) x38 = x20;
            f32 x40 = x39 * x36;
            s32 v17 = toUInt(x38 * 255.0f);
            f32 x41 = field<f32>(v16, 0xB8);
            if (x40 > 1.0f) x40 = x20;
            f32 x42 = x41 * x37;
            red = (u8)v17;
            s32 v18 = toUInt(x40 * 255.0f);
            if (x42 > 1.0f) x42 = x20;
            green = (u8)v18;
            x21 = particles->mAlpha * x21;
            blue = (u8)toUInt(x42 * 255.0f);
            if (x21 > 1.0f) goto LE1;
        }
        x20 = x21;
    LE1:;
        s32 alphaByte = (u8)toUInt(x20 * 255.0f);
        if (!mIsStripe || sIsDrawingChildren == 1) {
            nw::eft::ParticleCommands* sCommands2 = sCommands;
            f32 fade = emitter->mFade;
            a = emitter->mColor.a;
            sCommands2->mIndexHeader = 0xF02C0;
            sCommands2->mDataHeader = 0xBF02C1;
            sCommands2->mFirstRegister = (s32)(s32)0x80000052;
            s32 sVertexColorIndex2 = sVertexColorIndex;
            s32 v20 = (s32)&b78[sVertexColorIndex2 * 3 + 4];
            f32 x43 = setRed * field<f32>(v20, 0x0);
            f32 x44 = y * field<f32>(v20, 0x4);
            f32 x45 = z * field<f32>(v20, 0x8);
            sCommands2->mAlpha = fade * a * alpha;
            sCommands2->mColorR = x43;
            sCommands2->mSubTextureRotation = subPatternHeight;
            sCommands2->mTextureRotation = subPatternWidth;
            sCommands2->mScaleY = patternHeight;
            sCommands2->mScaleX = patternWidth;
            sCommands2->mColorB = x45;
            sCommands2->mColorG = x44;
            sCommands2->mTextureScaleY = 0.0f;
            sCommands2->mTextureScaleX = x18;
            sCommands2->mTextureOffsetY = centerY;
            sCommands2->mTextureOffsetX = centerX;
            sCommands2->mSubTextureScaleY = 0.0f;
            sCommands = (nw::eft::ParticleCommands*)&sCommands2->mSubTextureScaleX;
        }
        s32 v21 = (s32)((u8*)emitter + isChild + 0x200);
        s8 skipsMatrix = field<s8>(v21, 0x90);
        mSkipsMatrix = skipsMatrix;
        mUsesRotation = field<u8>(v21, 0x8C);
        mUsesDirection = field<u8>(v21, 0x8E);
        sParticleRegisterNum = skipsMatrix != 0 ? 7 : 0xA;
        b78[2] = isChild;
        b78[0] = blue;
        b78[1] = alphaByte;
        u32* p4 = emitter->mCommands.writeConstantColor((u32*)sCommands, red, green, b78[0], b78[1], b78[2]);
        nw::eft::EmitterSet* emitterSet3 = emitter->mEmitterSet;
        sCommands = (nw::eft::ParticleCommands*)p4;
        sDrawnParticleNum = mDrawnParticleNum;
        *&sParticleScale = emitterSet3->mParticleScale;
        copy<4>(&b78[10], (void*)data_006B4D78);
        s32 functionIndex = b78[(mUsesDirection | mUsesRotation << 1) + 10];
        bool hasPrimitive = mHasPrimitive;
        bool isStripe = mIsStripe;
        if ((u8)mSkipsMatrix == 0) functionIndex += 8;
        if (hasPrimitive) functionIndex += 4;
        if (isStripe && sIsDrawingChildren == 0) functionIndex = -1;
        if (hasPrimitive) {
            if (isChild == 0) {
                if (!emitter->mPrimitives[0]) return -1;
            } else if (!emitter->mPrimitives[1]) {
                return -1;
            }
        }
        return functionIndex;
    }
    return -1;
}

// Used while effects stand still: writes the commands again without moving the particle on.
void nw::eft::EmitterSimpleCalc::drawParticle(nw::eft::Particle* particle)
{
    f32 m;
    f32 y;
    f32 z;
    f32 x;
    nw::eft::ParticleCommands* sCommands2 = sCommands;
    s32 sBatchNum2 = sBatchNum;
    nw::eft::EmitterInstance* emitter = particle->mEmitter;
    sCommands2->mFirstRegister = sBatchNum2 * 0xA + 1 | (s32)0x80000000;
    sCommands2->mIndexHeader = 0xF02C0;
    sead::Matrix34f* matrixSRT = particle->mMatrixSRT;
    nw::eft::EmitterData* data = particle->mData;
    s32 followType = emitter->mFollowType;
    sCommands2->mDataHeader = 0xF02C0 | 0xF02C0 >> 0x13 | (sParticleRegisterNum << 0x16) + (s32)(s32)0xFFF00000;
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
    if (emitter->mUpdatesDirection) {
        y = particle->mWorldDirection.y;
        z = particle->mWorldDirection.z;
        sCommands2->mDirectionX = particle->mWorldDirection.x;
        sCommands2->mDirectionY = y;
        sCommands2->mDirectionZ = z;
    }
    f32 y2 = particle->mPosition.y;
    f32 z2 = particle->mPosition.z;
    x = particle->mPosition.x;
    f32 worldX = matrixSRT->m[0][1] * y2 + matrixSRT->m[0][2] * z2 + (matrixSRT->m[0][3] + matrixSRT->m[0][0] * x);
    f32 worldY = matrixSRT->m[1][1] * y2 + matrixSRT->m[1][2] * z2 + (matrixSRT->m[1][3] + matrixSRT->m[1][0] * x);
    sCommands2->mPositionZ = matrixSRT->m[2][1] * y2 + matrixSRT->m[2][2] * z2 + (matrixSRT->m[2][3] + matrixSRT->m[2][0] * x);
    sCommands2->mPositionY = worldY;
    sCommands2->mPositionX = worldX;
    sCommands2->mDirectionW = 0;
    sCommands2->mAlpha = particle->mAlpha * particle->mFade;
    f32 subTextureRotation = particle->mSubTextureRotation;
    f32 textureRotation = particle->mTextureRotation;
    f32 y3 = particle->mScale.y;
    s32 colorBase = (s32)((u8*)particle + sVertexColorIndex * 16);
    f32 x4 = particle->mScale.x;
    f32 scaleFactor = particle->mScaleFactor;
    sCommands2->mColorB = field<f32>(colorBase, 0xB8);
    sCommands2->mColorG = field<f32>(colorBase, 0xB4);
    sCommands2->mColorR = field<f32>(colorBase, 0xB0);
    sCommands2->mSubTextureRotation = subTextureRotation;
    sCommands2->mTextureRotation = textureRotation;
    f32 speedScaleY = data->mSpeedScaleY;
    f32 scaleY = y3 * sParticleScale.y * scaleFactor;
    f32 scaleX = x4 * sParticleScale.x * scaleFactor;
    if (speedScaleY > 0.0f) {
        f32 x7 = particle->mVelocity.x;
        f32 y4 = particle->mVelocity.y;
        f32 z3 = particle->mVelocity.z;
        f32 y5 = particle->mDirection.y;
        f32 z4 = particle->mDirection.z;
        f32 x8 = particle->mDirection.x;
        scaleY = scaleY + (__builtin_sqrtf(x7 * x7 + y4 * y4 + z3 * z3) + __builtin_sqrtf(x8 * x8 + y5 * y5 + z4 * z4)) * speedScaleY;
    }
    f32 x9 = particle->mTextureScale.x;
    f32 y6 = particle->mTextureScale.y;
    sCommands2->mScaleY = scaleY;
    sCommands2->mScaleX = scaleX;
    sCommands2->mTextureScaleX = x9;
    sCommands2->mTextureScaleY = y6;
    sCommands2->mTextureOffsetY = particle->mTextureOffset.y - particle->mTextureScroll.y;
    sCommands2->mTextureOffsetX = particle->mTextureOffset.x + particle->mTextureScroll.x;
    f32 y7 = particle->mSubTextureScale.y;
    sCommands2->mSubTextureScaleX = particle->mSubTextureScale.x;
    sCommands2->mSubTextureScaleY = y7;
    sCommands2->mSubTextureOffsetY = particle->mSubTextureOffset.y - particle->mSubTextureScroll.y;
    sCommands2->mSubTextureOffsetX = particle->mSubTextureOffset.x + particle->mSubTextureScroll.x;
    f32 z5 = particle->mRotation.z;
    f32 y8 = particle->mRotation.y;
    sCommands2->mRotationX = particle->mRotation.x;
    sCommands2->mRotationZ = z5;
    sCommands2->mRotationY = y8;
}

// A frame interval of 0 spreads the patterns over the particle's life.
void nw::eft::calcTexturePattern(f32* u, f32* v, nw::eft::Particle* particle, nw::eft::TextureAnim* anim)
{
    s32 life;
    s16 frameInterval = anim->mFrameInterval;
    s16 patternNum = anim->mPatternNum;
    s32 age = particle->mAge;
    if (frameInterval == 0) {
        life = particle->mLife;
        age *= patternNum;
    } else {
        life = frameInterval;
    }
    s32 patternFrame = age / life;
    bool stopsAtEnd = anim->mStopsAtEnd;
    if (!stopsAtEnd || (u32)patternNum > (u32)patternFrame) {
        if (frameInterval != 0 && !stopsAtEnd && anim->mStartsRandomly) patternFrame += particle->mRandom;
        u8 columnNum = anim->mColumnNum;
        u8 pattern = anim->mPatterns[(u32)patternFrame % (u32)patternNum];
        *u = anim->mPatternSize.x * (f32)(s32)(pattern % columnNum);
        *v = anim->mPatternSize.y * (f32)(s32)(pattern / columnNum);
    }
}

f32 nw::eft::EmitterAnimCurve::getValue(f32 frame)
{
    s32 keyNum = mKeyNum;
    if (keyNum != 1) {
        nw::eft::EmitterAnimKey* key = (nw::eft::EmitterAnimKey*)((u8*)this + keyNum * 8 + 0xC);
        if (mIsLoop == 0) {
            if (mKeys[0].mFrame >= frame) return mKeys[0].mValue;
            if (key->mFrame <= frame) return key->mValue;
        } else {
            frame = fmodF(frame, key->mFrame);
            key = &mKeys[0];
            if (frame <= mKeys[0].mFrame) return key->mValue;
        }
        s32 keyNum2 = mKeyNum;
        s32 i = -1;
        s32 j = 0;
        if (keyNum2 != 0) {
            while (!(mKeys[j].mFrame > frame)) {
                j++;
                i++;
                if ((u32)keyNum2 <= (u32)j) break;
            }
        }
        key = &mKeys[i];
        s32 nextKey = (s32)(keyNum2 != i + 1 ? (u8*)key + 0x8 : (u8*)key);
        f32 keyFrame = key->mFrame;
        f32 interval = field<f32>(nextKey, 0x0) - keyFrame;
        if (interval != 0.0f) {
            f32 rate = (frame - keyFrame) / interval;
            if (mInterpolation == 1) rate = rate * rate * (3.0f - rate * 2.0f);
            return key->mValue * (1.0f - rate) + field<f32>(nextKey, 0x4) * rate;
        }
        return key->mValue;
    }
    return mKeys[0].mValue;
}

u32* nw::eft::EmitterSimpleCalc::calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped)
{
    emitter->mDrawnParticleNum = 0;
    mRenderer.resetCounts();
    nw::eft::Particle* particles = emitter->mParticles;
    if (!particles) return commands;
    s32 drawFunctionIndex = mRenderer.beginDraw(commands, emitter, 0);
    if (isStopped == 0) {
        do {
            if (particles->mAge < particles->mLife) {
                if (drawFunctionIndex < 0) {
                    nw::eft::EmitterSimpleCalc::updateParticle(emitter, particles);
                } else {
                    nw::eft::EmitterSimpleCalc::updateAndDrawParticle(particles);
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
            nw::eft::EmitterSimpleCalc::drawParticle(particles);
            ((void (*)(s32))sDrawParticleFunctions[drawFunctionIndex])((s32)particles);
            emitter->mDrawnParticleNum++;
            particles = particles->mNext;
            if (!particles) break;
        }
    }
    return mRenderer.endDraw();
}

// Emits a particle for each mEmissionDistance that the emitter has moved since the last frame, spread over its way.
void nw::eft::EmitterCalc::emitByDistance(nw::eft::EmitterData* data, nw::eft::EmitterInstance* emitter)
{
    f32 x;
    if ((emitter->mAnimFlags & 16) == 0) {
        ((void (*)(s32))sEmitFunctions[data->mVolumeType])((s32)emitter);
        return;
    }
    f32 positionX = emitter->mMatrixRT.m[0][3];
    f32 positionY = emitter->mMatrixRT.m[1][3];
    f32 positionZ = emitter->mMatrixRT.m[2][3];
    f32 x5 = 0.0f;
    f32 prevX = emitter->mPrevPosition.x;
    f32 prevY = emitter->mPrevPosition.y;
    f32 prevZ = emitter->mPrevPosition.z;
    f32 movedDistance = __builtin_sqrtf((prevX - positionX) * (prevX - positionX) + (prevY - positionY) * (prevY - positionY) + (prevZ - positionZ) * (prevZ - positionZ));
    f32 leftDistance = emitter->mLeftDistance;
    if (data->mIgnoredMoveDistance > movedDistance) movedDistance = x5;
    if (movedDistance == x5) {
        movedDistance = data->mMinMoveDistance;
    } else {
        f32 limit = data->mMinMoveDistance;
        if (!(limit > movedDistance)) {
            limit = data->mMaxMoveDistance;
            if (!(limit < movedDistance)) goto L27;
        }
        movedDistance = limit;
    }
L27:;
    f32 emissionDistance = data->mEmissionDistance;
    f32 restDistance = leftDistance + movedDistance;
    s32 emissionNum = toInt(restDistance * (emissionDistance == x5 ? x5 : 1.0f / emissionDistance));
    if (movedDistance != x5) x5 = 1.0f / movedDistance;
    s32 i = 0;
    if (emissionNum > 0) {
        do {
            restDistance -= data->mEmissionDistance;
            f32 currentRate = 1.0f - restDistance * x5;
            f32 emitX = positionX * currentRate + prevX * (restDistance * x5);
            f32 emitY = positionY * currentRate + prevY * (restDistance * x5);
            f32 emitZ = positionZ * currentRate + prevZ * (restDistance * x5);
            emitter->mMatrixRT.m[0][3] = emitX;
            emitter->mMatrixRT.m[1][3] = emitY;
            emitter->mMatrixRT.m[2][3] = emitZ;
            emitter->mMatrixSRT.m[0][3] = emitX;
            emitter->mMatrixSRT.m[1][3] = emitY;
            emitter->mMatrixSRT.m[2][3] = emitZ;
            ((void (*)(s32))sEmitFunctions[data->mVolumeType])((s32)emitter);
            emitter->mMatrixRT.m[0][3] = positionX;
            emitter->mMatrixSRT.m[0][3] = positionX;
            emitter->mMatrixRT.m[1][3] = positionY;
            emitter->mMatrixSRT.m[1][3] = positionY;
            emitter->mMatrixRT.m[2][3] = positionZ;
            i++;
            emitter->mMatrixSRT.m[2][3] = positionZ;
        } while (emissionNum > i);
    }
    emitter->mLeftDistance = restDistance;
}

void nw::eft::EmitterSimpleCalc::calcParticlesUndrawn(nw::eft::EmitterInstance* emitter)
{
    s32 v = 0;
    emitter->mDrawnParticleNum = v;
    nw::eft::Particle* particles = emitter->mParticles;
    if ((s32)(emitter->mData->mFlags & 0x400) != 0) {
        particles = emitter->mLastParticle;
        v = 1;
    }
    if (particles) {
        if (v != 0) {
            do {
                if (particles->mLife > particles->mAge) {
                    nw::eft::EmitterSimpleCalc::updateParticle(emitter, particles);
                    emitter->mDrawnParticleNum++;
                    particles = particles->mPrev;
                } else {
                    nw::eft::Particle* prev = particles->mPrev;
                    nw::eft::removeParticle(particles);
                    particles = prev;
                }
            } while (particles);
            return;
        }
        do {
            if (particles->mAge < particles->mLife) {
                nw::eft::EmitterSimpleCalc::updateParticle(emitter, particles);
                v = emitter->mDrawnParticleNum + 1;
                emitter->mDrawnParticleNum = v;
                particles = particles->mNext;
            } else {
                nw::eft::Particle* next = particles->mNext;
                nw::eft::removeParticle(particles);
                particles = next;
            }
        } while (particles);
    }
}

void nw::eft::EmitterSimpleCalc::applyAnims(nw::eft::EmitterInstance* emitter)
{
    s32 i = 0;
    if (emitter->mAnimNum != 0) {
        do {
            s32 curveSlot = (s32)((u8*)emitter + i * 4);
            i++;
            field<f32>(emitter, field<s32>(field<s32>(curveSlot, 0x104), 0x8) * 4 + 0x168) = ((nw::eft::EmitterAnimCurve*)field<s32>(curveSlot, 0x104))->getValue((f32)emitter->mFrame);
        } while ((u32)emitter->mAnimNum > (u32)i);
    }
    if ((emitter->mAnimFlags & 4) != 0) {
        f32 scaleX = emitter->mScale.x;
        f32 angleX = emitter->mRotation.x * 683565248.0f;
        f32 y = emitter->mScale.y;
        f32 z = emitter->mScale.z;
        f32 y2 = emitter->mRotation.y;
        f32 z2 = emitter->mRotation.z;
        f32 x3 = emitter->mPosition.x;
        f32 y3 = emitter->mPosition.y;
        f32 z3 = emitter->mPosition.z;
        nw::eft::SinCosSample* sinCosSample = &sEffectSinCosTable[((u32)(s32)(s64)(angleX) >> 0x18)];
        f32 fractionX = (f32)(u32)((s32)(s64)(angleX) & 0xFFFFFF) * 5.9604645e-8f;
        f32 sinX = sinCosSample->mSin + sinCosSample->mSinStep * fractionX;
        f32 cosX = sinCosSample->mCos + sinCosSample->mCosStep * fractionX;
        s32 angleY = radToAngle(y2);
        nw::eft::SinCosSample* sinCosSample2 = &sEffectSinCosTable[((u32)angleY >> 0x18)];
        f32 fractionY = (f32)(u32)(angleY & 0xFFFFFF) * 5.9604645e-8f;
        f32 sinY = sinCosSample2->mSin + sinCosSample2->mSinStep * fractionY;
        f32 cosY = sinCosSample2->mCos + sinCosSample2->mCosStep * fractionY;
        s32 angleZ = radToAngle(z2);
        nw::eft::SinCosSample* sinCosSample3 = &sEffectSinCosTable[((u32)angleZ >> 0x18)];
        f32 fractionZ = (f32)(u32)(angleZ & 0xFFFFFF) * 5.9604645e-8f;
        f32 cosZ = sinCosSample3->mCos + sinCosSample3->mCosStep * fractionZ;
        f32 sinZ = sinCosSample3->mSin + sinCosSample3->mSinStep * fractionZ;
        emitter->mLocalMatrixSRT.m[0][0] = cosY * cosZ * scaleX;
        emitter->mLocalMatrixSRT.m[1][0] = cosY * sinZ * scaleX;
        emitter->mLocalMatrixSRT.m[2][0] = -(scaleX * sinY);
        emitter->mLocalMatrixSRT.m[0][1] = y * (sinX * sinY * cosZ - cosX * sinZ);
        emitter->mLocalMatrixSRT.m[1][1] = y * (cosX * cosZ + sinX * sinY * sinZ);
        emitter->mLocalMatrixSRT.m[2][1] = sinX * cosY * y;
        emitter->mLocalMatrixSRT.m[0][2] = (sinX * sinZ + cosX * cosZ * sinY) * z;
        emitter->mLocalMatrixSRT.m[1][2] = (sinY * (cosX * sinZ) - sinX * cosZ) * z;
        emitter->mLocalMatrixSRT.m[2][2] = cosX * cosY * z;
        emitter->mLocalMatrixSRT.m[0][3] = x3;
        emitter->mLocalMatrixSRT.m[1][3] = y3;
        emitter->mLocalMatrixSRT.m[2][3] = z3;
        nw::eft::SinCosSample* sinCosSample4 = &sEffectSinCosTable[((u32)(s32)(s64)(angleX) >> 0x18)];
        f32 x13 = (f32)(u32)((s32)(s64)(angleX) & 0xFFFFFF) * 5.9604645e-8f;
        f32 sinX2 = sinCosSample4->mSin + sinCosSample4->mSinStep * x13;
        f32 cosX2 = sinCosSample4->mCos + sinCosSample4->mCosStep * x13;
        s32 v4 = radToAngle(y2);
        nw::eft::SinCosSample* sinCosSample5 = &sEffectSinCosTable[((u32)v4 >> 0x18)];
        f32 x16 = (f32)(u32)(v4 & 0xFFFFFF) * 5.9604645e-8f;
        f32 sinY2 = sinCosSample5->mSin + sinCosSample5->mSinStep * x16;
        f32 cosY2 = sinCosSample5->mCos + sinCosSample5->mCosStep * x16;
        s32 v5 = radToAngle(z2);
        nw::eft::SinCosSample* sinCosSample6 = &sEffectSinCosTable[((u32)v5 >> 0x18)];
        f32 x19 = (f32)(u32)(v5 & 0xFFFFFF) * 5.9604645e-8f;
        f32 sinZ2 = sinCosSample6->mSin + sinCosSample6->mSinStep * x19;
        f32 cosZ2 = sinCosSample6->mCos + sinCosSample6->mCosStep * x19;
        emitter->mLocalMatrixRT.m[0][0] = cosY2 * cosZ2;
        emitter->mLocalMatrixRT.m[1][0] = cosY2 * sinZ2;
        emitter->mLocalMatrixRT.m[2][0] = -sinY2;
        emitter->mLocalMatrixRT.m[0][1] = sinX2 * sinY2 * cosZ2 - cosX2 * sinZ2;
        emitter->mLocalMatrixRT.m[1][1] = cosX2 * cosZ2 + sinX2 * sinY2 * sinZ2;
        emitter->mLocalMatrixRT.m[2][1] = sinX2 * cosY2;
        emitter->mLocalMatrixRT.m[0][2] = sinX2 * sinZ2 + cosX2 * cosZ2 * sinY2;
        emitter->mLocalMatrixRT.m[1][2] = sinY2 * (cosX2 * sinZ2) - sinX2 * cosZ2;
        emitter->mLocalMatrixRT.m[2][2] = cosX2 * cosY2;
        emitter->mLocalMatrixRT.m[0][3] = x3;
        emitter->mLocalMatrixRT.m[1][3] = y3;
        emitter->mLocalMatrixRT.m[2][3] = z3;
    }
}

void nw::eft::EmitterSimpleCalc::calcEmitter(nw::eft::EmitterInstance* emitter)
{
    s32 isEmitting;
    f32 m;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    nw::eft::EmitterData* data = emitter->mData;
    f32 fade = emitter->mFade;
    f32* p = &emitter->mData->mTextureAnims[1].mRandomScroll.y;
    f32 fadeSpeed = p[79];
    if (emitterSet->mIsFading == 0) {
        f32 newFade = fade + fadeSpeed;
        isEmitting = 1;
        emitter->mFade = newFade;
        if (newFade > 1.0f) newFade = 1.0f;
        emitter->mFade = newFade;
    } else {
        isEmitting = !data->mStopsEmittingInFade ? 1 : 0;
        emitter->mFade = fade - fadeSpeed;
        nw::eft::System* sEmitterCalcSystem2 = sEmitterCalcSystem;
        if (fade - fadeSpeed <= 0.0f || (p[79] <= 0.0f && data->mParticleLife == 0x7FFFFFFF)) {
            sEmitterCalcSystem2->killEmitter(emitter);
            return;
        }
    }
    if (emitter->mAnims != 0) applyAnims(emitter);
    nn::math::MTX34Mult(&emitter->mMatrixRT, &emitter->mEmitterSet->mMatrixRT, &emitter->mLocalMatrixRT);
    nn::math::MTX34Mult(&emitter->mMatrixSRT, &emitter->mEmitterSet->mMatrixSRT, &emitter->mLocalMatrixSRT);
    s32 frame = emitter->mFrame;
    if (frame == 0) {
        m = emitter->mMatrixRT.m[1][3];
        f32 m2 = emitter->mMatrixRT.m[2][3];
        emitter->mPrevPosition.x = emitter->mMatrixRT.m[0][3];
        emitter->mPrevPosition.y = m;
        emitter->mPrevPosition.z = m2;
    }
    s32 emissionFrame = frame - emitterSet->mStartFrame;
    if (data->mEmissionEndFrame <= emissionFrame || isEmitting == 0) {
        if (!emitter->mParticles && !emitter->mChildren) {
            sEmitterCalcSystem->killEmitter(emitter);
            return;
        }
    } else if (data->mEmissionStartFrame <= emissionFrame) {
        if (!data->mEmitsByDistance) {
            f32 x18 = (f32)emitter->mInterval;
            s32 emitsNow = 0;
            f32 intervalRatio = emitter->mController->mIntervalRatio;
            if ((emitter->mAnimFlags & 8) == 0) emitsNow = 1;
            s32 emissionInterval = toInt(x18 * intervalRatio);
            if (emissionInterval != 0) {
                s32 intervalTimer = emitter->mIntervalTimer;
                if (emissionInterval <= intervalTimer) {
                    emitter->mIntervalTimer = 0;
                } else {
                    emitter->mIntervalTimer = intervalTimer + 1;
                    if (emitsNow == 0) goto LAC;
                }
            }
            if (emitterSet->mEmissionPointNum > 0) {
                s32 i = 0;
                do {
                    nw::eft::Particle* particles = emitter->mParticles;
                    ((void (*)(s32))sEmitFunctions[data->mVolumeType])((s32)emitter);
                    nw::eft::Particle* particles2 = emitter->mParticles;
                    if (particles2 != particles) {
                        s32 v13 = i * 3;
                        do {
                            sead::Vector3f* emissionPoints = emitterSet->mEmissionPoints;
                            particles2->mPosition.x = field<f32>(emissionPoints, v13 * 4) + particles2->mPosition.x;
                            particles2->mPosition.y = field<f32>(emissionPoints, v13 * 4 + 0x4) + particles2->mPosition.y;
                            particles2->mPosition.z = field<f32>(emissionPoints, v13 * 4 + 0x8) + particles2->mPosition.z;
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
                nn::math::MTX34Mult(&emitter->mMatrixRT, &emitter->mEmitterSet->mMatrixRT, &emitter->mLocalMatrixRT);
                nn::math::MTX34Mult(&emitter->mMatrixSRT, &emitter->mEmitterSet->mMatrixSRT, &emitter->mLocalMatrixSRT);
            }
        LAC:;
            s32 random = emitter->mRandom;
            s32 randomInterval = data->mRandomInterval;
            emitter->mRandom = random * 0x41C64E6D + 0x3039;
            emitter->mInterval = random * (randomInterval >> 0x1F) + (randomInterval * 0 + (s32)(((s64)((u64)(u32)random * (u32)randomInterval)) >> 32)) + data->mInterval;
        } else {
            emitByDistance(data, emitter);
        }
    }
    emitter->mAnimFlags |= 16;
    f32 m3 = emitter->mMatrixRT.m[1][3];
    f32 m4 = emitter->mMatrixRT.m[2][3];
    emitter->mPrevPosition.x = emitter->mMatrixRT.m[0][3];
    emitter->mPrevPosition.y = m3;
    emitter->mPrevPosition.z = m4;
    emitter->mFrame++;
}

void nw::eft::System::killEmitter(nw::eft::EmitterInstance* emitter)
{
    nw::eft::Particle* particles = emitter->mParticles;
    while (particles) {
        particles = nw::eft::EmitterCalc::removeParticle(particles);
    }
    nw::eft::Particle* children = emitter->mChildren;
    while (children) {
        children = nw::eft::EmitterCalc::removeParticle(children);
    }
    emitter->mCommands.finalize();
    emitter->mCalc = NULL;
    nw::eft::EmitterSet* emitterSet = emitter->mEmitterSet;
    emitterSet->mEmitterNum--;
    emitter->mCreateId = -1;
    if (emitter->mEmitterSet->mEmitterNum == 0) mActiveEmitterSetNum--;
    mFreeEmitterNum++;
    s32 group = (s32)((u8*)this + emitter->mGroupId * 4);
    nw::eft::EmitterInstance* prev = emitter->mPrev;
    if ((u32)field<s32>(group, 0x20) != (u32)(s32)emitter) {
        if (prev) prev->mNext = emitter->mNext;
        emitter->mNext->mPrev = emitter->mPrev;
        return;
    }
    field<s32>(group, 0x20) = (s32)prev;
    if (prev) prev->mNext = NULL;
}

u32* nw::eft::EmitterCommands::writeConstantColor(u32* commands, s32 red, s32 green, s32 blue, s32 alpha, s32 index)
{
    u32* current = commands;
    s32 stageMask = field<s32>(this, index * 4 + 0x28);
    if ((stageMask & 1) != 0) {
        *current = -1;
        current[1] = 0xF00C3;
        current = &current[2];
    }
    if ((stageMask & 2) != 0) {
        *current = red | green << 8 | blue << 16 | alpha << 0x18;
        current[1] = 0xF00CB;
        current = &current[2];
    }
    if ((stageMask & 4) != 0) {
        *current = red | green << 8 | blue << 16 | alpha << 0x18;
        current[1] = 0xF00D3;
        current = &current[2];
    }
    if ((stageMask & 8) != 0) {
        *current = red | green << 8 | blue << 16 | alpha << 0x18;
        current[1] = 0xF00DB;
        current = &current[2];
    }
    if ((stageMask & 16) != 0) {
        *current = red | green << 8 | blue << 16 | alpha << 0x18;
        current[1] = 0xF00F3;
        current = &current[2];
    }
    if ((stageMask & 32) != 0) {
        *current = red | green << 8 | blue << 16 | alpha << 0x18;
        current[1] = 0xF00FB;
        current = &current[2];
    }
    return current;
}

EffectParticleType nw::eft::EmitterSimpleCalc::getParticleType()
{
    return cEffectParticleType_Simple;
}
