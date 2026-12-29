#include "Effect/EffectDepth.hpp"

#include "Types.hpp"

s32 compareEffectDepth(EffectDrawEntry* a, EffectDrawEntry* b)
{
    f32 depth = a->mDepth;
    f32 otherDepth = b->mDepth;
    return depth > otherDepth ? 1 : (depth < otherDepth ? -1 : 0);
}
