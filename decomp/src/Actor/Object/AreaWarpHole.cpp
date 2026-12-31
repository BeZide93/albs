#include "Actor/Object/AreaWarpHole.hpp"

#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/AreaChangeDelegate.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WarpHoleBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_00708BC8[];
extern s32 data_00708BD0;

void AreaWarpHole::onPlayerLand()
{
    s32 handle[2];
    if (!mEventPlayer.mEffects) {
        mLandEffect.mEvent = NULL;
        mLandEffect.mId = 0;
        return;
    }
    xlink::EventELink* event = mLandEffect.mEvent;
    if (event && event->mId == mLandEffect.mId) event->fade();
    xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Land");
    mLandEffect = (*(xlink::HandleELink*)handle);
}

void AreaWarpHole::enterHide()
{

}

void AreaWarpHole::enterHold()
{
    mTimer.mDuration = 0xA;
    mTimer.mRate = 0.1f;
    mTimer.mTime = 0;
    sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_APPEAR"), NULL);
}

void AreaWarpHole::enterNear()
{
    s32 handle[2];
    if (getPlayerDistanceSq() < 1.0f) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), effects, "Come");
    }
}

void AreaWarpHole::enterShow()
{
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    mIsEventRequested = true;
}

void AreaWarpHole::enterWait()
{

}

void AreaWarpHole::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f target;
    if (mIsEventRequested) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 angleX = flt(sCameraParams[6].mAngleX);
        f32 angleY = flt(sCameraParams[6].mAngleY);
        f32 distance = sCameraParams[6].mDistance;
        f32 levelDistance = sCameraParams[6].mStereoParam.mLevelDistance;
        f32 factor = sCameraParams[6].mStereoParam.mFactor;
        f32 x = data_00708BC0;
        f32 x2 = sCameraParams[6].mAtOffset.x;
        cameraParam.mFovy = sCameraParams[6].mFovy;
        (f32&)cameraParam.mAngleX = angleX;
        (f32&)cameraParam.mAngleY = angleY;
        cameraParam.mDistance = distance;
        cameraParam.mStereoParam.mLevelDistance = levelDistance;
        cameraParam.mStereoParam.mFactor = factor;
        field<f32>(&cameraParam, 0x18) = x;
        cameraParam.mAtOffset.x = x2;
        s32 v = data_00708BD0;
        copy<2>(&cameraParam.mAtOffset.y, (void*)data_00708BC8);
        field<s32>(&cameraParam, 0x28) = v;
        cameraParam.mAngleY = camera->mAngleY;
        target.setAdd(mPosition, cameraParam.mAtOffset);
        if (sCameraMgr->hasDistance()) {
            cameraParam.mStartFrames = 0;
            if (hasCameraFocusOnFlag()) {
                cameraParam.mEndFrames = 1;
                sCameraMgr->mIsNextFocusWaiting = true;
            } else {
                cameraParam.mEndFrames = 0;
            }
            cameraParam.mAngleY = 0;
        }
        mCameraReturnFrames = cameraParam.mEndFrames;
        CameraEvent* cameraEvent = mCameraEvent;
        if (cameraEvent->requestWithCamera(&target, &cameraParam, false)) {
            mIsEventRequested = false;
            mIsEventEnded = false;
        }
    }
    if (mIsWarpRequested) {
        if (sPlayerMgr->startWarpHoleOut(&mLocation, mId)) mIsWarping = true;
        mIsWarpRequested = false;
    }
}

void AreaWarpHole::startArrivalCamera()
{
    CameraParam cameraParam;
    sead::Vector3f limit;
    sead::Vector3f target;
    f32 y;
    f32 z;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 dx = playerPosition->x - mPosition.x;
    f32 x2 = playerPosition->z - mPosition.z;
    f32 x3 = playerPosition->y - mPosition.y;
    if (!(x3 > 0.0f)) x3 = -x3;
    if (x3 <= 0.1f && dx * dx + x2 * x2 <= 0.25f) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 angleX = flt(sCameraParams[37].mAngleX);
        f32 angleY = flt(sCameraParams[37].mAngleY);
        f32 distance = sCameraParams[37].mDistance;
        f32 levelDistance = sCameraParams[37].mStereoParam.mLevelDistance;
        f32 factor = sCameraParams[37].mStereoParam.mFactor;
        f32 x4 = data_00709114;
        f32 x5 = sCameraParams[37].mAtOffset.x;
        cameraParam.mFovy = sCameraParams[37].mFovy;
        (f32&)cameraParam.mAngleX = angleX;
        (f32&)cameraParam.mAngleY = angleY;
        cameraParam.mDistance = distance;
        cameraParam.mStereoParam.mLevelDistance = levelDistance;
        cameraParam.mStereoParam.mFactor = factor;
        field<f32>(&cameraParam, 0x18) = x4;
        cameraParam.mAtOffset.x = x5;
        y = sCameraParams[37].mAtOffset.y;
        z = sCameraParams[37].mAtOffset.z;
        field<s32>(&cameraParam, 0x28) = data_00709124;
        cameraParam.mAtOffset.y = y;
        cameraParam.mAtOffset.z = z;
        target.setAdd(mPosition, cameraParam.mAtOffset);
        limit.x = -1.0f;
        limit.y = 0.0f;
        limit.z = -1.0f;
        if (camera->moveTo(&mCameraRequest, &target, &cameraParam, cameraParam.mStartFrames, 0, &limit)) {
            mCameraFrames = 5;
            mFlags |= 8;
        }
    }
}

