#include "Cutscene/DemoWaitCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoWaitCommand::execute(DemoMgr* demoMgr)
{
    if (demoMgr->mMessageState == 0) demoMgr->mIsPaused = true;
}
