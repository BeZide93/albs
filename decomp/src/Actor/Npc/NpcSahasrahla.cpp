#include "Actor/Npc/NpcSahasrahla.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcSahasrahlaStateBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Action 0 moves the camera to the barrier, 1 brings it back and 2 saves the game; each takes several steps and returns true once it is done.
bool NpcSahasrahla::updateTalkAction(s32 action)
{
    bool isDone;
    s32 actionStep = mActionStep;
    if (mPrevActionStep != actionStep) {
        mPrevActionStep = actionStep;
        mActionTimer = 0;
    }
    if (action == 0) {
        bool isStarted = startBarrierCamera();
        if (!isStarted) return isStarted;
    } else if (action == 1) {
        bool isEnded = endBarrierCamera();
        if (!isEnded) return isEnded;
    } else {
        if (action != 2) {
            isDone = false;
            return isDone;
        }
        isDone = updateSaving();
        if (!isDone) return isDone;
    }
    isDone = true;
    mActionStep = 0;
    return isDone;
}

void NpcSahasrahla::init()
{
    if (!mIsDead) {
        NpcBase::init();
        if (sMapMgr->isFlagOn(0xFB, 4) && !sMapMgr->isFlagOn(0x136, 4)) {
            Event* roomChange = sEventMgr->mCurrent;
            RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(roomChange);
            if (roomChangeEvent && roomChangeEvent->mKind == cRoomChangeKind_None) {
                roomChangeEvent->finish(true);
                mColorFade.start(1, 0x1E, 0x3C, cColorFadeColor_Black, 3, true);
            }
        }
    }
}

// Moves on for two seconds while the talk goes on.
void NpcSahasrahla::updateBarrierCamera()
{
    sead::Vector3f target;
    CameraParam param;
    CameraParam newParam;
    MainCamera* camera = sCameraMgr->mCamera;
    if (camera) {
        f32 time = (f32)(u32)mActionTimer;
        target = mPosition;
        ActorMgr* actorMgr = sActorMgr;
        ActorBase** slot = actorMgr->findNextActor(cActorId_MojBarrier, actorMgr->mTable.mActors);
        ActorBase* barrier = *slot;
        if (barrier) target = barrier->mStartPosition;
        NpcSahasrahla::calcCameraParam(&newParam, this, (time - 0.0f) / 120.0f);
        f32 angleX = flt(newParam.mAngleX);
        f32 angleY = flt(newParam.mAngleY);
        f32 distance = newParam.mDistance;
        f32 levelDistance = newParam.mStereoParam.mLevelDistance;
        f32 factor = newParam.mStereoParam.mFactor;
        f32 isReal = field<f32>(&newParam, 0x18);
        f32 atOffsetX = newParam.mAtOffset.x;
        param.mFovy = newParam.mFovy;
        (f32&)param.mAngleX = angleX;
        (f32&)param.mAngleY = angleY;
        param.mDistance = distance;
        param.mStereoParam.mLevelDistance = levelDistance;
        param.mStereoParam.mFactor = factor;
        field<f32>(&param, 0x18) = isReal;
        param.mAtOffset.x = atOffsetX;
        copy<3>(&param.mAtOffset.y, &newParam.mAtOffset.y);
        camera->updateMove(&mCameraRequest, &target, &param);
        s32 nextTimer = mActionTimer + 1;
        mActionTimer = nextTimer;
        if ((u32)nextTimer > 0x78) {
            mActionTimer = 0;
            mIsCameraMoving = false;
        }
    }
}

void NpcSahasrahla::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModel();
    placeShape(mCollisionShape, &mRootPosition, &mBodyOffset);
    if (!mIsCameraMoving) return;
    updateBarrierCamera();
}

void NpcSahasrahla::onTalkEnd()
{
    s32 flags;
    if (mKind == 2) {
        if (isFlagOn(0) && !isFlagOn(1)) {
            mFirstState = 6;
            flags = mNpcFlags | 32;
        } else {
            mFirstState = 0;
            flags = mNpcFlags & ~32;
        }
        mNpcFlags = flags;
    }
    NpcSahasrahlaStateBase::onTalkEnd();
}

