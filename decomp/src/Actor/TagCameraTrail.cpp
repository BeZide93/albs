#include "Actor/TagCameraTrail.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TagCameraTrailStep.hpp"
#include "Actor/TagHolocaustChecker.hpp"
#include "Camera/CameraFocusEvent.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void TagCameraTrail::executeMove()
{
    s32 endFrames;
    if (mIsTrail) sCameraMgr->mCamera->updateMove(&mCameraRequest, &mCameraTarget, &mCameraParam);
    mRailMover->update();
    bool isAtRest = mRailMover->isAtRest();
    if (isAtRest) {
        s32 args = (u16)mArgs[1];
        s32 waitsForRiddle = (u16)mArgs[3] != 0 ? 1 : 0;
        if (args != 0) {
            endFrames = 0;
        } else {
            u8 cameraParamIndex = mCameraParamIndex;
            endFrames = sCameraParams[cameraParamIndex].mEndFrames;
        }
        mEndFrames = endFrames;
        if (!mIsTrail) {
            if (waitsForRiddle == 0) {
                mIsDead = true;
                bool isEnded = mEvent->requestEnd((u16)mEndFrames);
                if (!isEnded || ((u16)mArgs[2] & 1) == 0) return;
                mEvent->releasePlayer();
                return;
            }
            mStep = cTagCameraTrailStep_RiddleWait;
        } else {
            s32 endFrames2 = mEndFrames;
            mStep = cTagCameraTrailStep_End;
            if (endFrames2 == 0) mIsDead = true;
            mIsReleasePending = true;
            if (waitsForRiddle == 0) return;
        }
        sSoundMgr->playRiddleSound(0);
    }
}

void TagCameraTrail::executeWait()
{
    if (!mIsTrail) {
        bool isTrail = sCameraMgr->isTrail(mId);
        mIsTrail = isTrail;
        if (!isTrail && !isFlagOn(0)) return;
    }
    mIsCameraPending = true;
    mStep = cTagCameraTrailStep_Move;
}

void TagCameraTrail::executeEnd()
{
    if (mIsTrail) sCameraMgr->mCamera->updateMove(&mCameraRequest, &mCameraTarget, &mCameraParam);
    s32 framesLeft = mEndFrames - 1;
    mEndFrames = framesLeft;
    if (framesLeft <= 0) {
        if (sSoundMgr->isReadingRiddle()) {
            mEndFrames = 1;
        } else {
            mIsDead = true;
        }
    }
}

void TagCameraTrail::onEventCalc(Event* event)
{
    sead::Vector3f target;
    CameraParam cameraParamCopy;
    f32 x;
    if (mIsCameraPending) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 y = camera->mAt.y;
        f32 z = camera->mAt.z;
        target.x = camera->mAt.x;
        target.y = y;
        target.z = z;
        target.y = y + mFloatArg;
        u8 cameraParamIndex = mCameraParamIndex;
        CameraParam* cameraParam = &sCameraParams[cameraParamIndex];
        f32 angleX = flt(cameraParam->mAngleX);
        f32 angleY = flt(cameraParam->mAngleY);
        f32 distance = cameraParam->mDistance;
        f32 levelDistance = cameraParam->mStereoParam.mLevelDistance;
        f32 factor = cameraParam->mStereoParam.mFactor;
        x = field<f32>(cameraParam, 0x18);
        f32 x2 = cameraParam->mAtOffset.x;
        cameraParamCopy.mFovy = cameraParam->mFovy;
        (f32&)cameraParamCopy.mAngleX = angleX;
        (f32&)cameraParamCopy.mAngleY = angleY;
        cameraParamCopy.mDistance = distance;
        cameraParamCopy.mStereoParam.mLevelDistance = levelDistance;
        cameraParamCopy.mStereoParam.mFactor = factor;
        field<f32>(&cameraParamCopy, 0x18) = x;
        cameraParamCopy.mAtOffset.x = x2;
        f32 y2 = cameraParam->mAtOffset.y;
        f32 z2 = cameraParam->mAtOffset.z;
        field<s32>(&cameraParamCopy, 0x28) = field<s32>(cameraParam, 0x28);
        cameraParamCopy.mAtOffset.y = y2;
        cameraParamCopy.mAtOffset.z = z2;
        cameraParamCopy.mAngleY = camera->mAngleY;
        if ((u16)mArgs[1] != 0) {
            cameraParamCopy.mStartFrames = 0;
            cameraParamCopy.mEndFrames = 0;
        }
        if (bits(x) != 0) {
            f32 newDistance = distance + camera->mDistance;
            cameraParamCopy.mDistance = newDistance;
            if (newDistance <= 1.0f) newDistance = 1.0f;
            cameraParamCopy.mDistance = newDistance;
            f32 newLevelDistance = levelDistance + camera->mStereoParam.mLevelDistance;
            cameraParamCopy.mStereoParam.mLevelDistance = newLevelDistance;
            if (newLevelDistance <= 1.0f) newLevelDistance = 1.0f;
            cameraParamCopy.mStereoParam.mLevelDistance = newLevelDistance;
            field<s32>(&cameraParamCopy, 0x18) = 0;
        }
        if (!mIsTrail) {
            CameraFocusEvent* event2 = mEvent;
            if (!event2->requestWithCamera(&target, &cameraParamCopy, false)) return;
            mIsEventStarting = true;
        } else {
            mCameraTarget = target;
            mCameraParam.mFovy = cameraParamCopy.mFovy;
            mCameraParam.mAngleX = cameraParamCopy.mAngleX;
            mCameraParam.mAngleY = cameraParamCopy.mAngleY;
            mCameraParam.mDistance = cameraParamCopy.mDistance;
            mCameraParam.mStereoParam = cameraParamCopy.mStereoParam;
            mCameraParam.mAtOffset = cameraParamCopy.mAtOffset;
            mCameraParam.mStartFrames = cameraParamCopy.mStartFrames;
            mCameraParam.mEndFrames = cameraParamCopy.mEndFrames;
            mIsMovePending = true;
        }
        mIsCameraPending = false;
    }
}

