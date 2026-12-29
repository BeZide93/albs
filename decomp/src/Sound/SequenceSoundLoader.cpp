#include "Sound/WaveArchiveFileHeader.hpp"

#include "Library/Applet.hpp"
#include "Library/DeviceMemory.hpp"
#include "Library/Sound/BlockReference.hpp"
#include "Library/Sound/WaveArchiveInfoBlock.hpp"
#include "Library/Sound/WaveId.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/PlayerHeapDataManager.hpp"
#include "Sound/SequenceSoundLoader.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void func_0040FA70();

bool nw::snd::internal::SoundArchiveLoader::loadIndividualWave(u32 waveArchiveId, u32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize)
{
    s32 reader[13];
    s32 isSucceeded;
    void* waveMemory;
    u32 waveFileSize;
    u32 fileId = mSoundArchive->getItemFileId(waveArchiveId);
    void* waveArchiveFile = (void*)vcall<s32>(this, 0x10, fileId);
    if (!waveArchiveFile) {
        waveArchiveFile = loadWaveArchiveTable(waveArchiveId, allocator, loadBlockSize);
        if (!waveArchiveFile) goto L4F;
    }
    new (reader) nw::snd::internal::WaveArchiveFileReader(waveArchiveFile, true);
    if (field<u8>(reader, 0xC) != 0 && ((nw::snd::internal::WaveArchiveFileReader*)reader)->getWaveFile(waveIndex)) {
        isSucceeded = 1;
        return isSucceeded;
    }
    waveFileSize = ((nw::snd::internal::WaveArchiveFileReader*)reader)->getWaveFileSize(waveIndex);
    waveMemory = allocator->alloc((s32)waveFileSize + 32);
    if (waveMemory) {
        void* deviceMemory = nn::os::getDeviceMemoryAddress();
        s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
        if (deviceMemory <= waveMemory && (s32)((u8*)waveMemory + waveFileSize + 0x20) <= (u32)deviceMemoryEnd) {
            field<s32>(reader, 0x18) = waveIndex;
            field<s32>(reader, 0x10) = 0x56574943;
            field<s32>(reader, 0x14) = fileId;
            memcpy(waveMemory, (void*)((s32)reader + 16), 32);
            if (readFile(fileId, (u8*)waveMemory + 0x20, waveFileSize, ((nw::snd::internal::WaveArchiveFileReader*)reader)->getWaveFileOffset(waveIndex), loadBlockSize) == (s32)waveFileSize) {
                ((nw::snd::internal::WaveArchiveFileReader*)reader)->setWaveFile(waveIndex, (u8*)waveMemory + 0x20);
                nn::dsp::flushBuffer((S_003D2908*)((u8*)waveMemory + 0x20), waveFileSize);
                return true;
            }
        }
    }
L4F:;
    isSucceeded = 0;
    return isSucceeded;
}

bool nw::snd::internal::SoundArchiveLoader::loadWaveArchive(u32 waveArchiveId, u32 waveIndex, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    waveArchiveInfo.mFileId = -1;
    waveArchiveInfo.mIsLoadIndividual = false;
    bool isSucceeded = mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo);
    if (isSucceeded) {
        if (!waveArchiveInfo.mIsLoadIndividual) {
            if ((s32)(loadFlags & 8) != 0) {
                isSucceeded = (s32)loadFile(mSoundArchive->getItemFileId(waveArchiveId), allocator, loadBlockSize, true);
                if (!isSucceeded) return isSucceeded;
            }
        } else {
            isSucceeded = loadIndividualWave(waveArchiveId, waveIndex, allocator, loadBlockSize);
            if (!isSucceeded) return isSucceeded;
        }
        isSucceeded = true;
    }
    return isSucceeded;
}

