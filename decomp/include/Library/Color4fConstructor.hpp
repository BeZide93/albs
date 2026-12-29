#pragma once

#include "Types.hpp"

namespace sead { class Color4f; }

// 0x10 bytes, as far as is known
class sead::Color4f
{
public:
    Color4f(f32 r, f32 g, f32 b, f32 a) : r(r), g(g), b(b), a(a) {}
    Color4f(); // 0049C1D4
    Color4f(f32 r, f32 g, f32 b); // 004F1998
    void setLerp(const sead::Color4f& from, const sead::Color4f& to, f32 t); // 0049C154

    f32 r; // 0
    f32 g; // 4
    f32 b; // 8
    f32 a; // C
};
