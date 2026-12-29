#include "Actor/ActorModel.hpp"
#include "Gfx/Drawable.hpp"
#include "Types.hpp"

void ActorModel::setMeshLayer(u8 layer)
{
    s32 i = 0;
    if (mDrawables.mPtrNum <= 0) return;
    do {
        Drawable* drawable = mDrawables.at(i);
        i++;
        drawable->mLayer = layer;
        drawable->mSortKey = drawable->mSortKey & ~0x30000000 | (u32)(layer << 0x1E) >> 2;
    } while (mDrawables.mPtrNum > i);
}
