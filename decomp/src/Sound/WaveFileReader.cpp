#include "Sound/WaveFileReader.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::snd::internal::WaveFileReader::WaveFileReader(void* file, s8 waveType)
{
    mWaveType = waveType;
    mFile = NULL;
    if (waveType == 0 && field<s32>(file, 0x0) == 0x56415743 && (u32)(field<s32>(file, 0x8) + (s32)(s32)0xFE000000) <= 0x10000) {
        void* infoBlock_ = nw::snd::internal::WaveFileReader::getInfoBlock((nw::ut::BinaryFileHeader*)file);
        void* dataBlock = nw::snd::internal::WaveFileReader::getDataBlock((nw::ut::BinaryFileHeader*)file);
        if (infoBlock_ && dataBlock && field<s32>(infoBlock_, 0x0) == 0x4F464E49 && field<s32>(dataBlock, 0x0) == 0x41544144) {
            mDataAddress = (u8*)dataBlock + 0x8;
            mFile = (nw::ut::BinaryFileHeader*)((u8*)infoBlock_ + 0x8);
        }
    }
}
