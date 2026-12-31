#include "Menu/ItemMenu.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Types.hpp"

bool MainSystemBase::isItemSelectionDone()
{
    s32 v2;
    if ((u8)mStepMachine.mState == 0 && !mIsButtonPressed && mItemMenu->isSelectionDone()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}
