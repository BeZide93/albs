#include "Actor/Player/PlayerItemsHasBottle.hpp"

#include "Types.hpp"

bool PlayerItems::hasBottle()
{
    s32 levels;
    if (mLevels[18] == 0 && mLevels[19] == 0 && mLevels[20] == 0 && mLevels[21] == 0) {
        levels = mLevels[22];
        if (levels == 0) return levels;
    }
    levels = 1;
    return levels;
}
