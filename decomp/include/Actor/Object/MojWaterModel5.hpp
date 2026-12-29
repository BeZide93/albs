#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel5 : public WaterModelBase
{
public:
    MojWaterModel5(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel5, WaterModelBase);
    ~MojWaterModel5(); // 00281788

};
