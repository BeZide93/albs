#pragma once

#include "Actor/Object/LockedDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// The church's door; a closed one answers that it is locked.
// 0x4d0 bytes
class MojDoorChurch : public LockedDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorChurch, LockedDoorBase);
    MojDoorChurch(ActorParam* param); // 0023F1E4
    ~MojDoorChurch(); // 0023F3EC

};
