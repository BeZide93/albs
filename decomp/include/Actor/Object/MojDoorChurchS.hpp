#pragma once

#include "Actor/Object/InteractDoorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x4ac bytes
class MojDoorChurchS : public InteractDoorBase
{
public:
    SEAD_RTTI_OVERRIDE(MojDoorChurchS, InteractDoorBase);
    MojDoorChurchS(ActorParam* param); // 0027CAD8
    ~MojDoorChurchS(); // 0027CC90

};
