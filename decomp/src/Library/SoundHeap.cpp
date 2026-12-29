#include "Library/FrameHeapBlock.hpp"

#include "Library/FrameHeap.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/SoundFrameHeapState.hpp"
#include "Library/SoundHeap.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

void* nw::ut::FrameHeap::alloc(s32 size, s32 alignment)
{
    void* address;
    if (size == 0) size = 1;
    s32 alignedSize = size + 3 & ~3;
    s32 result = 0;
    if (alignment < 0) {
        s32 tail = mTail;
        address = (void*)(tail - alignedSize & ~(-alignment - 1));
        if ((u32)mHead <= (u32)(s32)address) {
            fillAllocated(address, tail - (s32)address);
            mTail = (s32)address;
            return address;
        }
    } else {
        s32 head = mHead;
        s32 start = head + alignment - 1 & ~(alignment - 1);
        if ((u32)mTail >= (u32)(start + alignedSize)) {
            fillAllocated((void*)head, start + alignedSize - head);
            result = start;
            mHead = start + alignedSize;
        }
    }
    address = (void*)result;
    return address;
}

void nw::snd::internal::FrameHeap::clear()
{
    clearSections();
    mHeap->free(3);
    newSection();
}

bool nw::snd::internal::FrameHeap::newSection()
{
    s32 section = (s32)mHeap->alloc(0x18, 4);
    if (section != 0) {
        field<s32>(section, 0x0) = 0;
        field<s32>(section, 0x4) = 0;
        field<s32>(section, 0x8) = 0;
        field<s32>(section, 0xC) = 0;
        field<s32>(section, 0x10) = 0;
        field<s32>(section, 0x14) = 0;
        field<s32>(section, 0x0) = 0;
        field<s32>(section, 0x4) = 0;
        field<s32>(section, 0x8) = 0;
        field<s32>(section, 0xC) = section + 0xC;
        field<s32>(section, 0x10) = section + 0xC;
        field<u8>(section, 0x14) = 1;
        ((nw::ut::internal::LinkListImpl*)(section + 8))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(section, 0xC), (nw::ut::internal::LinkListNode*)(section + 0xC));
        mSections.insert(&mSections.mNode, (nw::ut::internal::LinkListNode*)section);
        section = 1;
    }
    return section;
}

void nw::snd::internal::FrameHeap::clearSections()
{
    s32 areDisposed = disposeSectionsAtOnce(0);
    while ((s32)mSections.mCount != 0) {
        nw::ut::internal::LinkListNode* section = mSections.mNode.mPrev;
        if (areDisposed != 0) field<u8>(section, 0x14) = 0;
        if (field<u8>(section, 0x14) != 0) {
            s32 block = (s32)((u8*)section + 0xC);
            while (block != field<s32>(section, 0xC)) {
                block = field<s32>(block, 0x4);
                s32 callback = field<s32>(block, 0x10);
                if (callback != 0) ((void (*)(s32, s32, s32))callback)(field<s32>(block, 0x8), field<s32>(block, 0xC), field<s32>(block, 0x14));
            }
        }
        ((nw::ut::internal::LinkListImpl*)((u8*)section + 0x8))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(section, 0xC), (nw::ut::internal::LinkListNode*)((u8*)section + 0xC));
        mSections.erase(section);
    }
}

bool nw::snd::internal::FrameHeap::disposeSectionsAtOnce(s32 sectionIndex)
{
    s32 r2;
    s32 r6;
    s32 block;
    nw::ut::internal::LinkListNode* targetSection = NULL;
    s32 isDisposed = 0;
    nw::ut::internal::LinkListNode* firstSection = mSections.mNode.mNext;
    u32 index = mSections.mCount;
    s32 end = 0;
    nw::ut::internal::LinkListNode* section = &mSections.mNode;
    s32 isSameCallback = 1;
    if (section != firstSection) {
        do {
            nw::ut::internal::LinkListNode* prev = section->mPrev;
            index = (s32)index - 1;
            section = prev;
            if (end == 0 && field<s32>(prev, 0x8) != 0) {
                s32 lastBlock = field<s32>(prev, 0x10);
                r6 = field<s32>(lastBlock, 0x10);
                r2 = field<s32>(lastBlock, 0x14);
                end = field<s32>(lastBlock, 0x8) + field<s32>(lastBlock, 0xC);
            }
            block = field<s32>(prev, 0xC);
            if (block != (s32)((u8*)prev + 0xC)) {
                for (;;) {
                    s32 v6 = block;
                    block = field<s32>(block, 0x0);
                    s32 v7 = field<s32>(v6, 0x14);
                    if (r6 != field<s32>(v6, 0x10) || r2 != v7) break;
                    if (block == (s32)((u8*)prev + 0xC)) goto L2D;
                }
                isSameCallback = 0;
            }
        L2D:;
            if ((s32)index == sectionIndex) {
                targetSection = section;
                break;
            }
        } while (section != firstSection);
        if (end != 0 && isSameCallback != 0) {
            if (r6 != 0) ((void (*)(s32, s32, s32, s32))r6)((s32)targetSection, end - (s32)targetSection, r2, block);
            isDisposed = 1;
        }
    }
    return isDisposed;
}

void* nw::snd::internal::FrameHeap::alloc(s32 size, void* disposeCallback, void* disposeCallbackArg)
{
    void* block = mHeap->alloc((size + 0x1F & ~0x1F) + 32, 32);
    if (block) {
        field<s32>(block, 0x0) = 0;
        field<s32>(block, 0x4) = 0;
        field<s32>(block, 0x8) = (s32)((u8*)block + 0x20);
        field<s32>(block, 0xC) = size;
        field<s32>(block, 0x10) = (s32)disposeCallback;
        field<s32>(block, 0x14) = (s32)disposeCallbackArg;
        nw::ut::internal::LinkListNode* section = mSections.mNode.mPrev;
        ((nw::ut::internal::LinkListImpl*)((u8*)section + 0x8))->insert((nw::ut::internal::LinkListNode*)((u8*)section + 0xC), (nw::ut::internal::LinkListNode*)block);
        block = (u8*)block + 0x20;
    }
    return block;
}

nw::snd::internal::FrameHeap::FrameHeap()
{
    mHeap = NULL;
    mSections.mCount = 0;
    mSections.mNode.mNext = &mSections.mNode;
    mSections.mNode.mPrev = &mSections.mNode;
}

nw::snd::internal::FrameHeap::~FrameHeap()
{
    if (mHeap) {
        clearSections();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }
}

void* nw::snd::SoundHeap::alloc(s32 size)
{
    mLock.enter();
    mLock.enter();
    void* data = mFrameHeap.alloc(size, (void*)&nw::snd::SoundHeap::disposeCallback, NULL);
    mLock.leave();
    mLock.leave();
    return data;
}

nw::snd::SoundHeap::SoundHeap()
{
    mLock.mLock = 0;
    mLock.mOwner = 0;
    mLock.mLockCount = -1;
    mLock.initialize();
}

nw::snd::SoundHeap::~SoundHeap()
{
    mLock.enter();
    if (mFrameHeap.mHeap) {
        mLock.enter();
        mFrameHeap.clear();
        mLock.leave();
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        instance->waitCommandReply(instance->flushCommand(true));
        mFrameHeap.destroy();
        mLock.leave();
    } else {
        mLock.leave();
    }
    mLock.mLockCount = -1;
}
