#include "Camera/CameraShakeWave.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraController.hpp"
#include "Camera/CameraShake.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/RequestedCamera.hpp"
#include "Camera/RequestedCameraParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Shows the target view at once.
void CameraBase::skipBlend()
{
    mPosition = mTargetView.mPosition;
    mAt = mTargetView.mAt;
    f32 x = mPosition.x - mAt.x;
    f32 x2 = mPosition.y - mAt.y;
    f32 x3 = mPosition.z - mAt.z;
    mDistance = __builtin_sqrtf(x * x + x2 * x2 + x3 * x3);
    mFovy = mTargetView.mFovy;
    mStereoParam = mTargetStereoParam;
}

// mBlendKind 0 comes closer to the target, which may still move, with a smooth rate; 1 goes evenly from the start view.
void CameraBase::calc(PlayerCameraInfo* player)
{
    s32 vectors[24];
    f32 atZ = mTargetView.mAt.z;
    f32 atX = mTargetView.mAt.x;
    f32 atY = mTargetView.mAt.y;
    f32 positionX = mTargetView.mPosition.x;
    f32 positionY = mTargetView.mPosition.y;
    f32 z2 = mTargetView.mPosition.z;
    ((sead::Vector3f*)((s32)vectors + 64))->setSub(mTargetView.mAt, mTargetView.mPosition);
    mStack->calc(&mTargetView, &mTargetStereoParam, player);
    ((sead::Vector3f*)((s32)vectors + 0x34))->setSub(mTargetView.mAt, mTargetView.mPosition);
    if (field<f32>(vectors, 0x34) != 0.0f || field<f32>(vectors, 0x3C) != 0.0f) {
        field<f32>(vectors, 0x38) = 0.0f;
        if (limitMinLength((sead::Vector3f*)((s32)vectors + 0x34), 0.2f)) {
            f32 x20 = mTargetView.mAt.z - field<f32>(vectors, 0x3C);
            mTargetView.mPosition.x = mTargetView.mAt.x - field<f32>(vectors, 0x34);
            mTargetView.mPosition.z = x20;
        }
    } else {
        f32 x15 = mTargetView.mAt.z - field<f32>(vectors, 0x48);
        mTargetView.mPosition.x = mTargetView.mAt.x - field<f32>(vectors, 0x40);
        mTargetView.mPosition.z = x15;
    }
    s32 holdFlags = mHoldFlags;
    if (holdFlags != 0) {
        if ((holdFlags & 1) != 0) {
            mTargetView.mPosition.x = positionX;
            mTargetView.mPosition.y = positionY;
            mTargetView.mPosition.z = z2;
        } else if ((holdFlags & 2) != 0) {
            mTargetView.mAt.z = atZ;
            mTargetView.mAt.x = atX;
            mTargetView.mAt.y = atY;
        }
    }
    if (mBlendsAfterFade && !sFaderMgr->isFading()) {
        if (mBlendFrames < 0) {
            mBlendFrames = 0xF;
            mBlendKind = 0;
            mBlendDuration = 0xF;
        }
        mBlendsAfterFade = false;
    }
    s32 blendFrames = mBlendFrames;
    if (blendFrames < 0) {
        skipBlend();
    } else {
        s32 blendKind = mBlendKind;
        f32 x25 = 1.0f;
        if (blendKind == 0) {
            s32 blendDuration = mBlendDuration;
            f32 x26 = x25 / (f32)(blendDuration + 1);
            f32 x27 = (f32)(blendDuration - blendFrames) * x26;
            f32 x28 = x27 * x27 - x27;
            f32 x29 = x27 * x27 - x28 * x27 * 2.0f;
            f32 x30 = 1024.0f - x29 * 1024.0f + x29 * 0.0f + (x28 * x27 - x28) * 0.0f + x28 * x27 * 0.0f;
            f32 x31 = (f32)(blendDuration - blendFrames + 1) * x26;
            f32 x32 = x31 * x31 - x31;
            f32 x33 = x31 * x31 - x32 * x31 * 2.0f;
            f32 x34 = 1024.0f - x33 * 1024.0f + x33 * 0.0f + (x32 * x31 - x32) * 0.0f + x32 * x31 * 0.0f;
            if (x30 > x34) {
                copy<3>((void*)((s32)vectors + 4), &mTargetView);
                f32 x35 = (x30 - x34) / x30;
                ((sead::Vector3f*)((s32)vectors + 0x28))->setSub(*(sead::Vector3f*)((s32)vectors + 4), mPosition);
                copy<3>((void*)((s32)vectors + 0x1C), (void*)((s32)vectors + 0x28));
                ((sead::Vector3f*)((s32)vectors + 0x28))->setMul(*(sead::Vector3f*)((s32)vectors + 0x1C), x35);
                copy<3>((void*)((s32)vectors + 16), (void*)((s32)vectors + 0x28));
                mPosition.setAdd(mPosition, *(sead::Vector3f*)((s32)vectors + 16));
                copy<3>((void*)((s32)vectors + 4), &mTargetView.mAt);
                ((sead::Vector3f*)((s32)vectors + 0x50))->setSub(*(sead::Vector3f*)((s32)vectors + 4), mAt);
                copy<3>((void*)((s32)vectors + 0x1C), (void*)((s32)vectors + 0x50));
                ((sead::Vector3f*)((s32)vectors + 0x28))->setMul(*(sead::Vector3f*)((s32)vectors + 0x1C), x35);
                copy<3>((void*)((s32)vectors + 16), (void*)((s32)vectors + 0x28));
                mAt.setAdd(mAt, *(sead::Vector3f*)((s32)vectors + 16));
                f32 x58 = mPosition.x - mAt.x;
                f32 x59 = mPosition.y - mAt.y;
                f32 x60 = mPosition.z - mAt.z;
                mDistance = __builtin_sqrtf(x58 * x58 + x59 * x59 + x60 * x60);
                f32 fovy = mFovy;
                mFovy = fovy + (mTargetView.mFovy - fovy) * x35;
                f32 levelDistance = mStereoParam.mLevelDistance;
                mStereoParam.mLevelDistance = levelDistance + (mTargetStereoParam.mLevelDistance - levelDistance) * x35;
                f32 factor = mStereoParam.mFactor;
                mStereoParam.mFactor = factor + (mTargetStereoParam.mFactor - factor) * x35;
            }
        } else if (blendKind == 1) {
            s32 blendDuration2 = mBlendDuration;
            if (blendDuration2 != 0) x25 -= (f32)blendFrames / (f32)blendDuration2;
            f32 x61 = mStartView.mAt.x;
            f32 y3 = mStartView.mAt.y;
            f32 z3 = mStartView.mAt.z;
            f32 x62 = x61 + (mTargetView.mAt.x - x61) * x25;
            f32 x63 = y3 + (mTargetView.mAt.y - y3) * x25;
            f32 x64 = z3 + (mTargetView.mAt.z - z3) * x25;
            mAt.x = x62;
            mAt.y = x63;
            mAt.z = x64;
            f32 x65 = mStartView.mPosition.x;
            f32 y4 = mStartView.mPosition.y;
            f32 z4 = mStartView.mPosition.z;
            f32 x66 = x65 + (mTargetView.mPosition.x - x65) * x25;
            f32 x67 = y4 + (mTargetView.mPosition.y - y4) * x25;
            f32 x68 = z4 + (mTargetView.mPosition.z - z4) * x25;
            mPosition.x = x66;
            mPosition.y = x67;
            mPosition.z = x68;
            mDistance = __builtin_sqrtf((x66 - x62) * (x66 - x62) + (x67 - x63) * (x67 - x63) + (x68 - x64) * (x68 - x64));
            f32 fovy2 = mStartView.mFovy;
            mFovy = fovy2 + (mTargetView.mFovy - fovy2) * x25;
            f32 levelDistance2 = mStartStereoParam.mLevelDistance;
            mStereoParam.mLevelDistance = levelDistance2 + (mTargetStereoParam.mLevelDistance - levelDistance2) * x25;
            f32 factor2 = mStartStereoParam.mFactor;
            mStereoParam.mFactor = factor2 + (mTargetStereoParam.mFactor - factor2) * x25;
        }
        mBlendFrames--;
    }
    ((sead::Vector3f*)vectors)->setSub(mPosition, mAt);
    mAngleY = getAngle(field<f32>(vectors, 0x0), field<f32>(vectors, 0x8));
    f32 x73 = field<f32>(vectors, 0x0);
    f32 x74 = field<f32>(vectors, 0x8);
    mAngleX = getAngle(field<f32>(vectors, 0x4), __builtin_sqrtf(x73 * x73 + x74 * x74));
    mShake->calc();
    CameraShake* shake = mShake;
    if (shake->mActiveWaves == 0) {
        mShakenPosition = mPosition;
        mShakenAt = mAt;
    } else {
        shake->getOffset((sead::Vector3f*)vectors);
        f32 x79 = field<f32>(vectors, 0x0);
        if (x79 != 0.0f) {
            sinCos((f32*)((s32)vectors + 0xC), (f32*)((s32)vectors + 16), mAngleY);
            field<f32>(vectors, 0x0) = x79 * field<f32>(vectors, 0x10);
            field<f32>(vectors, 0x8) = -(x79 * field<f32>(vectors, 0xC));
        }
        mShakenPosition.setAdd(mPosition, *(sead::Vector3f*)vectors);
        mShakenAt.setAdd(mAt, *(sead::Vector3f*)vectors);
    }
    mLookAtCamera.mPosition = mShakenPosition;
    mLookAtCamera.mAt = mShakenAt;
    f32 fovyRadians = mFovy * 0.017453292f;
    if (mProjection.mAngle != fovyRadians) mProjection.setFovy(fovyRadians);
    mLookAtCamera.doUpdateMatrix(&mLookAtCamera.mMatrix);
    StereoCameraParam* stereoParam = sWorldRenderer->getStereoParam();
    stereoParam->mLevelDistance = mStereoParam.mLevelDistance;
    stereoParam->mFactor = mStereoParam.mFactor;
    stereoParam->mIsReal = false;
}

