#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel6 : public WaterModelBase
{
public:
    MojWaterModel6(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel6, WaterModelBase);
    ~MojWaterModel6(); // 0028178C

};
