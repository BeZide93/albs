#include "Actor/Npc/NpcWoodGirl.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/NpcWoodGirlStateBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojSagesPlaceStep.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/TagSageRoomCameraMgr.hpp"
#include "Camera/TagSageRoomCameraMgrTriForce.hpp"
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

extern s32 data_0070F038;
extern sead::Color4u8 data_0070F03C;

bool NpcWoodGirl::updateTalkAction(s32 action)
{
    u8 kind = mKind;
    if (kind == 1) return updateOpeningAction(action);
    if (kind != 0xA) return true;
    return updateSageAction(action);
}

void NpcWoodGirl::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    updateModel();
}

void NpcWoodGirl::executeSurprise()
{

}

void NpcWoodGirl::enterSurprise()
{

}

// Actions 4 to 7: finds the Triforce of Courage, finds the step and the camera, strikes the sages' poses, lets the step appear.
bool NpcWoodGirl::updateSageAction(s32 action)
{
    s32 v;
    if (!sActorMgr) {
        v = 1;
    } else {
        if ((u32)(action - 4) >= 4) return updateSageTalkAction(action);
        if (action == 4) {
            findTriForce(false);
        } else {
            if (action != 5) {
                if (action == 6) {
                    if (mTalkActionStep == 0) {
                        NpcBase::startAllSagePoses(2);
                        mTalkActionStep++;
                    } else if (mAnim == mFollowingAnim) {
                        goto L56;
                    }
                } else {
                    if (action != 7) goto L56;
                    u16 talkActionStep = mTalkActionStep;
                    ActorTable* actorTable = &sActorMgr->mTable;
                    if (talkActionStep == 0) {
                        Actor* actor = actorTable->findById(mSagesPlaceStepHandle);
                        if (actor) {
                            ((MojSagesPlaceStep*)actor)->appear();
                            mTalkActionStep++;
                        }
                    } else if (talkActionStep == 1) {
                        Actor* actor2 = actorTable->findById(mSagesPlaceStepHandle);
                        if (actor2 && ((MojSagesPlaceStep*)actor2)->isAppearEnd()) {
                            NpcBase::endAllSagePoses();
                            goto L56;
                        }
                    }
                }
                return false;
            }
            if (mTalkActionStep == 0) {
                unk9C7 = 1;
                findSageCamera();
                findSagesPlaceStep();
            }
        }
    L56:;
        mTalkActionStep = 0;
        v = 1;
    }
    return v;
}

// Holds the camera on the player behind the glass filter, then takes both away.
bool NpcWoodGirl::updateOpeningAction(s32 action)
{
    sead::Vector3f direction;
    MainCamera* camera2;
    if (action == 0) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        if (sCameraMgr2) {
            u16 talkActionStep = mTalkActionStep;
            if (talkActionStep == 0) {
                if (mOpeningTimer == 0xAF) {
                    unkA08 = 0.0f;
                    MainCamera* camera = sCameraMgr2->mCamera;
                    if (!camera) goto L5F;
                    mCameraParam.mFovy = sCameraParams[69].mFovy;
                    mCameraParam.mAngleX = sCameraParams[69].mAngleX;
                    mCameraParam.mAngleY = sCameraParams[69].mAngleY;
                    mCameraParam.mDistance = sCameraParams[69].mDistance;
                    mCameraParam.mStereoParam = sCameraParams[69].mStereoParam;
                    mCameraParam.mAtOffset = sCameraParams[69].mAtOffset;
                    mCameraParam.mStartFrames = sCameraParams[69].mStartFrames;
                    mCameraParam.mEndFrames = sCameraParams[69].mEndFrames;
                    mCameraDistance = mCameraParam.mDistance;
                    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                    f32 x = playerPosition->x;
                    f32 y = playerPosition->y;
                    mCameraTarget.z = playerPosition->z;
                    mCameraTarget.x = x;
                    mCameraTarget.y = y;
                    mCameraTarget.x -= 1.5f;
                    mCameraTarget.z -= 1.0f;
                    mCameraTarget.y += 1.0f;
                    direction.x = -1.0f;
                    direction.y = 0.0f;
                    direction.z = -1.0f;
                    camera->moveTo(&mCameraRequest, &mCameraTarget, &mCameraParam, 0, 0, &direction);
                }
                if (mOpeningTimer == 0) {
                    FilterMgr* sFilterMgr2 = sFilterMgr;
                    if (!sFilterMgr2) goto L75;
                    sFilterMgr2->endExtraFilter(0x12C);
                    goto L75;
                }
            L5F:;
                mOpeningTimer--;
                return false;
            }
            if (talkActionStep != 1) {
                if (talkActionStep != 2) return false;
                MainCamera* camera3 = sCameraMgr2->mCamera;
                if (!camera3 || camera3->mBlendFrames < 0) return true;
                return false;
            }
            camera2 = sCameraMgr2->mCamera;
            if (camera2) camera2->CameraBase::release(&mCameraRequest, 0x190, 0);
        L75:;
            mTalkActionStep++;
            return false;
        }
    } else if (action == 1 && mIsTurning) {
        return false;
    }
    return true;
}

