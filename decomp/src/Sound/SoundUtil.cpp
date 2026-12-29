#include "Sound/SoundUtil.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/Sound/WaveIdTable.hpp"
#include "Library/Sound/WaveSoundNoteInfo.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BankFileReader.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundArchiveLoader.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveInfo.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u16 sLowPassFreqs[24];
extern f32 sSemitonePitchRatios[12];
extern f32 sFinePitchRatios[256];
extern f32 sVolumeRatios[61];
extern f32 data_006C07C4;
extern f32 data_006C07C8;
extern f32 data_006C07CC;
extern u32 sRandomSeed;
extern f32* sPanTables[3];
extern f32* sSurroundOutputPanTables[3];

s32 nw::snd::internal::Util::calcRandom()
{
    s32 newSeed = (s32)(sRandomSeed * 0x19660D) + 0x3C6EF35F;
    sRandomSeed = newSeed;
    return (u32)newSeed >> 16;
}

s32 nw::snd::internal::Util::calcLowPassFreq(f32 scale)
{
    s32 freq;
    if (scale > 1.0f) {
        scale = 1.0f;
    } else if (scale < 0.0f || scale < 0.13561438f) {
        freq = 0x50;
        return freq;
    }
    if (scale < 0.9f) return sLowPassFreqs[toInt((scale - 0.13561438f) * 29.999998f)];
    freq = 0x3E80;
    return freq;
}

f32 nw::snd::internal::Util::calcPanRatio(f32 pan, nw::snd::internal::PanInfo* panInfo)
{
    f32 limit = 1.0f;
    if (pan > limit) {
        pan = limit;
    } else if (pan < -1.0f) {
        pan = -1.0f;
    }
    s32 panTable = field<s32>(!panInfo->mIsFrontBypass && sHardwareManager.mOutputMode == 2 ? (void*)sSurroundOutputPanTables : (void*)sPanTables, panInfo->mCurve * 4);
    f32 ratio = field<f32>(panTable, toInt(0.5f + (pan + limit) * 0.5f * 256.0f) * 4);
    if (panInfo->mIsCenterZero) ratio = ratio / field<f32>(panTable, 0x200);
    if (!panInfo->mIsZeroClamp) {
        limit = 2.0f;
        if (!(ratio > limit)) {
            if (!(ratio < 0.0f)) return ratio;
            return 0.0f;
        }
    } else if (!(ratio > limit)) {
        if (!(ratio < 0.0f)) return ratio;
        return 0.0f;
    }
    ratio = limit;
    return ratio;
}

f32 nw::snd::internal::Util::calcPitchRatio(s32 pitch)
{
    s32 octave = 0;
    s32 v2 = 0xBFF - pitch;
    if (v2 >= 0xC00) {
        s32 v3 = (s32)(((s64)0x2AAAAAAB * v2) >> 32);
        s32 v4 = (v3 >> 9) - (v3 >> 0x1F);
        octave = -v4;
        pitch = pitch + v4 * 0xC00;
    }
    s32 v5 = (s32)(((s64)0x2AAAAAAB * -pitch) >> 32);
    if (-((v5 >> 9) - (v5 >> 0x1F)) > 0) {
        s32 v6 = (s32)(((s64)0x2AAAAAAB * pitch) >> 32);
        s32 v7 = (v6 >> 9) - (v6 >> 0x1F);
        octave += v7;
        pitch = pitch + (v7 - (v7 << 2) << 0xA);
    }
    f32 ratio = 1.0f;
    s32 semitone = (s32)(pitch + ((u32)(pitch >> 0x1F) >> 0x18)) >> 8;
    s32 fraction = pitch + (-semitone << 8);
    if (octave > 0) {
        if ((octave & 1) != 0) ratio = 2.0f;
        s32 upCount = octave >> 1;
        if (upCount != 0) {
            do {
                upCount--;
                ratio = ratio * 2.0f * 2.0f;
            } while (upCount != 0);
        }
        octave -= octave;
    }
    s32 downOctave = -octave;
    if (downOctave > 0) {
        if ((octave & 1) != 0) ratio *= 0.5f;
        s32 downCount = downOctave >> 1;
        if (downCount != 0) {
            do {
                downCount--;
                ratio = ratio * 0.5f * 0.5f;
            } while (downCount != 0);
        }
    }
    if (semitone != 0) ratio = sSemitonePitchRatios[semitone] * ratio;
    if (fraction != 0) ratio = sFinePitchRatios[fraction] * ratio;
    return ratio;
}

