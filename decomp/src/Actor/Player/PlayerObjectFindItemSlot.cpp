#include "Actor/Player/PlayerObject.hpp"
#include "Types.hpp"

s32 PlayerObject::findItemSlot(s32 item)
{
    s32 i = 0;
    while (mItemSlots[i].mItem != item) {
        i++;
        if (i >= 3) return -1;
    }
    return (s8)i;
}
