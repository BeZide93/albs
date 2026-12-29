#pragma once

#include "Actor/Object/MapSurfaceBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4bc bytes
class MapSurfaceRoom : public MapSurfaceBase
{
public:
    MapSurfaceRoom(ActorParam* param) : MapSurfaceBase(param) {}
    SEAD_RTTI_OVERRIDE(MapSurfaceRoom, MapSurfaceBase);
    ~MapSurfaceRoom(); // 00279BB0

};
