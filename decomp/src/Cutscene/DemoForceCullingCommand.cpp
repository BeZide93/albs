#include "Cutscene/DemoForceCullingCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoForceCullingCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->mForceCullingFrame = 2;
}
