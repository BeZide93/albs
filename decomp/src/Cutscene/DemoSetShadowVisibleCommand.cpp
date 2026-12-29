#include "Cutscene/DemoSetShadowVisibleCommand.hpp"

#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoSetShadowVisibleCommand::execute(DemoMgr* demoMgr)
{
    s32 actorIndex = mActorIndex;
    bool isVisible = mIsVisible;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (!actor) return;
    actor->setShadowVisible(isVisible);
}
