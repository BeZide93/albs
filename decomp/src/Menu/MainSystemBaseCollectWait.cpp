#include "Menu/MainSystemBaseCollectWait.hpp"

#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

bool MainSystemBase::isFieldMapReady()
{
    s32 isReady;
    if ((u8)mState == 3 && (u8)mNextState == 3) {
        FieldMap* fieldMap = mFieldMap;
        if (fieldMap && (u8)fieldMap->mState == 3 && (u8)fieldMap->mNextState == 3) {
            isReady = 1;
            return isReady;
        }
    }
    isReady = 0;
    return isReady;
}

void MainSystemBase::executeStepCollectOpen()
{
    if (sMenuMgr->isCollectMenuShown()) mStepMachine.change(0xB);
}

void MainSystemBase::executeStepCollectWait()
{
    if (!sMenuMgr->isCollectMenuActive()) {
        InOutWidget* contents = mContents;
        if (contents) {
            s8 state = contents->mState;
            if (state == 0 && (u8)contents->mNextState == 0) {
                contents->mNextState = 1;
                return;
            }
            if (state != 3 || (u8)contents->mNextState != 3) return;
        }
        mStepMachine.change(0xC);
    }
}
