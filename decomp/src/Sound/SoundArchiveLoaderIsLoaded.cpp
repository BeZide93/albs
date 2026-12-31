#include "Sound/SoundArchiveLoaderIsLoaded.hpp"

#include "Library/Sound/GroupInfo.hpp"
#include "Library/Sound/WaveId.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Library/Sound/WaveSoundNoteInfo.hpp"
#include "Raw.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::snd::internal::SoundArchiveLoader::isAvailable()
{
    s32 soundArchive = (s32)mSoundArchive;
    if (soundArchive != 0) {
        soundArchive = ((nw::snd::SoundArchive*)soundArchive)->isAvailable();
        if (soundArchive != 0) soundArchive = 1;
    }
    return soundArchive;
}

bool nw::snd::internal::SoundArchiveLoader::isDataLoaded(const char* name, u32 loadFlags)
{
    return isDataLoaded(((nw::snd::MemorySoundArchive*)mSoundArchive)->getItemId(name), loadFlags);
}

bool nw::snd::internal::SoundArchiveLoader::isDataLoaded(u32 itemId, u32 loadFlags)
{
    s32 soundType;
    u32 itemFileId;
    s32 isLoaded;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive && soundArchive->isAvailable() && (s32)itemId != -1) {
        switch (itemId >> 0x18) {
        case 1:
            soundType = mSoundArchive->getSoundType(itemId);
            if (soundType == 1) return isSequenceSoundDataLoaded(itemId, loadFlags);
            if (soundType == 3) return isWaveSoundDataLoaded(itemId, loadFlags);
            break;
        case 2:
            return isSoundGroupDataLoaded(itemId, loadFlags);
        case 3:
            return isBankDataLoaded(itemId, loadFlags);
        case 5:
            return isWaveArchiveDataLoaded(itemId, -1);
        case 6:
            itemFileId = mSoundArchive->getItemFileId(itemId);
            isLoaded = vcall<s32>(this, 0x10, itemFileId);
            if (isLoaded != 0) isLoaded = 1;
            return isLoaded;
        case 0: case 4: default:
            break;
        }
    }
    return false;
}

bool nw::snd::internal::SoundArchiveLoader::isBankDataLoaded(u32 bankId, u32 loadFlags)
{
    s32 reader[4];
    nw::snd::internal::WaveIdTable* waveIdTable2;
    bool result;
    void* file = (void*)vcall<s32>(this, 0x10, mSoundArchive->getItemFileId(bankId));
    if ((s32)(loadFlags & 0xC) == 0) {
        if ((s32)(loadFlags & 8) == 0) goto L2E;
    } else {
        if (!file) return false;
        if ((s32)(loadFlags & 8) == 0) goto L2E;
    }
    new (((nw::snd::internal::BankFileReader*)reader)) nw::snd::internal::BankFileReader(file);
    waveIdTable2 = ((nw::snd::internal::BankFileReader*)reader)->getWaveIdTable();
    if (waveIdTable2) {
        s32 i = 0;
        if ((s32)waveIdTable2->mCount == 0) goto L2E;
        while (waveIdTable2->mCount > (u32)i) {
            nw::snd::internal::WaveId* waveId = &waveIdTable2->mItems[i];
            if (!waveId) break;
            result = isWaveArchiveDataLoaded(waveId->mWaveArchiveId, waveId->mWaveIndex);
            if (!result) return result;
            i++;
            if (waveIdTable2->mCount <= (u32)i) goto L2E;
        }
    }
    return false;
L2E:;
    result = true;
    return result;
}

bool nw::snd::internal::SoundArchiveLoader::isWaveSoundDataLoaded(u32 soundId, u32 loadFlags)
{
    nw::snd::internal::WaveSoundNoteInfo note;
    s32 reader[2];
    bool result;
    u32 waveArchiveId;
    void* file = (void*)vcall<s32>(this, 0x10, mSoundArchive->getItemFileId(soundId));
    if ((s32)(loadFlags & 0xA) == 0) {
        if ((s32)(loadFlags & 8) == 0) goto L37;
    } else {
        if (!file) {
            result = false;
            return result;
        }
        if ((s32)(loadFlags & 8) == 0) goto L37;
    }
    note.mAdshrCurve.mAttack = 0;
    note.mWaveIndex = 0;
    note.mAdshrCurve.mDecay = 0;
    result = mSoundArchive->readWaveSoundInfo(soundId, (nw::snd::WaveSoundInfo*)&note);
    if (!result) return result;
    waveArchiveId = note.mWaveArchiveId;
    new (reader) nw::snd::internal::WaveSoundFileReader(file);
    note.mAdshrCurve.mAttack = 0;
    note.mAdshrCurve.mDecay = 0;
    note.mAdshrCurve.mSustain = 0;
    note.mAdshrCurve.mHold = 0;
    note.mAdshrCurve.mRelease = 0;
    result = ((nw::snd::internal::WaveSoundFileReader*)reader)->readNoteInfo(&note, waveArchiveId, 0);
    if (!result) return result;
    result = isWaveArchiveDataLoaded(note.mWaveArchiveId, note.mWaveIndex);
    if (!result) return result;
L37:;
    result = true;
    return result;
}

