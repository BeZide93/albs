#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Types.hpp"

void MainSystemBase::requestCloseWarpMap()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && (u8)fieldMap->mState == 3 && (u8)fieldMap->mNextState == 3) {
        fieldMap->mIsWarpRequested = false;
        fieldMap->mIsWarpEndRequested = true;
    }
    s8 state = mStateMachine.mState;
    if (state != 1 && state != 2) return;
    mStepMachine.change(9);
}
