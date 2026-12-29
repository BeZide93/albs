#include "Library/Util/LinkListNode.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/WaveSoundLoader.hpp"
#include "Sound/WaveSoundLoaderManager.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::WaveSoundLoaderManager::onEndFrame()
{

}

bool nw::snd::internal::driver::WaveSoundLoader::isInUse()
{
    s32 v2;
    if (mFinishedEvent.tryWait()) {
        v2 = 0;
    } else {
        v2 = 1;
    }
    return v2;
}

void nw::snd::internal::driver::WaveSoundLoader::freePlayerHeap()
{
    nw::snd::internal::PlayerHeap* playerHeap = mPlayerHeap;
    if (!playerHeap) return;
    mSoundPlayer->freePlayerHeap(playerHeap);
}

void nw::snd::internal::driver::WaveSoundLoaderManager::onBeginFrame()
{
    nw::ut::internal::LinkListNode* next = mUsedList.mNode.mNext;
    while (next != &mUsedList.mNode) {
        nw::ut::internal::LinkListNode* usedNode = next;
        next = next->mNext;
        if (!((nw::snd::internal::driver::WaveSoundLoader*)((u8*)usedNode + -0x44))->isInUse()) {
            ((nw::snd::internal::driver::WaveSoundLoader*)((u8*)usedNode + -0x44))->freePlayerHeap();
            mUsedList.erase(usedNode);
            mFreeList.insert(&mFreeList.mNode, usedNode);
        }
    }
}
