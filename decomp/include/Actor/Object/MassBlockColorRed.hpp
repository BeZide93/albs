#pragma once

#include "Actor/Object/MassBlockColorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x648 bytes
class MassBlockColorRed : public MassBlockColorBase
{
public:
    SEAD_RTTI_OVERRIDE(MassBlockColorRed, MassBlockColorBase);
    MassBlockColorRed(ActorParam* param); // 003306C0
    ~MassBlockColorRed(); // 00330890

};
