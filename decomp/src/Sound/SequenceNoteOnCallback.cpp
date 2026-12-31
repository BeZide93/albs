#include "Sound/WaveInfo.hpp"

#include "Layout/BinaryBlockHeader.hpp"
#include "Library/Sound/AdshrCurve.hpp"
#include "Library/Sound/WaveChannelInfo.hpp"
#include "Library/Sound/WaveId.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Raw.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/Channel.hpp"
#include "Sound/SequenceNoteOnCallback.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveFileReader.hpp"
#include "Sound/WaveSoundPlayer.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

nw::snd::internal::driver::Channel* nw::snd::internal::SequenceNoteOnCallback::noteOn(nw::snd::internal::driver::SequenceSoundPlayer* player, s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info)
{
    nw::snd::internal::driver::Bank bank;
    nw::snd::SoundArchive* soundArchive = mSoundArchivePlayer->mSoundArchive;
    if (!soundArchive || !soundArchive->isAvailable()) return NULL;
    nw::snd::internal::driver::Channel* channel = bank.noteOn(&player->mBankReaders[bankIndex], &player->mWaveArchiveReaders[bankIndex], info);
    nw::snd::internal::driver::SoundThread* instance = nw::snd::internal::driver::SoundThread::getInstance();
    field<s32>(instance, 0x1FC)++;
    return channel;
}

// What a velocity region holds when it has all options.
struct BankRegionParameter
{
    u8 mOriginalKey; // 0
    u8 unk1[0x3];
    u8 mVolume; // 4
    u8 unk5[0x3];
    u8 mPan; // 8
    u8 unk9[0x3];
    f32 mPitch; // C
    bool mIsIgnoreNoteOff; // 10
    u8 mKeyGroup; // 11
    u8 mInterpolationType; // 12
    u8 unk13[0xD];
    nw::snd::internal::AdshrCurve mAdshrCurve; // 20
};

bool nw::snd::internal::BankFileReader::readVelocityRegionInfo(nw::snd::internal::VelocityRegionInfo* info, s32 programNo, s32 key, s32 velocity)
{
    if (!mIsInitialized) return false;
    nw::snd::internal::BankInfoBlock* infoBlock = (nw::snd::internal::BankInfoBlock*)mInfoBlock;
    if (programNo < 0 || programNo >= (s32)infoBlock->getInstrumentTable()->mCount) return false;

    nw::snd::internal::BankInstrument* instrument = infoBlock->getInstrument(programNo);
    if (!instrument) return false;
    nw::snd::internal::BankKeyRegion* keyRegion = instrument->getKeyRegion(key);
    if (!keyRegion) return false;
    nw::snd::internal::BankVelocityRegion* region = keyRegion->getVelocityRegion(velocity);
    if (!region) return false;

    u32 waveIdIndex = region->mWaveIdIndex;
    nw::snd::internal::WaveIdTable* waveIdTable = infoBlock->getWaveIdTable();
    if (waveIdIndex >= waveIdTable->mCount) return false;
    nw::snd::internal::WaveId* waveId = &waveIdTable->mItems[waveIdIndex];
    if (!waveId || waveId->mWaveIndex == 0xFFFFFFFF) return false;
    info->mWaveArchiveId = waveId->mWaveArchiveId;
    info->mWaveIndex = waveId->mWaveIndex;

    const BankRegionParameter* parameter = (const BankRegionParameter*)region->getRegionParameter();
    if (parameter) {
        info->mOriginalKey = parameter->mOriginalKey;
        info->mVolume = parameter->mVolume;
        info->mPan = parameter->mPan;
        info->mPitch = parameter->mPitch;
        info->mIsIgnoreNoteOff = parameter->mIsIgnoreNoteOff;
        info->mKeyGroup = parameter->mKeyGroup;
        info->mInterpolationType = parameter->mInterpolationType;
        info->mAdshrCurve = parameter->mAdshrCurve;
    } else {
        info->mOriginalKey = region->getOriginalKey();
        info->mVolume = region->getVolume();
        info->mPan = region->getPan();
        info->mPitch = region->getPitch();
        info->mIsIgnoreNoteOff = region->isIgnoreNoteOff();
        info->mKeyGroup = region->getKeyGroup();
        info->mInterpolationType = region->getInterpolationType();
        info->mAdshrCurve = *(nw::snd::internal::AdshrCurve*)region->getAdshrCurve();
    }
    return true;
}