void AreaWarpHole::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    s32 cameraFrames = mCameraFrames;
    s32* p = &mCameraFrames;
    if (cameraFrames > 0) {
        *p = cameraFrames - 1;
        if (cameraFrames == 1) {
            sCameraMgr->mCamera->CameraBase::release(&mCameraRequest, (u32)data_00709124 >> 16, 0);
            p = (s32*)(mFlags & ~8);
            mFlags = (s32)p;
        }
    }
}

bool AreaWarpHole::onContact()
{
    if (!mIsWarping) {
        AreaChangeDelegate* changeDelegate = mChangeDelegate;
        if ((!changeDelegate || !changeDelegate->invoke(this)) && (u8)mStateMachine.mState == cState_Wait) {
            s32 stage = (s16)mRailTurnFrames;
            s32 course = (s8)mRailWaitFrames;
            s16 entrance = mArgs[0];
            if (stage == -1) {
                sSceneMgr->requestFileSelect();
                return true;
            }
            mIsWarpRequested = true;
            mLocation.mCourse = (Course)course;
            mLocation.mStage = stage;
            mLocation.mEntrance = entrance;
            mLocation.mHasEntrance = (entrance >> 0x1F) + 1;
        }
    }
    return false;
}

void AreaWarpHole::onPlayerGo()
{
    s32 handle[2];
    xlink::EventELink* event = mLandEffect.mEvent;
    if (event && event->mId == mLandEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
    if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), effects, "Go");
}

void AreaWarpHole::executeHide()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Show);
}

void AreaWarpHole::executeHold()
{
    s32 v;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        v = (s32)time + 1;
        mTimer.mTime = v;
    } else {
        if (getPlayerDistanceSq() > 1.0f) mStateMachine.change(cState_Wait);
        v = (s32)&mSoundSources.mCount;
        if (!mIsEventEnded) {
            mCameraEvent->requestEnd(field<u16>(v, 0x80));
            v = 1;
            mIsEventEnded = v;
        }
    }
}

void AreaWarpHole::executeNear()
{
    if (getPlayerDistanceSq() > 1.0f) mStateMachine.change(cState_Wait);
}

void AreaWarpHole::executeShow()
{
    CameraEvent* cameraEvent = mCameraEvent;
    Event* current = sEventMgr->mCurrent;
    if (!current) return;
    if (current != cameraEvent) return;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Hold);
}

void AreaWarpHole::executeWait()
{
    checkHitInRoom(mShape, (ContactDelegate*)&mOwnContactDelegate, 0x100, NULL, NULL);
}

AreaWarpHole::AreaWarpHole(ActorParam* param)
    : WarpHoleBase(param),
      mChangeDelegate(NULL),
      mShape(createShape(0)),
      mShapeRadius(getShapeHalfSize(0, 1)),
      mCameraEvent(new CameraEvent("\203\217\201\133\203\166\203\136\203\117\203\103\203\170\203\223\203\147" /* ワープタグイベント */, mId, 0, true)),
      mIsEventRequested(false),
      mIsWarpRequested(false),
      mIsWarping(false),
      mIsEventEnded(false),
      mCameraRequest(0),
      mCameraFrames(0)
{
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mLandEffect.mEvent = NULL;
    mCameraEvent->mPriority = 4;
    mOwnContactDelegate.mOwner = this;
    (bool (AreaWarpHole::*&)())mOwnContactDelegate.mFunction = &AreaWarpHole::onContact;

    mStateMachine.initialize(this, 5);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.registerState(cState_Hide, "cState_Hide", &AreaWarpHole::enterHide, &AreaWarpHole::executeHide, NULL);
    mStateMachine.registerState(cState_Show, "cState_Show", &AreaWarpHole::enterShow, &AreaWarpHole::executeShow, NULL);
    mStateMachine.registerState(cState_Hold, "cState_Hold", &AreaWarpHole::enterHold, &AreaWarpHole::executeHold, NULL);
    mStateMachine.registerState(cState_Near, "cState_Near", &AreaWarpHole::enterNear, &AreaWarpHole::executeNear, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &AreaWarpHole::enterWait, &AreaWarpHole::executeWait, NULL);
    if (!isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else {
        EventPlayerHost::createEventPlayer(this);
        mStateMachine.change(cState_Near);
    }

    mShape->update();
    registerEventReceiver();
    startArrivalCamera();
}

AreaWarpHole::~AreaWarpHole()
{

}
