#pragma once

#include "Actor/Object/MojDoorWallHideBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4f4 bytes
class MojDoorWallHideWater : public MojDoorWallHideBase
{
public:
    MojDoorWallHideWater(ActorParam* param) : MojDoorWallHideBase(param) {}
    SEAD_RTTI_OVERRIDE(MojDoorWallHideWater, MojDoorWallHideBase);
    ~MojDoorWallHideWater(); // 0038831C

};