// The table has a step for every 0.1 dB from -90.4 to 6 dB; its name is at 0 dB, so quieter volumes are before it.
f32 nw::snd::internal::Util::calcVolumeRatio(f32 decibels)
{
    if (decibels > 6.0f) {
        decibels = 6.0f;
    } else if (decibels < -90.4f) {
        decibels = -90.4f;
    }
    return sVolumeRatios[toInt(decibels * 10.0f)];
}

s32 nw::snd::internal::Util::getByteBySample(s32 sampleCount, s32 format)
{
    s32 byteCount = 0;
    if (format == 0) {
        byteCount = sampleCount;
    } else if (format == 1) {
        byteCount = sampleCount << 1;
    } else if (format == 3) {
        byteCount = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)sampleCount * (u32)0x49249249)) >> 32) >> 2 << 3;
        s32 adpcmFrameCount = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)sampleCount * (u32)0x49249249)) >> 32) >> 2;
        s32 v3 = adpcmFrameCount - (adpcmFrameCount << 3);
        if (sampleCount + (v3 << 1) != 0) byteCount = (s32)(byteCount + ((u32)(sampleCount + (v3 << 1) + 1) >> 1)) + 1;
    }
    return byteCount;
}

f32 nw::snd::internal::Util::calcSurroundPanRatio(f32 surroundPan, nw::snd::internal::PanInfo* panInfo)
{
    if (surroundPan > 2.0f) {
        surroundPan = 2.0f;
    } else if (surroundPan < 0.0f) {
        surroundPan = 0.0f;
    }
    f32 ratio = sPanTables[panInfo->mCurve][toInt(0.5f + surroundPan * 0.5f * 256.0f)];
    if (ratio > 2.0f) {
        ratio = 2.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    return ratio;
}

s32 nw::snd::internal::findBankWaveArchive(nw::snd::internal::LoadItemInfo* outWaveArchive, bool* outIsLoadIndividual, void* bankFile, nw::snd::SoundArchive* soundArchive, nw::snd::internal::SoundArchiveLoader* loader)
{
    nw::snd::WaveArchiveInfo archiveInfo;
    s32 result;
    outWaveArchive->mAddress = NULL;
    outWaveArchive->mItemId = -1;
    *outIsLoadIndividual = false;
    nw::snd::internal::BankFileReader bankReader(bankFile);
    nw::snd::internal::WaveIdTable* waveIdTable_ = bankReader.getWaveIdTable();
    if (waveIdTable_) {
        u32 waveCount = waveIdTable_->mCount;
        if ((s32)waveCount == 0) {
            result = 1;
        } else {
            if ((s32)waveCount == 0 || !waveIdTable_->mItems) return -2;
            void* archiveFile = loader->getFileAddressFromItem(waveIdTable_->mItems[0].mWaveArchiveId);
            if (!archiveFile) {
                result = -1;
            } else {
                archiveInfo.mFileId = -1;
                archiveInfo.mIsLoadIndividual = false;
                soundArchive->readWaveArchiveInfo(waveIdTable_->mItems[0].mWaveArchiveId, &archiveInfo);
                outWaveArchive->mItemId = waveIdTable_->mItems[0].mWaveArchiveId;
                outWaveArchive->mAddress = archiveFile;
                *outIsLoadIndividual = archiveInfo.mIsLoadIndividual;
                if (archiveInfo.mIsLoadIndividual) {
                    nw::snd::internal::WaveArchiveFileReader archiveReader(archiveFile, true);
                    s32 i = 0;
                    if ((s32)waveIdTable_->mCount != 0) {
                        for (;;) {
                            u32 waveIndex = waveIdTable_->mItems[0].mWaveIndex;
                            if (!archiveReader.mIsInitialized || !archiveReader.getWaveFile(waveIndex)) break;
                            i++;
                            if (waveIdTable_->mCount <= (u32)i) goto L41;
                        }
                        return 2;
                    }
                }
            L41:;
                result = 0;
            }
        }
        return result;
    }
    return -2;
}

void* nw::snd::internal::findWaveSoundWaveFile(void* waveSoundFile, s32 waveSoundIndex, nw::snd::SoundArchive* soundArchive, nw::snd::internal::SoundArchiveLoader* loader)
{
    nw::snd::internal::WaveSoundNoteInfo noteInfo;
    nw::snd::WaveArchiveInfo archiveInfo;
    s32 waveSoundReader[2];
    new (waveSoundReader) nw::snd::internal::WaveSoundFileReader(waveSoundFile);
    noteInfo.mAdshrCurve.mAttack = 0;
    noteInfo.mAdshrCurve.mDecay = 0;
    noteInfo.mAdshrCurve.mSustain = 0;
    noteInfo.mAdshrCurve.mHold = 0;
    noteInfo.mAdshrCurve.mRelease = 0;
    ((nw::snd::internal::WaveSoundFileReader*)waveSoundReader)->readNoteInfo(&noteInfo, waveSoundIndex, 0);
    void* waveFile = loader->getFileAddressFromItem(noteInfo.mWaveArchiveId);
    void* archiveFile = waveFile;
    if (archiveFile) {
        archiveInfo.mFileId = -1;
        archiveInfo.mIsLoadIndividual = false;
        soundArchive->readWaveArchiveInfo(noteInfo.mWaveArchiveId, &archiveInfo);
        nw::snd::internal::WaveArchiveFileReader archiveReader(archiveFile, archiveInfo.mIsLoadIndividual);
        waveFile = archiveReader.getWaveFile(noteInfo.mWaveIndex);
    }
    return waveFile;
}

void nw::snd::internal::driver::MultiVoice::setFormat(nw::snd::internal::WaveInfo* format)
{
    mSampleFormat = format->mSampleFormat;
    for (s32 i = 0; mVoiceNum > i; i++) {
        nn::snd::Voice* voice = mVoices[i];
        if (voice) {
            voice->setChannelNum(1);
            s32 sampleFormat = 1;
            switch (mSampleFormat) {
            case 0:
                sampleFormat = 0;
                break;
            case 3:
                sampleFormat = 2;
                break;
            case 1: case 2: default:
                break;
            }
            voice->setSampleFormat(sampleFormat);
            voice->setSampleRate(format->mSampleRate);
            u8 interpolationType = sHardwareManager.mInterpolationType;
            s32 voiceInterpolation = 0;
            if (interpolationType == 0) {
                voiceInterpolation = 2;
            } else if (interpolationType == 1) {
                voiceInterpolation = 1;
            }
            voice->setInterpolationType(voiceInterpolation);
        }
    }
    mIsPaused = false;
    mIsPausing = false;
    mIsStarting = false;
    mIsStarted = false;
}

void nw::snd::internal::driver::MultiVoice::setLowPassFreq(f32 freq)
{
    if (mLowPassFreq != freq) {
        u16 syncFlags = mSyncFlags;
        mLowPassFreq = freq;
        mSyncFlags = syncFlags | 16;
    }
}

void nw::snd::internal::driver::MultiVoice::setPanMode(u8 mode)
{
    if (mPanMode != mode) {
        u16 syncFlags = mSyncFlags;
        mPanMode = mode;
        mSyncFlags = syncFlags | 8;
    }
}

s32 nw::snd::internal::driver::MultiVoice::frameToByte(s32 frame, s32 format)
{
    s32 byteCount = 0;
    if (format == 0) {
        byteCount = frame;
    } else if (format == 1) {
        byteCount = frame << 1;
    } else if (format == 3) {
        s32 adpcmFrameCount = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)frame * (u32)0x49249249)) >> 32) >> 2;
        s32 v3 = adpcmFrameCount - (adpcmFrameCount << 3);
        s32 nibbleCount = (u32)(s32)((join(0x49249249, 0) + (s64)((u64)(u32)frame * (u32)0x49249249)) >> 32) >> 2 << 4;
        if (frame + (v3 << 1) != 0) nibbleCount = nibbleCount + (frame + (v3 << 1)) + 2;
        byteCount = (u32)nibbleCount >> 1;
    }
    return byteCount;
}

