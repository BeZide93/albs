#include "Resource/MainFileDevice.hpp"

#include "Cutscene/DemoMgrRead5.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/ArchiveFileDevice.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Resource/RomFileDevice.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_006F53F0[];

sead::MainFileDevice::MainFileDevice(sead::Heap* heap)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mSelf = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_006F5BF8;
    mIsPermitted = true;
    mDriveName.copy("main");
    mFileDevice = NULL;
    mFileDevice = new (heap, 4) sead::RomFileDevice("ctr");
}

bool sead::FileDevice::tryGetFileSize(u32* outSize, sead::FileHandle* handle)
{
    if (!mIsPermitted || !handle || !outSize) return false;
    return doGetFileSize(outSize, handle);
}

bool sead::MainFileDevice::doIsExistFile(bool* outIsExisting, const sead::SafeString& path)
{
    return mFileDevice->tryIsExistFile(outIsExisting, path);
}

bool sead::MainFileDevice::doGetFileSize(u32* outSize, sead::FileHandle* handle)
{
    return mFileDevice->tryGetFileSize(outSize, handle);
}

sead::FileDevice* sead::MainFileDevice::doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    return mFileDevice->tryOpen(handle, path, openFlag, handle->mDivSize);
}

bool sead::MainFileDevice::doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    return mFileDevice->tryRead(outReadSize, handle, buffer, size);
}

bool sead::MainFileDevice::doClose(sead::FileHandle* handle)
{
    return mFileDevice->tryClose(handle);
}

sead::MainFileDevice::~MainFileDevice()
{
    if (mFileDevice != NULL) {
        delete mFileDevice;
        mFileDevice = NULL;
    }
}

bool sead::MainFileDevice::doIsAvailable()
{
    return mFileDevice->isAvailable();
}

bool sead::MainFileDevice::doIsMatchDevice(sead::FileHandle* handle)
{
    sead::FileDevice* fileDevice = mFileDevice;
    return fileDevice->doIsMatchDevice(handle);
}
