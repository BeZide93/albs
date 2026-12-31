#include "Sound/GroupFileReaderBlocks.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Raw.hpp"
#include "Sound/GroupFileReader.hpp"
#include "Types.hpp"

void* nw::snd::internal::GroupFileReader::getFileBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 index = block;
    if (blockCount > 0) {
        while (field<u16>(file, index * 12 + 0x14) != 0x7801) {
            index++;
            if (blockCount <= index) return (void*)block;
        }
        s32 v3 = index * 3;
        if ((s32)((u8*)file + v3 * 4 + 0x14) != 0) {
            s32 offset = field<s32>(file, v3 * 4 + 0x18);
            if (offset != 0) block = (s32)((u8*)file + offset);
        }
    }
    return (void*)block;
}

void* nw::snd::internal::GroupFileReader::getInfoBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 index = block;
    if (blockCount > 0) {
        while (field<u16>(file, index * 12 + 0x14) != 0x7800) {
            index++;
            if (blockCount <= index) return (void*)block;
        }
        s32 v3 = index * 3;
        if ((s32)((u8*)file + v3 * 4 + 0x14) != 0) {
            s32 offset = field<s32>(file, v3 * 4 + 0x18);
            if (offset != 0) block = (s32)((u8*)file + offset);
        }
    }
    return (void*)block;
}

void* nw::snd::internal::GroupFileReader::getInfoExBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 index = block;
    if (blockCount > 0) {
        while (field<u16>(file, index * 12 + 0x14) != 0x7802) {
            index++;
            if (blockCount <= index) return (void*)block;
        }
        s32 v3 = index * 3;
        if ((s32)((u8*)file + v3 * 4 + 0x14) != 0) {
            s32 offset = field<s32>(file, v3 * 4 + 0x18);
            if (offset != 0) block = (s32)((u8*)file + offset);
        }
    }
    return (void*)block;
}
