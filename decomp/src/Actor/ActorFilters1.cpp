#include "Actor/ActorFilters1.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Enemy/EnemySoldierType.hpp"
#include "Event/AreaEventTalk.hpp"

void func_0058F43C()
{

}

bool isAreaEventTalk(void* filter, ActorBase* actor)
{
    AreaEventTalk* areaEventTalk = sead::DynamicCast<AreaEventTalk>(actor);
    return areaEventTalk ? 1 : 0;
}

// Unlike isMediumSoldier, any soldier.
bool isAnyMediumSoldier(void* filter, ActorBase* actor)
{
    EnemySoldierType* enemySoldierType = sead::DynamicCast<EnemySoldierType>(actor);
    return enemySoldierType ? 1 : 0;
}
