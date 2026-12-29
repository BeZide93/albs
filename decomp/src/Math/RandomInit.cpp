#include "System/Random.hpp"
#include "Types.hpp"

void sead::Random::init(u32 seed)
{
    s32 v = (s32)((seed ^ seed >> 0x1E) * 0x6C078965) + 1;
    s32 v2 = (s32)((v ^ (u32)v >> 0x1E) * 0x6C078965) + 2;
    mX = v;
    mY = v2;
    s32 v3 = (s32)((v2 ^ (u32)v2 >> 0x1E) * 0x6C078965) + 3;
    mZ = v3;
    mW = (s32)((v3 ^ (u32)v3 >> 0x1E) * 0x6C078965) + 4;
}
