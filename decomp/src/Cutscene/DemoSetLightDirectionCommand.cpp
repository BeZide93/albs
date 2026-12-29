#include "Cutscene/DemoSetLightDirectionCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoSetLightDirectionCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->setLightDirection(mLight, mAngleX, mAngleY);
}
