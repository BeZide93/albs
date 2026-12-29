#include "Actor/Boss/WallRingRay.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool WallRing::isGap(s32 wall)
{
    return (u32)mWallNum > (u32)wall ? mWalls[safeIndex(wall, 0x14)].mIsGap : 0;
}