bool nw::snd::internal::WaveFileReader::readWaveInfo(nw::snd::internal::WaveInfo* info)
{
    s32 isSucceeded;
    if (mWaveType != 0) {
        isSucceeded = 0;
    } else {
        s32 i = 0;
        s32 sampleFormat = field<u8>(mFile, 0x0);
        if (sampleFormat != 0 && sampleFormat != 1) sampleFormat = 3;
        info->mSampleFormat = sampleFormat;
        info->mChannelCount = field<s32>(mFile, 0x14);
        info->mSampleRate = field<s32>(mFile, 0x4);
        s32 isLoop = field<u8>(mFile, 0x1);
        if (isLoop != 1) isLoop = 0;
        info->mIsLoop = isLoop;
        info->mLoopStartFrame = mFile->mVersion;
        info->mLoopEndFrame = mFile->mFileSize;
        for (;;) {
            nw::ut::BinaryFileHeader* file = mFile;
            if (field<s32>(file, 0x14) <= i) break;
            if (i < 2) {
                nw::snd::internal::WaveChannelInfo* waveChannelInfo = &info->mChannels[i];
                nw::snd::internal::WaveChannelRecord* channelInfo = ((nw::snd::internal::WaveInfoBlock*)file)->getChannelInfo(i);
                if (channelInfo->mAdpcmInfoOffset != 0) {
                    void* adpcmInfo = channelInfo->getAdpcmInfo();
                    memcpy(&waveChannelInfo->mAdpcmParam, adpcmInfo, 0x26);
                    copySixBytes(&waveChannelInfo->mLoopPredictorScale, (u8*)adpcmInfo + 0x26);
                }
                waveChannelInfo->mData = channelInfo->getSampleAddress(mDataAddress);
            }
            i++;
        }
        isSucceeded = 1;
    }
    return isSucceeded;
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::Bank::noteOn(nw::snd::internal::BankFileReader* bankReader, nw::snd::internal::WaveArchiveFileReader* waveArchiveReader, nw::snd::internal::driver::NoteOnInfo* info)
{
    nw::snd::internal::WaveInfo waveInfo;
    nw::snd::internal::VelocityRegionInfo region;
    s32 waveReader[3];
    region.mAdshrCurve.mAttack = 0;
    region.mAdshrCurve.mDecay = 0;
    region.mAdshrCurve.mSustain = 0;
    region.mAdshrCurve.mHold = 0;
    region.mAdshrCurve.mRelease = 0;
    nw::snd::internal::driver::Channel* channel = (nw::snd::internal::driver::Channel*)bankReader->readVelocityRegionInfo(&region, info->mProgramNo, info->mKey, info->mVelocity);
    if (channel) {
        new (waveReader) nw::snd::internal::WaveFileReader(waveArchiveReader->getWaveFile(region.mWaveIndex), 0);
        channel = (nw::snd::internal::driver::Channel*)((nw::snd::internal::WaveFileReader*)waveReader)->readWaveInfo(&waveInfo);
        if (channel) {
            s32 channelCount = waveInfo.mChannelCount;
            if (channelCount > 2) channelCount = 2;
            channel = nw::snd::internal::driver::Channel::alloc(channelCount, info->mPriority, info->mCallback, (nw::snd::internal::driver::WaveSoundPlayer*)info->mCallbackArg);
            nw::snd::internal::driver::Channel* channel2 = channel;
            if (channel2) {
                u8 originalKey = region.mOriginalKey;
                channel2->mKey = info->mKey;
                channel2->mOriginalKey = originalKey;
                s32 velocity = info->mVelocity;
                channel2->mInitVolume = (f32)(region.mVolume * (velocity * velocity)) * 4.881899e-7f;
                channel2->mTune = region.mPitch;
                channel2->mEnvelope.setAttack(region.mAdshrCurve.mAttack);
                channel2->mEnvelope.setHold(region.mAdshrCurve.mHold);
                channel2->mEnvelope.setDecay(region.mAdshrCurve.mDecay);
                channel2->mEnvelope.mSustain = region.mAdshrCurve.mSustain;
                channel2->mEnvelope.setRelease(region.mAdshrCurve.mRelease);
                channel2->mInitPan = (f32)(region.mPan + info->mInitPan - 64) * 0.015873017f;
                channel2->mKeyGroup = region.mKeyGroup;
                channel2->mIgnoresNoteOff = region.mIsIgnoreNoteOff;
                channel2->mInterpolationType = region.mInterpolationType;
                channel2->start(&waveInfo, info->mLength, 0);
                channel = channel2;
            }
        }
    }
    return channel;
}

nw::snd::internal::BankKeyRegion* nw::snd::internal::BankInstrument::getKeyRegion(s32 key)
{
    s32 regionOffset;
    u16 divisionType = mDivisionType;
    s32 division = (s32)((u8*)this + mDivisionOffset);
    s32 region = 0;
    if (divisionType != 0x6000) {
        if (divisionType - 0x6000 == 1) {
            s32 indexCount = field<s32>(division, 0x0);
            s32 i = 0;
            if (indexCount != 0) {
                while (field<u8>(division, i + 0x4) < (u32)key) {
                    i++;
                    if ((u32)i >= (u32)indexCount) goto L26;
                }
                regionOffset = field<s32>(indexCount + 3 & ~3, i * 8 + division + 0x8);
                return (nw::snd::internal::BankKeyRegion*)(regionOffset + division);
            }
        } else {
            if (divisionType - 0x6001 != 1) return (nw::snd::internal::BankKeyRegion*)region;
            u8 lowestKey = field<u8>(division, 0x0);
            if (lowestKey <= (u32)key && (u32)key <= field<u8>(division, 0x1)) {
                regionOffset = field<s32>(division, key * 8 - lowestKey * 8 + 0x8);
                return (nw::snd::internal::BankKeyRegion*)(regionOffset + division);
            }
        }
    L26:;
        region = 0;
        return (nw::snd::internal::BankKeyRegion*)region;
    }
    region = field<s32>(division, 0x4) + division;
    return (nw::snd::internal::BankKeyRegion*)region;
}

nw::snd::internal::BankInstrument* nw::snd::internal::BankInfoBlock::getInstrument(s32 programNo)
{
    s32 instrument;
    s32 table = (s32)((u8*)this + mInstrumentTableOffset);
    s32 entry = table + (programNo << 3);
    u16 entryType = field<u16>(entry, 0x4);
    if (entryType == 0x5900) {
        if ((u32)field<s32>(table, 0x0) > (u32)programNo) {
            instrument = field<s32>(entry, 0x8) + table;
            return (nw::snd::internal::BankInstrument*)instrument;
        }
    } else {
        instrument = entryType - 0x5903;
        if (instrument == 0) return (nw::snd::internal::BankInstrument*)instrument;
    }
    instrument = 0;
    return (nw::snd::internal::BankInstrument*)instrument;
}

nw::snd::internal::WaveIdTable* nw::snd::internal::BankInfoBlock::getWaveIdTable()
{
    return (nw::snd::internal::WaveIdTable*)((u8*)this + mWaveIdTableOffset);
}

nw::snd::internal::InfoTable* nw::snd::internal::BankInfoBlock::getInstrumentTable()
{
    return (nw::snd::internal::InfoTable*)((u8*)this + mInstrumentTableOffset);
}

s32 nw::snd::internal::BankVelocityRegion::getKeyGroup()
{
    u32 optionValue;
    s32 value = mOptions.getValue(&optionValue, 4);
    if (value != 0) value = optionValue << 16 >> 0x18;
    return value;
}

void* nw::snd::internal::BankVelocityRegion::getAdshrCurve()
{
    u32 curveReferenceOffset;
    nw::snd::internal::AdshrCurve* adshrCurve;
    if (!mOptions.getValue(&curveReferenceOffset, 9)) {
        adshrCurve = &sDefaultVelocityRegionAdshrCurve;
    } else {
        s32 reference = (s32)((u8*)this + curveReferenceOffset);
        adshrCurve = (nw::snd::internal::AdshrCurve*)(reference + field<s32>(reference, 0x4));
    }
    return adshrCurve;
}

s32 nw::snd::internal::BankVelocityRegion::getOriginalKey()
{
    u32 optionValue;
    s32 originalKey;
    if (mOptions.getValue(&optionValue, 0)) {
        originalKey = (u8)optionValue;
    } else {
        originalKey = 0x3C;
    }
    return originalKey;
}

bool nw::snd::internal::BankVelocityRegion::isIgnoreNoteOff()
{
    u32 optionValue;
    s32 value = mOptions.getValue(&optionValue, 4);
    s32 hasValue = value;
    if (hasValue != 0) {
        value = (u8)optionValue;
        if (value != 0) value = 1;
    }
    return value;
}

// All the options in one piece, if the region has every one of them.
void* nw::snd::internal::BankVelocityRegion::getRegionParameter()
{
    return (s32)((s32)mOptions.mFlags - 0x200) == 0x1F ? (u8*)this + 0x8 : NULL;
}

s32 nw::snd::internal::BankVelocityRegion::getInterpolationType()
{
    u32 optionValue;
    s32 value = mOptions.getValue(&optionValue, 4);
    if (value != 0) value = optionValue << 8 >> 0x18;
    return value;
}

s32 nw::snd::internal::BankVelocityRegion::getPan()
{
    u32 optionValue;
    s32 pan;
    if (mOptions.getValue(&optionValue, 2)) {
        pan = (u8)optionValue;
    } else {
        pan = 64;
    }
    return pan;
}

f32 nw::snd::internal::BankVelocityRegion::getPitch()
{
    s32 hasPitch = 0;
    u32 flags = mOptions.mFlags;
    s32 storedCount = hasPitch;
    s32 optionIndex = hasPitch;
    s32 i = 4;
    do {
        if ((s32)(flags & lsl(1, optionIndex)) != 0) {
            storedCount++;
            if (optionIndex == 3) hasPitch = 1;
        }
        i--;
        optionIndex++;
    } while (i != 0);
    if (hasPitch == 0 || storedCount == 0) return 1.0f;
    return field<f32>(this, storedCount * 4 + 0x4);
}

s32 nw::snd::internal::BankVelocityRegion::getVolume()
{
    u32 optionValue;
    s32 volume;
    if (mOptions.getValue(&optionValue, 1)) {
        volume = (u8)optionValue;
    } else {
        volume = 0x7F;
    }
    return volume;
}

nw::snd::internal::BankVelocityRegion* nw::snd::internal::BankKeyRegion::getVelocityRegion(s32 velocity)
{
    s32 regionOffset;
    u16 divisionType = mDivisionType;
    s32 division = (s32)((u8*)this + mDivisionOffset);
    s32 region = 0;
    if (divisionType != 0x6000) {
        if (divisionType - 0x6000 == 1) {
            s32 indexCount = field<s32>(division, 0x0);
            s32 i = 0;
            if (indexCount != 0) {
                while (field<u8>(division, i + 0x4) < (u32)velocity) {
                    i++;
                    if ((u32)i >= (u32)indexCount) goto L26;
                }
                regionOffset = field<s32>(indexCount + 3 & ~3, i * 8 + division + 0x8);
                return (nw::snd::internal::BankVelocityRegion*)(regionOffset + division);
            }
        } else {
            if (divisionType - 0x6001 != 1) return (nw::snd::internal::BankVelocityRegion*)region;
            u8 lowestVelocity = field<u8>(division, 0x0);
            if (lowestVelocity <= (u32)velocity && (u32)velocity <= field<u8>(division, 0x1)) {
                regionOffset = field<s32>(division, velocity * 8 - lowestVelocity * 8 + 0x8);
                return (nw::snd::internal::BankVelocityRegion*)(regionOffset + division);
            }
        }
    L26:;
        region = 0;
        return (nw::snd::internal::BankVelocityRegion*)region;
    }
    region = field<s32>(division, 0x4) + division;
    return (nw::snd::internal::BankVelocityRegion*)region;
}

void* nw::snd::internal::WaveChannelRecord::getAdpcmInfo()
{
    return (u8*)this + mAdpcmInfoOffset;
}

void* nw::snd::internal::WaveChannelRecord::getSampleAddress(void* dataBlock)
{
    return (u8*)dataBlock + mSamplesOffset;
}

nw::snd::internal::WaveChannelRecord* nw::snd::internal::WaveInfoBlock::getChannelInfo(s32 index)
{
    return (u32)mChannelCount > (u32)index ? (nw::snd::internal::WaveChannelRecord*)((u8*)this + field<s32>(this, index * 8 + 0x1C) + 0x14) : NULL;
}
