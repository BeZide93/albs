#include "Sound/SoundMemoryAllocatable.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/Applet.hpp"
#include "Library/DeviceMemory.hpp"
#include "Library/FileIo.hpp"
#include "Library/Sound/PlayerHeapFileAddress.hpp"
#include "Library/Sound/WaveId.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Library/Sound/WaveSoundNoteInfo.hpp"
#include "Library/SoundArchiveFileStream.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/GroupFileItem.hpp"
#include "Sound/GroupFileReader.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/PlayerHeapDataManager.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Sound/SoundDataManager.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/WaveArchiveFileHeader.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveSoundLoader.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::loadWaveSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize, u32 waveSoundSetId)
{
    nw::snd::internal::WaveSoundNoteInfo waveSoundInfo;
    s32 reader[2];
    bool isSucceeded;
    void* waveSoundFile;
    u32 fileId = mSoundArchive->getItemFileId(soundId);
    if ((s32)(loadFlags & 2) == 0) {
        if ((s32)(loadFlags & 8) == 0) goto L62;
    } else {
        waveSoundInfo.mWaveArchiveId = 0;
        isSucceeded = (s32)loadFile(fileId, allocator, loadBlockSize, waveSoundInfo.mWaveArchiveId);
        if (!isSucceeded) return isSucceeded;
        if ((s32)(loadFlags & 8) == 0) goto L62;
    }
    waveSoundFile = (void*)vcall<s32>(this, 0x10, fileId);
    if (!waveSoundFile) {
        void* waveArchiveIdTable = mSoundArchive->getWaveArchiveIdTable((s32)waveSoundSetId != -1 ? (s32)waveSoundSetId : (s32)soundId);
        for (s32 i = 0; (u32)field<s32>(waveArchiveIdTable, 0x0) > (u32)i; i++) {
            s32 waveArchiveId_ = field<s32>(waveArchiveIdTable, i * 4 + 0x4);
            if ((s32)(loadFlags & 8) != 0) {
                isSucceeded = (s32)loadFile(mSoundArchive->getItemFileId(waveArchiveId_), allocator, loadBlockSize, true);
                if (!isSucceeded) return isSucceeded;
            }
        }
    } else {
        waveSoundInfo.mAdshrCurve.mAttack = 0;
        waveSoundInfo.mWaveIndex = 0;
        waveSoundInfo.mAdshrCurve.mDecay = 0;
        isSucceeded = mSoundArchive->readWaveSoundInfo(soundId, (nw::snd::WaveSoundInfo*)&waveSoundInfo);
        if (!isSucceeded) return isSucceeded;
        u32 waveArchiveId = waveSoundInfo.mWaveArchiveId;
        new (reader) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
        waveSoundInfo.mAdshrCurve.mAttack = 0;
        waveSoundInfo.mAdshrCurve.mDecay = 0;
        waveSoundInfo.mAdshrCurve.mSustain = 0;
        waveSoundInfo.mAdshrCurve.mHold = 0;
        waveSoundInfo.mAdshrCurve.mRelease = 0;
        isSucceeded = ((nw::snd::internal::WaveSoundFileReader*)reader)->readNoteInfo(&waveSoundInfo, waveArchiveId, 0);
        if (!isSucceeded) return isSucceeded;
        isSucceeded = loadWaveArchive(waveSoundInfo.mWaveArchiveId, waveSoundInfo.mWaveIndex, allocator, loadFlags, loadBlockSize);
        if (!isSucceeded) return isSucceeded;
    }
L62:;
    isSucceeded = true;
    return isSucceeded;
}

