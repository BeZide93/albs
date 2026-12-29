#include "Library/Color4fConstructor.hpp"

#include "Actor/Boss/ObjMediumGanonBallChild.hpp"
#include "Types.hpp"

sead::Color4f::Color4f(f32 r, f32 g, f32 b)
    : r(r), g(g), b(b), a(cColorElementMax)
{
}
