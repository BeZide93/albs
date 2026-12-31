#pragma once

#include "Actor/Object/DoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x498 bytes
class MojDoorHyruleGate : public DoorBase
{
public:
    MojDoorHyruleGate();
    SEAD_RTTI_OVERRIDE(MojDoorHyruleGate, DoorBase);
    ~MojDoorHyruleGate(); // 003320CC
    virtual void calc(); // 003320C8 v1C

};
