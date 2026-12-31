#include "Sound/WaveSoundLoadInfo.hpp"

#include "Actor/Enemy/EnemyBase.hpp"
#include "Library/Sound/AdshrCurve.hpp"
#include "Library/Sound/WaveSoundPlayer_44.hpp"
#include "Library/Sound/WaveSoundPlayer_50.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Message/FlowFileEntryCreate.hpp"
#include "Raw.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/Channel.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveFileReader.hpp"
#include "Sound/WaveInfo.hpp"
#include "Sound/WaveSoundFileWaveIds.hpp"
#include "Sound/WaveSoundLoader.hpp"
#include "Sound/WaveSoundLoaderManager.hpp"
#include "Sound/WaveSoundPlayer.hpp"
#include "Sound/WaveSoundPlayerUpdate.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::WaveSoundPlayer::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer::initialize();
    mIsReleasePriorityFix = false;
    mPanRange = 1.0f;
    mPriority = 64;
    mWaveSoundFile = NULL;
    mWaveFile = NULL;
    mStartInfo.mIndex = -1;
    mParam.mPitch = 1.0f;
    mParam.mPan = 64;
    mParam.mSurroundPan = 0;
    mParam.mFxSends[0] = 0;
    mParam.mFxSends[1] = 0;
    mParam.mMainSend = 0x7F;
    ((nw::snd::internal::CurveLfo*)&mLfoParam)->initializeParam();
    mIsChannelStarted = false;
    mChannel = NULL;
    mWaveType = -1;
    mPrepareState = 0;
    mIsCallbackRegistered = false;
    mIsInitialized = true;
}

void nw::snd::internal::driver::WaveSoundPlayer::requestLoad(nw::snd::internal::driver::WaveSoundStartInfo* startInfo, nw::snd::internal::driver::WaveSoundLoadInfo* loadInfo)
{
    mStartInfo.mIndex = startInfo->mIndex;
    mStartInfo.mStartOffsetType = startInfo->mStartOffsetType;
    mStartInfo.mStartOffset = startInfo->mStartOffset;
    f32 soundDataManager = flt((s32)loadInfo->mSoundDataManager);
    f32 soundPlayer = flt((s32)loadInfo->mSoundPlayer);
    f32 itemId = flt(loadInfo->mWaveSoundFile.mItemId);
    f32 address = flt((s32)loadInfo->mWaveSoundFile.mAddress);
    f32 index = flt(loadInfo->mIndex);
    (f32&)mLoadInfo.mSoundArchive = flt((s32)loadInfo->mSoundArchive);
    (f32&)mLoadInfo.mSoundDataManager = soundDataManager;
    (f32&)mLoadInfo.mSoundPlayer = soundPlayer;
    (f32&)mLoadInfo.mWaveSoundFile.mItemId = itemId;
    (f32&)mLoadInfo.mWaveSoundFile.mAddress = address;
    (f32&)mLoadInfo.mIndex = index;
    mPrepareState = 1;
    nw::snd::internal::driver::SoundThread::getInstance()->registerUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
    mIsCallbackRegistered = true;
}

