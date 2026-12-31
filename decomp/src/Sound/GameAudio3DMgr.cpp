#include "Sound/SoundListenerParam.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/Sound3DListener.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

GameAudio3DMgr::GameAudio3DMgr()
{
    f32 x;
    mEngine = new GameSound3DEngine(this, &mViewDirection);
    void* defaultParam = operator new(0x18);
    if (defaultParam) {
        field<f32>(defaultParam, 0x0) = 6.0f;
        field<f32>(defaultParam, 0x4) = 0.0f;
        field<f32>(defaultParam, 0x8) = 3.0f;
        field<s32>(defaultParam, 0xC) = 0;
        field<f32>(defaultParam, 0x10) = 0.25f;
        field<f32>(defaultParam, 0x14) = 0.5f;
    }
    mDefaultParam = (SoundListenerParam*)defaultParam;
    void* param2 = operator new(0x18);
    if (param2) {
        field<f32>(param2, 0x0) = 6.0f;
        field<f32>(param2, 0x4) = 4.0f;
        field<f32>(param2, 0x8) = 3.0f;
        field<s32>(param2, 0xC) = 0;
        field<f32>(param2, 0x10) = 0.25f;
        field<f32>(param2, 0x14) = 0.5f;
    }
    unk20 = (SoundListenerParam*)param2;
    void* param3 = operator new(0x18);
    if (param3) {
        field<f32>(param3, 0x0) = 50.0f;
        field<f32>(param3, 0x4) = 25.0f;
        field<f32>(param3, 0x8) = 25.0f;
        field<s32>(param3, 0xC) = 0;
        field<f32>(param3, 0x10) = 0.25f;
        field<f32>(param3, 0x14) = 0.5f;
    }
    unk24 = (SoundListenerParam*)param3;
    nn::math::MTX34Copy(&mCamera.mMatrix, &sIdentityMatrix);
    mCamera.mPosition.x = 0.0f;
    mCamera.mPosition.y = 0.0f;
    mCamera.mPosition.z = 10.0f;
    mCamera.mAt.x = 0.0f;
    mCamera.mAt.y = 0.0f;
    mCamera.mAt.z = 0.0f;
    mCamera.mUp.x = 0.0f;
    mCamera.mUp.y = 1.0f;
    mCamera.mUp.z = 0.0f;
    mViewDirection.x = 0.0f;
    mViewDirection.y = 1.0f;
    mViewDirection.z = 0.0f;
    mPlayer = NULL;
    mFieldOfView = 20.0f;
    mCameraHeight = 0.0f;
    unk98 = 25.0f;
    mCameraDistance = 25.0f;
    mIsScreenBased = false;
    unkA1 = 1;
    mIsCameraKnown = false;
    mEngine->startScreenBased();
    setListenerParam(mDefaultParam);
    mIsScreenBased = true;
}

void GameAudio3DMgr::setListenerParam(SoundListenerParam* param)
{
    mListener->mInteriorSize = param->mInteriorSize;
    mListener->mMaxVolumeDistance = param->mMaxVolumeDistance;
    mListener->mUnitDistance = param->mUnitDistance;
    mListener->mUserParam = param->mUserParam;
    mListener->mUnitBiquadFilterValue = param->unk10;
    mListener->mMaxBiquadFilterValue = param->unk14;
}
