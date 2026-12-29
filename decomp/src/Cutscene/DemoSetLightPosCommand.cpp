#include "Cutscene/DemoSetLightPosCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoSetLightPosCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->setLightPosition(&mPosition, mLights);
}
