#pragma once

#include "Actor/Object/WaterModelBaseTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x470 bytes
class MojWaterModel2 : public WaterModelBase
{
public:
    MojWaterModel2(ActorParam* param) : WaterModelBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWaterModel2, WaterModelBase);
    ~MojWaterModel2(); // 0028177C

};
