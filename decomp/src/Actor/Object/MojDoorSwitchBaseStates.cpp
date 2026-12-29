#include "Actor/ActorModel.hpp"
#include "Actor/Object/MojDoorSwitchBase.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojDoorSwitchBase::executeClose()
{
    s32 openSound[2];
    s32 closeSound[2];
    checkHitInRoom(mPushShape, (ContactDelegate*)&mPushDelegate, 0x100, NULL, NULL);
    s32 v3 = (s32)data_006F5988;
    if ((u16)mArgs[0] == 1) {
        if ((s32)mStateMachine.mTimer != 0) {
            field<s32>(((sead::SafeString*)closeSound), 0x0) = v3;
            ((sead::SafeString*)closeSound)->mStringTop = "SE_Door_CLOSE";
            playSE((*(sead::SafeString*)closeSound), NULL);
            playAnim(1);
            playSubAnim(1);
            mModel->setVisible(true);
            mStateMachine.change(cState_TurnBack);
        }
    } else {
        if (!mIsOpenSoundOn) {
            field<s32>(((sead::SafeString*)openSound), 0x0) = v3;
            ((sead::SafeString*)openSound)->mStringTop = "SE_Door_OPEN";
            playSE((*(sead::SafeString*)openSound), NULL);
            mIsOpenSoundOn = true;
        }
        v3 = isAnimEnd();
        if (v3 != 0) {
            updateCollisionBody();
            mStateMachine.change(cState_CloseStay);
            mHasClosed = true;
        }
    }
}

void MojDoorSwitchBase::exitOpen(s32 next)
{
    mIsOpenSoundOn = false;
}

void MojDoorSwitchBase::enterOpen()
{
    mIsOpened = true;
    if (!mIsFollower && (u8)mStateMachine.mPrevState != cState_WaitOpened) mIsEventRequested = true;
    updateCollisionBody();
    playAnim(0);
    playSubAnim(0);
    setAnimSpeed(1.0f);
    setSubAnimSpeed(1.0f);
    s32 frames = toUInt(getAnimEndFrame());
    mTimer.mDuration = frames;
    if (frames == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mTimer.mTime = 0;
}