bool NpcSahasrahla::updateSaving()
{
    s32 nextStep;
    SaveMgr* saveMgr = sSaveMgr;
    if (saveMgr) {
        MenuMgr* menuMgr = sMenuMgr;
        switch (mActionStep) {
        case 0:
            if (menuMgr) menuMgr->startSaveIcon(data_006A69B8);
            break;
        case 1:
            if (!saveMgr->save(7)) return false;
            break;
        case 2:
            if ((u32)saveMgr->mState > 1) return false;
            nextStep = 3;
            goto L2E;
        case 3:
            if (menuMgr) menuMgr->endSaveIcon();
            nextStep = mActionStep + 1;
            goto L2E;
        case 4:
            if (!menuMgr) return true;
            if (menuMgr->isSaveIconShown()) return false;
            mActionStep = 0;
            return true;
        default:
            return false;
        }
        mActionStep++;
        return false;
    L2E:;
        mActionStep = nextStep;
        return false;
    }
    return true;
}

// The way of the camera to the barrier, from 0 to 1.
void NpcSahasrahla::calcCameraParam(CameraParam* out, NpcSahasrahla* npc, f32 rate)
{
    f32 x;
    f32 fovy = NpcSahasrahla::interpolate(21.0f, 20.0f, rate);
    f32 angleX = flt(toInt(NpcSahasrahla::interpolate((f32)sNpcSahasrahlaCameraStartAngleX, (f32)sNpcSahasrahlaCameraEndAngleX, rate)));
    f32 angleY = flt(toInt(NpcSahasrahla::interpolate((f32)sNpcSahasrahlaCameraStartAngleY, (f32)sNpcSahasrahlaCameraEndAngleY, rate)));
    f32 distance = NpcSahasrahla::interpolate(42.0f, 30.0f, rate);
    f32 levelDistance = NpcSahasrahla::interpolate(4.0f, 4.0f, rate);
    f32 factor = NpcSahasrahla::interpolate(0.5f, 0.5f, rate);
    f32 isReal = flt(toUInt(NpcSahasrahla::interpolate(0.0f, 0.0f, rate)));
    f32 atOffsetX = NpcSahasrahla::interpolate(sNpcSahasrahlaCameraStartOffset.x, sNpcSahasrahlaCameraEndOffset.x, rate);
    f32 atOffsetY = NpcSahasrahla::interpolate(sNpcSahasrahlaCameraStartOffset.y, sNpcSahasrahlaCameraEndOffset.y, rate);
    f32 atOffsetZ = NpcSahasrahla::interpolate(sNpcSahasrahlaCameraStartOffset.z, sNpcSahasrahlaCameraEndOffset.z, rate);
    out->mFovy = fovy;
    out->mAtOffset.x = atOffsetX;
    out->mAtOffset.y = atOffsetY;
    out->mAtOffset.z = atOffsetZ;
    (f32&)out->mAngleX = angleX;
    (f32&)out->mAngleY = angleY;
    out->mStereoParam.mFactor = factor;
    field<f32>(out, 0x18) = isReal;
    out->mDistance = distance;
    out->mStereoParam.mLevelDistance = levelDistance;
    field<s32>(out, 0x28) = (u16)0 | 0x3C0000;
}

bool NpcSahasrahla::startBarrierCamera()
{
    sead::Vector3f target;
    CameraParam param;
    sead::Vector3f curve;
    CameraParam newParam;
    s32 isDone;
    f32 x;
    s32 nextTimer;
    s32 actionStep = mActionStep;
    if (actionStep == 0) {
        MainCamera* camera = sCameraMgr->mCamera;
        if (!camera) {
            isDone = 1;
            return isDone;
        }
        target = mPosition;
        ActorMgr* actorMgr = sActorMgr;
        ActorBase** slot = actorMgr->findNextActor(cActorId_MojBarrier, actorMgr->mTable.mActors);
        ActorBase* barrier = *slot;
        if (barrier) target = barrier->mStartPosition;
        NpcSahasrahla::calcCameraParam(&newParam, this, 0.0f);
        f32 angleX = flt(newParam.mAngleX);
        f32 angleY = flt(newParam.mAngleY);
        f32 distance = newParam.mDistance;
        f32 levelDistance = newParam.mStereoParam.mLevelDistance;
        f32 factor = newParam.mStereoParam.mFactor;
        f32 isReal = field<f32>(&newParam, 0x18);
        f32 atOffsetX = newParam.mAtOffset.x;
        param.mFovy = newParam.mFovy;
        (f32&)param.mAngleX = angleX;
        (f32&)param.mAngleY = angleY;
        param.mDistance = distance;
        param.mStereoParam.mLevelDistance = levelDistance;
        param.mStereoParam.mFactor = factor;
        field<f32>(&param, 0x18) = isReal;
        param.mAtOffset.x = atOffsetX;
        copy<3>(&param.mAtOffset.y, &newParam.mAtOffset.y);
        curve.x = -1.0f;
        curve.y = 0.0f;
        curve.z = -1.0f;
        camera->moveTo(&mCameraRequest, &target, &param, 0, 0, &curve);
        mActionStep++;
    } else if (actionStep != 1) {
        if (actionStep != 2) goto L4D;
        mIsCameraMoving = true;
        return true;
    }
    nextTimer = mActionTimer + 1;
    mActionTimer = nextTimer;
    if ((u32)nextTimer > 0x64) mActionStep++;
L4D:;
    isDone = 0;
    return isDone;
}

