#include "Gfx/Color4u8.hpp"

#include "Actor/Player/PlayerStateDemo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::Color4u8::setLerp(const sead::Color4u8& from, const sead::Color4u8& to, f32 ratio)
{
    if (ratio < 0.0f) {
        ratio = 0.0f;
    } else if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    u8 r2 = from.r;
    r = toInt((f32)r2 + (f32)(to.r - r2) * ratio);
    u8 a3 = from.a;
    a = toInt((f32)a3 + (f32)(to.a - a3) * ratio);
    u8 b2 = from.b;
    b = toInt((f32)b2 + (f32)(to.b - b2) * ratio);
    u8 g2 = from.g;
    g = toInt((f32)g2 + (f32)(to.g - g2) * ratio);
}
