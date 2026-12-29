#pragma once

#include "Math/Vector.hpp"
#include "Menu/MapMarker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The goal of the race on the map of the lower screen.
// 0x98 bytes
class RaceGoalIcon : public MapMarker
{
public:
    SEAD_RTTI_OVERRIDE(RaceGoalIcon, MapMarker);
    RaceGoalIcon(); // 00454A60
    virtual void updateLayout(); // 004744C4 v08

    u8 unk94[0x4];
};

extern sead::SafeString sRaceGoalIconName;
extern sead::Vector2f sRaceGoalIconPosition;
