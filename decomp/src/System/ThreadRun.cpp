#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

// Hands each message to calc until the quit message comes.
void sead::Thread::run()
{
    for (;;) {
        s32 v2 = ((sead::MessageQueue*)((u8*)this + 0x1C))->pop(mBlockType);
        if (mQuitMessage == v2) break;
        calc(v2);
    }
}

void sead::Thread::sleep(u32 spanLow, s32 spanHigh)
{
    s32 v = (s32)((s64)((u64)(u32)spanHigh * (u32)(s32)(s32)0xBAD34AEE));
    s32 v2 = spanHigh * 0 + ((spanHigh >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)spanHigh * (u32)(s32)(s32)0xBAD34AEE)) >> 32));
    s32 v3 = (s32)(join(v, v2) + (s64)((u64)(u32)3 * (u32)spanLow));
    s32 v4 = (s32)(((s64)((u64)(u32)spanLow * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
    nn::os::sleepThread(v4 + v3, (s32)((s64)((u64)(u32)spanHigh * (u32)3)) + ((u32)(v4) < (u32)0) + (s32)((join(v, v2) + (s64)((u64)(u32)3 * (u32)spanLow)) >> 32) + ((u32)(v4 + v3) < (u32)v3));
}
