#include "Actor/ActorFilters2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumFire.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool isMediumFire(void* arg, ActorBase* actor)
{
    ObjMediumFire* objMediumFire = sead::DynamicCast<ObjMediumFire>(actor);
    return objMediumFire ? 1 : 0;
}

bool isBoomerang(void* filter, ActorBase* actor)
{
    ObjBoomerangBase* objBoomerangBase = sead::DynamicCast<ObjBoomerangBase>(actor);
    return objBoomerangBase ? 1 : 0;
}

// The filter's byte at 4 says which way along the wall: 1 for a positive speed.
bool isFlatLightArrowInDirection(void* filter, ActorBase* actor)
{
    s32 actorId = ((Actor*)actor)->getActorId();
    if (actorId == cActorId_ObjFlatLightArrow) {
        ObjFlatLightArrow* objFlatLightArrow = sead::DynamicCast<ObjFlatLightArrow>(actor);
        if (objFlatLightArrow) {
            f32 wallSpeed2 = objFlatLightArrow->getWallSpeed();
            if ((wallSpeed2 > 0.0f && field<u8>(filter, 0x4) == 1) || (wallSpeed2 <= 0.0f && field<u8>(filter, 0x4) == 0)) return true;
        }
    }
    return false;
}

bool isMediumSummons(void* arg, ActorBase* actor)
{
    ObjMediumSummons* objMediumSummons = sead::DynamicCast<ObjMediumSummons>(actor);
    return objMediumSummons ? 1 : 0;
}

bool isMediumThunder(void* filter, ActorBase* actor)
{
    ObjMediumThunder* objMediumThunder = sead::DynamicCast<ObjMediumThunder>(actor);
    return objMediumThunder ? 1 : 0;
}
