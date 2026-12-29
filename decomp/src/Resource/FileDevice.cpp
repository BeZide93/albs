#include "Resource/DirectoryBase.hpp"

#include "Heap/DeleteArray.hpp"
#include "Library/FileBase.hpp"
#include "Library/FileIo.hpp"
#include "Library/ThreadParam.hpp"
#include "Library/ThreadSync.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileDeviceMgrLoad.hpp"
#include "Resource/FileHandle.hpp"
#include "Resource/RomFileDeviceBase.hpp"
#include "Resource/SZSDecompressor.hpp"
#include "Save/FileOutputStream.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/Container.hpp"
#include "System/GameCoinData.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006EFBF4[];

void nn::fs::closeDirectory(void* directory)
{
    if (!directory) return;
    vcall<void>(directory, 0x4);
}

s32 nn::fs::getFileSize(s32* outSize, void* file)
{
    if (!outSize || !file) return (s32)(s32)0xE0E046BC;
    return vcall<s32>(file, 0xC, (s32)outSize, (s32)outSize);
}

s32 nn::fs::DirectoryBase::tryOpen(const char16* path)
{
    s32 directory;
    s32 archivePath[4];
    char16 character;
    s32 result;
    void* archive = nn::fs::findArchive(path);
    if (!archive) {
        result = (s32)(s32)0xC8804465;
    } else {
        const char16* directoryPath = path;
        do {
            character = *directoryPath;
            directoryPath = &directoryPath[1];
        } while (character != 0x3A);
        field<s32>(archivePath, 0x4) = (s32)directoryPath;
        field<s32>(archivePath, 0x0) = 4;
        field<s32>(archivePath, 0x8) = ((s32)wcslen(directoryPath) + 1) * 2;
        result = vcall<s32>(archive, 0x4, (s32)&directory, (s32)archivePath);
        if ((result & (s32)0x80000000) >= 0) mDirectory = (void*)directory;
    }
    return result;
}

s32 nn::fs::FileBase::tryFlush()
{
    s32 file = mFile & ~1;
    mFile = file;
    return nn::fs::flushFile((void*)(file & ~1));
}

s32 nn::fs::flushFile(void* file)
{
    if (!file) return (s32)(s32)0xE0E046BC;
    return vcall<s32>(file, 0x14);
}

void nn::fs::closeFile(void* file)
{
    if (!file) return;
    vcall<void>(file, 0x30);
}

