#include "Cutscene/DemoCameraCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoCameraCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->mCameraAnim.setDemoAnimation(mAnimation);
}
