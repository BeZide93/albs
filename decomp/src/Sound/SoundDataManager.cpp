#include "Sound/FileAddressTable.hpp"

#include "Raw.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveFileReaderInfo.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Types.hpp"

extern u8 data_006F0374[];

nw::snd::SoundDataManager::SoundDataManager()
{
    unk4 = 0;
    unk8 = 0;
    mFileTable = NULL;
    field<s32>(this, 0xC) = (s32)data_006F0374;
    mFileManager = NULL;
}

void nw::snd::SoundDataManager::invalidateData(void* start, void* end)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    nw::snd::internal::FileAddressTable* fileTable = mFileTable;
    if (fileTable) {
        s32 i = 0;
        if ((s32)fileTable->mCount != 0) {
            do {
                nw::snd::internal::FileAddressTable* fileTable2 = mFileTable;
                s32 entryOffset = (i << 2) + 4;
                i++;
                s32 address = field<s32>(fileTable2, entryOffset);
                if ((u32)(s32)start <= (u32)address && (u32)address <= (u32)(s32)end) field<s32>(fileTable2, entryOffset) = 0;
            } while (mFileTable->mCount > (u32)i);
        }
    }
    nw::snd::SoundArchive* soundArchive = mSoundArchiveLoader.mSoundArchive;
    if (soundArchive) {
        u32 waveArchiveCount = soundArchive->getWaveArchiveCount();
        for (s32 j = 0; waveArchiveCount > (u32)j; j++) {
            waveArchiveInfo.mFileId = -1;
            waveArchiveInfo.mIsLoadIndividual = false;
            if (soundArchive->readWaveArchiveInfo(j | 0x5000000, &waveArchiveInfo) && waveArchiveInfo.mIsLoadIndividual) {
                void* fileAddressFromTable = getFileAddressFromTable(waveArchiveInfo.mFileId);
                if (fileAddressFromTable) {
                    nw::snd::internal::WaveArchiveFileReader waveArchiveReader(fileAddressFromTable, true);
                    for (s32 k = 0; waveArchiveInfo.mWaveCount > (u32)k; k++) {
                        void* waveFile = waveArchiveReader.getWaveFile(k);
                        if (waveFile && start <= waveFile && waveFile <= end) waveArchiveReader.setWaveFile(k, NULL);
                    }
                }
            }
        }
    }
}

nw::snd::SoundDataManager::~SoundDataManager()
{

}

void* nw::snd::SoundDataManager::getFileAddressImpl(u32 fileId)
{
    void* fileAddressInArchive;
    void* fileManager = mFileManager;
    if (fileManager) {
        fileAddressInArchive = (void*)vcall<s32>(fileManager, 0x8, fileId);
        if (fileAddressInArchive) return fileAddressInArchive;
    }
    fileAddressInArchive = mSoundArchiveLoader.getFileAddressInArchive(fileId);
    if (!fileAddressInArchive) return getFileAddressFromTable(fileId);
    return fileAddressInArchive;
}

u32 nw::snd::SoundDataManager::getRequiredMemSize(nw::snd::SoundArchive* soundArchive)
{
    return (s32)(soundArchive->getFileCount() << 2) + 7 & ~3;
}

void* nw::snd::SoundDataManager::getFileAddressFromTable(u32 fileId)
{
    nw::snd::internal::FileAddressTable* fileTable = mFileTable;
    if (fileTable) fileTable = fileTable->mCount > fileId ? (nw::snd::internal::FileAddressTable*)fileTable->mAddresses[fileId] : NULL;
    return fileTable;
}

u32 nw::snd::SoundArchive::getWaveArchiveCount()
{
    return mFileReader->getWaveArchiveCount();
}
