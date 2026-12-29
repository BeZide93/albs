#pragma once

#include "Actor/Object/SwitchStepBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x5bc bytes
class MojSwitchStep : public SwitchStepBase
{
public:
    MojSwitchStep();
    SEAD_RTTI_OVERRIDE(MojSwitchStep, SwitchStepBase);
    ~MojSwitchStep(); // 00241CC8
    virtual void calc(); // 003AAE38 v1C

};
