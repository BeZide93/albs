#include "Math/RandomSpread.hpp"

#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

f32 getRandomSpread(sead::Random* random, f32 range)
{
    s32 i = 0;
    f32 sum = 0.0f;
    do {
        i++;
        sum = sum + random->getF32() * range;
    } while (i < 3);
    f32 x2 = sum * 0.33333334f;
    if (x2 < 0.0f) {
        x2 = 0.0f;
    } else if (x2 > range) {
        x2 = range;
    }
    f32 spread = x2 - range * 0.5f;
    s32 wrapNum = toInt(spread / range);
    if (wrapNum >= 0) {
        if (wrapNum > 0) return spread - (f32)wrapNum * range;
        if (spread >= 0.0f) return spread;
    }
    return spread + (f32)(wrapNum + 1) * range;
}
