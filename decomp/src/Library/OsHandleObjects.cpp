#include "Library/OsHandleObjects.hpp"

#include "Event/Event.hpp"
#include "Library/Applet.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"

nn::os::SharedMemoryBlock::~SharedMemoryBlock()
{
    s32 v4;
    finalize();
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mHandle = 0;
    }
}

static void closeKernelHandle(s32& handle)
{
    if (handle == 0) return;
    s32 unused;
    svc<0x23, 0x1>(unused, handle);
    handle = 0;
}

nn::os::AutoStackManager::~AutoStackManager()
{
    unk0 = (S_001023E8_0*)data_006B4948;  // the class's table
    if (mIsInitialized) {
        closeKernelHandle(mHandle);
        mIsInitialized = false;
    }
    closeKernelHandle(mHandle);
}

nn::os::Event::Event()
{
    mHandle = 0;
}

nn::os::Event::~Event()
{
    s32 v2;
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle);
        mHandle = 0;
    }
}

s32* nn::os::closeHandle(s32* handle)
{
    s32 v2;
    s32 handle2 = *handle;
    if (handle2 != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle2);
        *handle = 0;
    }
    return handle;
}

nn::os::Thread::~Thread()
{
    s32 v4;
    join();
    s32 handle = mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mHandle = 0;
    }
}

void nn::os::SharedMemoryBlock::freeAddress()
{
    sSharedMemorySpace.free(this);
}

s32 nn::os::SharedMemoryBlock::allocateAddress(s32 size)
{
    return sSharedMemorySpace.allocate(this, size, 0x1000);
}

s32* nn::os::closeHandle_003CDC58(s32* handle)
{
    s32 v2;
    s32 handle2 = *handle;
    if (handle2 != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, handle2);
        *handle = 0;
    }
    return handle;
}
