#pragma once

#include "Actor/Object/MassShrubBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x634 bytes
class MassShrubLight : public MassShrubBase
{
public:
    MassShrubLight();
    SEAD_RTTI_OVERRIDE(MassShrubLight, MassShrubBase);
    ~MassShrubLight(); // 0027C920

};
