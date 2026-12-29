#include "Library/LinkListErase.hpp"

#include "Library/FrameHeap.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/Util/FrameHeapState.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"
#include <stdarg.h>

void nw::ut::internal::LinkListImpl::eraseNode(nw::ut::internal::LinkListNode* node)
{
    nw::ut::internal::LinkListNode* next2;
    nw::ut::internal::LinkListNode* next = node->mNext;
    if (node != next) {
        do {
            next2 = node->mNext;
            nw::ut::internal::LinkListNode* prev = node->mPrev;
            next2->mPrev = prev;
            prev->mNext = next2;
            mCount = (s32)mCount - 1;
            node->mNext = NULL;
            node->mPrev = NULL;
            node = next2;
        } while (next2 != next);
    }
}

void nw::ut::internal::LinkListImpl::eraseRange(nw::ut::internal::LinkListNode* begin, nw::ut::internal::LinkListNode* end)
{
    nw::ut::internal::LinkListNode* next;
    if (begin != end) {
        do {
            next = begin->mNext;
            nw::ut::internal::LinkListNode* prev = begin->mPrev;
            next->mPrev = prev;
            prev->mNext = next;
            mCount = (s32)mCount - 1;
            begin->mNext = NULL;
            begin->mPrev = NULL;
            begin = next;
        } while (next != end);
    }
}

void nw::font::CommandBuffer::add(void* commands, s32 size)
{
    memcpy((u8*)mBuffer + mSize, commands, size);
    mSize += size;
}

void nw::font::CommandBuffer::initialize(void* buffer, s32 capacity, u8 a3)
{
    s32 alignedBuffer = (s32)((u8*)buffer + 0x3) & ~3;
    mBuffer = (void*)alignedBuffer;
    unkC = a3;
    mSize = 0;
    mCapacity = (s32)((u8*)buffer + capacity - alignedBuffer) & ~7;
}

void nw::font::CommandBuffer::align(s32 alignment)
{
    s32 size = mSize;
    s32 alignedSize = size + alignment - 1 & ~(alignment - 1);
    __aeabi_memclr((u8*)mBuffer + size, alignedSize - size);
    mSize = alignedSize;
}

nw::font::CommandBuffer::CommandBuffer()
{
    mBuffer = NULL;
    mSize = 0;
    mCapacity = 0;
    unkC = 0;
}

void nw::ut::snprintf(const char* buffer, u32 size, u32 maxLength, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (size > maxLength + 1) size = maxLength + 1;
    vsnprintf((char*)buffer, size, format, args);
    va_end(args);
}

bool nw::ut::FrameHeap::restoreState(s32 tag)
{
    s32 isRestored;
    nw::ut::FrameHeapState* state = mStates;
    if (tag != 0) {
        if (!state) goto L27;
        while (state->mTag != tag) {
            state = state->mPrevious;
            if (!state) goto L27;
        }
    }
    if (state) {
        s32 savedHead = state->mHead;
        s32 oldHead = mHead;
        s32 oldTail = mTail;
        mHead = savedHead;
        mTail = state->mTail;
        mStates = state->mPrevious;
        fillFreed((void*)savedHead, oldHead - savedHead);
        fillFreed((void*)oldTail, mTail - oldTail);
        isRestored = 1;
        return isRestored;
    }
L27:;
    isRestored = 0;
    return isRestored;
}

bool nw::ut::FrameHeap::saveState(s32 tag)
{
    s32 isSaved;
    s32 head = mHead;
    s32 state = head + 3 & ~3;
    if ((u32)mTail >= (u32)(state + 16)) {
        fillAllocated((void*)head, state - head + 16);
        mHead = state + 16;
        if (state != 0) {
            field<s32>(state, 0x8) = 0;
            field<s32>(state, 0x4) = head;
            field<s32>(state, 0x0) = tag;
            field<s32>(state, 0xC) = 0;
            isSaved = 1;
            field<s32>(state, 0x8) = mTail;
            field<s32>(state, 0xC) = (s32)mStates;
            mStates = (nw::ut::FrameHeapState*)state;
            return isSaved;
        }
    }
    isSaved = 0;
    return isSaved;
}