CameraBase::CameraBase(f32 f0, f32 f1, f32 f2, f32 f3)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mProjection(f0, f1, f2, f3)
{
    f32 x;
    mDistance = 0.0f;
    mFovy = 0.0f;
    mBlendKind = 0;
    mBlendFrames = -1;
    mBlendDuration = 0;
    nn::math::MTX34Copy(&mLookAtCamera.mMatrix, &sIdentityMatrix);
    mLookAtCamera.mPosition.x = 0.0f;
    mLookAtCamera.mPosition.y = 0.0f;
    mLookAtCamera.mPosition.z = 10.0f;
    mLookAtCamera.mAt.x = 0.0f;
    mLookAtCamera.mAt.y = 0.0f;
    mLookAtCamera.mAt.z = 0.0f;
    mLookAtCamera.mUp.x = 0.0f;
    mLookAtCamera.mUp.y = 1.0f;
    mLookAtCamera.mUp.z = 0.0f;
    mShake = new CameraShake();
    mHoldFlags = 0;
    mStartStereoParam.mLevelDistance = 0.0f;
    mStartStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x194) = 0;
    mStereoParam.mLevelDistance = 0.0f;
    mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x1A0) = 0;
    mAngleX = 0;
    mAngleY = 0;
    mBlendsAfterFade = false;
    mStack = new CameraStack();
    mTargetStereoParam.mLevelDistance = 0.0f;
    mTargetStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x1D4) = 0;
    skipBlend();
    mShakenPosition = mPosition;
    mShakenAt = mAt;
    mLookAtCamera.mPosition = mShakenPosition;
    mLookAtCamera.mAt = mShakenAt;
}