// Waves can be loaded one by one: then only the archive's head is loaded, with a table for their addresses behind it.
void* nw::snd::internal::SoundArchiveLoader::loadWaveArchiveTable(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    u8 headerBuffer[0x60];
    void* header = (void*)((s32)headerBuffer + 0x1F & ~0x1F);
    u32 fileId = mSoundArchive->getItemFileId(waveArchiveId);
    u32 table = vcall<s32>(this, 0x10, fileId);
    if ((s32)table == 0) {
        waveArchiveInfo.mFileId = -1;
        waveArchiveInfo.mIsLoadIndividual = false;
        table = mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo);
        if ((s32)table != 0) {
            table = waveArchiveInfo.mWaveCount;
            if ((s32)table != 0) {
                u32 waveNum = table;
                if (readFile(fileId, header, 0x2C, 0, loadBlockSize) == 0x2C) {
                    s32 fileBlockOffset_ = ((nw::snd::internal::WaveArchiveFileHeader*)header)->getFileBlockOffset();
                    if ((u32)((nw::snd::internal::WaveArchiveFileHeader*)header)->getInfoBlockOffset() <= (u32)fileBlockOffset_) {
                        s32 tableSize = (s32)(fileBlockOffset_ + (waveNum << 2)) + 4;
                        void* memory = allocator->alloc(tableSize);
                        void* deviceMemory = nn::os::getDeviceMemoryAddress();
                        s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
                        if (deviceMemory <= memory && (u32)(s32)((u8*)memory + tableSize) <= (u32)deviceMemoryEnd && readFile(fileId, memory, fileBlockOffset_, 0, loadBlockSize) == fileBlockOffset_) {
                            field<s32>(memory, fileBlockOffset_) = cWaveArchiveTableSignature;
                            nw::snd::internal::WaveArchiveFileReader reader(memory, true);
                            reader.clearLoadTable();
                            vcall<void>(this, 0x8, fileId, (s32)memory);
                            return memory;
                        }
                    }
                }
                table = 0;
            }
        }
    }
    return (void*)table;
}

