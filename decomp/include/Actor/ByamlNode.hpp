#pragma once

#include "Resource/ByamlType.hpp"
#include "Types.hpp"

// The start of a list, table or list of strings: its type in the first byte and the number of entries in the other three.
// 0x4 bytes, as far as is known
class ByamlNode
{
public:
    ByamlType mType; // 0
    u8 unk1[0x3];
};