u8* sead::FileDevice::doLoad(sead::FileLoadArg* arg)
{
    s32 handle[15];
    u32 readSize;
    s32 fileSize[2];
    u8* bufferSize;
    if (arg->mBuffer) {
        bufferSize = (u8*)arg->mBufferSize;
        if (!bufferSize) return bufferSize;
    }
    new (((sead::FileHandle*)handle)) sead::IDisposer();
    ((sead::FileHandle*)handle)->mDevice = NULL;
    field<s32>(((sead::FileHandle*)handle), 0x0) = (s32)data_006F4EA8;
    ((sead::FileHandle*)handle)->mOriginalDevice = NULL;
    ((sead::FileHandle*)handle)->mDivSize = 0;
    u32 divSize = arg->mDivSize;
    if (mIsPermitted) {
        ((sead::FileHandle*)handle)->mDivSize = divSize;
        sead::FileDevice* openedDevice = doOpen(((sead::FileHandle*)handle), arg->mPath, 0);
        ((sead::FileHandle*)handle)->mDevice = openedDevice;
        if (openedDevice) {
            ((sead::FileHandle*)handle)->mOriginalDevice = this;
            field<s32>(fileSize, 0x0) = 0;
            if (mIsPermitted && doGetFileSize((u32*)fileSize, ((sead::FileHandle*)handle))) {
                s32 requiredSize = field<s32>(fileSize, 0x0);
                if (requiredSize != 0) {
                    u32 bufferSize2 = arg->mBufferSize;
                    if ((s32)bufferSize2 == 0) {
                        bufferSize2 = requiredSize + 0x1F & ~0x1F;
                    } else if ((u32)requiredSize > bufferSize2) {
                        goto L7B;
                    }
                    u8* buffer = arg->mBuffer;
                    s32 isAllocated = 0;
                    if (!buffer) {
                        s32 alignment = arg->mAlignment;
                        s32 absoluteAlignment = (alignment ^ alignment >> 0x1F) - (alignment >> 0x1F);
                        if (absoluteAlignment <= 32) absoluteAlignment = 32;
                        buffer = (u8*)operator new[](bufferSize2, arg->mHeap, (alignment >= 0 ? 1 : -1) * absoluteAlignment);
                        isAllocated = 1;
                    }
                    readSize = 0;
                    bool isRead = tryRead(&readSize, ((sead::FileHandle*)handle), buffer, bufferSize2);
                    if (!isRead) {
                        if (isAllocated == 0) goto L7B;
                    } else {
                        if (mIsPermitted && doIsMatchDevice(((sead::FileHandle*)handle)) && doClose(((sead::FileHandle*)handle))) {
                            ((sead::FileHandle*)handle)->mDevice = NULL;
                            ((sead::FileHandle*)handle)->mOriginalDevice = NULL;
                            arg->mReadSize = readSize;
                            arg->mRoundupSize = bufferSize2;
                            arg->mNeedUnload = isAllocated;
                            ((sead::FileHandle*)handle)->sead::FileHandle::~FileHandle();
                            bufferSize = buffer;
                            return bufferSize;
                        }
                        if (isAllocated == 0) goto L7B;
                    }
                    deleteArray(buffer);
                }
            }
        }
    }
L7B:;
    ((sead::FileHandle*)handle)->sead::FileHandle::~FileHandle();
    return NULL;
}

u8* sead::FileDevice::tryLoad(sead::FileLoadArg* arg)
{
    if (!mIsPermitted) return NULL;
    return doLoad(arg);
}

sead::FileDevice* sead::FileDevice::tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, u32 divSize)
{
    sead::FileDevice* device;
    if (!mIsPermitted || !handle) {
        device = NULL;
    } else {
        handle->mDivSize = divSize;
        device = doOpen(handle, path, openFlag);
        handle->mDevice = device;
        if (device) handle->mOriginalDevice = this;
    }
    return device;
}

bool sead::FileDevice::tryRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 readSize[2];
    u32 divSize;
    u32 previousRemainingSize;
    bool isPermitted = mIsPermitted;
    u32 remainingSize = size;
    u8* destination = buffer;
    if (isPermitted) {
        if (handle) {
            isPermitted = doIsMatchDevice(handle);
            if (!isPermitted) return isPermitted;
            if (destination) {
                if ((s32)handle->mDivSize == 0) return doRead(outReadSize, handle, destination, remainingSize);
                s32 totalSize = 0;
                s32 v4 = totalSize;
                do {
                    divSize = handle->mDivSize;
                    u8* p2 = destination;
                    if ((s32)divSize > (s32)remainingSize) divSize = remainingSize;
                    field<s32>(readSize, 0x0) = v4;
                    if (!doRead((u32*)readSize, handle, p2, divSize)) {
                        if (!outReadSize) return false;
                        *outReadSize = totalSize;
                        return false;
                    }
                    s32 currentReadSize = field<s32>(readSize, 0x0);
                    totalSize += currentReadSize;
                    if (divSize > (u32)currentReadSize) break;
                    previousRemainingSize = remainingSize;
                    remainingSize -= divSize;
                    destination = &destination[currentReadSize];
                } while ((s32)previousRemainingSize != (s32)divSize);
                isPermitted = true;
                if (!outReadSize) return isPermitted;
                *outReadSize = totalSize;
                return isPermitted;
            }
        }
        return false;
    }
    return isPermitted;
}

sead::FileDevice::~FileDevice()
{
    sead::FileDeviceMgr* sFileDeviceMgr2 = sFileDeviceMgr;
    if (sFileDeviceMgr2) sFileDeviceMgr2->unmount(this);
}

