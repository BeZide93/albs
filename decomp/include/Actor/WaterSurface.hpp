#pragma once

#include "Actor/MapPartsMoveBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// What a water switch looks for among the actors that it is linked to.
// 0x490 bytes, as far as is known
class WaterSurface : public MapPartsMoveBase
{
public:
    WaterSurface(ActorParam* param, bool loadsNow, const sead::SafeString& folder) : MapPartsMoveBase(param, loadsNow, folder) {}
    SEAD_RTTI_OVERRIDE(WaterSurface, MapPartsMoveBase);
};
