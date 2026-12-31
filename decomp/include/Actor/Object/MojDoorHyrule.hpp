#pragma once

#include "Actor/Object/LockedDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The large locked door of Hyrule Castle; gone once flag 0 is on.
// 0x4d0 bytes
class MojDoorHyrule : public LockedDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorHyrule, LockedDoorBase);
    MojDoorHyrule(ActorParam* a1); // 0023F414
    ~MojDoorHyrule(); // 0023F714

};