bool nw::snd::internal::SoundArchiveLoader::isSoundGroupDataLoaded(u32 groupId, u32 loadFlags)
{
    s32 group[3];
    s32 waveSoundInfo[7];
    s32 reader[2];
    s32 waveArchiveId;
    field<s32>(group, 0x0) = -1;
    field<s32>(group, 0x4) = -1;
    field<s32>(group, 0x8) = 0;
    bool result = mSoundArchive->readSoundGroupInfo(groupId, group);
    if (result) {
        s32 soundType = mSoundArchive->getSoundType(field<s32>(group, 0x0));
        if (soundType == 1) {
            s32 soundId = field<s32>(group, 0x0);
            if ((u32)field<s32>(group, 0x4) >= (u32)soundId) {
                do {
                    result = isSequenceSoundDataLoaded(soundId, loadFlags);
                    if (!result) return result;
                    soundId++;
                } while ((u32)soundId <= (u32)field<s32>(group, 0x4));
            }
        } else if (soundType == 3) {
            s32 waveSoundId = field<s32>(group, 0x0);
            if ((u32)field<s32>(group, 0x4) >= (u32)waveSoundId) {
                for (;;) {
                    void* file = (void*)vcall<s32>(this, 0x10, mSoundArchive->getItemFileId(waveSoundId));
                    if ((s32)(loadFlags & 0xA) == 0) {
                        if ((s32)(loadFlags & 8) == 0) goto L5D;
                    } else {
                        if (!file) break;
                        if ((s32)(loadFlags & 8) == 0) goto L5D;
                    }
                    field<u8>(waveSoundInfo, 0x8) = 0;
                    field<s32>(waveSoundInfo, 0x4) = 0;
                    field<u8>(waveSoundInfo, 0x9) = 0;
                    if (!mSoundArchive->readWaveSoundInfo(waveSoundId, (nw::snd::WaveSoundInfo*)waveSoundInfo)) break;
                    waveArchiveId = field<s32>(waveSoundInfo, 0x0);
                    new (reader) nw::snd::internal::WaveSoundFileReader(file);
                    field<u8>(waveSoundInfo, 0xC) = 0;
                    field<u8>(waveSoundInfo, 0xD) = 0;
                    field<u8>(waveSoundInfo, 0xE) = 0;
                    field<u8>(waveSoundInfo, 0xF) = 0;
                    field<u8>(waveSoundInfo, 0x10) = 0;
                    if (!((nw::snd::internal::WaveSoundFileReader*)reader)->readNoteInfo((nw::snd::internal::WaveSoundNoteInfo*)((s32)waveSoundInfo + 4), waveArchiveId, 0) || !isWaveArchiveDataLoaded(field<s32>(waveSoundInfo, 0x4), field<s32>(waveSoundInfo, 0x8))) break;
                L5D:;
                    waveSoundId++;
                    if ((u32)waveSoundId > (u32)field<s32>(group, 0x4)) goto L61;
                }
                return false;
            }
        }
    L61:;
        result = true;
    }
    return result;
}