NpcWoodGirl::NpcWoodGirl(ActorParam* param)
    : NpcWoodGirlStateBase(param, 0, 6, handedUp((NpcModelInfo){.mType = 0, .mModelIndex = 0, .mIndex = 0, .mInteractShapeIndex = 0, .unkD = 1})), mFade(), mCameraRequest(0)
{
    f32 x;
    mOpeningTimer = 0;
    mKind = 0;
    unk9C7 = 0;
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x9F4) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0xA04) = 0;
    unkA08 = 0.0f;
    mCameraDistance = 0.0f;
    s32 v = (u8)(u16)mArgs[3];
    mKind = v;
    if (v == 1) {
        bool v2 = isFlagOn(0);
        if (v2 && !isFlagOn(1)) {
            if ((data_0070F038 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070F038) != 0) {
                data_0070F03C.r = 0xFF;
                data_0070F03C.g = 0xFF;
                data_0070F03C.b = 0xFF;
                data_0070F03C.a = 0xFF;
            }
            FilterMgr* sFilterMgr2 = sFilterMgr;
            if (sFilterMgr2) sFilterMgr2->startExtraFilter("Environment/GlassFilter.bch", &data_0070F03C, -1);
            mOpeningTimer = 0xAF;
            mFade.start(1, 0x15E, 0x190, cColorFadeColor_Black, 3, true);
        }
    } else if (v == 2) {
        mPosition.y += -0.5f;
        mInteractOffset.y = 0.2f;
        mTalkAnim = 5;
        mWaitAnim = 4;
        mNpcFlags |= 16;
    }
    initAnim(7, 0, "\222\142\226\350\211\256\202\314\221\247\216\161" /* 鍛冶屋の息子 */, &sNpcWoodGirlAnimTable[0]);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcWoodGirl::enterWait, &NpcWoodGirl::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcWoodGirl::enterWalk, &NpcWoodGirl::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcWoodGirl::enterEvent, &NpcWoodGirl::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcWoodGirl::enterEventEnd, &NpcWoodGirl::executeEventEnd, &NpcWoodGirl::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcWoodGirl::enterHide, &NpcWoodGirl::executeHide, &NpcWoodGirl::exitHide);
    mStateMachine.registerState(cState_Surprise, "cState_Surprise", &NpcWoodGirl::enterSurprise, &NpcWoodGirl::executeSurprise, NULL);
    if (mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(mFirstState, 0);
    }
    setParam(&sNpcWoodGirlParam);
    u8 kind = mKind;
    if (kind == 2) {
        setShapeRadius(mInteractShape, 1.0f);
    } else if (kind == 0xA) {
        setShapeRadius(mInteractShape, 2.0f);
    }
    mRunSpeed = mKind == 3 ? 0.06f : 0.1f;
    updateModel();
}

NpcWoodGirl::~NpcWoodGirl()
{

}

void MojSagesPlaceStep::appear()
{
    mStateMachine.change(cState_Appear);
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_TagSageRoomCameraMgr, sActorMgr2->mTable.mActors);
    ActorBase* p2 = *p;
    TagSageRoomCameraMgr* tagSageRoomCameraMgr = sead::DynamicCast<TagSageRoomCameraMgr>(p2);
    if (!tagSageRoomCameraMgr) return;
    tagSageRoomCameraMgr->advance();
}

void NpcBase::findSagesPlaceStep()
{
    ActorBase* actor;
    if (mSagesPlaceStepHandle == 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** p = sActorMgr2->findNextActor(cActorId_MojSagesPlaceStep, sActorMgr2->mTable.mActors);
            if (sActorMgr2->mTable.mEnd != p) {
                for (;;) {
                    actor = *p;
                    if (actor) break;
                    p = sActorMgr2->findNextActor(cActorId_MojSagesPlaceStep, &p[1]);
                    if (sActorMgr2->mTable.mEnd == p) return;
                }
                mSagesPlaceStepHandle = actor->mId;
            }
        }
    }
}

void NpcBase::findSageCamera()
{
    ActorBase* actor;
    if (mSageCameraHandle == 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** p = sActorMgr2->findNextActor(cActorId_TagSageRoomCameraMgr, sActorMgr2->mTable.mActors);
            if (sActorMgr2->mTable.mEnd != p) {
                for (;;) {
                    actor = *p;
                    if (actor) break;
                    p = sActorMgr2->findNextActor(cActorId_TagSageRoomCameraMgr, &p[1]);
                    if (sActorMgr2->mTable.mEnd == p) return;
                }
                mSageCameraHandle = actor->mId;
            }
        }
    }
}

void NpcBase::endAllSagePoses()
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        s32 i = 0;
        s32 v = i;
        for (;;) {
            s32 actorId = sSageActorIds[v];
            ActorBase** p = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
            while (sActorMgr2->mTable.mEnd != p) {
                ActorBase* actor = *p;
                if (actor) vcall<void>(actor, 0xA0);
                p = sActorMgr2->findNextActor(actorId, &p[1]);
            }
            i++;
            if (i >= 7) break;
            v = (u32)i >= 7 ? 0 : i;
        }
    }
}

void NpcWoodGirl::onEventCalc(Event* event)
{
    if (mKind == 0xA) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

void NpcBase::findTriForce(bool linksBack)
{
    ActorBase* actor;
    if (mTriForceHandle == 0) {
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorBase** p = sActorMgr2->findNextActor(cActorId_ObjTriForceBrave, sActorMgr2->mTable.mActors);
            if (sActorMgr2->mTable.mEnd != p) {
                for (;;) {
                    actor = *p;
                    if (actor) break;
                    p = sActorMgr2->findNextActor(cActorId_ObjTriForceBrave, &p[1]);
                    if (sActorMgr2->mTable.mEnd == p) return;
                }
                mTriForceHandle = actor->mId;
                field<s32>(actor, 0x3E8) = mAngle;
                if (linksBack) field<s32>(actor, 0x4C0) = mId;
            }
        }
    }
}

void NpcWoodGirl::onTalkEnd()
{
    if (unk9C7 != 0) unk9C7 = 0;
    NpcWoodGirlStateBase::onTalkEnd();
}

bool NpcWoodGirl::updateWait(bool looksAtPlayer)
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

void NpcWoodGirl::enterWait()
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

void NpcWoodGirl::executeWait()
{
    updateWait(true);
}
