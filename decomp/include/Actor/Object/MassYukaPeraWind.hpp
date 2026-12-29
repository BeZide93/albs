#pragma once

#include "Actor/Object/MassYukaPera.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x634 bytes
class MassYukaPeraWind : public MassYukaPera
{
public:
    MassYukaPeraWind();
    SEAD_RTTI_OVERRIDE(MassYukaPeraWind, MassYukaPera);
    ~MassYukaPeraWind(); // 0030216C

};
