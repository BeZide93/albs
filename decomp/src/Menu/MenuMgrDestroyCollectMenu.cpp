#include "Heap/Heap.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

void MenuMgr::destroyCollectMenu()
{
    if ((u16)mBottomSlot.mIndex == 3 && mBottomSlot.mWindow) {
        sead::Heap* heap = mBottomSlot.mHeap;
        if (heap) heap->freeAll();
        mBottomSlot.mWindow = NULL;
        mBottomSlot.mIndex = -1;
    }
}
