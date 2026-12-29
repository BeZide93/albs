#pragma once

#include "Types.hpp"

// 0x101 bytes, as far as is known
class Crc8Table
{
public:
    void initialize(); // 003E2FBC

    u8 unk0[0x1];
    u8 mTable[256]; // 1
};