void nw::snd::internal::driver::MultiVoice::setMainSend(f32 send)
{
    f32 newMainSend = send + 1.0f;
    f32 mainSend = mMainSend;
    if (newMainSend < 0.0f) newMainSend = 0.0f;
    if (mainSend != newMainSend) {
        u16 syncFlags = mSyncFlags;
        mMainSend = newMainSend;
        mSyncFlags = syncFlags | 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setPanCurve(u8 curve)
{
    if (mPanCurve != curve) {
        u16 syncFlags = mSyncFlags;
        mPanCurve = curve;
        mSyncFlags = syncFlags | 8;
    }
}

void nw::snd::internal::driver::MultiVoice::setPriority(s32 priority)
{
    mPriority = priority;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->changePriority(this);
    if (mPriority == 1) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voice = mVoices[i];
            if (voice) voice->setPriority(1);
        }
    }
}

void nw::snd::internal::driver::MultiVoice::calcMix(s32 channel, nn::snd::MixParam* mix)
{
    nw::snd::internal::PanInfo panInfo;
    f32 rightRatio = 0.0f;
    f32 mainSend = mMainSend;
    f32 mainVolume = rightRatio;
    if (mainSend > 1.0f) {
        mainVolume = 1.0f;
    } else if (!(mainSend < mainVolume)) {
        mainVolume = mainSend;
    }
    f32 fxSendA = mFxSends[0];
    if (fxSendA > 1.0f) {
        fxSendA = 1.0f;
    } else if (!(fxSendA > rightRatio)) {
        fxSendA = rightRatio;
    }
    f32 fxSendB = mFxSends[1];
    if (fxSendB > 1.0f) {
        fxSendB = 1.0f;
    } else if (!(fxSendB > rightRatio)) {
        fxSendB = rightRatio;
    }
    panInfo.mCurve = 0;
    panInfo.mIsCenterZero = false;
    panInfo.mIsZeroClamp = false;
    f32 rearRatio = rightRatio;
    f32 x4 = rightRatio;
    f32 x5 = rightRatio;
    panInfo.mIsFrontBypass = false;
    switch (mPanCurve) {
    case 1:
        break;
    case 2:
        panInfo.mIsCenterZero = true;
        panInfo.mIsZeroClamp = true;
        goto L4A;
    case 3:
        panInfo.mCurve = 1;
        goto L4A;
    case 4:
        panInfo.mCurve = 1;
        break;
    case 5:
        panInfo.mCurve = 1;
        panInfo.mIsCenterZero = true;
        panInfo.mIsZeroClamp = true;
        goto L4A;
    case 6:
        panInfo.mCurve = 2;
        goto L4A;
    case 7:
        panInfo.mCurve = 2;
        break;
    case 8:
        panInfo.mCurve = 2;
        panInfo.mIsCenterZero = true;
        panInfo.mIsZeroClamp = true;
        goto L4A;
    case 0: default:
        goto L4A;
    }
    panInfo.mIsCenterZero = true;
L4A:;
    panInfo.mIsFrontBypass = mIsFrontBypass;
    u8 outputMode = sHardwareManager.mOutputMode;
    if (outputMode == 0) {
        f32 monoRatio = nw::snd::internal::Util::calcPanRatio(data_006C07C4, &panInfo);
        rightRatio = monoRatio;
        x5 = monoRatio;
    } else {
        if (outputMode == 1 || outputMode == 2) {
            s32 voiceNum = mVoiceNum;
            if (voiceNum > 1 && mPanMode == 1) {
                if (channel == 0) {
                    x5 = nw::snd::internal::Util::calcPanRatio(mPan, &panInfo);
                } else if (channel == 1) {
                    x5 = rightRatio;
                    rightRatio = nw::snd::internal::Util::calcPanRatio(data_006C07C4 - mPan, &panInfo);
                }
            } else {
                f32 pan = mPan;
                if (voiceNum == 2) {
                    if (channel == 0) {
                        pan -= 1.0f;
                    } else if (channel == 1) {
                        pan += 1.0f;
                    }
                }
                x5 = nw::snd::internal::Util::calcPanRatio(pan, &panInfo);
                rightRatio = nw::snd::internal::Util::calcPanRatio(data_006C07C4 - pan, &panInfo);
            }
        }
        if (outputMode != 1) {
            if (outputMode != 2) goto LA2;
            x4 = nw::snd::internal::Util::calcSurroundPanRatio(mSurroundPan, &panInfo);
            rearRatio = nw::snd::internal::Util::calcSurroundPanRatio(data_006C07CC - mSurroundPan, &panInfo);
            goto LA2;
        }
    }
    x4 = nw::snd::internal::Util::calcSurroundPanRatio(data_006C07C8, &panInfo);
    rearRatio = nw::snd::internal::Util::calcSurroundPanRatio(data_006C07CC, &panInfo);
LA2:;
    mix->mMainBus[0] = x4 * x5 * mainVolume;
    mix->mAuxBusA[0] = fxSendA * (x4 * x5);
    mix->mMainBus[1] = x4 * rightRatio * mainVolume;
    mix->mAuxBusA[1] = fxSendA * (x4 * rightRatio);
    mix->mAuxBusB[3] = fxSendB * (rearRatio * rightRatio);
    mix->mAuxBusB[0] = fxSendB * (x4 * x5);
    mix->mAuxBusB[1] = fxSendB * (x4 * rightRatio);
    mix->mAuxBusB[2] = fxSendB * (rearRatio * x5);
    mix->mMainBus[2] = rearRatio * x5 * mainVolume;
    mix->mMainBus[3] = rearRatio * rightRatio * mainVolume;
    mix->mAuxBusA[2] = fxSendA * (rearRatio * x5);
    mix->mAuxBusA[3] = fxSendA * (rearRatio * rightRatio);
}