bool nw::snd::internal::driver::WaveSoundPlayer::startChannel()
{
    s32 waveSoundReader[2];
    nw::snd::internal::WaveInfo waveInfo;
    s32 waveReader[3];
    s32 priority = mPriority + 64;
    new (waveReader) nw::snd::internal::WaveFileReader(mWaveFile, mWaveType);
    bool isOk = ((nw::snd::internal::WaveFileReader*)waveReader)->readWaveInfo(&waveInfo);
    if (isOk) {
        u8 startOffsetType = mStartInfo.mStartOffsetType;
        s32 startOffset = 0;
        if (startOffsetType == 0) {
            startOffset = mStartInfo.mStartOffset;
        } else if (startOffsetType == 1) {
            s32 startOffset2 = mStartInfo.mStartOffset;
            s32 sampleRate = waveInfo.mSampleRate;
            startOffset = (s32)(join((s32)((s64)startOffset2 * sampleRate), (s32)(((s64)startOffset2 * sampleRate) >> 32)) / join(0x3E8, 0));
        }
        if ((u32)waveInfo.mLoopEndFrame >= (u32)startOffset) {
            s32 channelCount = waveInfo.mChannelCount;
            if (channelCount > 2) channelCount = 2;
            nw::snd::internal::driver::Channel* channel = nw::snd::internal::driver::Channel::alloc(channelCount, priority, (s32)&nw::snd::internal::driver::WaveSoundPlayer::channelCallback, this);
            if (channel) {
                new (waveSoundReader) nw::snd::internal::WaveSoundFileReader(mWaveSoundFile);
                isOk = ((nw::snd::internal::WaveSoundFileReader*)waveSoundReader)->readPlayParam(&mParam, mStartInfo.mIndex);
                if (!isOk) return isOk;
                channel->mEnvelope.setAttack(mParam.mAdshrCurve.mAttack);
                channel->mEnvelope.setHold(mParam.mAdshrCurve.mHold);
                channel->mEnvelope.setDecay(mParam.mAdshrCurve.mDecay);
                channel->mEnvelope.mSustain = mParam.mAdshrCurve.mSustain;
                channel->mEnvelope.setRelease(mParam.mAdshrCurve.mRelease);
                channel->mIsReleasePriorityFix = mIsReleasePriorityFix;
                channel->mVoice->setFrontBypass(mIsFrontBypass);
                channel->start(&waveInfo, -1, startOffset);
                isOk = true;
                mChannel = channel;
                mIsChannelStarted = isOk;
                return isOk;
            }
        }
        return false;
    }
    return isOk;
}

void nw::snd::internal::driver::WaveSoundPlayer::updateChannel()
{
    s32 fxSendBytes[2];
    s32 userFxSends[3];
    if (mChannel) {
        u8 pan = mParam.mPan;
        f32 volume = mVolume;
        f32 pitch = mParam.mPitch * mPitch;
        u8 surroundPan = mParam.mSurroundPan;
        f32 x2 = mPan + mPanRange * (pan > 1 ? 0.0f + (f32)(pan - 64) * 0.015873017f : 0.0f + (f32)(pan - 0x3F) * 0.015873017f);
        f32 playerSurroundPan = mSurroundPan;
        s8 biquadFilterType = mBiquadFilterType;
        s32 lowPassOffset = mParam.mLowPassFreq - 64;
        s32 biquadFilterType2 = mParam.mBiquadFilterType;
        f32 lowPassFreq = mLowPassFreq;
        if (biquadFilterType != -1) biquadFilterType2 = biquadFilterType;
        s32 i = 0;
        u8 mainSendByte = mParam.mMainSend;
        f32 biquadFilterValue = (f32)(u32)mParam.mBiquadFilterValue * 0.007874016f;
        f32 mainSend = mMainSend;
        u8 firstFxSend = mParam.mFxSends[0];
        if (biquadFilterType != -1) biquadFilterValue = mBiquadFilterValue;
        field<u8>(fxSendBytes, 0x0) = firstFxSend;
        field<u8>(fxSendBytes, 0x1) = mParam.mFxSends[1];
        do {
            s32 fxSendSlot = (s32)userFxSends + (i << 2);
            field<f32>(fxSendSlot, 0x0) = 0.0f;
            field<f32>(fxSendSlot, 0x0) = 0.0f + (f32)(u32)field<u8>(fxSendBytes, i) * 0.007874016f;
            f32 fxSend2 = getFxSend((u8)i);
            i++;
            field<f32>(fxSendSlot, 0x0) = fxSend2 + field<f32>(fxSendSlot, 0x0);
        } while (i < 2);
        mChannel->mPanMode = mPanMode;
        mChannel->mPanCurve = mPanCurve;
        mChannel->mUserVolume = volume;
        mChannel->mUserPitchRatio = pitch;
        mChannel->mUserPan = x2;
        mChannel->mUserLowPassFreq = lowPassFreq + (f32)lowPassOffset * 0.015625f;
        mChannel->setUserBiquadFilter(biquadFilterType2, biquadFilterValue);
        mChannel->mUserMainSend = mainSend + ((f32)(u32)mainSendByte * 0.007874016f - 1.0f);
        mChannel->mUserFxSends[0] = field<f32>(userFxSends, 0x0);
        mChannel->mUserFxSends[1] = field<f32>(userFxSends, 0x4);
        mChannel->mUserSurroundPan = playerSurroundPan + (surroundPan > 0x3F ? 0.0f + (f32)(u32)(surroundPan + 1) * 0.015625f : 0.0f + (f32)(u32)surroundPan * 0.015873017f);
        nw::snd::internal::driver::Channel* channel = mChannel;
        f32 depth = mLfoParam.mDepth;
        f32 speed = mLfoParam.mSpeed;
        copy<2>(&channel->mLfos[0].mDelay, &mLfoParam.mDelay);
        channel->mLfos[0].mDepth = depth;
        channel->mLfos[0].mSpeed = speed;
    }
}

