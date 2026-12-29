#include "Library/AudioDataHeap.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

bool sead::AudioDataMgr::loadData(s32 itemId, s32 loadFlags, s32 loadBlockSize, sead::AudioDataHeap* heap)
{
    sead::AudioDataHeap* dataHeap = heap;
    if (!dataHeap) {
        dataHeap = mDataHeap;
        if (!dataHeap) return false;
    }
    if (mSoundArchiveLoader.isAvailable()) return mSoundArchiveLoader.loadData(itemId, (nw::snd::SoundMemoryAllocatable*)dataHeap, loadFlags, loadBlockSize);
    return false;
}
