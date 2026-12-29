#pragma once

#include "Actor/Object/LockedDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4d0 bytes
class MojDoorGanon : public LockedDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorGanon, LockedDoorBase);
    MojDoorGanon(ActorParam* param); // 001C0428
    ~MojDoorGanon(); // 001C071C

};
