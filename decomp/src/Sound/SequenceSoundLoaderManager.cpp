#include "Sound/SequenceSoundLoaderManager.hpp"

#include "Library/Util/LinkListNode.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SequenceSoundLoader.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

bool nw::snd::internal::driver::SequenceSoundLoader::isInUse()
{
    s32 v2;
    if (mFinishedEvent.tryWait()) {
        v2 = 0;
    } else {
        v2 = 1;
    }
    return v2;
}

void nw::snd::internal::driver::SequenceSoundLoader::freePlayerHeap()
{
    nw::snd::internal::PlayerHeap* playerHeap = mPlayerHeap;
    if (!playerHeap) return;
    mSoundPlayer->freePlayerHeap(playerHeap);
}

void nw::snd::internal::driver::SequenceSoundLoaderManager::onBeginFrame()
{
    nw::ut::internal::LinkListNode* next = mUsedList.mNode.mNext;
    while (next != &mUsedList.mNode) {
        nw::ut::internal::LinkListNode* usedNode = next;
        next = next->mNext;
        if (!((nw::snd::internal::driver::SequenceSoundLoader*)((u8*)usedNode + -0x80))->isInUse()) {
            ((nw::snd::internal::driver::SequenceSoundLoader*)((u8*)usedNode + -0x80))->freePlayerHeap();
            mUsedList.erase(usedNode);
            mFreeList.insert(&mFreeList.mNode, usedNode);
        }
    }
}
