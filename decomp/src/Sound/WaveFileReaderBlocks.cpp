#include "Sound/WaveFileReaderBlocks.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/WaveFileReader.hpp"
#include "Types.hpp"

s32 nw::snd::internal::PoolImpl::countImpl()
{
    s32 i = 0;
    nw::snd::internal::PoolImpl* next = mNext;
    while (next) {
        next = next->mNext;
        i++;
    }
    return i;
}

void* nw::snd::internal::WaveFileReader::getDataBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 index = block;
    if (blockCount > 0) {
        while (field<u16>(file, index * 12 + 0x14) != 0x7001) {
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

void* nw::snd::internal::WaveFileReader::getInfoBlock(nw::ut::BinaryFileHeader* file)
{
    u16 blockCount = file->mBlockCount;
    s32 block = 0;
    s32 index = block;
    if (blockCount > 0) {
        while (field<u16>(file, index * 12 + 0x14) != 0x7000) {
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
