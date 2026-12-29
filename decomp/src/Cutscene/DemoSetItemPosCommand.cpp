#include "Cutscene/DemoSetItemPosCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoModel.hpp"
#include "Types.hpp"

void DemoSetItemPosCommand::execute(DemoMgr* demoMgr)
{
    s32 propIndex = mPropIndex;
    if ((u32)propIndex < 6) {
        DemoModel* demoModel = &demoMgr->mProps[propIndex];
        demoModel->mPosition = mPosition;
    }
}