void sead::FileDeviceMgr::unmount(sead::FileDevice* device)
{
    sead::ListNode* listNode = device ? &device->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mDevices.mCount--;
    }
    if (mDefaultDevice == device) mDefaultDevice = NULL;
}

bool sead::RomFileDeviceBase::doGetFileSize(u32* outSize, sead::FileHandle* handle)
{
    s32 fileSize[3];
    fileSize[0] = 0;
    fileSize[1] = 0;
    mLastResult = ((nn::fs::FileBase*)&handle->mStreamBuffer[8])->tryGetSize((s32*)fileSize);
    s32 fileSize2 = fileSize[0];
    s32 sizeHigh = fileSize[1];
    if (sizeHigh >= 0) {
        *outSize = fileSize2;
        fileSize2 = mLastResult;
    }
    return sizeHigh < 0 ? 0 : (fileSize2 >> 0x1F) + 1;
}

bool sead::RomFileDeviceBase::doIsExistFile(bool* outIsExisting, const sead::SafeString& path)
{
    s32 file[8];
    nn::fs::Directory directory;
    field<s32>(&directory, 0x0) = (s32)data_006EFBF4;
    directory.mDirectoryBase.mDirectory = NULL;
    s32 directoryResult = sead::openDirectory(&directory, (const char*)vcall<s32>(this, 0x70), path);
    mLastResult = directoryResult;
    if (((s32)((u32)(directoryResult & 0x3FC00) >> 0xA) == 0x11 && (directoryResult & 0x3FF) >= 0x64 && (directoryResult & 0x3FF) <= 0xB3) || (directoryResult & (s32)0x80000000) >= 0) {
        *outIsExisting = false;
        nn::fs::closeDirectory(directory.mDirectoryBase.mDirectory);
        return true;
    }
    ((nn::fs::FileStream*)file)->mFileBase.mFile = 0;
    ((nn::fs::FileStream*)file)->mFileBase.mPosition[0] = 0;
    ((nn::fs::FileStream*)file)->mFileBase.mPosition[1] = 0;
    ((nn::fs::FileStream*)file)->mFileBase.mSize[0] = 0;
    ((nn::fs::FileStream*)file)->mFileBase.mSize[1] = 0;
    s32 v4 = data_006EF848;
    ((nn::fs::FileStream*)file)->unk0 = v4;
    field<s32>(((nn::fs::FileStream*)file), field<s32>(v4, -0x30)) = data_006EF868;
    ((nn::fs::FileStream*)file)->unk4 = data_006EF86C;
    s32 fileResult = sead::openFile(((nn::fs::FileStream*)file), (const char*)vcall<s32>(this, 0x70), path, 1);
    mLastResult = fileResult;
    if ((fileResult & (s32)0x80000000) >= 0) {
        *outIsExisting = true;
        ((nn::fs::FileStream*)file)->~FileStream();
        nn::fs::closeDirectory(directory.mDirectoryBase.mDirectory);
        return true;
    }
    *outIsExisting = false;
    ((nn::fs::FileStream*)file)->~FileStream();
    nn::fs::closeDirectory(directory.mDirectoryBase.mDirectory);
    return false;
}

s32 sead::openDirectory(nn::fs::Directory* directory, const sead::SafeString& archiveName, const sead::SafeString& path)
{
    sead::WFixedSafeString<256> fullPath;
    const char* pathString = path.cstr();
    fullPath.format(L"%s:/%s", archiveName.cstr(), pathString);
    return directory->mDirectoryBase.tryOpen(fullPath.cstr());
}

s32 sead::openFile(nn::fs::FileStream* file, const sead::SafeString& archiveName, const sead::SafeString& path, s32 openMode)
{
    sead::WFixedSafeString<256> fullPath;
    const char* pathString = path.cstr();
    fullPath.format(L"%s:/%s", archiveName.cstr(), pathString);
    const char16* fullPathString = fullPath.cstr();
    file->mFileBase.mSize[0] = 0;
    file->mFileBase.mSize[1] = 0;
    file->mFileBase.mPosition[0] = 0;
    file->mFileBase.mPosition[1] = 0;
    return file->mFileBase.tryOpen(fullPathString, openMode);
}

