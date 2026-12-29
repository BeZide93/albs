#include "Resource/ArchiveFileDevice.hpp"

#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileDeviceMgrLoad.hpp"
#include "Resource/FileHandle.hpp"
#include "Resource/sead__ArchiveRes.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool sead::ArchiveFileDevice::doGetFileSize(u32* outSize, sead::FileHandle* handle)
{
    s32 isDone;
    if (!handle || !mArchive) {
        isDone = 0;
    } else {
        *outSize = field<s32>(handle, 0x20);
        isDone = 1;
    }
    return isDone;
}

bool sead::ArchiveFileDevice::doIsExistFile(bool* outIsExisting, const sead::SafeString& path)
{
    s32 isDone = (s32)mArchive;
    if (isDone != 0) {
        isDone = (s32)path.cstr();
        if (isDone != 0) {
            sead::ArchiveRes* archive2 = mArchive;
            s32 isExisting = vcall<s32>(archive2, 0x1C, (s32)&path, 0);
            if (isExisting != 0) isExisting = 1;
            *outIsExisting = isExisting;
            isDone = 1;
        }
    }
    return isDone;
}

u8* sead::ArchiveFileDevice::doLoad(sead::FileLoadArg* arg)
{
    s32 fileInfo[3];
    u8* data;
    if (!mArchive) {
        data = NULL;
    } else if (!arg->mBuffer && !arg->mHeap) {
        field<s32>(fileInfo, 0x0) = 0;
        field<s32>(fileInfo, 0x4) = 0;
        sead::ArchiveRes* archive = mArchive;
        data = (u8*)vcall<s32>(archive, 0x1C, (s32)arg, (s32)fileInfo);
        if (data) {
            arg->mReadSize = field<s32>(fileInfo, 0x4);
            s32 fileSize = field<s32>(fileInfo, 0x4);
            arg->mNeedUnload = false;
            arg->mRoundupSize = fileSize;
            return data;
        }
    } else {
        data = sead::FileDevice::doLoad(arg);
    }
    return data;
}

sead::FileDevice* sead::ArchiveFileDevice::doOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag)
{
    if (!handle) return NULL;
    sead::ArchiveRes* archive = mArchive;
    if (archive) {
        archive = (sead::ArchiveRes*)path.cstr();
        if (archive) {
            sead::ArchiveRes* archive2 = mArchive;
            archive = (sead::ArchiveRes*)vcall<s32>(archive2, 0x1C, (s32)&path, (s32)&handle->mStreamBuffer[4], (s32)archive2);
            if (archive) {
                field<s32>(handle, 0x18) = (s32)archive;
                archive = (sead::ArchiveRes*)this;
                field<s32>(handle, 0x24) = 0;
            }
        }
    }
    return (sead::FileDevice*)archive;
}

bool sead::ArchiveFileDevice::doRead(u32* outReadSize, sead::FileHandle* handle, u8* buffer, u32 size)
{
    u32 readSize = size;
    s32 fileSize = field<s32>(handle, 0x20);
    s32 v3 = field<s32>(handle, 0x24);
    if (v3 + readSize > (u32)fileSize) readSize = fileSize - v3;
    memcpy(buffer, (void*)(v3 + field<s32>(handle, 0x18)), readSize);
    field<s32>(handle, 0x24) += readSize;
    if (outReadSize) *outReadSize = readSize;
    return true;
}

bool sead::ArchiveFileDevice::doClose(sead::FileHandle* handle)
{
    return true;
}

sead::ArchiveFileDevice::~ArchiveFileDevice()
{

}

bool sead::ArchiveFileDevice::doIsAvailable()
{
    return true;
}
