#include "Cutscene/DemoSetBasePosCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Types.hpp"

void DemoSetBasePosCommand::execute(DemoMgr* demoMgr)
{
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    demoMgr->mOffset.z = mPosition.z;
    demoMgr->mOffset.x = x;
    demoMgr->mOffset.y = y;
}
