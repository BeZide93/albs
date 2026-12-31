#pragma once

#include "Menu/KMap.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x16c bytes, as far as is known
class KMapLight : public KMap
{
public:
    SEAD_RTTI_OVERRIDE(KMapLight, KMap);
    KMapLight(); // 0046E814

};
