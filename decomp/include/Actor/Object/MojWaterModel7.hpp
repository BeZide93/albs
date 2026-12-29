#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel7 : public WaterModelBase
{
public:
    MojWaterModel7(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel7, WaterModelBase);
    ~MojWaterModel7(); // 00281790

};
