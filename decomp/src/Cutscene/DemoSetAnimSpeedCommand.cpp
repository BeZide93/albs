#include "Cutscene/DemoSetAnimSpeedCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetAnimSpeedCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    f32 speed = mSpeed;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (!actor) return;
    actor->setBaseAnimSpeed(speed);
}
