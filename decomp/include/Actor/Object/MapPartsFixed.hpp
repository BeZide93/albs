#pragma once

#include "Actor/Object/MapFixed.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x54c bytes
class MapPartsFixed : public MapFixed
{
public:
    MapPartsFixed();
    SEAD_RTTI_OVERRIDE(MapPartsFixed, MapFixed);
    ~MapPartsFixed(); // 00234BC0

};
