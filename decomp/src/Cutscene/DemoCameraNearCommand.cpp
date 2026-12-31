#include "Cutscene/DemoCameraNearCommand.hpp"

#include "Camera/CameraMgr.hpp"
#include "Cutscene/DemoMgr.hpp"

void DemoCameraNearCommand::execute(DemoMgr* demoMgr)
{
    CameraMgr::setNear(mNear);
}