void nw::snd::internal::driver::WaveSoundPlayer::channelCallback(nw::snd::internal::driver::Channel* dropChannel, s32 status, nw::snd::internal::driver::WaveSoundPlayer* player)
{
    if (status == 2) nw::snd::internal::driver::Channel::detachCallback(dropChannel);
    player->mChannel = NULL;
}

void nw::snd::internal::driver::WaveSoundPlayer::stop()
{
    bool isCallbackRegistered = mIsCallbackRegistered;
    mIsFinished = true;
    if (isCallbackRegistered) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
        mIsCallbackRegistered = false;
    }
    if (mIsStarted) mIsStarted = false;
}

void nw::snd::internal::driver::WaveSoundPlayer::pause(bool isPaused)
{
    mIsPaused = isPaused;
    nw::snd::internal::driver::Channel* channel = mChannel;
    if (channel && channel->mIsActive) {
        bool isChannelPaused = channel->mIsPaused;
        if (isChannelPaused) isChannelPaused = true;
        if (isChannelPaused != isPaused) {
            channel->mIsPaused = isPaused;
            channel->mVoice->pause(isPaused);
        }
    }
}

void nw::snd::internal::driver::WaveSoundPlayer::start()
{
    mIsStarted = true;
}

void nw::snd::internal::driver::WaveSoundPlayer::finalize()
{
    bool isCallbackRegistered = mIsCallbackRegistered;
    mIsFinished = true;
    if (isCallbackRegistered) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_50&)*this));
        mIsCallbackRegistered = false;
    }
    if (mIsStarted) mIsStarted = false;
    if (mIsActive) {
        nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&((nw::snd::internal::driver::WaveSoundPlayer_44&)*this));
        nw::snd::internal::driver::Channel* channel = mChannel;
        if (channel) {
            if (channel->mIsActive) {
                updateChannel();
                mChannel->release();
                if (!mChannel) goto L27;
            }
            nw::snd::internal::driver::Channel::detachCallback(mChannel);
            mChannel = NULL;
        }
    L27:;
        mIsActive = false;
    }
    if (mIsInitialized) {
        nw::snd::internal::driver::BasicSoundPlayer::finalize();
        mIsInitialized = false;
    }
    nw::snd::internal::driver::WaveSoundLoader* loader = mLoader;
    if (loader) {
        nw::snd::internal::driver::WaveSoundLoaderManager* loaderManager = mLoaderManager;
        if (!loader->mFinishedEvent.tryWait()) {
            loaderManager->mUsedList.insert(&loaderManager->mUsedList.mNode, (nw::ut::internal::LinkListNode*)((u8*)loader + 0x44));
        } else {
            nw::snd::internal::PlayerHeap* playerHeap = loader->mPlayerHeap;
            if (playerHeap) loader->mSoundPlayer->freePlayerHeap(playerHeap);
            loaderManager->mFreeList.insert(&loaderManager->mFreeList.mNode, (nw::ut::internal::LinkListNode*)((u8*)loader + 0x44));
        }
        mLoader = NULL;
    }
}

