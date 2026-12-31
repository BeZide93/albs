#pragma once

#include "Field/MapVRBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;

// A background that always stays around the camera.
// 0x418 bytes
class MapVRSimple : public MapVRBase
{
public:
    MapVRSimple();
    SEAD_RTTI_OVERRIDE(MapVRSimple, MapVRBase);
    ~MapVRSimple(); // 0016F24C
    virtual void postCalc(s32 result); // 0016F1A4 v20

    ActorModel* mModel; // 410
    bool mIsStill; // 414
    u8 unk415[0x3];
};