// waveIndex -1: all waves; only matters for archives whose waves are loaded one by one.
bool nw::snd::internal::SoundArchiveLoader::isWaveArchiveDataLoaded(u32 waveArchiveId, s32 waveIndex)
{
    nw::snd::WaveArchiveInfo info;
    void* file = (void*)vcall<s32>(this, 0x10, mSoundArchive->getItemFileId(waveArchiveId));
    if (file) {
        info.mIsLoadIndividual = false;
        info.mFileId = -1;
        bool result = mSoundArchive->readWaveArchiveInfo(waveArchiveId, &info);
        if (result) {
            if (info.mIsLoadIndividual == 1) {
                nw::snd::internal::WaveArchiveFileReader reader(file, true);
                if (waveIndex == -1) {
                    u32 waveFileCount = reader.getWaveFileCount();
                    for (s32 i = 0; waveFileCount > (u32)i; i++) {
                        s32 index = i;
                        if (!reader.mIsInitialized || !reader.getWaveFile(index)) return false;
                    }
                } else if (!reader.mIsInitialized || !reader.getWaveFile(waveIndex)) {
                    return false;
                }
            }
            result = true;
        }
        return result;
    }
    return false;
}

bool nw::snd::internal::SoundArchiveLoader::isSequenceSoundDataLoaded(u32 soundId, u32 loadFlags)
{
    nw::snd::SequenceSoundInfo info;
    bool result;
    s32 i;
    if ((s32)(loadFlags & 1) == 0) {
        if ((s32)(loadFlags & 0xC) == 0) goto L55;
    } else {
        u32 itemFileId = mSoundArchive->getItemFileId(soundId);
        result = vcall<s32>(this, 0x10, itemFileId);
        if (!result) return result;
        if ((s32)(loadFlags & 0xC) == 0) goto L55;
    }
    info.mStartOffset = 0;
    info.mChannelPriority = 0;
    info.mAllocTrackFlags = 0;
    info.mIsReleasePriorityFix = false;
    info.mBankIds[0] = -1;
    info.mBankIds[1] = -1;
    info.mBankIds[2] = -1;
    info.mBankIds[3] = -1;
    result = mSoundArchive->readSequenceSoundInfo(soundId, &info);
    if (!result) return result;
    i = 0;
    for (;;) {
        u32 bankId = info.mBankIds[i];
        if ((s32)bankId != -1) {
            void* file = (void*)vcall<s32>(this, 0x10, mSoundArchive->getItemFileId(bankId));
            if ((s32)(loadFlags & 0xC) == 0) {
                if ((s32)(loadFlags & 8) == 0) goto L52;
            } else {
                if (!file) break;
                if ((s32)(loadFlags & 8) == 0) goto L52;
            }
            nw::snd::internal::BankFileReader reader(file);
            nw::snd::internal::WaveIdTable* waveIdTable2 = reader.getWaveIdTable();
            if (!waveIdTable2) break;
            for (s32 j = 0; waveIdTable2->mCount > (u32)j; j++) {
                if (waveIdTable2->mCount <= (u32)j) return false;
                nw::snd::internal::WaveId* waveId = &waveIdTable2->mItems[j];
                if (!waveId || !isWaveArchiveDataLoaded(waveId->mWaveArchiveId, waveId->mWaveIndex)) return false;
            }
        }
    L52:;
        i++;
        if ((u32)i >= 4) goto L55;
    }
    return false;
L55:;
    result = true;
    return result;
}

void* nw::snd::internal::SoundArchiveLoader::getFileAddressFromItem(u32 itemId)
{
    nw::snd::SoundInfo info;
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (soundArchive) {
        s32 address = 0;
        if ((s32)(itemId >> 0x18) == 1) {
            soundArchive->readSoundInfo(itemId, &info);
        } else if ((s32)(itemId >> 0x18) == 3) {
            info.mFileId = -1;
            soundArchive->readBankInfo(itemId, &info);
        } else if ((s32)(itemId >> 0x18) == 5) {
            field<u8>(&info, 0x8) = 0;
            info.mFileId = -1;
            mSoundArchive->readWaveArchiveInfo(itemId, (nw::snd::WaveArchiveInfo*)&info);
        } else {
            if ((s32)(itemId >> 0x18) != 6) return NULL;
            info.mFileId = -1;
            info.mPlayerId = 0;
            mSoundArchive->readGroupInfo(itemId, (nw::snd::GroupInfo*)&info);
        }
        u32 fileId = info.mFileId;
        if ((s32)fileId != -1) address = vcall<s32>(this, 0x10, fileId);
        return (void*)address;
    }
    return NULL;
}

// Only an archive that lies in memory as a whole has an address.
void* nw::snd::internal::SoundArchiveLoader::getFileAddressInArchive(u32 fileId)
{
    nw::snd::SoundArchive* soundArchive = mSoundArchive;
    if (!soundArchive) return soundArchive;
    return soundArchive->getFileAddress(fileId);
}