bool nw::snd::internal::SoundArchiveLoader::loadWaveArchivesOfBank(void* bankFile, nw::snd::SoundMemoryAllocatable* allocator)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    if (bankFile) {
        nw::snd::internal::BankFileReader reader(bankFile);
        nw::snd::internal::WaveIdTable* waveIdTable2 = reader.getWaveIdTable();
        if (waveIdTable2) {
            for (s32 i = 0; waveIdTable2->mCount > (u32)i; i++) {
                if (waveIdTable2->mCount <= (u32)i) return false;
                nw::snd::internal::WaveId* waveId = &waveIdTable2->mItems[i];
                if (!waveId) return false;
                u32 waveArchiveId = waveId->mWaveArchiveId;
                u32 waveIndex = waveId->mWaveIndex;
                waveArchiveInfo.mFileId = -1;
                waveArchiveInfo.mIsLoadIndividual = false;
                if (!mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) return false;
                if (!waveArchiveInfo.mIsLoadIndividual) {
                    if (!loadFile(mSoundArchive->getItemFileId(waveArchiveId), allocator, 0, true)) return false;
                } else if (!loadIndividualWave(waveArchiveId, waveIndex, allocator, 0)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}

void nw::snd::internal::driver::SequenceSoundLoader::execute()
{
    s32 dataManager[153];
    s32 waveArchives[14];
    s32 isIndividual[5];
    new (((nw::snd::internal::PlayerHeapDataManager*)dataManager)) nw::snd::internal::PlayerHeapDataManager();
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->initialize(mSoundArchive);
    if (!mSequenceFile.mAddress) {
        u32 itemId = mSequenceFile.mItemId;
        if ((s32)itemId != -1) {
            if (!((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.loadData(itemId, mPlayerHeap, 1, 0)) goto L88;
            mSequenceFile.mAddress = ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.getFileAddressFromItem(itemId);
        }
    }
    __aeabi_vec_ctor_nocookie_nodtor(waveArchives, (void*)&func_0040FA70, 8, 4);
    field<s32>(isIndividual, 0x0) = 0;
    field<s32>(isIndividual, 0xC) = (s32)&((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader;
    for (s32 i = 0; (u32)i < 4; i++) {
        s32 bankBase = (s32)((u8*)this + i * 8);
        if (field<s32>(bankBase, 0x34) == 0) {
            s32 bankId = field<s32>(bankBase, 0x30);
            if (bankId == -1) goto L61;
            if (!((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.loadData(bankId, mPlayerHeap, 4, 0)) goto L88;
            field<s32>(bankBase, 0x34) = (s32)((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.getFileAddressFromItem(bankId);
        }
        if (field<s32>(bankBase, 0x30) != -1) {
            void* bankFile = (void*)field<s32>(bankBase, 0x34);
            if (bankFile) {
                s32 soundDataManager = (s32)mSoundDataManager;
                if (soundDataManager != 0) soundDataManager += 0xC;
                nw::snd::SoundArchive* soundArchive = mSoundArchive;
                nw::snd::internal::LoadItemInfo* loadItemInfo = (nw::snd::internal::LoadItemInfo*)((s32)waveArchives + (i << 3));
                bool* isBankIndividual = (bool*)((s32)isIndividual + i);
                field<s32>(waveArchives, 0x20) = (s32)loadItemInfo;
                s32 waveArchiveState = nw::snd::internal::findBankWaveArchive(loadItemInfo, (bool*)((s32)isIndividual + i), bankFile, soundArchive, (nw::snd::internal::SoundArchiveLoader*)soundDataManager);
                if (waveArchiveState == -1 || (waveArchiveState != 0 && waveArchiveState != 1 && waveArchiveState == 2)) {
                    if (!((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.loadWaveArchivesOfBank((void*)field<s32>(bankBase, 0x34), mPlayerHeap)) goto L88;
                    nw::snd::internal::findBankWaveArchive((nw::snd::internal::LoadItemInfo*)field<s32>(waveArchives, 0x20), isBankIndividual, (void*)field<s32>(bankBase, 0x34), mSoundArchive, (nw::snd::internal::SoundArchiveLoader*)field<s32>(isIndividual, 0xC));
                }
            }
        }
    L61:;
    }
    mLoadedSequenceFile = mSequenceFile.mAddress;
    mLoadedBankFiles[0] = mBankFiles[0].mAddress;
    mLoadedWaveArchiveFiles[0] = (void*)field<s32>(waveArchives, 0x4);
    mIsLoadIndividual[0] = field<u8>(isIndividual, 0x0);
    mLoadedBankFiles[1] = mBankFiles[1].mAddress;
    mLoadedWaveArchiveFiles[1] = (void*)field<s32>(waveArchives, 0xC);
    mIsLoadIndividual[1] = field<u8>(isIndividual, 0x1);
    mLoadedBankFiles[2] = mBankFiles[2].mAddress;
    mLoadedWaveArchiveFiles[2] = (void*)field<s32>(waveArchives, 0x14);
    mIsLoadIndividual[2] = field<u8>(isIndividual, 0x2);
    mLoadedBankFiles[3] = mBankFiles[3].mAddress;
    mLoadedWaveArchiveFiles[3] = (void*)field<s32>(waveArchives, 0x1C);
    mIsLoadIndividual[3] = field<u8>(isIndividual, 0x3);
    mPlayerHeap->mState = 2;
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->finalize();
    mIsSucceeded = true;
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->nw::snd::internal::PlayerHeapDataManager::~PlayerHeapDataManager();
    return;
L88:;
    mPlayerHeap->mState = 2;
    mIsSucceeded = false;
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->nw::snd::internal::PlayerHeapDataManager::~PlayerHeapDataManager();
}

static const nw::snd::internal::BlockReference* findBlock(const nw::snd::internal::BlockReference* blocks, s32 num, u32 type)
{
    for (s32 i = 0; i < num; i++) {
        if (blocks[i].mType == type) return &blocks[i];
    }
    return NULL;
}

s32 nw::snd::internal::WaveArchiveFileHeader::getInfoBlockOffset()
{
    return findBlock(mBlocks, 2, 0x6800)->mOffset;
}

void* nw::snd::internal::WaveArchiveFileReader::getWaveFile(s32 waveIndex)
{
    if (mIsInitialized) {
        nw::snd::internal::WaveArchiveInfoBlock* infoBlock = mInfoBlock;
        if (infoBlock->mWaveCount > (u32)waveIndex) {
            void** loadTable = mLoadTable;
            if (loadTable) return loadTable[waveIndex];
            s32 offset = infoBlock->mEntries[waveIndex].mOffset;
            return (u8*)((nw::snd::internal::WaveArchiveFileHeader*)mFile)->getFileBlock() + offset + 0x8;
        }
    }
    return NULL;
}

u32 nw::snd::internal::WaveArchiveFileReader::getWaveFileSize(s32 waveIndex)
{
    return !mIsInitialized ? 0 : (s32)mInfoBlock->mEntries[waveIndex].mSize;
}

u32 nw::snd::internal::WaveArchiveFileReader::getWaveFileCount()
{
    return mIsInitialized ? (s32)mInfoBlock->mWaveCount : 0;
}

s32 nw::snd::internal::WaveArchiveFileReader::getWaveFileOffset(s32 waveIndex)
{
    s32 isInitialized = mIsInitialized;
    if (isInitialized != 0) {
        s32 fileBlockOffset = ((nw::snd::internal::WaveArchiveFileHeader*)mFile)->getFileBlockOffset();
        isInitialized = mInfoBlock->mEntries[waveIndex].mOffset + fileBlockOffset + 8;
    }
    return isInitialized;
}
