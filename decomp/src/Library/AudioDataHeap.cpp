#include "Library/FrameHeap.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Library/AudioDataHeap.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/SoundFrameHeapState.hpp"
#include "Library/SoundHeap.hpp"
#include "Library/Util/FrameHeapState.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006EFD9C[];
extern const s32 data_006F6974[];
extern s32 sUnusedHeapFill;

void nw::ut::FrameHeap::initializeBase(s32 magic, s32 start, s32 end, s32 options)
{
    mOptions = (u8)options;
    mMagic = magic;
    mStart = start;
    mEnd = end;
    if (((u8)options & 2) != 0) __aeabi_memset((void*)start, end - start, sUnusedHeapFill);
    nw::ut::internal::LinkListImpl* siblings = &sHeaps;
    nw::ut::FrameHeap* parent = nw::ut::FrameHeap::findContaining(siblings, this);
    if (parent) siblings = &parent->mChildren;
    siblings->insert(&siblings->mNode, &mLink);
}

nw::ut::FrameHeap* nw::ut::FrameHeap::free(s32 mode)
{
    if ((mode & 1) != 0) {
        s32 start = mStart;
        fillFreed((void*)start, mHead - start);
        s32 start2 = mStart;
        mStates = NULL;
        mHead = start2;
    }
    if ((mode & 2) != 0) {
        s32 tail = mTail;
        fillFreed((void*)tail, mEnd - tail);
        nw::ut::FrameHeapState* state = mStates;
        while (state) {
            state->mTail = mEnd;
            state = state->mPrevious;
        }
        mTail = mEnd;
    }
    return this;
}

nw::ut::FrameHeap* nw::ut::FrameHeap::findContaining(nw::ut::internal::LinkListImpl* heaps, void* address)
{
    nw::ut::internal::LinkListNode* node;
    nw::ut::internal::LinkListNode* nextNode = heaps->mNode.mNext;
    if (nextNode != &heaps->mNode) {
        for (;;) {
            node = nextNode;
            nextNode = nextNode->mNext;
            if ((u32)field<s32>(node, 0x8) <= (u32)(s32)address && (u32)(s32)address < (u32)field<s32>(node, 0xC)) break;
            if (nextNode == &heaps->mNode) return NULL;
        }
        nw::ut::FrameHeap* heap = nw::ut::FrameHeap::findContaining((nw::ut::internal::LinkListImpl*)((u8*)node + 0x14), address);
        if (!heap) heap = (nw::ut::FrameHeap*)((u8*)node + -0x4);
        return heap;
    }
    return NULL;
}

void nw::ut::FrameHeap::finalizeBase()
{
    nw::ut::internal::LinkListImpl* siblings = &sHeaps;
    nw::ut::FrameHeap* parent = nw::ut::FrameHeap::findContaining(siblings, this);
    if (parent) siblings = &parent->mChildren;
    siblings->erase(&mLink);
    mMagic = 0;
}

nw::ut::FrameHeap* nw::ut::FrameHeap::create(void* start, s32 size, s32 options, s32 a3)
{
    s32 end = (s32)((u8*)start + size) & ~3;
    nw::ut::FrameHeap* heap = (nw::ut::FrameHeap*)((s32)((u8*)start + 0x3) & ~3);
    if ((s32)((u8*)heap + -end) > 0 || (u32)(end - (s32)heap) < 0x34) return NULL;
    if (heap) {
        heap->mLink.mNext = NULL;
        heap->mLink.mPrev = NULL;
        heap->mChildren.mNode.mNext = &heap->mChildren.mNode;
        heap->mChildren.mCount = 0;
        field<s32>(heap, 0x0) = (s32)data_006EFD9C;
        heap->mChildren.mNode.mPrev = &heap->mChildren.mNode;
    }
    heap->initializeBase(0x46524D48, (s32)((u8*)heap + 0x34), end, options);
    copy<2>(&heap->mHead, &heap->mStart);
    heap->mStates = NULL;
    return heap;
}

nw::ut::FrameHeap* nw::ut::FrameHeap::destroy()
{
    finalizeBase();
    return this;
}

bool nw::snd::internal::FrameHeap::create(void* buffer, s32 size)
{
    if (mHeap) {
        clearSections();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }

    u32 start = ((u32)buffer + 3) & ~3;
    u32 end = (u32)buffer + size;
    if (start > end) return false;
    mHeap = nw::ut::FrameHeap::create((void*)start, end - start, 0, 0);
    if (!mHeap) return false;
    return newSection();
}

void nw::snd::internal::FrameHeap::destroy()
{
    if (mHeap) {
        clearSections();
        mHeap->free(3);
        mHeap->destroy();
        mHeap = NULL;
    }
}

bool nw::snd::SoundHeap::create(void* buffer, s32 size)
{
    mLock.enter();
    s32 isCreated = mFrameHeap.create(buffer, size);
    mLock.leave();
    return isCreated;
}

void nw::snd::SoundHeap::destroy()
{
    mLock.enter();
    if (!mFrameHeap.mHeap) {
        mLock.leave();
        return;
    }
    mLock.enter();
    mFrameHeap.clear();
    mLock.leave();
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    instance->waitCommandReply(instance->flushCommand(true));
    mFrameHeap.destroy();
    mLock.leave();
}

sead::AudioDataHeap::AudioDataHeap(s32 size, sead::Heap* heap) : mBuffer(NULL), mDataMgr(NULL), mArchive(NULL)
{
    field<const s32*>(this, 0x20) = data_006F6974; // the second parent's table
    if (!heap) heap = sead::Heap::getCurrent();
    if (size == 0) size = heap->getMaxAllocatableSize(32) - 32;
    mBuffer = operator new[](size, heap, 32);
    create(mBuffer, size);
}

sead::AudioDataHeap::~AudioDataHeap()
{
    destroy();
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}
