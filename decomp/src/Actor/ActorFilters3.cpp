#include "Actor/ActorFilters3.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"

// The same test as isMediumFire, for the filters of EnemyMedium.
bool isMediumFire2(void* filter, ActorBase* actor)
{
    ObjMediumFire* objMediumFire = sead::DynamicCast<ObjMediumFire>(actor);
    return objMediumFire ? 1 : 0;
}
