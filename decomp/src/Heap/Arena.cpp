#include "Heap/Arena.hpp"

#include "Gfx/Graphics.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Library/DeviceMemory.hpp"
#include "Library/OsLightEvent.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/HeapFunctions.hpp"
#include "System/MainThread.hpp"
#include "System/Thread.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "System/ThreadMgr.hpp"
#include "Types.hpp"

extern u8 data_006F4EB8[];
extern bool sIsArenaInitialized;

void sead::Arena::initialize(u32 size)
{
    sIsArenaInitialized = true;
    mSize = size;
    mStart = nn::os::getDeviceMemoryAddress();
}

void sead::Graphics::lockDrawContext()
{
    s32 v2;
    void* lockCallback = mLockCallback;
    if (lockCallback) {
        ((void (*)(s32))lockCallback)(1);
        return;
    }
    s32 v = sThreadMgr->mCurrentThread.getValue();
    if ((u32)(s32)mLockThread == (u32)v) {
        s32 lockCount = mLockCount;
        if (lockCount > 0) {
            v2 = lockCount + 1;
            goto L1C;
        }
    }
    mCriticalSection.lock();
    vf44();
    v2 = 1;
    mLockThread = (sead::Thread*)v;
L1C:;
    mLockCount = v2;
}

void sead::Graphics::unlockDrawContext()
{
    void* lockCallback = mLockCallback;
    if (lockCallback) {
        ((void (*)(s32))lockCallback)(0);
        return;
    }
    sThreadMgr->mCurrentThread.getValue();
    s32 v = mLockCount - 1;
    mLockCount = v;
    if (v != 0) return;
    mLockThread = NULL;
    vf48();
    mCriticalSection.unlock();
}

void sead::ThreadMgr::init(sead::Heap* heap)
{
    createMainThread(heap);
}

void sead::ThreadMgr::createMainThread(sead::Heap* heap)
{
    u32 threadId;
    s32 result = nn::svc::getThreadId(&threadId, sCurrentThreadHandle);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailure(result);
    sead::IDisposer* threadId2 = (sead::IDisposer*)threadId;
    void* mainThread = operator new(0x8C, heap, 4);
    if (mainThread) {
        new (mainThread) sead::MainThread(heap, &sMainThread, threadId2);
        field<s32>(mainThread, 0x18) = (s32)data_006F4F04;
    }
    mMainThread = (sead::Thread*)mainThread;
    mCurrentThread.setValue((s32)mainThread);
}
