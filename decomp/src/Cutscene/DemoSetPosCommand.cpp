#include "Cutscene/DemoSetPosCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetPosCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) actor->mPosition = mPosition;
}
