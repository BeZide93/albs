#include "Actor/NearActorFinder.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Types.hpp"

bool NearActorFinder::isNear(ActorBase* actor)
{
    s32 isFound;
    s32 actorId = ((Actor*)actor)->getActorId();
    if (actorId == mActorId) {
        Actor* found = sead::DynamicCast<Actor>(actor);
        if (found) {
            f32 radius = mRadius;
            f32 distanceX = mPosition.x - found->mPosition.x;
            f32 distanceY = mPosition.y - found->mPosition.y;
            f32 x3 = mPosition.z - found->mPosition.z;
            if (radius * radius > distanceX * distanceX + distanceY * distanceY + x3 * x3) {
                isFound = 1;
                return isFound;
            }
        }
    }
    isFound = 0;
    return isFound;
}
