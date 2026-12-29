#include "Actor/Npc/NpcBlacksmithWifeUra.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBlacksmithWifeUraStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0070D9F0;
extern sead::Color4u8 sNpcBlacksmithWifeUraFilterColor;

bool NpcBlacksmithWifeUra::updateTalkAction(s32 action)
{
    sead::Vector3f limit;
    if (action == 0) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2) {
            u16 talkActionStep = mTalkActionStep;
            if (talkActionStep == 0) {
                if (mWakeUpFrames == 0xAF) {
                    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                    f32 x = playerPosition->x;
                    f32 y = playerPosition->y;
                    mCameraAt.z = playerPosition->z;
                    mCameraAt.x = x;
                    mCameraAt.y = y;
                    mCameraAt.x -= 1.5f;
                    mCameraAt.z -= 1.0f;
                    mCameraAt.y += 1.0f;
                    MainCamera* camera = sCameraMgr2->mCamera;
                    if (camera) {
                        mCameraParam.mFovy = sCameraParams[70].mFovy;
                        mCameraParam.mAngleX = sCameraParams[70].mAngleX;
                        mCameraParam.mAngleY = sCameraParams[70].mAngleY;
                        mCameraParam.mDistance = sCameraParams[70].mDistance;
                        mCameraParam.mStereoParam = sCameraParams[70].mStereoParam;
                        mCameraParam.mAtOffset = sCameraParams[70].mAtOffset;
                        mCameraParam.mStartFrames = sCameraParams[70].mStartFrames;
                        mCameraParam.mEndFrames = sCameraParams[70].mEndFrames;
                        limit.x = -1.0f;
                        limit.y = 0.0f;
                        limit.z = -1.0f;
                        camera->moveTo(&mCameraRequest, &mCameraAt, &mCameraParam, 0, 0, &limit);
                    }
                }
                u16 wakeUpFrames = mWakeUpFrames;
                if (wakeUpFrames != 0) {
                    mWakeUpFrames = wakeUpFrames - 1;
                    return false;
                }
                FilterMgr* sFilterMgr2 = sFilterMgr;
                if (sFilterMgr2) sFilterMgr2->endExtraFilter(0x12C);
            } else {
                if (talkActionStep != 1) {
                    if (talkActionStep != 2) return false;
                    MainCamera* camera3 = sCameraMgr2->mCamera;
                    if (!camera3 || camera3->mBlendFrames < 0) return true;
                    return false;
                }
                MainCamera* camera2 = sCameraMgr2->mCamera;
                if (camera2) camera2->CameraBase::release(&mCameraRequest, 0x1F4, 0);
            }
            mTalkActionStep++;
            return false;
        }
    }
    return true;
}

void NpcBlacksmithWifeUra::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcBlacksmithWifeUra::onEventCalc(Event* event)
{
    if (!mTalksAfterGameOver) {
        TalkActor::onEventCalc(event);
        return;
    }
    mTalksAfterGameOver = false;
    startTalk(&sNpcBlacksmithWifeUraAfterGameOverTalk);
}

NpcBlacksmithWifeUra::NpcBlacksmithWifeUra(ActorParam* param)
    : NpcBlacksmithWifeUraStateBase(param, 0, -1, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mColorFade(), mCameraRequest(0)
{
    f32 x;
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x9F0) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0xA00) = 0;
    mWakeUpFrames = 0;
    mTalksAfterGameOver = false;
    unkA08 = 0;
    initAnim(3, 0, "\222\142\226\350\211\256\202\314\215\310\201\151\210\305\201\152" /* 鍛冶屋の妻（闇） */, &sNpcBlacksmithWifeUraAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcBlacksmithWifeUra::enterWait, &NpcBlacksmithWifeUra::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcBlacksmithWifeUra::enterWalk, &NpcBlacksmithWifeUra::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcBlacksmithWifeUra::enterEvent, &NpcBlacksmithWifeUra::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcBlacksmithWifeUra::enterEventEnd, &NpcBlacksmithWifeUra::executeEventEnd, &NpcBlacksmithWifeUra::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcBlacksmithWifeUra::enterHide, &NpcBlacksmithWifeUra::executeHide, &NpcBlacksmithWifeUra::exitHide);
    changeState(mFirstState, 0);
    setParam(&sNpcBlacksmithWifeUraParam);
    updateModel();
    if (isFlagOn(0) && !isFlagOn(1)) {
        if ((data_0070D9F0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070D9F0) != 0) {
            sNpcBlacksmithWifeUraFilterColor.r = 0xFF;
            sNpcBlacksmithWifeUraFilterColor.g = 0xFF;
            sNpcBlacksmithWifeUraFilterColor.b = 0xFF;
            sNpcBlacksmithWifeUraFilterColor.a = 0xFF;
        }
        FilterMgr* sFilterMgr2 = sFilterMgr;
        if (sFilterMgr2) sFilterMgr2->startExtraFilter("Environment/GlassFilter.bch", &sNpcBlacksmithWifeUraFilterColor, -1);
        mWakeUpFrames = 0xAF;
        mColorFade.start(1, 0x15E, 0x190, cColorFadeColor_Black, 3, true);
    }
    if (sPlayerMgr->isRentItemBack()) {
        sPlayerMgr->setRentItemBack(false);
        mTalksAfterGameOver = true;
    }
}

NpcBlacksmithWifeUra::~NpcBlacksmithWifeUra()
{

}

bool NpcBlacksmithWifeUra::updateWait(bool looksAtPlayer)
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

void NpcBlacksmithWifeUra::enterWait()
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

void NpcBlacksmithWifeUra::executeWait()
{
    updateWait(true);
}