void NpcSahasrahla::executeLookAtPlayer()
{
    s32 buffer2;
    sead::Vector3f toPlayer;
    sead::Vector3f buffer;
    buffer.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = buffer;
    s32 playerAngle = angleOf(toPlayer);
    buffer2 = mAngle - playerAngle;
    f32 angleRate = (f32)(u32)absAngle(&buffer2) * 4.656613e-10f;
    if (mAnim == 2) {
        chaseRate(&mAngle, playerAngle, 0xB60B60, 0x4444444, 0.1f);
        if (angleRate < 0.01f) playAnim(mWaitAnim, -1);
    } else if (angleRate > 0.3f) {
        playAnim(mTurnAnim, -1);
    }
}

bool NpcSahasrahla::endBarrierCamera()
{
    sead::Vector3f target;
    CameraParam param;
    CameraParam newParam;
    sead::Vector3f curve;
    f32 x;
    s32 nextStep;
    s32 actionStep = mActionStep;
    CameraMgr* cameraMgr = sCameraMgr;
    if (actionStep == 0) {
        MainCamera* camera = cameraMgr->mCamera;
        if (!camera) return true;
        camera->CameraBase::release(&mCameraRequest, 0x3C, 0);
        nextStep = mActionStep + 1;
    } else {
        if (actionStep == 1) {
            mActionStep = 2;
            return true;
        }
        if (actionStep != 2) {
            if (actionStep != 3) return false;
            MainCamera* returnCamera = cameraMgr->mCamera;
            if (!returnCamera) return true;
            target = mPosition;
            ActorMgr* actorMgr = sActorMgr;
            ActorBase** slot = actorMgr->findNextActor(cActorId_MojBarrier, actorMgr->mTable.mActors);
            ActorBase* barrier = *slot;
            if (barrier) target = barrier->mStartPosition;
            NpcSahasrahla::calcCameraParam(&newParam, this, 1.0f);
            f32 angleX = flt(newParam.mAngleX);
            f32 angleY = flt(newParam.mAngleY);
            f32 distance = newParam.mDistance;
            f32 levelDistance = newParam.mStereoParam.mLevelDistance;
            f32 factor = newParam.mStereoParam.mFactor;
            f32 isReal = field<f32>(&newParam, 0x18);
            f32 atOffsetX = newParam.mAtOffset.x;
            param.mFovy = newParam.mFovy;
            (f32&)param.mAngleX = angleX;
            (f32&)param.mAngleY = angleY;
            param.mDistance = distance;
            param.mStereoParam.mLevelDistance = levelDistance;
            param.mStereoParam.mFactor = factor;
            field<f32>(&param, 0x18) = isReal;
            param.mAtOffset.x = atOffsetX;
            copy<3>(&param.mAtOffset.y, &newParam.mAtOffset.y);
            curve.x = -1.0f;
            curve.y = 0.0f;
            curve.z = -1.0f;
            returnCamera->moveTo(&mCameraRequest, &target, &param, 0, 0, &curve);
            mActionStep = 0;
            return false;
        }
        s32 nextTimer = mActionTimer + 1;
        mActionTimer = nextTimer;
        if ((u32)nextTimer <= 0x3C) return false;
        nextStep = 3;
    }
    mActionStep = nextStep;
    return false;
}

s32 NpcSahasrahla::getHomeAngle()
{
    sead::Vector3f playerPos;
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    s32 homeAngle;
    if (mKind != 2) {
        homeAngle = mStartAngleY;
    } else {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x = playerPosition->x;
        f32 y = playerPosition->y;
        playerPos.z = playerPosition->z;
        playerPos.x = x;
        playerPos.y = y;
        difference.setSub(playerPos, mPosition);
        toPlayer = difference;
        homeAngle = angleOf(toPlayer);
    }
    return homeAngle;
}

