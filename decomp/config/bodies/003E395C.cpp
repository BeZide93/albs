enum {
    cResult_NoQueue = 0xD8A02BF8,
    cResult_NoInterrupt = 0x2BEF,
    cResult_InterruptsLost = 0xD8A02A02,
};

static void checkResult(s32 result)
{
    if (result < 0) nn::err::handleFailure(result);
}

// The memory that the system shares holds the first interrupt's place, their number, whether some were lost, and behind twelve bytes
// a ring of 52 interrupts.
static s32 popInterrupt(nn::gxlow::InterruptQueue* queue, u8* outInterrupt)
{
    const u8* shared = (const u8*)queue->mAddress;
    if (shared == NULL) return cResult_NoQueue;
    if (shared[1] == 0) return cResult_NoInterrupt;
    *outInterrupt = shared[12 + shared[0]];

    s32 header, address;
    do {
        address = queue->mAddress;
        header = ldrex(address);
        u8 first = ((u8)header + 1u) % 52;
        u8 num = (u8)(header >> 8) - 1;
        header = (header & ~0xFFFF) | num << 8 | first;
    } while (strex(header, address) != 0);
    return ((const u8*)queue->mAddress)[2] == 1 ? cResult_InterruptsLost : 0;
}

void nn::gxlow::InterruptMgr::run()
{
    enum { cWaitState_Waiting = 1, cWaitState_Signaled = 2 };

    for (;;) {
        s32 unused;
        checkResult(::svc<0x24, 0xD>(unused, mEvent, -1, -1)); // WaitSynchronization, without an end
        checkResult(::svc<0x19, 0x1>(unused, mEvent));         // ClearEvent
        if (mIsEnding) return;

        u8 interrupt;
        while (popInterrupt(&mQueue, &interrupt) != cResult_NoInterrupt) {
            mLock.enter();
            void (*handler)() = (void (*)())mHandlers[interrupt];
            if (handler != NULL) handler();
            u8 waitState = mWaitState;
            mWaitState = cWaitState_Signaled;
            if (waitState == cWaitState_Waiting) mInterruptEvent.signal();
            mLock.leave();
        }
    }
}
