#include "Sound/PlayerHeap.hpp"
#include "Types.hpp"

void* nw::snd::internal::PlayerHeap::alloc(u32 size)
{
    void* memory;
    void* current = mCurrent;
    if ((u32)(s32)mEnd < (u32)(s32)((u8*)current + size)) {
        memory = NULL;
    } else {
        mCurrent = (void*)((s32)((u8*)current + size + 0x1F) & ~0x1F);
        memory = current;
    }
    return memory;
}

void nw::snd::internal::PlayerHeap::clear()
{
    mCurrent = mStart;
}

bool nw::snd::internal::PlayerHeap::create(void* buffer, u32 size)
{
    s32 isSucceeded;
    s32 start = (s32)((u8*)buffer + 0x1F) & ~0x1F;
    if ((u32)start > (s32)((u8*)buffer + size)) {
        isSucceeded = 0;
    } else {
        mStart = (void*)start;
        mEnd = (u8*)buffer + size;
        mCurrent = (void*)start;
        isSucceeded = 1;
    }
    return isSucceeded;
}

nw::snd::internal::PlayerHeap::PlayerHeap()
{
    unk4 = 0;
    mSoundPlayer = NULL;
    mStart = NULL;
    mEnd = NULL;
    mCurrent = NULL;
    mState = 0;
    mSoundPlayerLink.mNext = NULL;
    mSoundPlayerLink.mPrev = NULL;
}
