#include "Math/Crc.hpp"

#include "Library/Crc32.hpp"
#include "Menu/CtpkFile.hpp"
#include "Raw.hpp"
#include "System/Crc8Table.hpp"
#include "Types.hpp"

// Table of the CRC-8 with the polynomial 7.
void Crc8Table::initialize()
{
    for (s32 i = 0; (u32)i < 0x100; i++) {
        s32 value = i;
        for (s32 j = 4; j != 0; j--) {
            s32 shifted = (value & 128) != 0 ? 7 ^ value << 1 : value << 1;
            value = (shifted & 128) != 0 ? 7 ^ shifted << 1 : shifted << 1;
        }
        mTable[i] = value;
    }
}

s32 calcCrc32(void* data, s32 size, s32 seed)
{
    s32 b420[259];
    for (s32 i = 0; (u32)i < 0x100; i++) {
        s32 v = i;
        for (s32 j = 4; j != 0; j--) {
            s32 v2 = (v & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)v >> 1) : (s32)((u32)v >> 1);
            v = (v2 & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)v2 >> 1) : (s32)((u32)v2 >> 1);
        }
        b420[i] = v;
    }
    if (size != 0) {
        s32 v3 = (s32)((u8*)data + -0x1);
        if ((size & 1) != 0) {
            u8 v4 = field<u8>(v3, 0x1);
            v3++;
            seed = b420[(u8)(v4 ^ seed)] ^ (u32)seed >> 8;
        }
        s32 v5 = (u32)size >> 1;
        if (v5 != 0) {
            do {
                v5--;
                s32 v6 = (u8)(field<u8>(v3, 0x1) ^ seed);
                u8 v7 = field<u8>(v3, 0x2);
                v3 += 2;
                s32 v8 = b420[v6] ^ (u32)seed >> 8;
                seed = b420[(u8)(v7 ^ v8)] ^ (u32)v8 >> 8;
            } while (v5 != 0);
        }
    }
    return ~seed;
}
