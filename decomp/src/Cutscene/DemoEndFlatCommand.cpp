#include "Cutscene/DemoEndFlatCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Types.hpp"

void DemoEndFlatCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->setPaintingVisible(mPaintingIndex, false, false, NULL);
}
