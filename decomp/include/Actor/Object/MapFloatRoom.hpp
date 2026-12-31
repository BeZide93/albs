#pragma once

#include "Actor/MapPartsMoveBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;

// 0x490 bytes
class MapFloatRoom : public MapPartsMoveBase
{
public:
    MapFloatRoom(ActorParam* param, bool loadsNow, const sead::SafeString& folder) : MapPartsMoveBase(param, loadsNow, folder) {}
    SEAD_RTTI_OVERRIDE(MapFloatRoom, MapPartsMoveBase);
    ~MapFloatRoom(); // 001BAA0C
    virtual void postCalc(s32 result); // 001B9A40 v20
    bool isRoomShown(); // 00520FE4

};
