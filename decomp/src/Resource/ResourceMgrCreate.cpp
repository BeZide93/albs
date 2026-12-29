#include "Resource/ResourceMgrCreate.hpp"

#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsThreadEntry.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Resource/AnyFileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/RomFileDevice.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

s32 func_00100070(s32, s32, s32);

// Constructor of the resource manager: seven stacked levels of resources, of which the lowest is Res:Root, and three more.
GameResourceMgr::GameResourceMgr()
    : mStageSide(0), mLevel(0), mCurrentHeap(NULL), mCurrentResources(NULL), mVramHeaps(NULL), mFileDevice(NULL)
{
    for (s32 i = 0; i < 7; ++i) mArchives[i] = NULL;

    sead::RomFileDevice* romDevice = new sead::RomFileDevice();
    AnyFileDevice* fileDevice = new AnyFileDevice(1, NULL, 4);
    mFileDevice = fileDevice;
    fileDevice->addDevice(romDevice);

    mVramHeaps = new VramHeapSet();

    sead::Heap* heap = sead::ExpHeap::tryCreate(0x1A60000, "Res:Root", NULL, 1, false);
    mLevels[safeIndex(mLevel, 7)].mHeap = heap;
    mCurrentHeap = heap;
    mLevels[safeIndex(mLevel, 7)].mResources.mPtrNum = 0;
    mCurrentResources = &mLevels[safeIndex(mLevel, 7)].mResources;
}

s32 nn::fs::cmdInitializeWithSdkVersion(s32* session, s32 version)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8610042;
    field<s32>(tls(), 0x84) = version;
    field<s32>(tls(), 0x88) = 32;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

void nn::os::LightEvent::initialize(bool isManualReset)
{
    s32 v3;
    nn::os::initializeSimpleLock((s32*)((u8*)this + 0x4));
    do {
        s32 v2 = ldrex((s32)this);
        v3 = strex(isManualReset ? -2 : -1, (s32)this);
    } while (v3 != 0);
}

void nn::os::clearThreadLocalStorage()
{
    field<s32>(tls(), 0x0) = 0;
    field<s32>(tls(), 0x4) = 0;
    field<s32>(tls(), 0x8) = 0;
    field<s32>(tls(), 0xC) = 0;
    field<s32>(tls(), 0x10) = 0;
    field<s32>(tls(), 0x14) = 0;
    field<s32>(tls(), 0x18) = 0;
    field<s32>(tls(), 0x1C) = 0;
    field<s32>(tls(), 0x20) = 0;
    field<s32>(tls(), 0x24) = 0;
    field<s32>(tls(), 0x28) = 0;
    field<s32>(tls(), 0x2C) = 0;
    field<s32>(tls(), 0x30) = 0;
    field<s32>(tls(), 0x34) = 0;
    field<s32>(tls(), 0x38) = 0;
    field<s32>(tls(), 0x3C) = 0;
}

// The C library's own data for this thread.
s32 nn::os::initializeThreadLibrary()
{
    s32 v;
    field<s32>(tls(), 0x5C) = tls() + 0x60;
    field<s32>(tls(), 0x64) = 0x100048;
    field<s32>(tls(), 0x68) = 0x104244;
    field<s32>(tls(), 0x60) = 0;
    field<u8>(tls(), 0x6C) = 0;
    field<s32>(tls(), 0x70) = 0;
    field<s32>(tls(), 0x74) = 0;
    field<s32>(tls(), 0x78) = 0;
    if (0 == 0) {
        v = 0;
    } else {
        v = func_00100070(0x104244, 0, tls() + 0x60);
    }
    field<s32>(tls(), 0x7C) = v;
    return v;
}

s32 nn::os::startThread(s32 thread, s32 typeInfo, s32 function, s32 param, s32 stackBottom, s32 priority, s32 processor, s32 isAutoStack)
{
    s32 handle;
    s32 v8;
    s32 v = stackBottom;
    s32 v2 = field<s32>(typeInfo, 0x4);
    s32 v3 = v - field<s32>(typeInfo, 0x0) & ~7;
    if (isAutoStack == 0) v = 0;
    ((void (*)(s32, s32))v2)(param, v3);
    s32 v6 = v3 - 0x14 & ~7;
    field<s32>(v6, 0x0) = field<s32>(typeInfo, 0x8);
    s32 v7 = field<s32>(typeInfo, 0xC);
    field<s32>(v6, 0x10) = v;
    field<s32>(v6, 0xC) = v3;
    field<s32>(v6, 0x4) = v7;
    field<s32>(v6, 0x8) = function;
    if ((u32)priority <= 32) {
        v8 = priority + 32;
    } else if ((u32)(priority + (s32)(s32)0xAEF62B00) <= 0x27) {
        v8 = priority + (s32)(s32)0xAEF62B18;
    } else {
        v8 = priority + (s32)(s32)0x93725B00;
        if ((u32)v8 > 64) v8 = -1;
    }
    s32 v9 = nn::svc::createThread(&handle, (s32)&nn::os::runThread, v6, v6, v8, processor);
    if ((s32)((u32)v9 >> 0x1F) == 0) {
        field<s32>(thread, 0x0) = handle;
        field<u8>(thread, 0x4) = 0;
        v9 = 0;
        field<u8>(thread, 0x5) = 0;
    }
    return v9;
}
