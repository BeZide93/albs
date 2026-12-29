#include "Library/LightSemaphore.hpp"

#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_003CD760()
{

}

bool nn::os::CriticalSection::tryLock()
{
    s32 isFailed;
    do {
        s32 lock = ldrex((s32)this);
        if (lock <= 0) {
            clrex();
            return false;
        }
        isFailed = strex(-lock, (s32)this);
    } while (isFailed != 0);
    return true;
}

// Gives a plain memory block of the heap back.
void nn::os::SharedMemoryBlock::freeInHeap()
{
    if (mAddress == 0) return;
    sMemoryBlockSpace.free(this);
}

void nn::os::LightSemaphore::acquire()
{
    s32 v3;
    s32 v7;
    for (;;) {
        for (;;) {
            s32 count = ldrex((s32)this);
            if (count <= 0) break;
            s32 v8 = strex(count - 1, (s32)this);
            if (v8 == 0) return;
        }
        clrex();
        do {
            s32 v2 = ldrexh((s32)&mWaitingNum);
            v3 = strexh((s16)(v2 + 1), (s32)&mWaitingNum);
        } while (v3 != 0);
        nn::svc::arbitrateAddress(sAddressArbiter, (s32)this, 1, 1, 0, 0);
        do {
            s32 v6 = ldrexh((s32)&mWaitingNum);
            v7 = strexh((s16)(v6 - 1), (s32)&mWaitingNum);
        } while (v7 != 0);
    }
}

s32 nn::os::LightSemaphore::release(s32 num)
{
    s32 count;
    s32 isFailed;
    s16 maxCount = mMaxCount;
    do {
        count = ldrex((s32)this);
        isFailed = strex(maxCount - num < count ? maxCount : count + num, (s32)this);
    } while (isFailed != 0);
    if (count <= 0 || mWaitingNum > 0) nn::svc::arbitrateAddress(sAddressArbiter, (s32)this, 0, num, 0, 0);
    return count;
}

bool sead::CriticalSection::tryLock()
{
    return ((nn::os::CriticalSection*)&unk10)->tryEnter();
}

bool nn::os::CriticalSection::tryEnter()
{
    bool isLocked;
    if (tls() != mOwner) {
        isLocked = tryLock();
        if (!isLocked) return isLocked;
        mOwner = tls();
    }
    mLockCount++;
    isLocked = true;
    return isLocked;
}

void func_003CD92C()
{

}

nn::os::SharedMemoryBlock* nn::os::SharedMemoryBlock::destructMapped()
{
    s32 v4;
    close();
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mHandle = 0;
    }
    return this;
}
