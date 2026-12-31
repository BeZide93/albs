#include "Actor/Npc/NpcGameTreasure.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Library/CameraActivate.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

extern u8 data_0069F4F8[];
extern u8 data_0069F4FA[];

void NpcGameTreasure::createItems()
{
    sead::allocatePtrArrayBuffer(&mItems, 2, NULL, 4);
    s32 ptrNum = mItems.mPtrNum;
    if (ptrNum < mItems.mPtrNumMax) {
        mItems.mPtrs[ptrNum] = (void*)data_0069F4F8;
        mItems.mPtrNum++;
    }
    s32 ptrNum2 = mItems.mPtrNum;
    if (ptrNum2 < mItems.mPtrNumMax) {
        mItems.mPtrs[ptrNum2] = (void*)data_0069F4FA;
        mItems.mPtrNum++;
    }
}

void NpcGameTreasure::startGame()
{
    sMiniGameMgr->startTreasure(2, 1, &mItems);
}

bool NpcGameTreasure::startEndTalk()
{
    return startTalk(&sNpcGameTreasureEndTalkLabel);
}

NpcGameTreasure::~NpcGameTreasure()
{

}
