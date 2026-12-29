#pragma once

#include "Actor/Item/ItemId.hpp"

// 0x8 bytes, as far as is known
class SelectPowerUpEntry
{
public:
    const char* mLabel; // 0
    ItemId mItem; // 4
};
