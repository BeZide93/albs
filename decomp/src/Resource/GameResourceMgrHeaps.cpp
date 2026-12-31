#include "Heap/Heap.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Types.hpp"

void GameResourceMgr::popHeaps(s32 level)
{
    if (level > mLevel || level == 0) return;
    sead::Heap* heap = mLevels[safeIndex(level, 7)].mHeap;
    heap->destroy();
    s32 index = level;
    if (level < 7) {
        do {
            mLevels[safeIndex(index, 7)].mHeap = NULL;
            mLevels[safeIndex(index, 7)].mSubHeap = NULL;
            mLevels[safeIndex(index, 7)].mArchiveHeap = NULL;
            ResourceLevel* resourceLevel = &mLevels[safeIndex(index, 7)];
            index++;
            resourceLevel->mResources.mPtrNum = 0;
        } while (index < 7);
    }
    mLevel = level - 1;
    mCurrentHeap = mLevels[safeIndex(level - 1, 7)].mHeap;
    mCurrentResources = &mLevels[safeIndex(level - 1, 7)].mResources;
    mVramHeaps->pop(level);
}
