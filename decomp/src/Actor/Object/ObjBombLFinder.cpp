#include "Actor/Object/ObjBombLFinder.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Types.hpp"

bool ObjBombLFinder::isBombWithParent(Actor* actor)
{
    s32 actorId = actor->getActorId();
    if (actorId != cActorId_ObjBombL || actor->mParentId == 0) return false;
    mCount++;
    return true;
}
