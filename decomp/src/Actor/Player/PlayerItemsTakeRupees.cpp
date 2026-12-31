#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Types.hpp"

s32 PlayerItems::takeCountedRupees()
{
    s32 rupees;
    if (!mIsCountingRupees) {
        rupees = 0;
    } else {
        s32 countedRupees = mCountedRupees;
        mCountedRupees = 0;
        rupees = countedRupees;
    }
    return rupees;
}
