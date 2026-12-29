#pragma once

#include "Actor/Object/MassYukaByun.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

class ActorParam;

// 0x640 bytes
class MassYukaByunGanon : public MassYukaByun
{
public:
    MassYukaByunGanon(ActorParam* param) : MassYukaByun(param) {}
    SEAD_RTTI_OVERRIDE(MassYukaByunGanon, MassYukaByun);
    ~MassYukaByunGanon(); // 003308B8
    virtual sead::SafeString getMaterialAnimName(); // 00550710 v6C

};
