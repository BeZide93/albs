#include "Minigame/ShadowLinkMedalsStore.hpp"

#include "Minigame/ShadowLinkMedals.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ShadowLinkMedals::store(u32* medals, s32* winNum, s32* winStreak)
{
    for (s32 medal = 0; medal < 0x32; medal++) {
        s32 word = medal >> 5;
        s32 bit = lsl(1, medal & 0x1F);
        if ((s32)(mNewMedals[word] & bit) != 0 && (u32)medal < 0x32) medals[word] = bit | medals[word];
    }
    *winNum = mWinNum;
    *winStreak = mWinStreak;
}
