#include "Input/Controller.hpp"
#include "Input/ControllerMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::Controller::calc()
{
    s32 idleFrame;
    u32 padHold = mBase.mPadHold;
    s32 wasPointerOn = mBase.mPointerFlag & 1;
    calcImpl();
    mBase.updateDerivativeParams(padHold, wasPointerOn);
    sead::ListNode* next = mAddons.mStartEnd.mNext;
    s32 addonsOffset = mAddonsOffset;
    s32 isAddonIdle = 1;
    for (;;) {
        s32 addon = (s32)((u8*)next + -addonsOffset);
        if (addon == (s32)((u8*)this + -mAddonsOffset + 0x13C)) break;
        if (vcall<s32>(addon, 0x10) != 0) isAddonIdle = 0;
        next = (sead::ListNode*)field<s32>(addon, addonsOffset + 0x4);
    }
    if (isAddonIdle != 0 && isIdle()) {
        idleFrame = mBase.mIdleFrame + 1;
    } else {
        idleFrame = 0;
    }
    mBase.mIdleFrame = idleFrame;
    sead::ListNode* next2 = mWrappers.mStartEnd.mNext;
    s32 wrappersOffset = mWrappersOffset;
    for (;;) {
        s32 wrapper = (s32)((u8*)next2 + -wrappersOffset);
        if (wrapper == (s32)((u8*)this + -mWrappersOffset + 0x14C)) break;
        vcall<void>(wrapper, 0x10, padHold, wasPointerOn);
        next2 = (sead::ListNode*)field<s32>(wrapper, wrappersOffset + 0x4);
    }
}

sead::Controller::Controller(sead::ControllerMgr* mgr)
    : mBase(0x1C, 0x14, 0x18, 0xF)
{
    mId = 0;
    mMgr = mgr;
    mAddons.mStartEnd.mNext = &mAddons.mStartEnd;
    mAddons.mCount = 0;
    mAddons.mStartEnd.mPrev = &mAddons.mStartEnd;
    mWrappers.mStartEnd.mNext = &mWrappers.mStartEnd;
    mWrappers.mCount = 0;
    mWrappers.mStartEnd.mPrev = &mWrappers.mStartEnd;
    mAddonsOffset = 4;
    mWrappersOffset = 0x148;
}

bool sead::Controller::isIdle()
{
    return mBase.isIdleBase();
}

bool sead::Controller::isConnected()
{
    return true;
}
