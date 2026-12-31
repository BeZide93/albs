#include "Actor/Boss/MediumGanonBallRally.hpp"

#include "Actor/Player/PlayerTarget.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sGanonBallRallyMaxs[4];

void func_00437870()
{

}

bool clampToCircle(sead::Vector3f* position, sead::Vector3f* center, f32 radius)
{
    sead::Vector3f offset;
    f32 x;
    s32 isOutside;
    offset.setSub(*position, *center);
    offset.y = 0.0f;
    f32 offsetX = offset.x;
    f32 offsetZ = offset.z;
    if (!(__builtin_sqrtf(offsetX * offsetX + offsetZ * offsetZ) > radius)) {
        isOutside = 0;
    } else {
        setLength(&offset, radius);
        position->setAdd(offset, *center);
        isOutside = 1;
    }
    return isOutside;
}

void func_004378F8()
{

}

// After how many hits the boss can miss the ball.
s32 getGanonBallRallyMax(s32 level)
{
    s32 maxs[4];
    f32 clampedLevel = (f32)level;
    s32 max0 = sGanonBallRallyMaxs[0];
    if (clampedLevel > 3.0f) clampedLevel = 3.0f;
    f32 max1 = flt(sGanonBallRallyMaxs[1]);
    f32 max2 = flt(sGanonBallRallyMaxs[2]);
    f32 max3 = flt(sGanonBallRallyMaxs[3]);
    maxs[0] = max0;
    (f32&)maxs[1] = max1;
    (f32&)maxs[2] = max2;
    (f32&)maxs[3] = max3;
    return maxs[toInt(clampedLevel)];
}

s32 compareTargetDistance(PlayerTarget* a, PlayerTarget* b)
{
    f32 difference = a->mDistance - b->mDistance;
    return difference == 0.0f ? 0 : (difference < 0.0f ? -1 : 1);
}