nw::snd::internal::driver::WaveSoundPlayer::WaveSoundPlayer()
{
    field<s32>(this, 0x48) = 0;
    field<s32>(this, 0x4C) = 0;
    mPlayerCallbackLink.mNext = NULL;
    mPlayerCallbackLink.mPrev = NULL;
    ((nw::snd::internal::CurveLfo*)&mLfoParam)->initializeParam();
    mParam.mAdshrCurve.mAttack = 0;
    mParam.mAdshrCurve.mDecay = 0;
    mParam.mAdshrCurve.mSustain = 0;
    mParam.mAdshrCurve.mHold = 0;
    mParam.mAdshrCurve.mRelease = 0;
    mIsInitialized = false;
    mIsCallbackRegistered = false;
    mLoaderManager = NULL;
    mLoader = NULL;
    mLoadInfo.mSoundArchive = NULL;
    mLoadInfo.mSoundDataManager = NULL;
    mLoadInfo.mSoundPlayer = NULL;
    mLoadInfo.mWaveSoundFile.mItemId = -1;
    mLoadInfo.mWaveSoundFile.mAddress = NULL;
    mLoadInfo.mIndex = 0;
}

nw::snd::internal::driver::WaveSoundPlayer::~WaveSoundPlayer()
{
    finalize();
}

nw::snd::internal::WaveSoundDataRecord* nw::snd::internal::WaveSoundFileInfoBlock::getWaveSoundData(s32 index)
{
    s32 record;
    s32 table = (s32)((u8*)this + mWaveSoundTableOffset);
    if ((u32)field<s32>(table, 0x0) > (u32)index) {
        s32 entry = table + (index << 3);
        if (field<u16>(entry, 0x4) == 0x4900) {
            record = table + field<s32>(entry, 0x8);
            return (nw::snd::internal::WaveSoundDataRecord*)record;
        }
    }
    record = 0;
    return (nw::snd::internal::WaveSoundDataRecord*)record;
}

nw::snd::internal::WaveSoundParamRecord* nw::snd::internal::WaveSoundDataRecord::getParam()
{
    return (nw::snd::internal::WaveSoundParamRecord*)((u8*)this + mParamOffset);
}

u8 nw::snd::internal::WaveSoundParamRecord::getLowPassFreq()
{
    u32 value;
    s32 lowPassFreq;
    if (((nw::snd::internal::BitFlag*)this)->getValue(&value, 2)) {
        lowPassFreq = (u8)value;
    } else {
        lowPassFreq = 64;
    }
    return lowPassFreq;
}

void nw::snd::internal::WaveSoundParamRecord::getSends(u8* mainSend, u8* fxSends, s32 count)
{
    u32 value;
    u8* p;
    s32 v4;
    s32 i;
    u8 v6;
    s32 v7;
    value = count;
    if (!((nw::snd::internal::BitFlag*)this)->getValue(&value, 8)) {
        i = 0x7F;
        *mainSend = i;
        if (count != 0) {
            i = (s32)&fxSends[-1];
            if ((count & 1) != 0) {
                field<u8>(i, 0x1) = 0;
                i++;
            }
            s32 v = (u32)count >> 1;
            if (v != 0) {
                do {
                    field<u8>(i, 0x1) = 0;
                    v--;
                    field<u8>(i, 0x2) = 0;
                    i += 2;
                } while (v != 0);
            }
        }
    } else {
        s32 sendRecord = (s32)((u8*)this + value);
        *mainSend = field<u8>(sendRecord, 0x0);
        s32 fxSendNum = field<u8>(sendRecord, 0x1);
        if ((u32)fxSendNum > 2) {
            fxSendNum = 2;
        } else if (fxSendNum - 1 <= 0) {
            goto L35;
        }
        p = &fxSends[-1];
        v4 = sendRecord + 1;
        if ((fxSendNum & 1) == 0) {
            u8 v5 = field<u8>(v4, 0x1);
            v4++;
            p[1] = v5;
            p = &p[1];
        }
        v6 = field<u8>(v4, 0x1);
        v7 = fxSendNum - 1 >> 1;
        if (v7 != 0) {
            do {
                u8 v8 = field<u8>(v4, 0x2);
                v4 += 2;
                p[1] = v6;
                v6 = field<u8>(v4, 0x1);
                v7--;
                p[2] = v8;
                p = &p[2];
            } while (v7 != 0);
        }
    L35:;
        i = fxSendNum - 1;
        if (fxSendNum - 1 >= 0) fxSends[i] = field<u8>(sendRecord, i + 0x2);
    }
}

