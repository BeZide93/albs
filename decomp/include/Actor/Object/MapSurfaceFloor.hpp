#pragma once

#include "Actor/Object/MapSurfaceBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// 0x4bc bytes
class MapSurfaceFloor : public MapSurfaceBase
{
public:
    MapSurfaceFloor(ActorParam* param) : MapSurfaceBase(param) {}
    SEAD_RTTI_OVERRIDE(MapSurfaceFloor, MapSurfaceBase);
    ~MapSurfaceFloor(); // 002C4A8C
    virtual void calc(); // 002C4A58 v1C
    virtual void postCalc(s32 result); // 002C49F8 v20
    void updateMain(); // 0027866C

};
