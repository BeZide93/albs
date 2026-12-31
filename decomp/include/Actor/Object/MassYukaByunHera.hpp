#pragma once

#include "Actor/Object/MassYukaByun.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x640 bytes
class MassYukaByunHera : public MassYukaByun
{
public:
    MassYukaByunHera(ActorParam* param) : MassYukaByun(param) {}
    SEAD_RTTI_OVERRIDE(MassYukaByunHera, MassYukaByun);
    ~MassYukaByunHera(); // 003019F8
    virtual sead::SafeString getMaterialAnimName(); // 00549CC0 v6C

};
