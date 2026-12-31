#include "Actor/Object/CastToFlatLightArrow.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"

ObjFlatLightArrow* castToFlatLightArrow(ActorBase* actor)
{
    ObjFlatLightArrow* objFlatLightArrow = sead::DynamicCast<ObjFlatLightArrow>(actor);
    return objFlatLightArrow ? objFlatLightArrow : objFlatLightArrow;
}