bool nw::snd::internal::SoundArchiveLoader::loadSoundGroup(u32 soundGroupId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize)
{
    s32 groupInfo[3];
    nw::snd::SequenceSoundInfo sequenceSoundInfo;
    field<s32>(groupInfo, 0x0) = -1;
    field<s32>(groupInfo, 0x4) = -1;
    field<s32>(groupInfo, 0x8) = 0;
    bool isSucceeded = mSoundArchive->readSoundGroupInfo(soundGroupId, groupInfo);
    if (isSucceeded) {
        s32 firstSoundId = field<s32>(groupInfo, 0x0);
        if (firstSoundId != -1) {
            s32 soundType = mSoundArchive->getSoundType(firstSoundId);
            if (soundType == 1) {
                s32 sequenceSoundId = field<s32>(groupInfo, 0x0);
                if ((u32)field<s32>(groupInfo, 0x4) >= (u32)sequenceSoundId) {
                    for (;;) {
                        if ((s32)(loadFlags & 1) == 0) {
                            if ((s32)(loadFlags & 0xC) == 0) goto L50;
                        } else {
                            if (!loadFile(mSoundArchive->getItemFileId(sequenceSoundId), allocator, loadBlockSize, false)) break;
                            if ((s32)(loadFlags & 0xC) == 0) goto L50;
                        }
                        sequenceSoundInfo.mChannelPriority = 0;
                        sequenceSoundInfo.mStartOffset = 0;
                        sequenceSoundInfo.mIsReleasePriorityFix = false;
                        sequenceSoundInfo.mAllocTrackFlags = 0;
                        sequenceSoundInfo.mBankIds[0] = -1;
                        sequenceSoundInfo.mBankIds[1] = -1;
                        sequenceSoundInfo.mBankIds[2] = -1;
                        sequenceSoundInfo.mBankIds[3] = -1;
                        if (!mSoundArchive->readSequenceSoundInfo(sequenceSoundId, &sequenceSoundInfo)) break;
                        for (s32 i = 0; (u32)i < 4; i++) {
                            u32 bankIds = sequenceSoundInfo.mBankIds[i];
                            if ((s32)bankIds != -1 && !loadBank(bankIds, allocator, loadFlags, loadBlockSize)) goto L55;
                        }
                    L50:;
                        sequenceSoundId++;
                        if ((u32)sequenceSoundId > (u32)field<s32>(groupInfo, 0x4)) return true;
                    }
                L55:;
                    isSucceeded = false;
                    return isSucceeded;
                }
            } else if (soundType == 3) {
                s32 waveSoundId = field<s32>(groupInfo, 0x0);
                if ((u32)field<s32>(groupInfo, 0x4) >= (u32)waveSoundId) {
                    do {
                        isSucceeded = loadWaveSound(waveSoundId, allocator, loadFlags, loadBlockSize, soundGroupId);
                        if (!isSucceeded) return isSucceeded;
                        waveSoundId++;
                    } while ((u32)waveSoundId <= (u32)field<s32>(groupInfo, 0x4));
                }
            }
        }
        return true;
    }
    return isSucceeded;
}

void nw::snd::internal::PlayerHeapDataManager::initialize(nw::snd::SoundArchive* soundArchive)
{
    if (mIsInitialized) return;
    mIsInitialized = true;
    mIsFinalized = false;
    s32 index = 0;
    s32 i = 9;
    do {
        nw::snd::internal::PlayerHeapFileAddress* playerHeapFileAddress = &mFileAddresses[index];
        i--;
        playerHeapFileAddress->mFileId = -1;
        playerHeapFileAddress->mAddress = NULL;
        index++;
    } while (i != 0);
    mSoundArchiveLoader.setSoundArchive(soundArchive);
}

bool nw::snd::internal::SoundArchiveLoader::loadSequenceSound(u32 soundId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize)
{
    nw::snd::SequenceSoundInfo sequenceSoundInfo;
    bool isSucceeded;
    if ((s32)(loadFlags & 1) == 0) {
        if ((s32)(loadFlags & 0xC) == 0) goto L36;
    } else {
        isSucceeded = (s32)loadFile(mSoundArchive->getItemFileId(soundId), allocator, loadBlockSize, false);
        if (!isSucceeded) return isSucceeded;
        if ((s32)(loadFlags & 0xC) == 0) goto L36;
    }
    sequenceSoundInfo.mChannelPriority = 0;
    sequenceSoundInfo.mStartOffset = 0;
    sequenceSoundInfo.mIsReleasePriorityFix = false;
    sequenceSoundInfo.mAllocTrackFlags = 0;
    sequenceSoundInfo.mBankIds[0] = -1;
    sequenceSoundInfo.mBankIds[1] = -1;
    sequenceSoundInfo.mBankIds[2] = -1;
    sequenceSoundInfo.mBankIds[3] = -1;
    isSucceeded = mSoundArchive->readSequenceSoundInfo(soundId, &sequenceSoundInfo);
    if (!isSucceeded) return isSucceeded;
    for (s32 i = 0; (u32)i < 4; i++) {
        u32 bankIds = sequenceSoundInfo.mBankIds[i];
        if ((s32)bankIds != -1) {
            isSucceeded = loadBank(bankIds, allocator, loadFlags, loadBlockSize);
            if (!isSucceeded) return isSucceeded;
        }
    }
L36:;
    isSucceeded = true;
    return isSucceeded;
}

