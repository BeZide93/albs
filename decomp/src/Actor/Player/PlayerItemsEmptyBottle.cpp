#include "Actor/Item/BottleContent.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerItems::emptyBottleWith(BottleContent content)
{
    s32 item;
    if (mLevels[18] == 2 && mBottleContents[0] == content) {
        item = 0x12;
    } else if (mLevels[19] == 2 && mBottleContents[1] == content) {
        item = 0x13;
    } else if (mLevels[20] == 2 && mBottleContents[2] == content) {
        item = 0x14;
    } else if (mLevels[21] == 2 && mBottleContents[3] == content) {
        item = 0x15;
    } else {
        if (mLevels[22] != 2 || mBottleContents[4] != content) return false;
        item = 0x16;
    }
    if ((u32)(item - 0x12) <= 4) {
        s32 v2 = (s32)((u8*)this + item * 4);
        s32 v3 = field<s32>(v2, 0x28);
        if (v3 != 0) {
            v3 = 1;
            field<s32>(v2, 0x94) = 0;
        }
        return v3;
    }
    return false;
}
