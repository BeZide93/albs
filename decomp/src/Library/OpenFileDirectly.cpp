#include "Library/OpenFileDirectly.hpp"

#include "Raw.hpp"
#include "Types.hpp"

// Asks the file system to open an archive and a file in it at once.
s32 nn::fs::openFileDirectly(s32* session, s32* file, s32 transaction, s32 archiveId, s32 archivePathType, s32 archivePath, s32 archivePathSize, s32 filePathType, s32 filePath, s32 filePathSize, s32 openFlags, s32 attributes)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8030204;
    field<s32>(tls(), 0x8C) = archivePathType;
    field<s32>(tls(), 0x90) = archivePathSize;
    field<s32>(tls(), 0x9C) = openFlags;
    field<s32>(tls(), 0x84) = transaction;
    field<s32>(tls(), 0x88) = archiveId;
    field<s32>(tls(), 0x94) = filePathType;
    field<s32>(tls(), 0x98) = filePathSize;
    field<s32>(tls(), 0xA0) = attributes;
    field<s32>(tls(), 0xA4) = 0x800 | archivePathSize << 0xE | 2;
    field<s32>(tls(), 0xA8) = archivePath;
    field<s32>(tls(), 0xAC) = 0 | filePathSize << 0xE | 2;
    field<s32>(tls(), 0xB0) = filePath;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *file = field<s32>(tls(), 0x8C);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