nw::snd::internal::AdshrCurve* nw::snd::internal::WaveSoundParamRecord::getAdshrCurve()
{
    u32 value;
    nw::snd::internal::AdshrCurve* adshrCurve;
    if (!((nw::snd::internal::BitFlag*)this)->getValue(&value, 9)) {
        adshrCurve = &sDefaultAdshrCurve;
    } else {
        s32 reference = (s32)((u8*)this + value);
        adshrCurve = (nw::snd::internal::AdshrCurve*)(reference + field<s32>(reference, 0x4));
    }
    return adshrCurve;
}

u8 nw::snd::internal::WaveSoundParamRecord::getBiquadFilterType()
{
    u32 filterBits;
    s32 value = ((nw::snd::internal::BitFlag*)this)->getValue(&filterBits, 2);
    if (value != 0) value = filterBits << 16 >> 0x18;
    return value;
}

u8 nw::snd::internal::WaveSoundParamRecord::getBiquadFilterValue()
{
    u32 filterBits;
    s32 value = ((nw::snd::internal::BitFlag*)this)->getValue(&filterBits, 2);
    if (value != 0) value = filterBits << 8 >> 0x18;
    return value;
}

s8 nw::snd::internal::WaveSoundParamRecord::getSurroundPan()
{
    u32 panBits;
    s32 value = ((nw::snd::internal::BitFlag*)this)->getValue(&panBits, 0);
    if (value != 0) value = (s8)((s32)panBits >> 8);
    return value;
}

u8 nw::snd::internal::WaveSoundParamRecord::getPan()
{
    u32 panBits;
    s32 pan;
    if (((nw::snd::internal::BitFlag*)this)->getValue(&panBits, 0)) {
        pan = (u8)panBits;
    } else {
        pan = 64;
    }
    return pan;
}

f32 nw::snd::internal::WaveSoundParamRecord::getPitch()
{
    s32 hasPitch = 0;
    u32 flags = mOptions.mFlags;
    s32 wordIndex = hasPitch;
    s32 bit = hasPitch;
    s32 i = 2;
    do {
        if ((s32)(flags & lsl(1, bit)) != 0) {
            wordIndex++;
            if (bit == 1) hasPitch = 1;
        }
        i--;
        bit++;
    } while (i != 0);
    if (hasPitch == 0 || wordIndex == 0) return 1.0f;
    return field<f32>(this, wordIndex * 4);
}

bool nw::snd::internal::WaveSoundFileReader::readPlayParam(nw::snd::internal::WaveSoundPlayParam* outParam, s32 index)
{
    s32 biquadFilterValue;
    nw::snd::internal::WaveSoundParamRecord* param = (((nw::snd::internal::WaveSoundFileInfoBlock*)mInfoBlock)->getWaveSoundData(index))->getParam();
    outParam->mPitch = param->getPitch();
    outParam->mPan = param->getPan();
    outParam->mSurroundPan = param->getSurroundPan();
    param->getSends(&outParam->mMainSend, &outParam->mFxSends[0], 2);
    ((FlowFileEntry*)&outParam->mAdshrCurve)->copyFrom((S_004FC5F8*)param->getAdshrCurve());
    if ((u32)field<s32>(mFile, 0x8) < 0x1000100) {
        biquadFilterValue = 0;
        outParam->mLowPassFreq = 64;
        outParam->mBiquadFilterType = biquadFilterValue;
    } else {
        outParam->mLowPassFreq = param->getLowPassFreq();
        outParam->mBiquadFilterType = param->getBiquadFilterType();
        biquadFilterValue = param->getBiquadFilterValue();
    }
    outParam->mBiquadFilterValue = biquadFilterValue;
    return true;
}

f32 nw::snd::internal::driver::BasicSoundPlayer::getFxSend(s32 bus)
{
    return mFxSend[bus];
}
