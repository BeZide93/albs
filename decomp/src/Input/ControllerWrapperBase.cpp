#include "Input/ControllerBase.hpp"

#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Input/Controller.hpp"
#include "Input/ControllerWrapperBase.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

bool sead::ControllerBase::isIdleBase()
{
    return (s32)mPadHold == 0 && (s32)(mPointerFlag & 1) == 0 && mLeftStick.x == sVector2Zero.x && mLeftStick.y == sVector2Zero.y && mRightStick.x == sVector2Zero.x && mRightStick.y == sVector2Zero.y && mLeftAnalogTrigger == 0.0f && mRightAnalogTrigger == 0.0f ? 1 : 0;
}

void sead::ControllerWrapperBase::setIdle()
{
    mBase.setIdleBase();
}

bool sead::ControllerWrapperBase::isIdle()
{
    return mBase.isIdleBase();
}

sead::ControllerWrapperBase::ControllerWrapperBase()
    : mBase(0x1C, -1, -1, 0xF)
{
    mController = NULL;
    mIsEnabled = true;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
}

sead::ControllerWrapperBase::~ControllerWrapperBase()
{
    sead::Controller* controller = mController;
    if (controller) {
        ((sead::ListNode*)((u8*)this + controller->mWrappersOffset))->erase();
        controller->mWrappers.mCount--;
        mController = NULL;
    }
}
