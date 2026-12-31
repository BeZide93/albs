#include "Event/CameraEvent.hpp"

#include "Actor/EventPlayerHost.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 func_002E1B70(void*);

void CameraEvent::setCamera(sead::Vector3f* target, CameraParam* param, sead::Vector3f* limit)
{
    f32 x;
    f32 y = target->y;
    f32 z = target->z;
    mCameraTarget.x = target->x;
    mCameraTarget.y = y;
    mCameraTarget.z = z;
    mCameraParam.mFovy = param->mFovy;
    mCameraParam.mAngleX = param->mAngleX;
    mCameraParam.mAngleY = param->mAngleY;
    mCameraParam.mDistance = param->mDistance;
    f32 factor = param->mStereoParam.mFactor;
    x = field<f32>(param, 0x18);
    mCameraParam.mStereoParam.mLevelDistance = param->mStereoParam.mLevelDistance;
    mCameraParam.mStereoParam.mFactor = factor;
    field<f32>(this, 0xD8) = x;
    mCameraParam.mAtOffset = param->mAtOffset;
    mCameraParam.mStartFrames = param->mStartFrames;
    mCameraParam.mEndFrames = param->mEndFrames;
    mBlendFrames = param->mStartFrames;
    mIsCameraMovePending = true;
    mCameraLimit.x = limit->x;
    mCameraLimit.y = limit->y;
    mCameraLimit.z = limit->z;
}

bool CameraEvent::requestWithCamera(sead::Vector3f* target, CameraParam* param, bool canInterrupt)
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->request(this, canInterrupt)) return false;
    mCameraTarget = *target;
    mCameraParam.mFovy = param->mFovy;
    mCameraParam.mAngleX = param->mAngleX;
    mCameraParam.mAngleY = param->mAngleY;
    mCameraParam.mDistance = param->mDistance;
    mCameraParam.mStereoParam = param->mStereoParam;
    mCameraParam.mAtOffset = param->mAtOffset;
    mCameraParam.mStartFrames = param->mStartFrames;
    mCameraParam.mEndFrames = param->mEndFrames;
    mBlendFrames = param->mStartFrames;
    mMovesCameraOnStart = true;
    return true;
}

bool CameraEvent::requestWithoutCamera(bool canInterrupt)
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->request(this, canInterrupt)) return false;
    mMovesCameraOnStart = false;
    return true;
}

void CameraEvent::end()
{
    sead::ListNode* next2;
    mCameraRequest.~CameraRequest();
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
    sead::ListNode* next = mActiveActors.mStartEnd.mNext;
    if ((s32)next != (s32)&mActiveActors) {
        do {
            next2 = next->mNext;
            next->erase();
            mActiveActors.mCount--;
            field<s32>(next, -0x4) = (s32)mFreeNode;
            mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = next2;
        } while ((s32)next2 != (s32)&mActiveActors);
    }
    EventCallback* endCallback = mEndCallback;
    if (!endCallback) return;
    endCallback->invoke();
}

void CameraEvent::start()
{
    EventCallback* startCallback = mStartCallback;
    if (startCallback) startCallback->invoke();
    bool movesCameraOnStart = mMovesCameraOnStart;
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = movesCameraOnStart;
}

void CameraEvent::cancel()
{
    sead::ListNode* next2;
    mCameraRequest.~CameraRequest();
    sead::ListNode* next = mActiveActors.mStartEnd.mNext;
    if ((s32)next != (s32)&mActiveActors) {
        do {
            next2 = next->mNext;
            next->erase();
            mActiveActors.mCount--;
            field<s32>(next, -0x4) = (s32)mFreeNode;
            mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
            next = next2;
        } while ((s32)next2 != (s32)&mActiveActors);
    }
}

bool CameraEvent::calc()
{
    sead::Vector3f vector;
    f32 x;
    if (mIsEndRequested) {
        if (mIsCameraReleasePending) {
            u16 blendFrames = mBlendFrames;
            mIsCameraReleasePending = false;
            mCameraRequest.mFrames = blendFrames;
            s32 v7 = func_002E1B70(&mCameraRequest);
            if (v7 == 0 || sEventMgr->isCameraEventPending()) return true;
        }
        CameraMgr* sCameraMgr3 = sCameraMgr;
        if (sCameraMgr3) {
            MainCamera* camera2 = sCameraMgr3->mCamera;
            return camera2 && camera2->mBlendFrames >= 1 ? 0 : 1;
        }
        return true;
    }
    if (!mIsCameraMovePending) {
        if (mIsCameraReleasePending) {
            mIsCameraReleasePending = false;
            mCameraRequest.~CameraRequest();
        }
    } else {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2) {
            f32 x5 = mCameraTarget.x;
            f32 y = mCameraTarget.y;
            f32 z = mCameraTarget.z;
            MainCamera* camera = sCameraMgr2->mCamera;
            vector.x = x5;
            vector.y = y;
            vector.z = z;
            vector.x = x5 + mTargetOffsetX;
            vector.z = z + mTargetOffsetZ;
            if (camera) {
                mCameraRequest.mFrames = mBlendFrames;
                mCameraRequest.~CameraRequest();
                bool v5 = camera->moveTo(&mCameraRequest, &vector, &mCameraParam, mBlendFrames, 0, &mCameraLimit);
                if (v5) mIsCameraMovePending = false;
            }
        }
    }
    return false;
}

CameraEvent::CameraEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear)
    : ActorEvent(&sEmptyString, actorId, priority, endsOnClear), mCameraRequest(0)
{
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0xD8) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0xE8) = 0;
    mBlendFrames = 0;
    mTargetOffsetX = 0.0f;
    mTargetOffsetZ = 0.0f;
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
    mMovesCameraOnStart = true;
    mCameraLimit.x = -1.0f;
    mCameraLimit.y = 0.0f;
    mCameraLimit.z = -1.0f;
    mUsesCamera = true;
}

void CameraEvent::abort()
{
    mCameraRequest.~CameraRequest();
}

bool CameraRequest::end()
{
    if (mId != 0) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2) {
            MainCamera* camera = sCameraMgr2->mCamera;
            if (camera) return camera->CameraBase::release(this, mFrames, 0);
        }
    }
    return false;
}

CameraRequest::CameraRequest(s32 frames)
{
    mId = 0;
    mFrames = frames;
}
