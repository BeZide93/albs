#include "Sound/SoundDataManagerFileAddress.hpp"

#include "Raw.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Types.hpp"

void* nw::snd::SoundDataManager::setFileAddressToTable(u32 fileId, void* address)
{
    s32 oldAddress;
    s32 table = field<s32>(this, 0x20C);
    if (table == 0) {
        oldAddress = 0;
    } else {
        s32 entryOffset = (s32)(fileId << 2) + 4;
        oldAddress = field<s32>(table, entryOffset);
        field<s32>(table, entryOffset) = (s32)address;
    }
    return (void*)oldAddress;
}

// What getFileAddressImpl does, for calls through the SoundArchiveLoader.
void* nw::snd::SoundDataManager::getFileAddressForLoader(u32 fileId)
{
    void* fileAddressInArchive;
    s32 fileManager = field<s32>(this, 0x210);
    if (fileManager != 0) {
        fileAddressInArchive = (void*)vcall<s32>(fileManager, 0x8, fileId);
        if (fileAddressInArchive) return fileAddressInArchive;
    }
    fileAddressInArchive = ((nw::snd::internal::SoundArchiveLoader*)this)->getFileAddressInArchive(fileId);
    if (!fileAddressInArchive) return (void*)vcall<s32>(((u8*)this + -0xC), 0x10, fileId);
    return fileAddressInArchive;
}
