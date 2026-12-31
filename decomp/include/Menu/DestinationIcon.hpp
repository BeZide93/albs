#pragma once

#include "Menu/MapMarker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// A place to go to on the map of the lower screen.
// 0x94 bytes
class DestinationIcon : public MapMarker
{
public:
    SEAD_RTTI_OVERRIDE(DestinationIcon, MapMarker);
    DestinationIcon(); // 00481E90

};

extern sead::SafeString sDestinationIconName;
