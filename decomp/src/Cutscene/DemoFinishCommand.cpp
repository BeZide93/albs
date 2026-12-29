#include "Cutscene/DemoFinishCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoFinishCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->mIsFinished = true;
}
