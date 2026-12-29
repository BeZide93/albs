#pragma once

#include "Actor/Object/MapFixed.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x54c bytes
class MapSurfaceFixed : public MapFixed
{
public:
    MapSurfaceFixed();
    SEAD_RTTI_OVERRIDE(MapSurfaceFixed, MapFixed);
    ~MapSurfaceFixed(); // 002C49CC

};
