#include "Cutscene/DemoStopEffectCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoStopEffectCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->fadeActorEffect(mActorIndex, mName);
}
