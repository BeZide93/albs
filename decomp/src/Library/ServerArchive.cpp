#include "Library/ServerArchive.hpp"

#include "Library/FsPathType.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomArchiveMount.hpp"
#include "Library/RomFsArchiveBase.hpp"
#include "Library/ServerDirectory.hpp"
#include "Library/ServerFile.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

extern u8 data_006EFB40[];
extern s32 data_0079CE00;

s32 nn::fs::ServerArchive::createFile(nn::fs::Path* path, s32 sizeLow, s32 sizeHigh)
{
    s32 session;
    s32 result;
    s32 size = path->mSize;
    if ((u32)size > 0x200) {
        result = (s32)(s32)0xE0E046BF;
    } else {
        FsPathType type = path->mType;
        void* data = path->mData;
        s32 archiveLow = mArchive[0];
        s32 archiveHigh = mArchive[1];
        session = getSession();
        result = nn::fs::cmdCreateFile(&session, 0, archiveLow, archiveHigh, type, data, size, 0, sizeLow, sizeHigh);
    }
    return result;
}

s32 nn::fs::ServerArchive::deleteFile(nn::fs::Path* path)
{
    s32 session[2];
    s32 result;
    s32 size = path->mSize;
    if ((u32)size > 0x200) {
        result = (s32)(s32)0xE0E046BF;
    } else {
        FsPathType type = path->mType;
        void* data = path->mData;
        s32 archiveLow = mArchive[0];
        s32 archiveHigh = mArchive[1];
        field<s32>(session, 0x0) = getSession();
        result = nn::fs::cmdDeleteFile((s32*)session, 0, archiveLow, archiveHigh, type, data, size);
    }
    return result;
}

void nn::fs::ServerArchive::destroy()
{
    vcall<void>(this, 0x34);
    ((nn::os::CriticalSection*)&data_0079CE04)->enter();
    field<s32>(this, 0x0) = (s32)data_0079CDF8;
    data_0079CDF8 = this;
    data_0079CE00--;
    ((nn::os::CriticalSection*)&data_0079CE04)->leave();
}

s32 nn::fs::ServerArchive::openDirectory(nn::fs::ServerDirectory** outDirectory, nn::fs::Path* path)
{
    s32 directoryHandle;
    s32 session[2];
    s32 result;
    s32 v5;
    if ((u32)path->mSize > 0x200) {
        result = (s32)(s32)0xE0E046BF;
    } else {
        directoryHandle = 0;
        field<s32>(session, 0x0) = getSession();
        result = nn::fs::cmdOpenDirectory((s32*)session, &directoryHandle, mArchive[0], mArchive[1], path->mType, path->mData, path->mSize);
        if ((s32)((u32)result >> 0x1F) == 0) {
            void* directory = sServerDirectoryUnitHeap.allocate();
            if (directory) {
                s32 handle = directoryHandle;
                field<s32>(directory, 0x0) = (s32)data_006EFB40;
                field<s32>(directory, 0x4) = handle;
            }
            *outDirectory = (nn::fs::ServerDirectory*)directory;
            if (directory) {
                result = 0;
            } else {
                s32 v4 = ::svc<0x23, 0x1>(v5, directoryHandle);
                result = (s32)(s32)0xD8604659;
            }
        }
    }
    return result;
}

s32 nn::fs::ServerArchive::openFile(nn::fs::ServerFile** outFile, nn::fs::Path* path, s32 openMode)
{
    s32 fileHandle;
    s32 session[2];
    s32 result;
    s32 v5;
    if ((u32)path->mSize > 0x200) {
        result = (s32)(s32)0xE0E046BF;
    } else {
        fileHandle = 0;
        field<s32>(session, 0x0) = getSession();
        s32 size = path->mSize;
        result = nn::fs::cmdOpenFile((s32*)session, &fileHandle, 0, size, mArchive[0], mArchive[1], path->mType, path->mData, size, openMode, 0);
        if ((s32)((u32)result >> 0x1F) == 0) {
            void* file = sFileStorageUnitHeap.allocate();
            if (file) {
                s32 handle = fileHandle;
                field<s32>(file, 0x0) = (s32)data_006EFAFC;
                field<s32>(file, 0x4) = handle;
            }
            *outFile = (nn::fs::ServerFile*)file;
            if (file) {
                result = 0;
            } else {
                s32 v4 = ::svc<0x23, 0x1>(v5, fileHandle);
                result = (s32)(s32)0xD8604659;
            }
        }
    }
    return result;
}

