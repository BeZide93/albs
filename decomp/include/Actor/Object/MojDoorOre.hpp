#pragma once

#include "Actor/Object/InteractDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4ac bytes
class MojDoorOre : public InteractDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorOre, InteractDoorBase);
    MojDoorOre(ActorParam* a1); // 00137AD0
    ~MojDoorOre(); // 00137C84

};
