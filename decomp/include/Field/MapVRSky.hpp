#pragma once

#include "Field/MapVRBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;

// A backdrop that slowly turns.
// 0x418 bytes
class MapVRSky : public MapVRBase
{
public:
    MapVRSky();
    SEAD_RTTI_OVERRIDE(MapVRSky, MapVRBase);
    ~MapVRSky(); // 004D3A9C
    virtual void postCalc(s32 result); // 004D3A24 v20

    ActorModel* mModel; // 410
    s32 mRotation; // 414
};

extern s32 sMapVRSkyTurnSpeed;
