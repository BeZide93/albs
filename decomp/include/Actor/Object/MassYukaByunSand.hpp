#pragma once

#include "Actor/Object/MassYukaByun.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x640 bytes
class MassYukaByunSand : public MassYukaByun
{
public:
    MassYukaByunSand(ActorParam* param) : MassYukaByun(param) {}
    SEAD_RTTI_OVERRIDE(MassYukaByunSand, MassYukaByun);
    ~MassYukaByunSand(); // 00301A20
    virtual sead::SafeString getMaterialAnimName(); // 00549DA0 v6C

};
