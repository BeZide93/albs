#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Menu/StringIterator.hpp"
#include "Types.hpp"

void sead::Color4f::setLerp(const sead::Color4f& from, const sead::Color4f& to, f32 t)
{
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    f32 a3 = from.a;
    a = a3 + (to.a - a3) * t;
    f32 r2 = from.r;
    r = r2 + (to.r - r2) * t;
    f32 g2 = from.g;
    g = g2 + (to.g - g2) * t;
    f32 b2 = from.b;
    b = b2 + (to.b - b2) * t;
}

sead::Color4f::Color4f()
{
    r = cColorElementMin;
    g = cColorElementMin;
    b = cColorElementMin;
    a = cColorElementMax;
}
