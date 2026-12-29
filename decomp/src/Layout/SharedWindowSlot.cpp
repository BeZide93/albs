#include "Layout/SharedWindowSlot.hpp"

#include "Heap/Heap.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SharedWindowEntry.hpp"
#include "Raw.hpp"
#include "Scene/SharedWindowTable.hpp"
#include "Types.hpp"

LayoutWindow* SharedWindowSlot::create(s16 index)
{
    sead::Heap* heap = mHeap;
    heap->freeAll();
    SharedWindowTable* table = mTable;
    LayoutWindow* layoutWindow = (LayoutWindow*)((s32 (*)(s32))((u32)table->mNum > (u32)index ? &table->mEntries[index] : table->mEntries)->mCreate)((s32)mHeap);
    mWindow = layoutWindow;
    mIndex = index;
    SharedWindowTable* table2 = mTable;
    SharedWindowEntry* entries = table2->mEntries;
    if ((u32)table2->mNum > (u32)index) entries = &entries[index];
    layoutWindow->addToDrawList(lsl(1, entries->mLayer));
    return mWindow;
}