nn::fs::ServerArchive::~ServerArchive()
{
    s32 sessionHandle;
    s32 session;
    s32 archiveLow = mArchive[0];
    s32 archiveHigh = mArchive[1];
    if ((archiveLow | archiveHigh) != 0) {
        sessionHandle = getSession();
        nn::fs::cmdCloseArchive(&sessionHandle, session, archiveLow, archiveHigh);
        mArchive[0] = 0;
        mArchive[1] = 0;
    }
    mSession = 0;
}

s32 nn::fs::cmdCreateFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 attributes, s32 sizeLow, s32 sizeHigh)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8080202;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<s32>(tls(), 0x98) = attributes;
    field<s32>(tls(), 0xA4) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0xA8) = (s32)path;
    field<s32>(tls(), 0x9C) = sizeLow;
    field<s32>(tls(), 0xA0) = sizeHigh;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::cmdDeleteFile(s32* session, s32 transaction, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8040142;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<s32>(tls(), 0x98) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x9C) = (s32)path;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::cmdOpenArchive(s32* session, s32* outArchive, s32 archiveId, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80C00C2;
    field<s32>(tls(), 0x8C) = pathSize;
    field<s32>(tls(), 0x90) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x94) = (s32)path;
    field<s32>(tls(), 0x84) = archiveId;
    field<s32>(tls(), 0x88) = pathType;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        copy<2>(outArchive, (void*)(tls() + 0x88));
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::cmdCloseArchive(s32* session, s32 a1, s32 archiveLow, s32 archiveHigh)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80E0080;
    field<s32>(tls(), 0x84) = archiveLow;
    field<s32>(tls(), 0x88) = archiveHigh;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::fs::cmdGetFormatInfo(s32* session, s32* outTotalSize, s32* outDirectoryNumMax, s32* outFileNumMax, bool* outIsDuplicateAll, s32 archiveId, s32 pathType, void* path, s32 pathSize)
{
    s32* commandBuffer = (s32*)(tls() + 0x80);
    commandBuffer[0] = 0x84500C2;
    commandBuffer[1] = archiveId;
    commandBuffer[2] = pathType;
    commandBuffer[3] = pathSize;
    commandBuffer[4] = pathSize << 14 | 2;
    commandBuffer[5] = (s32)path;
    s32 unused;
    s32 result = ::svc<0x32, 1>(unused, *session);
    if (result < 0) return result;
    *outTotalSize = commandBuffer[2];
    *outDirectoryNumMax = commandBuffer[3];
    *outFileNumMax = commandBuffer[4];
    *(u8*)outIsDuplicateAll = commandBuffer[5];
    return commandBuffer[1];
}

s32 nn::fs::cmdOpenDirectory(s32* session, s32* outDirectory, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80B0102;
    field<s32>(tls(), 0x90) = pathSize;
    field<s32>(tls(), 0x94) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0x98) = (s32)path;
    field<s32>(tls(), 0x84) = archiveLow;
    field<s32>(tls(), 0x88) = archiveHigh;
    field<s32>(tls(), 0x8C) = pathType;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *outDirectory = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::cmdOpenFile(s32* session, s32* outFile, s32 transaction, s32 a3, s32 archiveLow, s32 archiveHigh, s32 pathType, void* path, s32 pathSize, s32 openMode, s32 attributes)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80201C2;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveLow;
    field<s32>(tls(), 0x8C) = archiveHigh;
    field<s32>(tls(), 0x90) = pathType;
    field<s32>(tls(), 0x94) = pathSize;
    field<s32>(tls(), 0x98) = openMode;
    field<s32>(tls(), 0x9C) = attributes;
    field<s32>(tls(), 0xA0) = 0 | pathSize << 0xE | 2;
    field<s32>(tls(), 0xA4) = (s32)path;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *outFile = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}

s32 nn::fs::ServerArchive::getSession()
{
    if (mSession == 0) nn::err::throwFatalErr((s32)(s32)0xE0A046DA, 0x561328);
    return mSession;
}
