#include "Actor/ActorIdFilter.hpp"

#include "Actor/Actor.hpp"
#include "Types.hpp"

bool ActorIdFilter::matches(Actor* actor)
{
    s32 actorId = actor->getActorId();
    return actorId == mActorId ? 1 : 0;
}
