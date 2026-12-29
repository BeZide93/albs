#include "Cutscene/DemoChangeUseTRCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoChangeUseTRCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    bool followsTransNode = mFollowsTransNode;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) actor->mFollowsTransNode = followsTransNode;
}
