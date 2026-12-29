#pragma once

#include "Types.hpp"

class SharedWindowEntry;

// 0x8 bytes, as far as is known
class SharedWindowTable
{
public:
    s32 mNum; // 0
    SharedWindowEntry* mEntries; // 4
};
