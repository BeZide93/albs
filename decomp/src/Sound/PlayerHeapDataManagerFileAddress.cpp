#include "Sound/PlayerHeapDataManagerFileAddress.hpp"

#include "Raw.hpp"
#include "Sound/PlayerHeapDataManager.hpp"
#include "Types.hpp"

void* nw::snd::internal::PlayerHeapDataManager::setFileAddressToTable(u32 fileId, void* address)
{
    for (s32 i = 0; i < 9; i++) {
        if (field<s32>(this, i * 8 + 0x20C) == (s32)fileId) {
            s32 entry = (s32)((u8*)this + i * 8 - 0xC);
            s32 oldAddress = field<s32>(entry, 0x21C);
            field<s32>(entry, 0x21C) = (s32)address;
            return (void*)oldAddress;
        }
    }
    s32 j = 0;
    s32 v = j;
    while (field<s32>(this, j * 8 + 0x20C) != -1) {
        j++;
        if (j >= 9) return (void*)v;
    }
    u8* freeEntry = &mSoundArchiveLoader.mStreamArea[j * 8 + 504];
    field<s32>(freeEntry, 0x0) = fileId;
    field<s32>(freeEntry, 0x4) = (s32)address;
    return (void*)v;
}
