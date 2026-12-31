#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Types.hpp"

void MainSystemBase::enterStepItemClose()
{

}

void MainSystemBase::enterStepWarpClose()
{

}

void MainSystemBase::hideRaceGoal()
{
    mIsRaceGoalShown = false;
}

void MainSystemBase::exitStepItemSelect()
{
    InOutWidget* contents = mContents;
    if (contents) {
        s8 state = contents->mState;
        if (state != 1 && (state != 3 || (u8)contents->mNextState != 3)) {
            contents->requestIn();
            return;
        }
        FieldMap* fieldMap = mFieldMap;
        if (contents == fieldMap) fieldMap->resetState();
    }
}
