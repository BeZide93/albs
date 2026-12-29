#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel3 : public WaterModelBase
{
public:
    MojWaterModel3(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel3, WaterModelBase);
    ~MojWaterModel3(); // 00281780

};
