#pragma once

#include "Actor/Object/InteractDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4ac bytes
class MojDoorHyruleSmall : public InteractDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorHyruleSmall, InteractDoorBase);
    MojDoorHyruleSmall(ActorParam* param); // 0035A62C
    ~MojDoorHyruleSmall(); // 0035AC64

};
