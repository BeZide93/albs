#pragma once

#include "Actor/Object/InteractDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4ac bytes
class MojDoorHouse : public InteractDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorHouse, InteractDoorBase);
    MojDoorHouse(ActorParam* param); // 001C0744
    ~MojDoorHouse(); // 001C0974

};
