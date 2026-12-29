#pragma once

#include "Actor/Object/MassYukaPera.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"

// 0x634 bytes
class MassYukaPeraDark : public MassYukaPera
{
public:
    MassYukaPeraDark();
    SEAD_RTTI_OVERRIDE(MassYukaPeraDark, MassYukaPera);
    ~MassYukaPeraDark(); // 00302144
    virtual sead::SafeString getMaterialAnimName(); // 00549F04 v6C

};
