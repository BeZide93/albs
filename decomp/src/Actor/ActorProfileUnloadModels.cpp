#include "Actor/ActorModelKind.hpp"
#include "Actor/ActorProfile.hpp"
#include "Types.hpp"

void ActorProfile::unloadModels(s32 kind)
{
    if (kind == 0) return;
    for (s32 i = 0; i < 0x280; i++) {
        if (getActorModelKind(i) == kind) {
            ActorProfile* actorProfile = ActorProfile::get(i);
            if (actorProfile) actorProfile->clearModels();
        }
    }
}
