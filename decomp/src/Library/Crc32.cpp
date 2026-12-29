#include "Library/Crc32.hpp"

#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Raw.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

s32 calcCrc32(void* data, s32 size)
{
    if (!sIsCrc32TableReady) {
        for (s32 i = 0; (u32)i < 0x100; i++) {
            s32 entry = i;
            for (s32 j = 4; j != 0; j--) {
                s32 halfEntry = (entry & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)entry >> 1) : (s32)((u32)entry >> 1);
                entry = (halfEntry & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)halfEntry >> 1) : (s32)((u32)halfEntry >> 1);
            }
            sGeneratedCrc32Table[i] = entry;
        }
        sIsCrc32TableReady = true;
    }
    s32 crc = -1;
    if (size != 0) {
        s32 bytes = (s32)((u8*)data + -0x1);
        if ((size & 1) != 0) {
            u8 firstByte = field<u8>(bytes, 0x1);
            bytes++;
            crc = sGeneratedCrc32Table[(u8)(firstByte ^ crc)] ^ (u32)crc >> 8;
        }
        s32 pairNum = (u32)size >> 1;
        if (pairNum != 0) {
            do {
                pairNum--;
                s32 tableIndex = (u8)(field<u8>(bytes, 0x1) ^ crc);
                u8 secondByte = field<u8>(bytes, 0x2);
                bytes += 2;
                s32 halfCrc = sGeneratedCrc32Table[tableIndex] ^ (u32)crc >> 8;
                crc = sGeneratedCrc32Table[(u8)(secondByte ^ halfCrc)] ^ (u32)halfCrc >> 8;
            } while (pairNum != 0);
        }
    }
    return ~crc;
}
