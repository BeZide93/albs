#include "Minigame/ShadowLinkBattle.hpp"
#include "Minigame/ShadowLinkMedals.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

ShadowLinkMedals::ShadowLinkMedals(ShadowLinkBattle* battle, u32* medals, s32 winNum, s32 winStreak)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mMedals = medals;
    mWinNum = winNum;
    mWinStreak = winStreak;
    mNewMedals[0] = 0;
    mNewMedals[1] = 0;
    mConditions[0] = 0;
    mConditions[1] = 0;
}

ShadowLinkMedals::~ShadowLinkMedals()
{

}