void TagCameraTrail::executeRiddleWait()
{
    if (mIsTrail) sCameraMgr->mCamera->updateMove(&mCameraRequest, &mCameraTarget, &mCameraParam);
    if (!sSoundMgr->isReadingRiddle()) {
        mIsDead = true;
        if (mEvent->requestEnd((u16)mEndFrames) && ((u16)mArgs[2] & 1) != 0) mEvent->releasePlayer();
    }
}

void TagCameraTrail::calc()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f railAngle;
    sead::ListNode* nextNode;
    f32 x;
    if (mIsEventStarting) {
        CameraFocusEvent* event = mEvent;
        Event* current = sEventMgr->mCurrent;
        if (current && current == event) {
            sead::ListNode* next = event->mActiveActors.mStartEnd.mNext;
            if ((s32)next != (s32)&event->mActiveActors) {
                do {
                    nextNode = next->mNext;
                    next->erase();
                    event->mActiveActors.mCount--;
                    field<s32>(next, -0x4) = (s32)event->mFreeNode;
                    event->mFreeNode = (ActiveActorNode*)((u8*)next + -0x4);
                    next = nextNode;
                } while ((s32)nextNode != (s32)&event->mActiveActors);
            }
            u8 linkCount = mLinkCount;
            for (s32 i = 0; i < linkCount; i++) {
                s16 links = mLinks[i * 3];
                if (links > 0) {
                    ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
                    if (actorBase) mEvent->addActiveActor(actorBase->mId);
                }
            }
            if (((u16)mArgs[2] & 1) != 0) mEvent->stopPlayer();
            mIsEventStarting = false;
        }
    }
    if (mIsMovePending) {
        MainCamera* camera = sCameraMgr->mCamera;
        vector.x = -1.0f;
        vector.y = 0.0f;
        vector.z = -1.0f;
        u16 startFrames = mCameraParam.mStartFrames;
        vector2.z = flt((s32)&vector);
        vector2.x = flt(startFrames);
        vector2.y = 0.0f;
        camera->moveTo(&mCameraRequest, &mCameraTarget, &mCameraParam, bits(vector2.x), bits(vector2.y), (sead::Vector3f*)bits(vector2.z));
        mIsMovePending = false;
    }
    if (mIsReleasePending) {
        mCameraRequest.mFrames = mEndFrames;
        mCameraRequest.~CameraRequest();
        mIsReleasePending = false;
    }
    if (mRailMover->mFirstPoint) {
        TagCameraTrailStep step = mStep;
        if (step == cTagCameraTrailStep_Wait) {
            executeWait();
        } else if (step == cTagCameraTrailStep_Move) {
            executeMove();
        } else if (step == cTagCameraTrailStep_End) {
            executeEnd();
        } else if (step == cTagCameraTrailStep_RiddleWait) {
            executeRiddleWait();
        }
        mRailMover->calcTransform(&vector, &railAngle, &vector2);
        mCameraTarget = vector2;
        mEvent->mTarget = vector2;
    }
}

TagCameraTrail::TagCameraTrail(ActorParam* param)
    : ActorBase(param), mCameraRequest(0)
{
    unk324 = (s32)&unk320;
    unk328 = 0;
    unk32C = 0;
    unk320 = (s32)&unk320;
    unk330 = 0;
    unk334 = 0;
    if (&unk338) {
        unk32C = (s32)&unk338;
        unk338 = 0;
        unk330 = (s32)&unk338;
        unk334 = 1;
    }
    unk348 = 0;
    unk349 = 0;
    mIsCameraPending = false;
    mIsTrail = false;
    mEndFrames = 0;
    mRailMover = NULL;
    mStep = cTagCameraTrailStep_Wait;
    mEvent = NULL;
    mCameraParamIndex = (u16)param->mArgs[0];
    mIsMovePending = false;
    mIsReleasePending = false;
    mIsEventStarting = false;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        void* p = operator new(0x11C);
        void* p2 = p;
        if (p2) {
            new (p2) CameraFocusEvent("TagCameraTrailEvent", mId, 0, true);
            p = p2;
        }
        mEvent = (CameraFocusEvent*)p;
        mRailMover = new RailMover(param);
        mEvent->mIsTargetMoving = true;
        registerEventReceiver();
    }
}

TagCameraTrail::~TagCameraTrail()
{

}

bool CameraMgr::isTrail(s32 actorId)
{
    s32 trailId = mTrailId;
    return trailId != 0 && trailId == actorId ? 1 : 0;
}
