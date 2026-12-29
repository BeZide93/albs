#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Types.hpp"

void AnimKeyCaches::initialize(AnimKeyCache* caches, s32 num)
{
    mCaches = caches;
    mNum = num;
    s32 i = 0;
    if (num != 0) {
        do {
            s32 v = i;
            i++;
            mCaches[v].mStartFrame = 0.0f;
            mCaches[v].mEndFrame = 0.0f;
            mCaches[v].mKey = NULL;
            mCaches[v].mLoop = 0;
        } while ((u32)i < (u32)num);
    }
}
