#pragma once

#include "Menu/KMap.hpp"
#include "System/RuntimeTypeInfo.hpp"

// 0x16c bytes, as far as is known
class KMapDark : public KMap
{
public:
    SEAD_RTTI_OVERRIDE(KMapDark, KMap);
    KMapDark(); // 00461310

};
