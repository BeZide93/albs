#include "Library/BitFlagUtil.hpp"

#include "Raw.hpp"
#include "Types.hpp"

s32 sead::BitFlagUtil::countOnBit(u32 bits)
{
    s32 pairs = bits - (0x55555555 & bits >> 1);
    s32 nibbles = (0x33333333 & (u32)pairs >> 2) + (pairs & 0x33333333);
    s32 byteSums = nibbles + ((u32)nibbles >> 4) & 0xF0F0F0F;
    s32 halfSums = byteSums + ((u32)byteSums >> 8);
    return halfSums + ((u32)halfSums >> 16) & 0x3F;
}

s32 sead::BitFlagUtil::countRightOnBit(u32 bits, s32 bit)
{
    s32 lowerBits = bits & (lsl(1, bit) - 1 | lsl(1, bit));
    s32 pairs = lowerBits - (0x55555555 & (u32)lowerBits >> 1);
    s32 nibbles = (0x33333333 & (u32)pairs >> 2) + (pairs & 0x33333333);
    s32 byteSums = nibbles + ((u32)nibbles >> 4) & 0xF0F0F0F;
    s32 halfSums = byteSums + ((u32)byteSums >> 8);
    return halfSums + ((u32)halfSums >> 16) & 0x3F;
}
