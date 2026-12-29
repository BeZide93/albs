#pragma once

#include "Actor/MapPartsMoveBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;

// A floating floor that turns transparent while the player is well below it.
// 0x490 bytes
class MapFloatAlways : public MapPartsMoveBase
{
public:
    MapFloatAlways(ActorParam* param, bool loadsNow, const sead::SafeString& folder) : MapPartsMoveBase(param, loadsNow, folder) {}
    SEAD_RTTI_OVERRIDE(MapFloatAlways, MapPartsMoveBase);
    ~MapFloatAlways(); // 00273CC8
    virtual void postCalc(s32 result); // 00273B10 v20
    void updateAlpha(); // 00273B3C

};
