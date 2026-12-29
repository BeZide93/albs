#include "Actor/Object/MojDoorWallHideBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/DoorBase.hpp"
#include "Actor/Object/MojDoorWallHideBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchDoorBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void MojDoorWallHideBase::enterWait()
{

}

void MojDoorWallHideBase::executeOpenFocus()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        ((ActorParam*)&mParamProfile)->markRemoved();
        mIsDead = true;
    }
}

void MojDoorWallHideBase::executeRejectWall()
{
    if ((s32)mStateMachine.mTimer <= 0x1E) return;
    mStateMachine.change(cState_Open);
}

void MojDoorWallHideBase::enterOpenFocus()
{
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
}

void MojDoorWallHideBase::enterRejectWall()
{

}

// Makes the player leave the wall when they are merged into one of the MojDoorWallHide doors; returns whether they were.
bool rejectPlayerFromWall()
{
    if (sPlayerMgr->isPlayerScaled()) {
        s32 actorId = sPlayerMgr->mWallInfo->mActorId;
        if (actorId != 0) {
            Actor* actor = sActorMgr->mTable.findById(actorId);
            s32 actorId2 = actor->getActorId();
            if (actorId2 != cActorId_MojDoorWallHideWater) {
                s32 actorId3 = actor->getActorId();
                if (actorId3 != cActorId_MojDoorWallHideDokuro) {
                    s32 actorId4 = actor->getActorId();
                    if (actorId4 != cActorId_MojDoorWallHideCastle) return false;
                }
            }
            sPlayerMgr->requestWallOut(true);
            return true;
        }
    }
    return false;
}

bool MojDoorWallHideBase::isInRange()
{
    s32 v2 = DoorBase::isInRange();
    mModel->setVisible(v2);
    return v2;
}

void MojDoorWallHideBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void MojDoorWallHideBase::executeOpen()
{
    updateAnims();
    mModel->updateMatrix();
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_OpenFocus);
    }
}

void MojDoorWallHideBase::executeWait()
{
    if ((u16)mArgs[0] == 1) {
        if (mIsOpenRequested) {
            if (!rejectPlayerFromWall()) {
                mStateMachine.change(cState_Open);
            } else {
                mStateMachine.change(cState_RejectWall);
            }
            setFlag(0, true);
            mIsOpenRequested = false;
        }
    } else if (isFlagOn(0)) {
        if (!rejectPlayerFromWall()) {
            mStateMachine.change(cState_Open);
            return;
        }
        mStateMachine.change(cState_RejectWall);
    }
}

MojDoorWallHideBase::MojDoorWallHideBase(ActorParam* param)
    : SwitchDoorBase(param)
{
    mStateMachine.mOwner = NULL;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    unk4F0 = 0;
    if (isFlagOn(0)) {
        mIsDead = true;
    } else {
        initAnimator(1);
        setAnimResource(0, sMojDoorWallHideAnimNames[0]);
        startAnimator();
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 4;
        mStateMachine.initialize(this, 4);
        mStateMachine.registerState(cState_Wait, "cState_Wait", &MojDoorWallHideBase::enterWait, &MojDoorWallHideBase::executeWait, NULL);
        mStateMachine.registerState(cState_RejectWall, "cState_RejectWall", &MojDoorWallHideBase::enterRejectWall, &MojDoorWallHideBase::executeRejectWall, NULL);
        mStateMachine.registerState(cState_Open, "cState_Open", &MojDoorWallHideBase::enterOpen, &MojDoorWallHideBase::executeOpen, NULL);
        mStateMachine.registerState(cState_OpenFocus, "cState_OpenFocus", &MojDoorWallHideBase::enterOpenFocus, &MojDoorWallHideBase::executeOpenFocus, NULL);
        mStateMachine.change(cState_Wait);
        mIsOpened = false;
    }
}
