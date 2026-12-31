#include "Input/ControllerWrapperRegister.hpp"

#include "Input/Controller.hpp"
#include "Input/ControllerWrapperBase.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void sead::ControllerWrapperBase::unregister()
{
    sead::Controller* controller = mController;
    if (controller) {
        ((sead::ListNode*)((u8*)this + controller->mWrappersOffset))->erase();
        controller->mWrappers.mCount--;
        mController = NULL;
    }
}

void sead::ControllerWrapperBase::registerWith(sead::Controller* controller, bool copiesRepeat)
{
    sead::Controller* controller2 = mController;
    if (controller2) {
        ((sead::ListNode*)((u8*)this + controller2->mWrappersOffset))->erase();
        controller2->mWrappers.mCount--;
        mController = NULL;
    }
    controller->mWrappers.mStartEnd.insertFront((sead::ListNode*)((u8*)this + controller->mWrappersOffset));
    controller->mWrappers.mCount++;
    mController = controller;
    if (!copiesRepeat) return;
    memcpy((void*)mBase.mRepeatDelays, (void*)controller->mBase.mRepeatDelays, 32);
    memcpy((void*)mBase.mRepeatIntervals, (void*)controller->mBase.mRepeatIntervals, 32);
}