void NpcSahasrahla::enterLookAtPlayer()
{
    playAnim(0, -1);
}

f32 NpcSahasrahla::interpolate(f32 from, f32 to, f32 rate)
{
    f32 t = rate / 1.0f;
    f32 tCurve = t * t - t;
    f32 x3 = t * t - tCurve * t * 2.0f;
    f32 eased = (0.0f - x3 * 0.0f + x3 * 1.0f + (tCurve * t - tCurve) * 1.5f + tCurve * t * 0.0f) / 1.0f;
    f32 easedCurve = eased * eased - eased;
    f32 easedBlend = eased * eased - easedCurve * eased * 2.0f;
    return from - easedBlend * from + easedBlend * to + (easedCurve * eased - easedCurve) * 0.0f + easedCurve * eased * 0.0f;
}

NpcSahasrahla::NpcSahasrahla(ActorParam* a1)
    : NpcSahasrahlaStateBase(a1, 0, 5, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mColorFade(3), mCameraRequest(0)
{
    s32 b4c;
    f32 x;
    mPrevActionStep = 3;
    mActionStep = 0;
    mActionTimer = 0;
    mIsCameraMoving = false;
    mCollisionBody = new CollisionBody();
    mCollisionShape = createShape(0);
    if (sSceneMgr->mSceneKind == cSceneKind_FileSelect) {
        mIsDead = true;
    } else {
        mKind = (u16)mArgs[3];
        initAnimInOwnHeap(6, 2, "\203\124\203\156\203\130\203\211\201\133\203\211" /* サハスラーラ */, &sNpcSahasrahlaAnimTable[0]);
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 7;
        mStateMachine.initialize(this, 7);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcSahasrahla::enterWait, &NpcSahasrahla::executeWait, NULL);
        mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcSahasrahla::enterWalk, &NpcSahasrahla::executeWalk, NULL);
        mStateMachine.registerState(cState_Event, "cState_Event", &NpcSahasrahla::enterEvent, &NpcSahasrahla::executeEvent, NULL);
        mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcSahasrahla::enterEventEnd, &NpcSahasrahla::executeEventEnd, &NpcSahasrahla::exitEventEnd);
        mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcSahasrahla::enterHide, &NpcSahasrahla::executeHide, &NpcSahasrahla::exitHide);
        mStateMachine.registerState(cState_SleepWait, "cState_SleepWait", &NpcSahasrahla::enterSleepWait, &NpcSahasrahla::executeSleepWait, NULL);
        mStateMachine.registerState(cState_LookAtPlayer, "cState_LookAtPlayer", &NpcSahasrahla::enterLookAtPlayer, &NpcSahasrahla::executeLookAtPlayer, NULL);
        if (mKind == 1) {
            changeState(5, 0);
        } else {
            changeState(mFirstState, 0);
        }
        setParam(&sNpcSahasrahlaParam);
        mRunSpeed = 0.06f;
        mTalkTurnSpeedMin = 0x38E38E0;
        mTalkTurnSpeedMax = 0xE38E380;
        mTurnSpeedMin = 0xB60B60;
        mTurnSpeedMax = 0x2D82D80;
        updateModel();
        CollisionShape* collisionShape = mCollisionShape;
        f32 x27 = mPosition.y + mBodyOffset.y;
        f32 z = mPosition.z;
        collisionShape->mPosition.x = mPosition.x;
        collisionShape->mPosition.y = x27;
        collisionShape->mPosition.z = z;
        mCollisionShape->mAttribute = 0x1E6;
        mCollisionShape->update();
        mCollisionBody->mShape = mCollisionShape;
        b4c = mId;
        mCollisionBody->setOwner(&b4c);
        mCollisionBody->mRoom = (u16)mRoom;
        sCollisionMgr->addBody(mCollisionBody, 3);
    }
}

NpcSahasrahla::~NpcSahasrahla()
{

}

void NpcBase::placeShape(CollisionShape* shape, sead::Vector3f* position, sead::Vector3f* offset)
{
    sead::Vector3f shapePosition;
    if (!shape) return;
    shapePosition = *position;
    shapePosition.setAdd(shapePosition, *offset);
    shape->mPosition = shapePosition;
    shape->update();
}

bool NpcSahasrahla::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 v10 = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)v10 >> 16;
                    if ((s32)((u32)v10 >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcSahasrahla::enterWait()
{
    s32 v3;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        v3 = 0;
    } else {
        v3 = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = v3;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcSahasrahla::executeWait()
{
    updateWait(true);
}
