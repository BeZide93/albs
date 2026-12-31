#include "Cutscene/DemoMgrRead5.hpp"
#include "Heap/Heap.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Raw.hpp"
#include "Resource/AnyFileDevice.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileDeviceMgrLoad.hpp"
#include "Resource/FileHandle.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

AnyFileDevice::AnyFileDevice(s32 capacity, sead::Heap* heap, s32 alignment)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mSelf = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_006F5BF8;
    mIsPermitted = true;
    mDriveName.copy("any");
    mDevices.mPtrNum = 0;
    mDevices.mPtrNumMax = 0;
    mDevices.ptrs() = NULL;
    mCurrentDevice = NULL;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mDevices, capacity, heap, alignment);
}

bool AnyFileDevice::doGetFileSize(u32* outSize, sead::FileHandle* handle)
{
    sead::FileDevice* device = handle->mDevice;
    mCurrentDevice = device;
    return device->tryGetFileSize(outSize, handle);
}

bool AnyFileDevice::doClose(sead::FileHandle* handle)
{
    sead::FileDevice* device = handle->mDevice;
    mCurrentDevice = device;
    return device->tryClose(handle);
}

bool AnyFileDevice::doIsExistFile(bool* outIsExisting, const sead::SafeString& path)
{
    sead::FileDevice* fileDevice = findDevice(path);
    mCurrentDevice = fileDevice;
    *outIsExisting = fileDevice ? 1 : 0;
    return true;
}

u8* AnyFileDevice::doLoad(sead::FileLoadArg* arg)
{
    sead::FileDevice* fileDevice = findDevice(arg->mPath);
    if (!fileDevice) return (u8*)fileDevice;
    mCurrentDevice = fileDevice;
    return fileDevice->tryLoad(arg);
}

sead::FileDevice* AnyFileDevice::doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    sead::FileDevice* fileDevice = findDevice(path);
    if (fileDevice) {
        mCurrentDevice = fileDevice;
        fileDevice = fileDevice->tryOpen(handle, path, openFlag, handle->mDivSize);
    }
    return fileDevice;
}

bool AnyFileDevice::doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    sead::FileDevice* device = handle->mDevice;
    mCurrentDevice = device;
    return device->tryRead(outReadSize, handle, buffer, size);
}

AnyFileDevice::~AnyFileDevice()
{
    freePtrArray((sead::PtrArrayImpl*)&mDevices);
}

bool sead::FileDevice::isAvailable()
{
    if (!mIsPermitted) return false;
    return doIsAvailable();
}

bool AnyFileDevice::doIsAvailable()
{
    sead::FileDevice** p = mDevices.ptrs();
    for (;;) {
        if (p == &mDevices.ptrs()[mDevices.mPtrNum]) return false;
        if ((*p)->isAvailable()) break;
        p = &p[1];
    }
    return true;
}

bool AnyFileDevice::doIsMatchDevice(sead::FileHandle* handle)
{
    sead::FileDevice** p = mDevices.ptrs();
    for (;;) {
        if (p == &mDevices.ptrs()[mDevices.mPtrNum]) return false;
        sead::FileDevice* p2 = *p;
        if (p2->doIsMatchDevice(handle)) break;
        p = &p[1];
    }
    return true;
}

sead::FileDevice* AnyFileDevice::findDevice(const sead::SafeString& path)
{
    s32 b20[1];
    sead::FileDevice* p2;
    sead::FileDevice** p = mDevices.ptrs();
    for (;;) {
        if (p == &mDevices.ptrs()[mDevices.mPtrNum]) return NULL;
        p2 = *p;
        if (p2->isAvailable()) {
            field<u8>(b20, 0x0) = 0;
            p2->tryIsExistFile((bool*)b20, path);
            if (field<u8>(b20, 0x0) != 0) break;
        }
        p = &p[1];
    }
    return p2;
}
