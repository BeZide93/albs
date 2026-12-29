#pragma once

#include "Actor/Object/MapFloatFloor.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x490 bytes
class MapPartsMove : public MapFloatFloor
{
public:
    MapPartsMove();
    SEAD_RTTI_OVERRIDE(MapPartsMove, MapFloatFloor);
    ~MapPartsMove(); // 001BAA90

};
