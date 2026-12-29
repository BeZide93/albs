#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjHookShot::executeHookedSwitchPull()
{
    s32 ba4[26];
    f32 x80;
    f32 y;
    f32 z;
    f32 speed = 0.7f;
    mHookedSwitch->getMove((sead::Vector3f*)ba4);
    mTipPosition.setAdd(mTipPosition, *(sead::Vector3f*)ba4);
    mPrevTipPosition.setAdd(mPrevTipPosition, *(sead::Vector3f*)ba4);
    updateChainShapes();
    copy<3>(ba4, (void*)&sead::Vector3f::zero);
    if (mSwitchFrames < 0xA) {
        ((sead::Vector3f*)((s32)ba4 + 0x24))->setDiv(mSwitchOffset, 10.0f);
        f32 x17 = field<f32>(ba4, 0x28);
        f32 x18 = field<f32>(ba4, 0x2C);
        field<f32>(ba4, 0x0) = field<f32>(ba4, 0x24);
        field<f32>(ba4, 0x4) = x17;
        field<f32>(ba4, 0x8) = x18;
        mTipPosition.setAdd(mTipPosition, *(sead::Vector3f*)ba4);
        mPrevTipPosition.setAdd(mPrevTipPosition, *(sead::Vector3f*)ba4);
        updateChainShapes();
        field<s32>(ba4, 0x38) = field<s32>(ba4, 0x0);
        field<f32>(ba4, 0x3C) = 0.0f;
        field<f32>(ba4, 0x40) = 0.0f;
        mChainStartPosition.setAdd(mChainStartPosition, *(sead::Vector3f*)((s32)ba4 + 0x38));
        field<f32>(ba4, 0x4) = 0.0f;
        if (mSwitchOffset.z < 0.0f) field<f32>(ba4, 0x8) = 0.0f;
        f32 x35 = mStartOffset.x;
        z = mStartOffset.z;
        f32 x36 = 1.0f - 1.0f / (f32)(0xA - mSwitchFrames);
        sinCos((f32*)((s32)ba4 + 0x44), (f32*)((s32)ba4 + 0x58), mAngle);
        f32 x41 = field<f32>(ba4, 0x44) * 0.5f;
        f32 x42 = field<f32>(ba4, 0x58) * 0.5f;
        y = mStartOffset.y;
        mStartOffset.x = x41 + (mStartOffset.x - x41) * x36;
        mStartOffset.y = 0.0f + (mStartOffset.y - 0.0f) * x36;
        f32 x43 = x42 + (mStartOffset.z - x42) * x36;
        mStartOffset.z = x43;
        mStartOffset.y = y;
        mChainStartPosition.z = x43 - z + mChainStartPosition.z;
        field<f32>(ba4, 0x0) = field<f32>(ba4, 0x0) - (mStartOffset.x - x35);
        ((sead::Vector3f*)((s32)ba4 + 0x28))->setSub(mChainStartPosition, mTipPosition);
        f32 x48 = field<f32>(ba4, 0x28);
        f32 x49 = field<f32>(ba4, 0x30);
        if (x48 * x48 + x49 * x49 > 64.0f) {
            s32 v5 = field<s32>(ba4, 0x2C);
            field<f32>(ba4, 0x2C) = 0.0f;
            setLength((sead::Vector3f*)((s32)ba4 + 0x28), 8.0f);
            field<s32>(ba4, 0x2C) = v5;
            copy<3>((void*)((s32)ba4 + 0x4C), &mChainStartPosition);
            mChainStartPosition.setAdd(mTipPosition, *(sead::Vector3f*)((s32)ba4 + 0x28));
            ((sead::Vector3f*)((s32)ba4 + 0x5C))->setSub(mChainStartPosition, *(sead::Vector3f*)((s32)ba4 + 0x4C));
            copy<3>((void*)((s32)ba4 + 16), (void*)((s32)ba4 + 0x5C));
            ((sead::Vector3f*)ba4)->setAdd(*(sead::Vector3f*)ba4, *(sead::Vector3f*)((s32)ba4 + 16));
        }
        field<s32>(ba4, 0x20) = 0;
        sPlayerMgr->addCarryMove((sead::Vector3f*)ba4, (s32*)((s32)ba4 + 32));
        mSwitchFrames++;
    }
    if (!sPlayerMgr->isLettingGoOfHookShot()) {
        if (!sPlayerMgr->isHookShotPullDone()) {
            if (!sPlayerMgr->isUsingHookShot()) {
                finish(false, false);
                return;
            }
        } else if ((u8)mStateMachine.mState == cState_HookedSwitchPull) {
            sinCos((f32*)ba4, (f32*)((s32)ba4 + 4), mAngle);
            f32 x78 = field<f32>(ba4, 0x0);
            f32 x79 = field<f32>(ba4, 0x4);
            mVelocity.y = 0.0f;
            x80 = x79 * 0.8f;
            mVelocity.x = x78 * 0.8f;
            goto LE4;
        }
    } else {
        s8 state = mStateMachine.mState;
        if (state == 0) goto LE5;
        if (state == 1) {
            if (!mIsReturning && (s32)mStateMachine.mTimer <= 1) mIsReturning = true;
        } else if (state == 6) {
            sinCos((f32*)ba4, (f32*)((s32)ba4 + 4), mAngle);
            f32 x85 = field<f32>(ba4, 0x0);
            if (!mIsLv2) speed = 0.4f;
            x80 = field<f32>(ba4, 0x4) * speed;
            mVelocity.x = x85 * speed;
            mVelocity.y = 0.0f;
            goto LE4;
        }
    }
    return;
LE4:;
    mVelocity.z = x80;
LE5:;
    mStateMachine.change(cState_Return);
    mIsReturning = true;
}

void ObjHookShot::enterReturnPutAway()
{
    putAway();
}

void ObjHookShot::enterHookedSwitchPull()
{
    sead::Vector3f grip;
    s32 angle[3];
    f32 x;
    sPlayerMgr->startHookShotPull(mHookedSwitch);
    field<s32>(angle, 0x0) = 0;
    PullSwitchBase* hookedSwitch = mHookedSwitch;
    hookedSwitch->getPullPosition(&grip, (s32*)angle);
    grip.y += 1.04f;
    grip.z += -0.17f;
    mSwitchOffset.setSub(grip, mTipPosition);
    mSwitchFrames = 0;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playSE(sead::SafeString("SE_HookShot_GRAB"), NULL);
}
