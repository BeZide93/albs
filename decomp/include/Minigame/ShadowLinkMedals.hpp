#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

class ShadowLinkBattle;

// Which of the 50 medals the player has earned in this battle.
// 0x2c bytes
class ShadowLinkMedals : public sead::IDisposer
{
public:
    ShadowLinkMedals(ShadowLinkBattle* battle, u32* medals, s32 winNum, s32 winStreak); // 00351F6C
    ~ShadowLinkMedals(); // 00351FBC
    void update(); // 00351D40
    void store(u32* medals, s32* winNum, s32* winStreak); // 00554EB0

    u32* mMedals; // 10
    s32 mWinNum; // 14
    s32 mWinStreak; // 18
    u32 mNewMedals[2]; // 1C
    u32 mConditions[2]; // 24
};
