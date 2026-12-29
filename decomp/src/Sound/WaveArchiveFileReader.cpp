#include "Sound/WaveArchiveFileReaderParts.hpp"

#include "Library/Sound/WaveArchiveInfoBlock.hpp"
#include "Raw.hpp"
#include "Sound/WaveArchiveFileHeader.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Types.hpp"

void nw::snd::internal::WaveArchiveFileReader::initialize(void* file, bool isLoadIndividual)
{
    if (!file) return;
    if (field<s32>(file, 0x0) == 0x52415743 && field<s32>(file, 0x8) == 0x1000000) {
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

void* nw::snd::internal::WaveArchiveFileReader::setWaveFile(s32 waveIndex, void* waveFile)
{
    void* oldWaveFile;
    if (mIsInitialized) {
        void** loadTable = mLoadTable;
        if (loadTable && mInfoBlock->mWaveCount > (u32)waveIndex) {
            oldWaveFile = loadTable[waveIndex];
            loadTable[waveIndex] = waveFile;
            return oldWaveFile;
        }
    }
    oldWaveFile = NULL;
    return oldWaveFile;
}

void nw::snd::internal::WaveArchiveFileReader::clearLoadTable()
{
    u32 waveCount;
    s32 i = 0;
    s32 v = i;
    if (mIsInitialized && (s32)mInfoBlock->mWaveCount != 0) {
        do {
            waveCount = v;
            mLoadTable[i] = (void*)v;
            i++;
            if (mIsInitialized) waveCount = mInfoBlock->mWaveCount;
        } while (waveCount > (u32)i);
    }
}
