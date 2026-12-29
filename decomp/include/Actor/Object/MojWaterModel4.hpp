#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel4 : public WaterModelBase
{
public:
    MojWaterModel4(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel4, WaterModelBase);
    ~MojWaterModel4(); // 00281784

};
