#pragma once

#include "Actor/Object/MojWindBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// 0x510 bytes
class MojWindS : public MojWindBase
{
public:
    MojWindS(ActorParam* param) : MojWindBase(param) {}
    SEAD_RTTI_OVERRIDE(MojWindS, MojWindBase);
    ~MojWindS(); // 004D9D28

};
