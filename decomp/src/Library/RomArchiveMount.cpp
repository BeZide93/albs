#include "Library/RomArchiveMount.hpp"

#include "Library/OpenFileDirectly.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomArchive.hpp"
#include "Library/UnitHeap.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "Types.hpp"

// Without the cache only the tables of open files and directories need memory; with it also the archive's own directory tables, whose sizes are in its header.
s32 nn::fs::getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool isCacheUsed, void* path)
{
    s32 pathArgs[6];
    s32 file[2];
    s32 header[10];
    s32* b40 = header;
    s32* session = &header[2];
    void* storage;
    s32 v8;
    s32 requiredSize;
    s32 v16;
    s32 v17;
    file[0] = 0;
    file[1] = 1;
    field<s32>(b40, 0x0) = (s32)b40;
    field<s32>(b40, 0x4) = 1;
    s32 v = field<s32>(b40, 0x0);
    session[0] = sFsSession;
    field<s32>(pathArgs, 0x10) = 1;
    field<s32>(pathArgs, 0x14) = 0;
    field<s32>(pathArgs, 0x0) = 1;
    field<s32>(pathArgs, 0x4) = 2;
    field<s32>(pathArgs, 0x8) = (s32)path;
    field<s32>(pathArgs, 0xC) = 0xC;
    s32 v2 = nn::fs::openFileDirectly((s32*)session, (s32*)file, 0, 3, 1, v, field<s32>(pathArgs, 0x0), field<s32>(pathArgs, 0x4), field<s32>(pathArgs, 0x8), field<s32>(pathArgs, 0xC), field<s32>(pathArgs, 0x10), field<s32>(pathArgs, 0x14));
    if ((s32)((u32)v2 >> 0x1F) != 0) nn::err::throwFatalErr(v2, 0x10DCDC);
    s32 fileHandle = file[0];
    void* p = sFileStorageUnitHeap.allocate();
    if (!p) {
        storage = p;
        s32 v7 = ::svc<0x23, 0x1>(v8, file[0]);
        nn::err::throwFatalErr((s32)(s32)0xF96047A2, 0x10DD6C);
    } else {
        field<s32>(p, 0x0) = (s32)data_006EFAFC;
        field<s32>(p, 0x4) = fileHandle;
        storage = p;
    }
    s32 cacheSize = 0;
    if (isCacheUsed) {
        requiredSize = -1;
        if ((vcall<s32>(storage, 0x0, (s32)pathArgs, 0, 0, (s32)b40, 0x28) & (s32)0x80000000) < 0 || field<s32>(pathArgs, 0x0) != 0x28) goto L4F;
        s32 directoryTableSize = session[0] + session[2];
        s32 fileTableSize = session[4] + session[6];
        cacheSize = fileTableSize + directoryTableSize;
        if (fileTableSize + directoryTableSize < 0) goto L51;
    }
    requiredSize = (maxFile << 5) + maxDirectory * 0x18 + cacheSize;
L4F:;
    if (requiredSize > 0) goto L56;
L51:;
    v16 = ::svc<0x23, 0x1>(v17, file[0]);
    nn::err::throwFatalErr((s32)(s32)0xF96047A2, 0x10DDC4);
L56:;
    vcall<void>(storage, 0x30);
    return requiredSize;
}

s32 nn::fs::mountRom(const char* archiveName, s32 maxFile, s32 maxDirectory, void* memory, u32 memorySize, bool isCacheUsed)
{
    void* archive;
    s32 path[4];
    void* r5;
    archive = NULL;
    field<s32>(path, 0x0) = 0;
    field<s32>(path, 0x4) = 0;
    field<s32>(path, 0x8) = 0;
    s32 result = nn::fs::openRomArchive(&archive, maxFile, maxDirectory, memory, memorySize, isCacheUsed, path);
    if ((s32)((u32)result >> 0x1F) == 0) {
        r5 = archive;
        result = 0;
    }
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalErr(result, 0x10DE40);
    s32 registerResult = nn::fs::registerArchive(archiveName, r5, false, false);
    if ((registerResult & (s32)0x80000000) < 0) {
        vcall<void>(r5, 0x30);
        if ((s32)((u32)registerResult >> 0x1F) != 0) nn::err::throwFatalErr(registerResult, 0x10DE80);
    }
    return 0;
}
