#include "Cutscene/DemoToFlatCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoToFlatCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->setPaintingVisible(mPaintingIndex, true, mHasPosition, &mPosition);
}
