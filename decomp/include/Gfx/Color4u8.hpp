#pragma once

#include "Types.hpp"

namespace sead { class Color4u8; }

// 0x4 bytes, as far as is known
class sead::Color4u8
{
public:
    Color4u8(); // 0016A7DC
    void setLerp(const sead::Color4u8& from, const sead::Color4u8& to, f32 ratio); // 0049ED20

    u8 r; // 0
    u8 g; // 1
    u8 b; // 2
    u8 a; // 3
};