sead::FileDevice* sead::RomFileDeviceBase::doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    s32 isExisting[1];
    s32 openMode = 1;
    if (openFlag != 0) {
        if (openFlag != 1) {
            if (openFlag == 2) {
                openMode = 3;
                goto L10;
            }
            if (openFlag != 3) goto L10;
        }
        openMode = 6;
    }
L10:;
    field<u8>(isExisting, 0x0) = 0;
    sead::RomFileDeviceBase* result = (sead::RomFileDeviceBase*)doIsExistFile((bool*)isExisting, path);
    if (result) {
        if (openFlag != 3 || field<u8>(isExisting, 0x0) == 0) {
            field<s32>(handle, 0x20) = 0;
            field<s32>(handle, 0x24) = 0;
            field<s32>(handle, 0x28) = 0;
            field<s32>(handle, 0x2C) = 0;
            field<s32>(handle, 0x30) = 0;
            s32 v3 = data_006EF848;
            field<s32>(handle, 0x18) = v3;
            field<s32>(handle, field<s32>(v3, -0x30) + 0x18) = data_006EF868;
            field<s32>(handle, 0x1C) = data_006EF86C;
            handle->mOpenFlag = 0;
            s32 openResult = sead::openFile((nn::fs::FileStream*)handle->mStreamBuffer, (const char*)vcall<s32>(this, 0x70), path, openMode);
            mLastResult = openResult;
            if ((openResult & (s32)0x80000000) >= 0) {
                result = this;
                handle->mOpenFlag = openFlag;
                return result;
            }
        }
        result = NULL;
    }
    return result;
}

bool sead::RomFileDeviceBase::doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    s32 readSize;
    u8 openFlag = handle->mOpenFlag;
    if (openFlag != 1 && openFlag != 3) {
        readSize = 0;
        mLastResult = ((nn::fs::FileBase*)&handle->mStreamBuffer[8])->tryRead(&readSize, buffer, size);
        s32 actualReadSize = readSize;
        if (actualReadSize >= 0) {
            if (outReadSize) *outReadSize = actualReadSize;
            return (mLastResult >> 0x1F) + 1;
        }
    }
    return false;
}

bool sead::RomFileDeviceBase::doClose(sead::FileHandle* handle)
{
    s32 isSuccessful = 1;
    u8 openFlag = handle->mOpenFlag;
    if (openFlag == 1 || openFlag == 2) {
        s32 flushResult = ((nn::fs::FileBase*)&handle->mStreamBuffer[8])->tryFlush();
        isSuccessful = (flushResult >> 0x1F) + 1;
        mLastResult = flushResult;
    }
    s32 v4 = field<s32>(handle, 0x20);
    if ((v4 & ~1) != 0) {
        if ((v4 & 1) != 0) nndbgPanic();
        nn::fs::closeFile((void*)(field<s32>(handle, 0x20) & ~1));
        field<s32>(handle, 0x20) = 0;
    }
    (((nn::fs::FileStream*)(nn::fs::FileStream*)handle->mStreamBuffer))->~FileStream();
    return isSuccessful;
}

bool sead::FileDevice::doIsMatchDevice(sead::FileHandle* handle)
{
    return handle->mDevice == this ? 1 : 0;
}

// Whether the archive's root can be opened.
bool sead::RomFileDeviceBase::doIsAvailable()
{
    nn::fs::Directory directory;
    directory.mDirectoryBase.mDirectory = NULL;
    field<s32>(&directory, 0x0) = (s32)data_006EFBF4;
    s32 result = sead::openDirectory(&directory, (const char*)vcall<s32>(this, 0x70), "");
    mLastResult = result;
    nn::fs::closeDirectory(directory.mDirectoryBase.mDirectory);
    return (result >> 0x1F) + 1;
}
