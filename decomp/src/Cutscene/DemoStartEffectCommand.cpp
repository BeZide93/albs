#include "Cutscene/DemoStartEffectCommand.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoStartEffectCommand::execute(DemoMgr* demoMgr)
{
    s32 handle[3];
    s32 actorIndex = mActorIndex;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) {
        EventPlayer* eventPlayer_ = actor->getEventPlayer();
        const char* name = mName.cstr();
        xlink::UserInstanceELink* effects = eventPlayer_->mEffects;
        const char* effectName = name;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), effects, effectName);
    }
}
