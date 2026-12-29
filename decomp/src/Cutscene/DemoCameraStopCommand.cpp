#include "Cutscene/DemoCameraStopCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoCameraStopCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->mCameraAnim.mIsPaused = mIsStop;
}