StereoCameraParam* WorldRenderer::getStereoParam()
{
    return &mCameras[0]->mStereoParam;
}

void CameraStack::calc(CameraView* outView, StereoCameraParam* outStereoParam, PlayerCameraInfo* player)
{
    CameraController* top = mTop;
    if (top) {
        s32 blendFrames = mBlendFrames;
        if (blendFrames >= 0) {
            f32 x = (f32)blendFrames * 0.05f;
            top->mBlendAt = mBlendAt;
            if (x > 1.0f) x = 1.0f;
            top->mBlendRate = x;
            mBlendFrames--;
        }
        CameraController* top2 = mTop;
        top2->calc(outView, player);
        CameraController* top3 = mTop;
        RequestedCamera* requestedCamera = sead::DynamicCast<RequestedCamera>(top3);
        if (requestedCamera) *outStereoParam = requestedCamera->mParam.mStereoParam;
    }
}

void CameraShake::calc()
{
    for (s32 i = 0; i < 2; i++) {
        if (!mWaves[i].calc()) mActiveWaves &= ~lsl(1, i);
    }
}

bool CameraShakeWave::calc()
{
    f32 rate;
    s32 framesLeft;
    u16 duration;
    s32 isActive;
    s32 phase;
    f32* sineEntry;
    f32 fraction;
    f32 frequency;
    f32 value;
    u16 frames = mFrames;
    if (frames == 0) {
        isActive = 0;
    } else {
        u16 delay = mDelay;
        if (delay != 0) {
            s32 nextDelay = (delay - 1) * 0x10000;
            mDelay = (u32)nextDelay >> 16;
            if ((s32)((u32)nextDelay >> 16) != 0) {
                mValue = 0.0f;
                goto L44;
            }
        }
        rate = 0.0f;
        framesLeft = (u16)(frames - 1);
        mFrames = framesLeft;
        duration = mDuration;
        if (duration != 0) rate = (f32)(u32)framesLeft / (f32)(u32)duration;
        frequency = mFrequency;
        phase = toInt((f32)((duration - framesLeft) * sShakePhasePerFrame) * frequency);
        sineEntry = &sSinCosTable[((u32)phase >> 0x18) * 4];
        fraction = (f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f;
        if (!mIsCosine) {
            value = (*sineEntry + sineEntry[1] * fraction) * rate * mAmplitude;
            mValue = value;
        } else {
            value = (sineEntry[2] + sineEntry[3] * fraction - 1.0f) * rate * mAmplitude;
            mValue = value;
        }
        if (frequency < 0.0f) mValue = -value;
    L44:;
        isActive = 1;
    }
    return isActive;
}

// Makes a vector that isn't zero at least as long as asked for.
bool limitMinLength(sead::Vector3f* vector, f32 length)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = __builtin_sqrtf(x * x + y * y + z * z);
    if (!(x2 > 0.0f) || !(x2 < length)) return false;
    vector->setMul(*vector, length / x2);
    return true;
}

// The second wave shakes sideways, the first up and down.
void CameraShake::getOffset(sead::Vector3f* out)
{
    f32 value = mWaves[0].mValue;
    out->x = mWaves[1].mValue;
    out->y = value;
    out->z = 0.0f;
}
