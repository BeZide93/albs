#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// A crack between the two worlds that the map shows, where it lies in the world (x and z).
// 0xc bytes, as far as is known
class FieldMapSlit
{
public:
    FieldMapSlit(); // 0044AF90

    sead::Vector2f mPosition; // 0
    bool mIsUsed; // 8
    u8 unk9[0x3];
};
