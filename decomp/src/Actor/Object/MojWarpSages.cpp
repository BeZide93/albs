#include "Actor/Object/MojWarpSages.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/AreaWarpHole.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WarpHoleBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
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
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069DD24;
extern s32 data_0069DD28;
extern u8 data_0069DD7C[];

void MojWarpSages::onPlayerLand()
{
    s32 effect[2];
    if (!mEventPlayer.mEffects) {
        mLandEffect.mEvent = NULL;
        mLandEffect.mId = 0;
    } else {
        xlink::EventELink* event = mLandEffect.mEvent;
        if (event && event->mId == mLandEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Land");
        mLandEffect = (*(xlink::HandleELink*)effect);
    }
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** entry = sActorMgr2->findNextActor(sSageRoomCameraMgrActorId, sActorMgr2->mTable.mActors);
    ActorBase* actor = *entry;
    TagSageRoomCameraMgr* tagSageRoomCameraMgr = sead::DynamicCast<TagSageRoomCameraMgr>(actor);
    if (!tagSageRoomCameraMgr) return;
    tagSageRoomCameraMgr->advance();
}

void MojWarpSages::enterHide()
{

}

void MojWarpSages::enterHold()
{
    mTimer.mDuration = 0xA;
    mTimer.mRate = 0.1f;
    mTimer.mTime = 0;
}

void MojWarpSages::enterShow()
{
    mTimer.mDuration = 0x3C;
    mTimer.mRate = 0.016666668f;
    mTimer.mTime = 0;
    mIsSceneAdvanceRequested = true;
    startArrivalCamera();
    sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_APPEAR_SAGE_OUT"), NULL);
}

void MojWarpSages::enterWait()
{

}

void MojWarpSages::onEventCalc(Event* event)
{
    if (mIsSceneAdvanceRequested) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** entry = sActorMgr2->findNextActor(sSageRoomCameraMgrActorId, sActorMgr2->mTable.mActors);
        ActorBase* actor = *entry;
        TagSageRoomCameraMgr* tagSageRoomCameraMgr = sead::DynamicCast<TagSageRoomCameraMgr>(actor);
        if (tagSageRoomCameraMgr) tagSageRoomCameraMgr->advance();
        mIsSceneAdvanceRequested = false;
        mHasAdvancedScene = false;
    }
    if (mIsWarpRequested) {
        if (sPlayerMgr->startWarpHoleOut(&mLocation, mId)) mIsWarping = true;
        mIsWarpRequested = false;
    }
}

// Only if the player already stands on the warp hole when it opens.
void MojWarpSages::startArrivalCamera()
{
    CameraParam cameraParam;
    sead::Vector3f vector;
    sead::Vector3f target;
    f32 y;
    f32 z;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 distanceX = playerPosition->x - mPosition.x;
    f32 distanceZ = playerPosition->z - mPosition.z;
    f32 x3 = playerPosition->y - mPosition.y;
    if (!(x3 > 0.0f)) x3 = -x3;
    if (x3 <= 0.1f && distanceX * distanceX + distanceZ * distanceZ <= 0.25f) {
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
        cameraParam.mAngleY = camera->mAngleY + bits(angleY);
        vector.x = -1.0f;
        vector.y = 0.0f;
        vector.z = -1.0f;
        if (camera->moveTo(&mCameraRequest, &target, &cameraParam, cameraParam.mStartFrames, 0, &vector)) {
            mCameraFrames = 5;
            mFlags |= 8;
        }
    }
}

void MojWarpSages::calc()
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

bool MojWarpSages::onContact()
{
    if (!mIsWarping && (u8)mStateMachine.mState == cState_Wait) {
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
    return false;
}

void MojWarpSages::onPlayerGo()
{
    s32 effect[2];
    xlink::EventELink* event = mLandEffect.mEvent;
    if (event && event->mId == mLandEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
    if (effectUser) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "Go");
    sSoundMgr->playSE(sead::SafeString("SE_S_WARP_HOLE_SAGE_OUT_START"), NULL);
}

void MojWarpSages::executeHide()
{
    if (isFlagOn(0)) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** entry = sActorMgr2->findNextActor(sSageRoomCameraMgrActorId, sActorMgr2->mTable.mActors);
        ActorBase* actor = *entry;
        TagSageRoomCameraMgr* tagSageRoomCameraMgr = sead::DynamicCast<TagSageRoomCameraMgr>(actor);
        if (tagSageRoomCameraMgr) tagSageRoomCameraMgr->mWarpId = mId;
        mStateMachine.change(cState_Show);
    }
}

void MojWarpSages::executeHold()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        if (getPlayerDistanceSq_00521238() > 1.0f) mStateMachine.change(cState_Wait);
        if (!mHasAdvancedScene) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** entry = sActorMgr2->findNextActor(sSageRoomCameraMgrActorId, sActorMgr2->mTable.mActors);
            ActorBase* actor = *entry;
            TagSageRoomCameraMgr* tagSageRoomCameraMgr = sead::DynamicCast<TagSageRoomCameraMgr>(actor);
            if (tagSageRoomCameraMgr) {
                tagSageRoomCameraMgr->advance();
                mHasAdvancedScene = true;
            }
        }
    }
}

void MojWarpSages::executeShow()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Hold);
}

void MojWarpSages::executeWait()
{
    checkHitInRoom(mShape, (ContactDelegate*)&mOwnContactDelegate, 0x100, NULL, NULL);
}

MojWarpSages::MojWarpSages(ActorParam* param)
    : WarpHoleBase(param), mCameraRequest(0)
{
    mShape = createShape(0);
    mShapeRadius = getShapeHalfSize(0, 1);
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mIsSceneAdvanceRequested = false;
    mIsWarpRequested = false;
    mIsWarping = false;
    mHasAdvancedScene = false;
    mLandEffect.mEvent = NULL;
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 0;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = false;
    mOwnContactDelegate.mOwner = NULL;
    copy<2>((void*)mOwnContactDelegate.mFunction, (void*)data_0069DD7C);
    mCameraFrames = 0;
    unk478 = 0;
    s32 v2 = data_0069DD24;
    s32 v3 = data_0069DD28;
    mOwnContactDelegate.mOwner = this;
    mOwnContactDelegate.mFunction[0] = v2;
    mOwnContactDelegate.mFunction[1] = v3;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojWarpSages::enterHide, &MojWarpSages::executeHide, NULL);
    mStateMachine.registerState(cState_Show, "cState_Show", &MojWarpSages::enterShow, &MojWarpSages::executeShow, NULL);
    mStateMachine.registerState(cState_Hold, "cState_Hold", &MojWarpSages::enterHold, &MojWarpSages::executeHold, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojWarpSages::enterWait, &MojWarpSages::executeWait, NULL);
    mStateMachine.change(cState_Hide);
    unk478 = (u16)mArgs[1];
    mShape->update();
    registerEventReceiver();
}

MojWarpSages::~MojWarpSages()
{

}
