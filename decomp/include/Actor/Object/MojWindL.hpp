#pragma once

#include "Actor/Object/MojWindBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x510 bytes
class MojWindL : public MojWindBase
{
public:
    MojWindL(ActorParam* param) : MojWindBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWindL, MojWindBase);
    ~MojWindL(); // 004D9D00

};
