#pragma once

#include "Types.hpp"

// 0x10 bytes, as far as is known
class ByamlHeader
{
public:
    u16 mMagic; // 0
    u16 mVersion; // 2
    u32 mKeyTableOffset; // 4
    u32 mStringTableOffset; // 8
    u32 mRootOffset; // C
};
