#include "Sound/SoundArchiveFileReader.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Library/Sound/WaveArchiveInfoBlock.hpp"
#include "Raw.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundArchiveInfoTables.hpp"
#include "Sound/SoundArchiveStringBlock.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/WaveArchiveFileHeader.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Types.hpp"

extern f32 sTriangleLfoSlopes[5];
extern f32 sTriangleLfoOffsets[5];

nw::snd::internal::WaveArchiveFileReader::WaveArchiveFileReader(void* file, bool isLoadIndividual)
{
    mFile = NULL;
    mInfoBlock = NULL;
    mLoadTable = NULL;
    mIsInitialized = false;
    if (file && field<s32>(file, 0x0) == 0x52415743 && field<s32>(file, 0x8) == 0x1000000) {
        mFile = file;
        mInfoBlock = (nw::snd::internal::WaveArchiveInfoBlock*)((u8*)((nw::snd::internal::WaveArchiveFileHeader*)file)->getInfoBlock() + 0x8);
        mIsInitialized = true;
        mLoadTable = NULL;
        if (isLoadIndividual) {
            void* file2 = mFile;
            s32 fileBlockOffset = ((nw::snd::internal::WaveArchiveFileHeader*)file2)->getFileBlockOffset();
            if (field<s32>(file2, fileBlockOffset) == 0x54415743) mLoadTable = (void**)((u8*)file + ((nw::snd::internal::WaveArchiveFileHeader*)mFile)->getFileBlockOffset() + 0x4);
        }
    }
}

nw::snd::internal::WaveArchiveFileReader::WaveArchiveFileReader()
{
    mFile = NULL;
    mInfoBlock = NULL;
    mLoadTable = NULL;
    mIsInitialized = false;
}

void nw::snd::internal::SoundArchiveFileReader::initialize(void* header)
{
    s32 signature = field<s32>(header, 0x0);
    if (signature != 0x52415343) return;
    s32 version = field<s32>(header, 0x8);
    if ((u32)(version + (s32)(s32)0xFE000000) <= 0x30100) {
        f32 x = field<f32>(header, 0x4);
        f32 x2 = field<f32>(header, 0xC);
        f32 x3 = field<f32>(header, 0x10);
        f32 x4 = field<f32>(header, 0x14);
        f32 x5 = field<f32>(header, 0x18);
        f32 x6 = field<f32>(header, 0x1C);
        field<s32>(this, 0x0) = signature;
        field<f32>(this, 0x4) = x;
        mVersion = version;
        field<f32>(this, 0xC) = x2;
        field<f32>(this, 0x10) = x3;
        field<f32>(this, 0x14) = x4;
        (f32&)mBlocks[0].mOffset = x5;
        (f32&)mBlocks[0].mSize = x6;
        f32 x7 = field<f32>(header, 0x24);
        f32 x8 = field<f32>(header, 0x28);
        f32 x9 = field<f32>(header, 0x2C);
        f32 x10 = field<f32>(header, 0x30);
        f32 x11 = field<f32>(header, 0x34);
        field<f32>(this, 0x20) = field<f32>(header, 0x20);
        (f32&)mBlocks[1].mOffset = x7;
        (f32&)mBlocks[1].mSize = x8;
        field<f32>(this, 0x2C) = x9;
        (f32&)mBlocks[2].mOffset = x10;
        (f32&)mBlocks[2].mSize = x11;
    }
}

void nw::snd::internal::SoundArchiveFileReader::setInfoBlock(void* block)
{
    mInfoBlock = (nw::snd::internal::SoundArchiveInfoBlock*)((u8*)block + 0x8);
}

void nw::snd::internal::SoundArchiveFileReader::setStringBlock(void* block)
{
    mStringBlock = (nw::snd::internal::SoundArchiveStringBlock*)((u8*)block + 0x8);
}

void nw::snd::internal::SoundArchiveFileReader::finalize()
{
    mStringBlock = NULL;
    mInfoBlock = NULL;
    field<s32>(this, 0x40) = 0;
}

nw::snd::internal::SoundArchiveFileReader::SoundArchiveFileReader()
{
    mStringBlock = NULL;
    mInfoBlock = NULL;
    field<s32>(this, 0x40) = 0;
}

nw::snd::internal::SequenceSoundFileReader::SequenceSoundFileReader(void* file)
{
    mFile = NULL;
    mData = NULL;
    mLabels = NULL;
    if (field<s32>(file, 0x0) != 0x51455343 || (u32)(field<s32>(file, 0x8) + (s32)(s32)0xFF000000) > 0x10000) return;
    mFile = file;
    mData = (u8*)nw::snd::internal::SequenceSoundFileReader::getDataBlock((nw::ut::BinaryFileHeader*)file) + 0x8;
    mLabels = (nw::snd::internal::SequenceLabelTable*)((u8*)nw::snd::internal::SequenceSoundFileReader::getLabelBlock((nw::ut::BinaryFileHeader*)mFile) + 0x8);
}

f32 nw::snd::internal::driver::getRandomLfo(f32 phase)
{
    return (f32)(u32)nw::snd::internal::Util::calcRandom() * 0.000015259022f;
}

f32 nw::snd::internal::driver::getSquareLfo(f32 phase)
{
    return phase < 0.5f ? 0.0f : 1.0f;
}

f32 nw::snd::internal::driver::getTriangleLfo(f32 phase)
{
    f32 slopes[5];
    f32 offsets[5];
    f32 sTriangleLfoSlopes2 = sTriangleLfoSlopes[1];
    f32 sTriangleLfoSlopes3 = sTriangleLfoSlopes[2];
    f32 sTriangleLfoSlopes4 = sTriangleLfoSlopes[3];
    f32 sTriangleLfoSlopes5 = sTriangleLfoSlopes[4];
    slopes[0] = sTriangleLfoSlopes[0];
    slopes[1] = sTriangleLfoSlopes2;
    slopes[2] = sTriangleLfoSlopes3;
    slopes[3] = sTriangleLfoSlopes4;
    slopes[4] = sTriangleLfoSlopes5;
    f32 sTriangleLfoOffsets2 = sTriangleLfoOffsets[1];
    f32 sTriangleLfoOffsets3 = sTriangleLfoOffsets[2];
    f32 sTriangleLfoOffsets4 = sTriangleLfoOffsets[3];
    f32 sTriangleLfoOffsets5 = sTriangleLfoOffsets[4];
    s32 quarter = toUInt(phase * 4.0f);
    offsets[0] = sTriangleLfoOffsets[0];
    offsets[1] = sTriangleLfoOffsets2;
    offsets[2] = sTriangleLfoOffsets3;
    offsets[3] = sTriangleLfoOffsets4;
    offsets[4] = sTriangleLfoOffsets5;
    return offsets[quarter] + slopes[quarter] * phase;
}

// The saw is the phase itself: it comes back in the register it came in.
void nw::snd::internal::driver::getSawLfo(f32 phase)
{

}

// The sine stays in the register that nn::math::SinIdx returns it in.
void nw::snd::internal::driver::getSineLfo(f32 phase)
{
    nn::math::SinIdx((u16)toUInt(phase * 65536.0f));
}
