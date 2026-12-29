#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel8 : public WaterModelBase
{
public:
    MojWaterModel8(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel8, WaterModelBase);
    ~MojWaterModel8(); // 00281794

};
