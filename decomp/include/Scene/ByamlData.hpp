#pragma once

#include "Resource/ByamlType.hpp"
#include "Types.hpp"

// A value of a byaml file and its type, which is the first byte of the file's node.
// 0x8 bytes, as far as is known
class ByamlData
{
public:
    s32 mValue; // 0
    ByamlType mType; // 4
    u8 unk5[0x3];
};
