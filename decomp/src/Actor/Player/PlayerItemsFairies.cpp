#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 PlayerItems::getFairyNum()
{
    s32 fairyNum = 0;
    for (s32 item = 0x12; item <= 0x16; item++) {
        if ((u32)(item - 0x12) <= 4) {
            s32 slot = (s32)((u8*)this + item * 4);
            if (field<s32>(slot, 0x28) != 0 && field<s32>(slot, 0x94) == 5) fairyNum++;
        }
    }
    return fairyNum;
}
