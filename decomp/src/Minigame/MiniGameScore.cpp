#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MiniGameMgr::startTreasure(s8 boxNum, s8 treasureNum, sead::PtrArrayImpl* items)
{
    mTreasureItems = items;
    mTreasureNum = 0;
    mTreasureBoxNum = boxNum;
    mTreasureNumMax = treasureNum;
    start(cMiniGameKind_Treasure, -1, -1);
}

void MiniGameMgr::addScore(s32 score)
{
    if ((u32)score >= 0x3E8) {
        mScore = 0x3E7;
    } else {
        s32 v = score + mScore;
        mScore = v;
        if ((u32)v >= 0x3E8) v = 0x3E7;
        mScore = v;
    }
}
