#include "Actor/Npc/NpcGameTreasureUra.hpp"

#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Library/CameraActivate.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

extern u8 data_0069F5AC[];

void NpcGameTreasureUra::createItems()
{
    sead::allocatePtrArrayBuffer(&mItems, 0xF, NULL, 4);
    for (s32 i = 0; i < 0xE; i++) {
        s32 item = (i << 1) + (s32)data_0069F5AC;
        s32 ptrNum = mItems.mPtrNum;
        if (ptrNum < mItems.mPtrNumMax) {
            mItems.mPtrs[ptrNum] = (void*)item;
            mItems.mPtrNum++;
        }
    }
    s32 ptrNum2 = mItems.mPtrNum;
    u16* p2 = &mLastItem;
    if (mItems.mPtrNumMax > ptrNum2) {
        mItems.mPtrs[ptrNum2] = p2;
        p2 = (u16*)(mItems.mPtrNum + 1);
        mItems.mPtrNum = (s32)p2;
    }
}

void NpcGameTreasureUra::startGame()
{
    sMiniGameMgr->startTreasure(0xF, 3, &mItems);
}

void NpcGameTreasureUra::updateItems()
{
    if (sEventMgr->isFlagOn(0x3E1)) mLastItem = 0x2D;
}

bool NpcGameTreasureUra::startEndTalk()
{
    return startTalk(&sNpcGameTreasureUraEndTalkLabel);
}

NpcGameTreasureUra::~NpcGameTreasureUra()
{

}
