#include "Cutscene/DemoStartSeCommand.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DemoStartSeCommand::execute(DemoMgr* demoMgr)
{
    xlink::HandleSLink handle;
    s32 actorIndex = mActorIndex;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) {
        EventPlayer* eventPlayer_ = actor->getEventPlayer();
        const char* name = mName.cstr();
        xlink::UserInstanceSLink* sounds = eventPlayer_->mSounds;
        const char* soundName = name;
        if (sounds) xlink::UserInstanceSLink::searchAndEmit(&handle, sounds, soundName);
    }
}
