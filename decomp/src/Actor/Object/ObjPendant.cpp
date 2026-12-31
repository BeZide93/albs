#include "Actor/Object/ObjPendant.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojHeart.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/WaitEvent.hpp"
#include "Gfx/Shadow.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/InterpolateHermite.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
extern u8 data_006A24D0[];
extern s32 data_006F818C[];
extern u8 data_007099EC[];
extern u8 data_00709A0C[];

void ObjPendant::init()
{
    mBossPlacementId = mLinks[0];
}

void ObjPendant::executeAppear()
{
    if (mStepTimer.mTime > 0xE6) {
        u32 time = mTransitionTimer.mTime;
        u32 duration = mTransitionTimer.mDuration;
        if (duration > time) {
            u32 v = duration;
            s32 v2 = 0;
            mTransitionTimer.mTime = (s32)time + 1;
            ActorModel* model = mModel;
            if ((s32)v != v2) {
                v = (s32)time + 1;
                v2 = 0;
            }
            model->mAlpha = (s32)v == v2 ? 0.0f : (duration <= (s32)time + 1 ? 1.0f : (f32)(u32)((s32)time + 1) * mTransitionTimer.mRate);
        }
    }
    u32 time2 = mStepTimer.mTime;
    if (time2 < mStepTimer.mDuration) {
        mStepTimer.mTime = (s32)time2 + 1;
    } else {
        mStateMachine.change(cState_Hold);
    }
    if (bits(mModel->mAlpha) == 0x3F800000) {
        f32 y = mBaseHeight + 0.5f;
        mPosition.y = y;
        s32 floatAngle = mFloatAngle;
        f32* sinEntry = &sSinCosTable[((u32)floatAngle >> 0x18) * 4];
        mPosition.y = y + (*sinEntry + sinEntry[1] * ((f32)(u32)(floatAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.25f;
        mFloatAngle = floatAngle + sObjPendantFloatAngleSpeed;
    }
}

void ObjPendant::postCalc(s32 result)
{
    updateModel();
    Actor::postCalc(result);
}

void ObjPendant::executeGetDemo()
{

}

void ObjPendant::enterDemo()
{
    Shadow* shadow = mShadow;
    if (shadow) shadow->setVisible(false);
    mModel->setVisible(false);
    mIsVisible = false;
}

void ObjPendant::enterHide()
{
    Shadow* shadow = mShadow;
    if (shadow) shadow->setVisible(false);
    mModel->setVisible(false);
    mIsVisible = false;
    mDelayTimer.mDuration = 0x12C;
    mDelayTimer.mRate = 0.0033333334f;
    mDelayTimer.mTime = 0;
}

void ObjPendant::enterHold()
{
    mHoldFrames = 0;
}

void ObjPendant::enterWait()
{
    Shadow* shadow = mShadow;
    if (shadow) shadow->setVisible(true);
    mModel->setVisible(true);
    mIsVisible = true;
}

void ObjPendant::enterExist()
{

}

// Called by the player's demo when it is over.
void ObjPendant::onGetDemoEnd()
{
    mIsGetDemoOver = true;
}

void ObjPendant::setKind(s32 kind)
{
    AnimTrack* tracks;
    f32 frame;
    Animator* animator = mAnimator;
    if (kind == 0) {
        tracks = animator->mTracks;
        frame = 0.0f;
        if (tracks->mFrame == frame) goto L11;
    } else if (kind == 1) {
        tracks = animator->mTracks;
        frame = 1.0f;
        if (tracks->mFrame == frame) goto L11;
    } else {
        if (kind != 2) goto L11;
        tracks = animator->mTracks;
        frame = 2.0f;
        if (tracks->mFrame == frame) goto L11;
    }
    tracks->mFrame = frame;
    tracks->mIsFrameSet = true;
L11:;
    mAnimator->apply(mModel, 0);
}

void ObjPendant::executeDemoAppear()
{
    sead::Vector3f* duration;
    f32 x;
    f32 progress;
    u32 time = mDelayTimer.mTime;
    if (mDelayTimer.mDuration > time) {
        duration = (sead::Vector3f*)((s32)time + 1);
        mDelayTimer.mTime = (s32)duration;
    } else {
        if (!mIsVisible) {
            Shadow* shadow = mShadow;
            if (shadow) shadow->setVisible(false);
            mModel->setVisible(true);
            mIsVisible = true;
            mScale.x = 0.1f;
            mScale.y = 0.1f;
            mScale.z = 0.1f;
        }
        duration = (sead::Vector3f*)mTransitionTimer.mDuration;
        u32 time2 = mTransitionTimer.mTime;
        if ((u32)time2 < (u32)(s32)duration) {
            mTransitionTimer.mTime = (s32)time2 + 1;
            x = (f32)(u32)(s32)duration;
            duration = &mPosition;
            interpolateHermite(duration, &mMoveStart, &mMoveEnd, (f32)(u32)((s32)time2 + 1), 0.0f, 1.0f, x, -0.05f);
            u32 duration2 = mTransitionTimer.mDuration;
            if ((s32)duration2 != 0) {
                duration = (sead::Vector3f*)mTransitionTimer.mTime;
                if (duration) {
                    progress = (u32)duration2 <= (u32)(s32)duration ? 1.0f : (f32)(u32)(s32)duration * mTransitionTimer.mRate;
                    goto L3F;
                }
            }
            progress = 0.0f;
        L3F:;
            f32 progressTerm = progress * progress - progress;
            f32 blend = progress * progress - progressTerm * progress * 2.0f;
            f32 scale = 0.1f - blend * 0.1f + blend * 1.0f + (progressTerm * progress - progressTerm) * 2.0f + progressTerm * progress * 0.0f;
            mScale.x = scale;
            mScale.y = scale;
            mScale.z = scale;
        }
    }
}

void ObjPendant::enterAppear()
{
    mIsVisible = true;
    mEventStep = 1;
    mStepTimer.mDuration = 0x1A4;
    mStepTimer.mRate = 0.0023809525f;
    mStepTimer.mTime = 0;
    mTransitionTimer.mDuration = 0x1E;
    mTransitionTimer.mRate = 0.033333335f;
    mTransitionTimer.mTime = 0;
    mModel->mAlpha = 0.0f;
    mModel->setVisible(true);
}

void ObjPendant::updateModel()
{
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    Shadow* shadow = mShadow;
    if (!shadow) return;
    shadow->setPosition(&mPosition);
}

void ObjPendant::createMaterialAnimator()
{
    AnimRequest request;
    Animator* animator = createAnimator(1, true);
    mAnimator = animator;
    animator->loadResource(0, sObjPendantMaterialAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mAnimator->apply(mModel, 0);
    mAnimator->mTracks->mSpeed = 0.0f;
}

// Steps: 1 looks at the pendant as it appears, 2 starts the player's item demo, 3 waits for its end, 4 goes to the next place.
void ObjPendant::onEventCalc(Event* event)
{
    CameraParam param;
    sead::Vector3f lookAt;
    u16* cameraEvent;
    f32 x;
    u8 eventStep = mEventStep;
    if (eventStep == 2) {
        s16 appearKind = mArgs[1];
        cameraEvent = (u16*)sPlayerMgr->startGetDemo((GetItem)(appearKind == 0 ? 0x17 : (appearKind == 2 ? 0x19 : 0x18)), &mGetDemoDelegate);
        if (cameraEvent) {
            mEventStep = 3;
            MainCamera* camera = sCameraMgr->mCamera;
            copy<8>(&param, (void*)data_007099EC);
            copy<3>(&param.mAtOffset.y, (void*)data_00709A0C);
            param.mAngleY = camera->mAngleY;
            f32 distance_ = func_00115C54(&lookAt, &mPosition, (void*)&sObjPendantCameraOffset);
            CameraEvent* cameraEvent2 = mCameraEvent;
            cameraEvent2->requestWithCamera(&lookAt, &param, false);
        }
    } else {
        cameraEvent = &sMenuMgr->mFlags;
        if (eventStep == 3) {
            if (mIsGetDemoOver == 1) {
                *cameraEvent |= 4;
                cameraEvent = (u16*)sPlayerMgr->isGetDemoRunning();
                if (!cameraEvent) {
                    cameraEvent = (u16*)mCameraEvent;
                    Event* current = sEventMgr->mCurrent;
                    if (current && (s32)current == (s32)cameraEvent) {
                        MainCamera* camera2 = sCameraMgr->mCamera;
                        if (camera2) {
                            cameraEvent = (u16*)camera2->mBlendFrames;
                            if ((s32)cameraEvent >= 0) return;
                        }
                        setFlag(1, true);
                        s16 args2 = mArgs[1];
                        if (args2 == 0) {
                            bool v7 = sEventMgr->isFlagOn(0x156);
                            if (!v7) goto L8A;
                        } else if (args2 != 1 || !sEventMgr->isFlagOn(0x174)) {
                            goto L8A;
                        }
                        sEventMgr->setFlag(0x10F, true);
                    L8A:;
                        sPlayerMgr->endTelepathy(true);
                        mEventStep = 4;
                        mStepTimer.mDuration = 0x6E;
                        mStepTimer.mRate = 0.009090909f;
                        mStepTimer.mTime = 0;
                    }
                }
            }
        } else if (eventStep == 4) {
            *cameraEvent |= 4;
            u32 time = mStepTimer.mTime;
            if (mStepTimer.mDuration > time) {
                cameraEvent = (u16*)((s32)time + 1);
                mStepTimer.mTime = (s32)cameraEvent;
            } else {
                field<u16>(&param, 0x8) = 0;
                field<u8>(&param, 0x0) = 0;
                param.mAngleX = 0;
                field<u8>(&param, 0xA) = 0;
                if ((u16)mArgs[1] == 0) {
                    field<u16>(&param, 0x8) = 3;
                    param.mAngleX = 2;
                    field<u8>(&param, 0xA) = 1;
                }
                if ((u16)mArgs[1] == 1) {
                    field<u16>(&param, 0x8) = 0;
                    param.mAngleX = 0x22;
                    field<u8>(&param, 0xA) = 1;
                }
                cameraEvent = (u16*)sStageMgr->requestChange((StageLocation*)&param, cFaderKind_Wipe, false);
                if (cameraEvent) {
                    u32 time2 = mSceneChangeTimer.mTime;
                    if (mSceneChangeTimer.mDuration <= time2) {
                        mEventStep = 0;
                        u16* menuFlags = &sMenuMgr->mFlags;
                        *menuFlags &= ~2;
                        bool v14 = mCameraEvent->requestEnd(sCameraParams[89].mEndFrames);
                        if (v14) mEventStep = 0;
                        ((ActorParam*)&mParamProfile)->markRemoved();
                        mIsDead = true;
                        return;
                    }
                    cameraEvent = (u16*)((s32)time2 + 1);
                    mSceneChangeTimer.mTime = (s32)cameraEvent;
                }
            }
        } else if (eventStep == 1) {
            MainCamera* camera3 = sCameraMgr->mCamera;
            f32 angleX = flt(sCameraParams[7].mAngleX);
            f32 angleY = flt(sCameraParams[7].mAngleY);
            f32 distance = sCameraParams[7].mDistance;
            f32 levelDistance = sCameraParams[7].mStereoParam.mLevelDistance;
            f32 factor = sCameraParams[7].mStereoParam.mFactor;
            f32 x21 = data_00708BEC;
            f32 x22 = sCameraParams[7].mAtOffset.x;
            param.mFovy = sCameraParams[7].mFovy;
            (f32&)param.mAngleX = angleX;
            (f32&)param.mAngleY = angleY;
            param.mDistance = distance;
            param.mStereoParam.mLevelDistance = levelDistance;
            param.mStereoParam.mFactor = factor;
            field<f32>(&param, 0x18) = x21;
            param.mAtOffset.x = x22;
            s32 v17 = data_00708BFC;
            copy<2>(&param.mAtOffset.y, (void*)data_00708BF4);
            field<s32>(&param, 0x28) = v17;
            param.mAngleY = camera3->mAngleY;
            f32 distance2 = func_00115C54(&lookAt, &mPosition, (void*)&sObjPendantCameraOffset);
            CameraEvent* cameraEvent3 = mCameraEvent;
            cameraEvent3->requestWithCamera(&lookAt, &param, false);
            mEventStep = 0;
        }
    }
}

void ObjPendant::enterDemoDisappear()
{

}

void ObjPendant::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ObjPendant::executeDemo()
{

}

// Appears once the linked actor (the boss) is gone, or after 300 frames.
void ObjPendant::executeHide()
{
    if (isFlagOn(0) && !isFlagOn(1)) {
        if (!sActorMgr->mTable.findByPlacementId(mBossPlacementId, 0)) mStateMachine.change(cState_Appear);
        u32 time = mDelayTimer.mTime;
        if (time < mDelayTimer.mDuration) {
            mDelayTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Appear);
        }
    }
}

void ObjPendant::executeHold()
{
    f32 y = mBaseHeight + 0.5f;
    mPosition.y = y;
    s32 floatAngle = mFloatAngle;
    f32* sinEntry = &sSinCosTable[((u32)floatAngle >> 0x18) * 4];
    mPosition.y = y + (*sinEntry + sinEntry[1] * ((f32)(u32)(floatAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.25f;
    mFloatAngle = floatAngle + sObjPendantFloatAngleSpeed;
    if (mHoldFrames > 0x14) {
        if (mCameraEvent->requestEnd(sCameraParams[7].mEndFrames)) mEventStep = 0;
        mStateMachine.change(cState_Wait);
    }
    mHoldFrames++;
}

void ObjPendant::executeWait()
{
    f32 y = mBaseHeight + 0.5f;
    mPosition.y = y;
    s32 floatAngle = mFloatAngle;
    f32* sinEntry = &sSinCosTable[((u32)floatAngle >> 0x18) * 4];
    mPosition.y = y + (*sinEntry + sinEntry[1] * ((f32)(u32)(floatAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.25f;
    mFloatAngle = floatAngle + sObjPendantFloatAngleSpeed;
    if (checkHitInRoom(mShape, NULL, 0x100, NULL, NULL)) {
        if (mIsTouchEnabled) {
            mEventStep = 2;
            mStateMachine.change(cState_GetDemo);
            mModel->setVisible(false);
            updateModel();
        }
    } else {
        mIsTouchEnabled = true;
    }
}

ObjPendant::ObjPendant(ActorParam* param)
    : Actor(param), mShape(createShape(0)), mHalfHeight(getShapeHalfSize(0, 1))
{
    s32 eventArg[9];
    f32 x;
    f32 z;
    f32 y;
    mHoldFrames = 0;
    mIsVisible = true;
    unk412 = 0;
    mIsGetDemoOver = false;
    mEventStep = 0;
    mBaseHeight = 0.0f;
    mFloatAngle = 0;
    mStateMachine.mOwner = NULL;
    f32 x5 = sead::Vector3f::ones.x;
    f32 vector3f = flt((s32)data_007A9258);
    mScale.z = flt((s32)data_007A925C);
    mScale.x = x5;
    mScale.y = vector3f;
    mMoveEnd = mPosition;
    mMoveStart = mPosition;
    mModel = NULL;
    mAnimator = NULL;
    mCameraEvent = new CameraEvent("\203\171\203\223\203\137\203\223\203\147\203\103\203\170\203\223\203\147" /* ペンダントイベント */, mId, 5, true);
    mWaitEvent = new WaitEvent(mId, 7);
    copy<2>((void*)mGetDemoDelegate.mFunction, (void*)data_006A24D0);
    mGetDemoDelegate.mOwner = this;
    mShadow = createShadow(0);
    mDelayTimer.mTime = 0;
    mDelayTimer.mDuration = 0;
    mDelayTimer.mRate = 1.0f;
    mStepTimer.mTime = 0;
    mStepTimer.mDuration = 0;
    mStepTimer.mRate = 1.0f;
    mTransitionTimer.mTime = 0;
    mTransitionTimer.mDuration = 0;
    mTransitionTimer.mRate = 1.0f;
    mSceneChangeTimer.mTime = 0;
    mSceneChangeTimer.mDuration = 0x32;
    mSceneChangeTimer.mRate = 1.0f;
    mBossPlacementId = 0;
    mIsTouchEnabled = false;
    if (mFlagNums[1] != 0 && isFlagOn(1)) {
        mIsDead = true;
    } else {
        mModel = createModel(1, 0, 0, true, 0, 0);
        createMaterialAnimator();
        setKind((u8)(u16)mArgs[1]);
        Shadow* shadow = mShadow;
        if (shadow) shadow->followActor();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 9;
        mStateMachine.initialize(this, 9);
        mStateMachine.registerState(cState_Hide, "cState_Hide", &ObjPendant::enterHide, &ObjPendant::executeHide, NULL);
        mStateMachine.registerState(cState_Appear, "cState_Appear", &ObjPendant::enterAppear, &ObjPendant::executeAppear, NULL);
        mStateMachine.registerState(cState_Hold, "cState_Hold", &ObjPendant::enterHold, &ObjPendant::executeHold, NULL);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjPendant::enterWait, &ObjPendant::executeWait, NULL);
        mStateMachine.registerState(cState_Exist, "cState_Exist", &ObjPendant::enterExist, &ObjPendant::executeExist, NULL);
        mStateMachine.registerState(cState_GetDemo, "cState_GetDemo", NULL, &ObjPendant::executeGetDemo, NULL);
        mStateMachine.registerState(cState_Demo, "cState_Demo", &ObjPendant::enterDemo, &ObjPendant::executeDemo, NULL);
        mStateMachine.registerState(cState_DemoAppear, "cState_DemoAppear", &ObjPendant::enterDemoAppear, &ObjPendant::executeDemoAppear, NULL);
        mStateMachine.registerState(cState_DemoDisappear, "cState_DemoDisappear", &ObjPendant::enterDemoDisappear, &ObjPendant::executeDemoDisappear, NULL);
        if ((u16)mArgs[2] == 1) {
            mStateMachine.change(cState_Demo);
            Actor* pedestal = sActorMgr->mTable.findById(mParentId);
            if (pedestal) {
                s32 pendantIndex = data_006F818C[mArgs[1]];
                field<s32>(pedestal, safeIndex(pendantIndex, 3) * 4 + 0x4E4) = mId;
            }
        } else if (mFlagNums[0] != 0 && !isFlagOn(0)) {
            mStateMachine.change(cState_Hide);
        } else {
            mStateMachine.change(cState_Exist);
        }
        CollisionShape* shape = mShape;
        if (shape) {
            z = mPosition.z;
            f32 centerY = mPosition.y + mHalfHeight;
            shape->mPosition.x = mPosition.x;
            shape->mPosition.y = centerY;
            shape->mPosition.z = z;
            mShape->update();
        }
        new (eventArg) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
        s16 args = mArgs[1];
        if (args == 0) {
            field<s32>(eventArg, 0x18) = 0;
        } else if (args == 1) {
            field<s32>(eventArg, 0x18) = 1;
        } else {
            field<s32>(eventArg, 0x18) = 2;
        }
        ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)eventArg, this);
        y = mPosition.y;
        mBaseHeight = y;
        mPosition.y = y + 0.5f;
        updateModel();
        registerEventReceiver();
    }
}

ObjPendant::~ObjPendant()
{

}

bool ObjPendant::isInRange()
{
    return Actor::isInRange();
}
