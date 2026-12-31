#include "Library/SoundFrameHeapState.hpp"

#include "Library/FrameHeap.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::FrameHeap::loadState(s32 level)
{
    if (level == 0) {
        clearSections();
        mHeap->free(3);
        newSection();
        return;
    }
    s32 isDisposed = disposeSectionsAtOnce(level);
    while ((s32)mSections.mCount > level) {
        nw::ut::internal::LinkListNode* sectionNode = mSections.mNode.mPrev;
        if (isDisposed != 0) field<u8>(sectionNode, 0x14) = 0;
        if (field<u8>(sectionNode, 0x14) != 0) {
            s32 callbackNode = (s32)((u8*)sectionNode + 0xC);
            while (callbackNode != field<s32>(sectionNode, 0xC)) {
                callbackNode = field<s32>(callbackNode, 0x4);
                s32 disposeFunction = field<s32>(callbackNode, 0x10);
                if (disposeFunction != 0) ((void (*)(s32, s32, s32))disposeFunction)(field<s32>(callbackNode, 0x8), field<s32>(callbackNode, 0xC), field<s32>(callbackNode, 0x14));
            }
        }
        ((nw::ut::internal::LinkListImpl*)((u8*)sectionNode + 0x8))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(sectionNode, 0xC), (nw::ut::internal::LinkListNode*)((u8*)sectionNode + 0xC));
        mSections.erase(sectionNode);
    }
    mHeap->restoreState(level);
    mHeap->saveState(mSections.mCount);
    newSection();
}

s32 nw::snd::internal::FrameHeap::saveState()
{
    s32 level;
    if (!mHeap->saveState(mSections.mCount)) {
        level = -1;
    } else if (newSection()) {
        level = (s32)mSections.mCount - 1;
    } else {
        mHeap->restoreState(0);
        level = -1;
    }
    return level;
}
