#include "Cutscene/DemoSetItemConstrainCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetItemConstrainCommand::execute(DemoMgr* demoMgr)
{
    s32 propIndex = mPropIndex;
    bool isMoved = mIsMoved;
    DemoModel* demoModel = &demoMgr->mProps[safeIndex(propIndex, 6)];
    demoModel->mIsAttached = mIsAttached;
    demoModel->mIsMoved = isMoved;
}