// Makes the files inside a loaded group known and loads the items that the group only names.
bool nw::snd::internal::SoundArchiveLoader::postProcessGroupFile(nw::ut::BinaryFileHeader* groupFile, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize)
{
    s32 work[33];
    bool isSucceeded;
    s32 itemExIndex;
    s32 itemExCount3;
    u32 itemExCount2;
    new ((void*)((s32)work + 0x44)) nw::snd::internal::GroupFileReader(groupFile);
    s32 i = 0;
    s32 itemCount = field<s32>(field<s32>(work, 0x44), 0x0);
    if (itemCount != 0) {
        for (;;) {
            isSucceeded = ((nw::snd::internal::GroupFileReader*)((s32)work + 0x44))->readItemLocationInfo((nw::snd::internal::GroupItemLocationInfo*)work, i);
            if (!isSucceeded) return isSucceeded;
            if (field<s32>(work, 0x4) == 0) {
                if (i == 0) break;
            } else {
                vcall<void>(this, 0x8, field<s32>(work, 0x0), field<s32>(work, 0x4));
            }
            i++;
            if ((u32)i >= (u32)itemCount) goto L22;
        }
        u32 itemExCount = ((nw::snd::internal::GroupFileReader*)((s32)work + 0x44))->getItemExCount();
        s32 j = 0;
        if ((s32)itemExCount == 0) goto L143;
        for (;;) {
            if (((nw::snd::internal::GroupFileReader*)((s32)work + 0x44))->readItemInfoEx((nw::snd::internal::GroupItemInfoEx*)((s32)work + 8), j)) {
                isSucceeded = loadData(field<s32>(work, 0x8), allocator, field<s32>(work, 0xC), loadBlockSize);
                if (!isSucceeded) return isSucceeded;
            }
            j++;
            if ((u32)j >= itemExCount) goto L143;
        }
    }
L22:;
    itemExCount2 = ((nw::snd::internal::GroupFileReader*)((s32)work + 0x44))->getItemExCount();
    field<s32>(work, 0x40) = itemExCount2;
    itemExIndex = 0;
    field<s32>(work, 0x3C) = itemExIndex;
    if ((s32)itemExCount2 != 0) {
        do {
            if (((nw::snd::internal::GroupFileReader*)((s32)work + 0x44))->readItemInfoEx((nw::snd::internal::GroupItemInfoEx*)((s32)work + 0x50), itemExIndex) && (field<s32>(work, 0x54) & 8) != 0) {
                s32 itemKind = (u32)field<s32>(work, 0x50) >> 0x18;
                if (itemKind == 1) {
                    if (mSoundArchive->getSoundType(field<s32>(work, 0x50)) == 1) {
                        field<u8>(work, 0x38) = 0;
                        s32 sequenceSoundId = field<s32>(work, 0x50);
                        field<s32>(work, 0x20) = 0;
                        field<u8>(work, 0x39) = 0;
                        field<s32>(work, 0x34) = 0;
                        field<s32>(work, 0x24) = -1;
                        field<s32>(work, 0x28) = -1;
                        field<s32>(work, 0x2C) = -1;
                        field<s32>(work, 0x30) = -1;
                        if (mSoundArchive->readSequenceSoundInfo(sequenceSoundId, (nw::snd::SequenceSoundInfo*)((s32)work + 32))) {
                            for (s32 k = 0; (u32)k < 4; k++) {
                                s32 bankId = field<s32>(work, k * 4 + 0x24);
                                if (bankId != -1) {
                                    field<s32>(work, 0x18) = -1;
                                    if (mSoundArchive->readBankInfo(bankId, (void*)((s32)work + 0x18))) {
                                        void* bankFile = (void*)vcall<s32>(this, 0x10, field<s32>(work, 0x18));
                                        if (bankFile) {
                                            new ((void*)((s32)work + 0x58)) nw::snd::internal::BankFileReader(bankFile);
                                            nw::snd::internal::WaveIdTable* waveIdTable = ((nw::snd::internal::BankFileReader*)((s32)work + 0x58))->getWaveIdTable();
                                            if (waveIdTable && (s32)waveIdTable->mCount != 0 && waveIdTable->mItems) setWaveArchiveTableInEmbeddedGroup(waveIdTable->mItems[0].mWaveArchiveId, allocator);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if (itemKind == 2) {
                    field<s32>(work, 0x28) = 0;
                    field<s32>(work, 0x20) = -1;
                    field<s32>(work, 0x24) = -1;
                    if (mSoundArchive->readSoundGroupInfo(field<s32>(work, 0x50), (void*)((s32)work + 32))) {
                        s32 firstSoundId = field<s32>(work, 0x20);
                        if (firstSoundId != -1) {
                            s32 soundType2 = mSoundArchive->getSoundType(firstSoundId);
                            if (soundType2 == 1) {
                                s32 groupSoundId = field<s32>(work, 0x20);
                                if ((u32)field<s32>(work, 0x24) >= (u32)groupSoundId) {
                                    do {
                                        field<u8>(work, 0x1C) = 0;
                                        field<s32>(work, 0x4) = 0;
                                        field<u8>(work, 0x1D) = 0;
                                        field<s32>(work, 0x18) = 0;
                                        field<s32>(work, 0x8) = -1;
                                        field<s32>(work, 0xC) = -1;
                                        field<s32>(work, 0x10) = -1;
                                        field<s32>(work, 0x14) = -1;
                                        if (mSoundArchive->readSequenceSoundInfo(groupSoundId, (nw::snd::SequenceSoundInfo*)((s32)work + 4))) {
                                            for (s32 m = 0; (u32)m < 4; m++) {
                                                s32 groupBankId = field<s32>(work, m * 4 + 0x8);
                                                if (groupBankId != -1) {
                                                    field<s32>(work, 0x5C) = -1;
                                                    if (mSoundArchive->readBankInfo(groupBankId, (void*)((s32)work + 0x5C))) {
                                                        void* groupBankFile = (void*)vcall<s32>(this, 0x10, field<s32>(work, 0x5C));
                                                        if (groupBankFile) {
                                                            new ((void*)((s32)work + 0x60)) nw::snd::internal::BankFileReader(groupBankFile);
                                                            nw::snd::internal::WaveIdTable* waveIdTable3 = ((nw::snd::internal::BankFileReader*)((s32)work + 0x60))->getWaveIdTable();
                                                            if (waveIdTable3 && (s32)waveIdTable3->mCount != 0 && waveIdTable3->mItems) setWaveArchiveTableInEmbeddedGroup(waveIdTable3->mItems[0].mWaveArchiveId, allocator);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        groupSoundId++;
                                    } while ((u32)groupSoundId <= (u32)field<s32>(work, 0x24));
                                }
                            } else if (soundType2 == 3) {
                                s32 waveSoundId = field<s32>(work, 0x20);
                                if (waveSoundId != -1 && mSoundArchive->readSoundInfo(waveSoundId, (nw::snd::SoundInfo*)((s32)work + 0x58))) {
                                    field<u8>(work, 0x34) = 0;
                                    field<s32>(work, 0x30) = 0;
                                    field<u8>(work, 0x35) = 0;
                                    if (mSoundArchive->readWaveSoundInfo(waveSoundId, (nw::snd::WaveSoundInfo*)((s32)work + 0x2C))) {
                                        void* waveSoundFile = (void*)vcall<s32>(this, 0x10, field<s32>(work, 0x58));
                                        if (waveSoundFile) {
                                            new ((void*)((s32)work + 0x70)) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
                                            field<u8>(work, 0x8) = 0;
                                            field<u8>(work, 0x9) = 0;
                                            field<u8>(work, 0xA) = 0;
                                            s32 waveSoundIndex = field<s32>(work, 0x2C);
                                            field<u8>(work, 0xB) = 0;
                                            field<u8>(work, 0xC) = 0;
                                            if (((nw::snd::internal::WaveSoundFileReader*)((s32)work + 0x70))->readNoteInfo((nw::snd::internal::WaveSoundNoteInfo*)work, waveSoundIndex, 0)) setWaveArchiveTableInEmbeddedGroup(field<s32>(work, 0x0), allocator);
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else if (itemKind == 3) {
                    s32 itemBankId = field<s32>(work, 0x50);
                    if (itemBankId != -1) {
                        field<s32>(work, 0x10) = -1;
                        if (mSoundArchive->readBankInfo(itemBankId, (void*)((s32)work + 16))) {
                            void* itemBankFile = (void*)vcall<s32>(this, 0x10, field<s32>(work, 0x10));
                            if (itemBankFile) {
                                new ((void*)((s32)work + 4)) nw::snd::internal::BankFileReader(itemBankFile);
                                nw::snd::internal::WaveIdTable* waveIdTable5 = ((nw::snd::internal::BankFileReader*)((s32)work + 4))->getWaveIdTable();
                                if (waveIdTable5 && (s32)waveIdTable5->mCount != 0 && waveIdTable5->mItems) setWaveArchiveTableInEmbeddedGroup(waveIdTable5->mItems[0].mWaveArchiveId, allocator);
                            }
                        }
                    }
                }
            }
            itemExIndex = field<s32>(work, 0x3C) + 1;
            itemExCount3 = field<s32>(work, 0x40);
            field<s32>(work, 0x3C) = itemExIndex;
        } while ((u32)itemExIndex < (u32)itemExCount3);
    }
L143:;
    isSucceeded = true;
    return isSucceeded;
}

bool nw::snd::internal::SoundArchiveLoader::loadWaveArchiveOfWaveSound(void* waveSoundFile, s32 waveSoundIndex, nw::snd::SoundMemoryAllocatable* allocator)
{
    nw::snd::internal::WaveSoundNoteInfo noteInfo;
    s32 reader[2];
    if (!waveSoundFile) return false;
    new (reader) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
    noteInfo.mAdshrCurve.mAttack = 0;
    noteInfo.mAdshrCurve.mDecay = 0;
    noteInfo.mAdshrCurve.mSustain = 0;
    noteInfo.mAdshrCurve.mHold = 0;
    noteInfo.mAdshrCurve.mRelease = 0;
    bool isSucceeded = ((nw::snd::internal::WaveSoundFileReader*)reader)->readNoteInfo(&noteInfo, waveSoundIndex, 0);
    if (isSucceeded) {
        isSucceeded = loadWaveArchive(noteInfo.mWaveArchiveId, noteInfo.mWaveIndex, allocator, 8, 0);
        if (isSucceeded) isSucceeded = true;
    }
    return isSucceeded;
}

void nw::snd::internal::SoundArchiveLoader::setWaveArchiveTableInEmbeddedGroup(u32 waveArchiveId, nw::snd::SoundMemoryAllocatable* allocator)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    waveArchiveInfo.mIsLoadIndividual = false;
    waveArchiveInfo.mFileId = -1;
    if (mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo) && waveArchiveInfo.mIsLoadIndividual) {
        void* embeddedFile = (void*)vcall<s32>(this, 0x10, waveArchiveInfo.mFileId);
        nw::snd::internal::WaveArchiveFileReader embeddedReader(embeddedFile, false);
        if (!embeddedReader.hasLoadTable()) {
            s32 fileBlockOffset_ = ((nw::snd::internal::WaveArchiveFileHeader*)embeddedFile)->getFileBlockOffset();
            void* copiedFile = allocator->alloc((s32)(fileBlockOffset_ + (waveArchiveInfo.mWaveCount << 2)) + 4);
            if (copiedFile) {
                memcpy(copiedFile, embeddedFile, fileBlockOffset_);
                field<s32>(copiedFile, fileBlockOffset_) = cWaveArchiveTableSignature;
                nw::snd::internal::WaveArchiveFileReader copiedReader(copiedFile, true);
                copiedReader.clearLoadTable();
                for (s32 i = 0; waveArchiveInfo.mWaveCount > (u32)i; i++) {
                    copiedReader.setWaveFile(i, embeddedReader.getWaveFile(i));
                }
                vcall<void>(this, 0x8, waveArchiveInfo.mFileId, (s32)copiedFile);
            }
        }
    }
}

bool nw::snd::internal::SoundArchiveLoader::loadBank(u32 bankId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize)
{
    nw::snd::WaveArchiveInfo waveArchiveInfo;
    nw::ut::BinaryFileHeader* binaryFileHeader;
    u32 fileId = mSoundArchive->getItemFileId(bankId);
    if ((s32)(loadFlags & 4) == 0) {
        if ((s32)(loadFlags & 8) == 0) return true;
    } else {
        binaryFileHeader = loadFile(fileId, allocator, loadBlockSize, false);
        if (!binaryFileHeader) return (s32)binaryFileHeader;
        if ((s32)(loadFlags & 8) == 0) return true;
    }
    void* bankFile = (void*)vcall<s32>(this, 0x10, fileId);
    if (!bankFile) {
        void* waveArchiveIdTable = mSoundArchive->getWaveArchiveIdTable(bankId);
        s32 i = 0;
        if (field<s32>(waveArchiveIdTable, 0x0) == 0) return true;
        for (;;) {
            s32 embeddedWaveArchiveId = field<s32>(waveArchiveIdTable, i * 4 + 0x4);
            if ((s32)(loadFlags & 8) != 0) {
                binaryFileHeader = loadFile(mSoundArchive->getItemFileId(embeddedWaveArchiveId), allocator, loadBlockSize, true);
                if (!binaryFileHeader) break;
            }
            i++;
            if ((u32)field<s32>(waveArchiveIdTable, 0x0) <= (u32)i) return true;
        }
    } else {
        nw::snd::internal::BankFileReader reader(bankFile);
        nw::snd::internal::WaveIdTable* waveIdTable2 = reader.getWaveIdTable();
        if (waveIdTable2) {
            s32 j = 0;
            if ((s32)waveIdTable2->mCount == 0) return true;
            while (waveIdTable2->mCount > (u32)j) {
                nw::snd::internal::WaveId* waveId = &waveIdTable2->mItems[j];
                if (!waveId) break;
                u32 waveArchiveId = waveId->mWaveArchiveId;
                u32 waveIndex = waveId->mWaveIndex;
                waveArchiveInfo.mIsLoadIndividual = false;
                waveArchiveInfo.mFileId = -1;
                if (!mSoundArchive->readWaveArchiveInfo(waveArchiveId, &waveArchiveInfo)) break;
                if (!waveArchiveInfo.mIsLoadIndividual) {
                    if ((s32)(loadFlags & 8) != 0 && !loadFile(mSoundArchive->getItemFileId(waveArchiveId), allocator, loadBlockSize, true)) break;
                } else if (!loadIndividualWave(waveArchiveId, waveIndex, allocator, loadBlockSize)) {
                    break;
                }
                j++;
                if (waveIdTable2->mCount <= (u32)j) return true;
            }
        }
        binaryFileHeader = NULL;
    }
    return (s32)binaryFileHeader;
}

bool nw::snd::internal::SoundArchiveLoader::loadData(u32 itemId, nw::snd::SoundMemoryAllocatable* allocator, u32 loadFlags, s32 loadBlockSize)
{
    nw::ut::BinaryFileHeader* binaryFileHeader;
    bool isSucceeded;
    s32 soundType;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (!soundArchive || !soundArchive->isAvailable() || (s32)itemId == -1 || !allocator) return false;
    bool isCanceling = mIsCanceling;
    mLoadingCount++;
    if (!isCanceling) {
        switch (itemId >> 0x18) {
        case 1:
            soundType = mSoundArchive->getSoundType(itemId);
            if (soundType == 1) {
                isSucceeded = loadSequenceSound(itemId, allocator, loadFlags, loadBlockSize);
                goto L30;
            }
            if (soundType != 3) goto L2F;
            isSucceeded = loadWaveSound(itemId, allocator, loadFlags, loadBlockSize, -1);
            goto L30;
        case 2:
            isSucceeded = loadSoundGroup(itemId, allocator, loadFlags, loadBlockSize);
            goto L30;
        case 3:
            isSucceeded = loadBank(itemId, allocator, loadFlags, loadBlockSize);
            goto L30;
        case 5:
            if ((s32)(loadFlags & 8) == 0 || loadFile(mSoundArchive->getItemFileId(itemId), allocator, loadBlockSize, true)) {
                isSucceeded = true;
                goto L30;
            }
            break;
        case 6:
            binaryFileHeader = loadFile(mSoundArchive->getItemFileId(itemId), allocator, loadBlockSize, true);
            if (binaryFileHeader) {
                isSucceeded = postProcessGroupFile(binaryFileHeader, allocator, loadBlockSize);
                goto L30;
            }
            break;
        case 0: case 4: default:
            goto L2F;
        }
        isSucceeded = false;
        goto L30;
    }
L2F:;
    isSucceeded = false;
L30:;
    s32 shiftedLoadingCount = mLoadingCount - 1 << 16;
    mLoadingCount = (u32)shiftedLoadingCount >> 16;
    if ((s32)((u32)shiftedLoadingCount >> 16) == 0) mIsCanceling = false;
    return isSucceeded;
}

// needsDeviceMemory: refuses memory that the sound chip can't read.
nw::ut::BinaryFileHeader* nw::snd::internal::SoundArchiveLoader::loadFile(u32 fileId, nw::snd::SoundMemoryAllocatable* allocator, s32 loadBlockSize, bool needsDeviceMemory)
{
    nw::snd::FileInfo fileInfo;
    void* file = (void*)vcall<s32>(this, 0x10, fileId);
    if (!file) {
        fileInfo.mFileSize = -1;
        fileInfo.mOffset = -1;
        fileInfo.mExternalPath = NULL;
        if (mSoundArchive->readFileInfo(fileId, &fileInfo)) {
            u32 fileSize = fileInfo.mFileSize;
            if ((s32)fileSize != 0 && (s32)fileSize != -1) {
                void* memory = allocator->alloc(fileSize);
                if (memory) {
                    if (needsDeviceMemory) {
                        void* deviceMemory = nn::os::getDeviceMemoryAddress();
                        s32 deviceMemoryEnd = (s32)((u8*)deviceMemory + nn::os::getDeviceMemorySize());
                        if (deviceMemory > memory || (s32)((u8*)memory + fileSize) > (u32)deviceMemoryEnd) {
                            memory = NULL;
                            goto L3C;
                        }
                    }
                    if (readFile(fileId, memory, fileSize, 0, loadBlockSize) != (s32)fileSize) return NULL;
                    nn::dsp::flushBuffer((S_003D2908*)memory, fileSize);
                L3C:;
                    if (memory) {
                        vcall<void>(this, 0x8, fileId, (s32)memory);
                        file = memory;
                        return (nw::ut::BinaryFileHeader*)file;
                    }
                }
            }
        }
        return NULL;
    }
    return (nw::ut::BinaryFileHeader*)file;
}

static bool readBlocks(const nw::snd::internal::SoundArchiveLoader* loader, nw::snd::internal::ArchiveFileStream* stream, u8* buffer, s32 size, s32 offset, s32 blockSize)
{
    if (!stream->canSeek() || !stream->canRead()) return false;
    stream->seek(offset, 0);

    if (blockSize == 0) return stream->read(buffer, (size + 31) & ~31) >= 0;

    s32 rest = size;
    while (rest > 0) {
        if (loader->mIsCanceling) return false;
        s32 readSize = stream->read(buffer, ((blockSize > rest ? rest : blockSize) + 31) & ~31);
        if (readSize < 0) return false;
        if (readSize >= rest) break;
        rest -= readSize;
        buffer += readSize;
    }
    return true;
}

s32 nw::snd::internal::SoundArchiveLoader::readFile(u32 fileId, void* buffer, s32 size, s32 offset, s32 loadBlockSize)
{
    mSoundArchive->mFileLock.enter();
    nw::snd::internal::ArchiveFileStream* stream = mSoundArchive->openFileStream(fileId, mStreamArea, sizeof(mStreamArea), NULL, 0, NULL, 1);
    bool isRead = stream && readBlocks(this, stream, (u8*)buffer, size, offset, loadBlockSize);
    mSoundArchive->mFileLock.leave();
    if (stream) stream->close();
    return isRead ? size : -1;
}

void nw::snd::internal::driver::WaveSoundLoader::execute()
{
    s32 dataManager[153];
    nw::snd::SoundDataManager* soundDataManager;
    void* waveFile;
    void* address;
    new (((nw::snd::internal::PlayerHeapDataManager*)dataManager)) nw::snd::internal::PlayerHeapDataManager();
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->initialize(mSoundArchive);
    if (!mWaveSoundFile.mAddress) {
        u32 itemId = mWaveSoundFile.mItemId;
        if ((s32)itemId != -1) {
            bool isFileLoaded = ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.loadData(itemId, mPlayerHeap, 2, 0);
            if (!isFileLoaded) goto L40;
            mWaveSoundFile.mAddress = ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.getFileAddressFromItem(itemId);
        }
    }
    soundDataManager = mSoundDataManager;
    waveFile = nw::snd::internal::findWaveSoundWaveFile(mWaveSoundFile.mAddress, mWaveSoundIndex, mSoundArchive, soundDataManager ? &soundDataManager->mSoundArchiveLoader : NULL);
    if (!waveFile) {
        bool isWaveLoaded = ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader.loadWaveArchiveOfWaveSound(mWaveSoundFile.mAddress, mWaveSoundIndex, mPlayerHeap);
        if (!isWaveLoaded) goto L40;
        waveFile = nw::snd::internal::findWaveSoundWaveFile(mWaveSoundFile.mAddress, mWaveSoundIndex, mSoundArchive, &((nw::snd::internal::PlayerHeapDataManager*)dataManager)->mSoundArchiveLoader);
    }
    address = mWaveSoundFile.mAddress;
    mLoadedWaveFile = waveFile;
    mLoadedWaveSoundFile = address;
    mPlayerHeap->mState = 2;
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->finalize();
    mIsSucceeded = true;
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->nw::snd::internal::PlayerHeapDataManager::~PlayerHeapDataManager();
    return;
L40:;
    mPlayerHeap->mState = 2;
    mIsSucceeded = false;
    ((nw::snd::internal::PlayerHeapDataManager*)dataManager)->nw::snd::internal::PlayerHeapDataManager::~PlayerHeapDataManager();
}

u32 nw::snd::internal::GroupFileReader::getItemExCount()
{
    nw::snd::internal::InfoTable* itemExTable = mItemExTable;
    if (itemExTable) itemExTable = (nw::snd::internal::InfoTable*)itemExTable->mCount;
    return (s32)itemExTable;
}

bool nw::snd::internal::GroupFileReader::readItemInfoEx(nw::snd::internal::GroupItemInfoEx* info, u32 index)
{
    s32 itemExTable = (s32)mItemExTable;
    if (itemExTable != 0) {
        if ((u32)field<s32>(itemExTable, 0x0) > index) {
            s32 itemOffset = field<s32>(itemExTable, index * 8 + 0x8);
            s32 item = itemExTable + itemOffset;
            if (itemExTable + itemOffset != 0) {
                copy<2>(info, (void*)item);
                itemExTable = 1;
                return itemExTable;
            }
        }
        return false;
    }
    return itemExTable;
}

// The table with the addresses of waves loaded one by one stands where the file's second block would be.
bool nw::snd::internal::WaveArchiveFileReader::hasLoadTable()
{
    s32 v;
    if (mIsInitialized) {
        void* file = mFile;
        s32 fileBlockOffset = ((nw::snd::internal::WaveArchiveFileHeader*)file)->getFileBlockOffset();
        if (field<s32>(file, fileBlockOffset) == 0x54415743) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}
