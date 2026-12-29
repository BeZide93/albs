#include "Cutscene/DemoSetScaleCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetScaleCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    f32 scale = mScale;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) actor->mScale = scale;
}
