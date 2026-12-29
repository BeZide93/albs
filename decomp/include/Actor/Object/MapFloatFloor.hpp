#pragma once

#include "Actor/MapPartsMoveBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;

// 0x490 bytes
class MapFloatFloor : public MapPartsMoveBase
{
public:
    MapFloatFloor(ActorParam* param, bool loadsNow, const sead::SafeString& folder) : MapPartsMoveBase(param, loadsNow, folder) {}
    SEAD_RTTI_OVERRIDE(MapFloatFloor, MapPartsMoveBase);
    ~MapFloatFloor(); // 00234B94
    virtual void postCalc(s32 result); // 00234B28 v20

};

inline MapFloatFloor::~MapFloatFloor()
{

}
