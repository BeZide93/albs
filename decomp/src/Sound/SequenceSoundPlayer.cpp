#include "Sound/WaveArchiveFileReader.hpp"

#include "Library/Empty.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/Sound/SequenceSoundPlayer_44.hpp"
#include "Library/Sound/SequenceSoundPlayer_50.hpp"
#include "Library/Sound/SequenceTrackSetter.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/Channel.hpp"
#include "Sound/EnvStatus.hpp"
#include "Sound/MmlSequenceTrackAllocator.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/PlayerHeap.hpp"
#include "Sound/SequenceSoundLoader.hpp"
#include "Sound/SequenceSoundLoaderManager.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_0040FA70();
extern nw::snd::internal::driver::SequenceTrackSetter sTrackMuteSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackVolumeSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackPitchSetter;
extern nw::snd::internal::driver::SequenceTrackSetter sTrackPanSetter;
extern s32 sMaxSkipTickPerFrame;

void nw::snd::internal::WaveArchiveFileReader::finalize()
{
    if (mIsInitialized) {
        mFile = NULL;
        mInfoBlock = NULL;
        mLoadTable = NULL;
        mIsInitialized = false;
    }
}

void nw::snd::internal::driver::SequenceTrack::setLowPassFreq(f32 freq)
{
    mLowPassFreq = freq;
}

void nw::snd::internal::driver::SequenceTrack::setSilence(bool isSilent, s32 fadeTime)
{
    s32 volumeNow;
    mIsSilent = isSilent;
    nw::snd::internal::driver::Channel* channel = mChannelList;
    while (channel) {
        u8* silenceVolume = &channel->mSilenceVolumeFrom;
        u16 counter = field<u16>(silenceVolume, 0x4);
        u16 frames = field<u16>(silenceVolume, 0x2);
        if (counter >= frames) {
            volumeNow = silenceVolume[1];
        } else {
            u8 volumeFrom = *silenceVolume;
            volumeNow = (u8)((silenceVolume[1] - volumeFrom) * counter / frames + volumeFrom);
        }
        *silenceVolume = volumeNow;
        silenceVolume[1] = isSilent ? 0 : 0xFF;
        field<u16>(silenceVolume, 0x2) = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)(fadeTime + 4))) >> 32) >> 2;
        field<u16>(silenceVolume, 0x4) = 0;
        channel = channel->mNext;
    }
}

void nw::snd::internal::driver::SequenceTrack::setPanRange(f32 range)
{
    mPanRange = range;
}

void nw::snd::internal::driver::SequenceTrack::setBankIndex(u8 bankIndex)
{
    mBankIndex = bankIndex;
}

void nw::snd::internal::driver::SequenceTrack::setTranspose(s8 transpose)
{
    mTranspose = transpose;
}

s32 nw::snd::internal::driver::SequenceTrack::parseNextTick(bool doesNoteOn)
{
    s32 wait;
    bool isOpen = mIsOpen;
    if (isOpen) {
        s16 counter = mVolume.mCounter;
        if (mVolume.mFrames > counter) mVolume.mCounter = counter + 1;
        s16 counter2 = mVolume2.mCounter;
        if (counter2 < mVolume2.mFrames) mVolume2.mCounter = counter2 + 1;
        s16 counter3 = mPan.mCounter;
        if (counter3 < mPan.mFrames) mPan.mCounter = counter3 + 1;
        s16 counter4 = mSurroundPan.mCounter;
        if (counter4 < mSurroundPan.mFrames) mSurroundPan.mCounter = counter4 + 1;
        s16 counter5 = mPitchBend.mCounter;
        if (counter5 < mPitchBend.mFrames) mPitchBend.mCounter = counter5 + 1;
        if (mIsNoteFinishWait) {
            nw::snd::internal::driver::Channel* channelList = mChannelList;
            if (channelList) goto L47;
            mIsNoteFinishWait = (s32)channelList;
        }
        wait = mWait;
        if (wait > 0) {
            mWait = wait - 1;
            if (wait - 1 > 0) goto L47;
        }
        if (mCurrentAddress) {
            s32 i = 0;
            do {
                if (mWait != 0 || mIsNoteFinishWait) goto L47;
                i++;
                if (i > 0x2710) goto L47;
            } while (parse(doesNoteOn) != 1);
            return -1;
        }
    L47:;
        isOpen = true;
    }
    return isOpen;
}

void nw::snd::internal::driver::SequenceTrack::freeAllChannels()
{
    nw::snd::internal::driver::Channel* channel = mChannelList;
    while (channel) {
        nw::snd::internal::driver::Channel::detachCallback(channel);
        channel = channel->mNext;
    }
    mChannelList = NULL;
}

s16* nw::snd::internal::driver::SequenceTrack::getVariable(s32 index)
{
    return index < 16 ? &mTrackVariables[index] : NULL;
}

void nw::snd::internal::driver::SequenceTrack::setSurroundPan(f32 pan)
{
    mExtSurroundPan = pan;
}

void nw::snd::internal::driver::SequenceTrack::pauseAllChannels(bool isPaused)
{
    nw::snd::internal::driver::Channel* channel = mChannelList;
    while (channel) {
        if (channel->mIsActive) {
            bool isChannelPaused = channel->mIsPaused;
            if (isChannelPaused) isChannelPaused = true;
            if (isChannelPaused != isPaused) {
                channel->mIsPaused = isPaused;
                channel->mVoice->pause(isPaused);
            }
        }
        channel = channel->mNext;
    }
}

void nw::snd::internal::driver::SequenceTrack::setBiquadFilter(s8 type, f32 value)
{
    mBiquadFilterValue = value;
    mBiquadFilterType = type;
}

void nw::snd::internal::driver::SequenceTrack::setTrackVariable(s32 index, s16 value)
{
    mTrackVariables[index] = value;
}

void nw::snd::internal::driver::SequenceTrack::setVelocityRange(u8 range)
{
    mVelocityRange = range;
}

void nw::snd::internal::driver::SequenceTrack::releaseAllChannels(s32 release)
{
    updateChannelParam();
    nw::snd::internal::driver::Channel* channel = mChannelList;
    while (channel) {
        if (channel->mIsActive) {
            if (release >= 0) channel->mEnvelope.setRelease((u8)release);
            channel->release();
        }
        channel = channel->mNext;
    }
}

void nw::snd::internal::driver::SequenceTrack::updateChannelLength()
{
    nw::snd::internal::driver::Channel* sweepChannel = (nw::snd::internal::driver::Channel*)mIsOpen;
    if (sweepChannel) {
        nw::snd::internal::driver::Channel* currentChannel = mChannelList;
        while (currentChannel) {
            s32 length = currentChannel->mLength;
            if (length > 0) currentChannel->mLength = length - 1;
            nw::snd::internal::driver::Channel* channel = currentChannel;
            if (currentChannel->mLength == 0 && channel->mEnvelope.mStatus != cEnvStatus_Release && !mIsDamper) channel->noteOff();
            sweepChannel = (nw::snd::internal::driver::Channel*)currentChannel->mIsAutoSweep;
            if (!sweepChannel) {
                sweepChannel = currentChannel;
                sweepChannel->updateSweep(1);
            }
            currentChannel = currentChannel->mNext;
        }
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer::initialize();
    mIsStarted = false;
    mIsPaused = false;
    mIsReleasePriorityFix = false;
    mIsActive = false;
    mTempoRatio = 1.0f;
    mTickFraction = 0.0f;
    mSkipTickCounter = 0;
    mSkipTimeCounter = 0.0f;
    mPanRange = 1.0f;
    mTickCounter = 0;
    mUserProcCallback = NULL;
    mUserProcCallbackArg = NULL;
    mTempo = 0x78;
    mTimebase = 0x30;
    mSequenceVolume.mOrigin = 0x7F;
    mSequenceVolume.mTarget = 0x7F;
    mSequenceVolume.mFrames = 0;
    mSequenceVolume.mCounter = 0;
    mPriority = 64;
    s32 variableIndex = 0;
    mNoteOnCallback = NULL;
    do {
        s32 variableSlots = (s32)((u8*)this + variableIndex * 2);
        variableIndex += 2;
        field<u16>(variableSlots, 0xD0) = -1;
        field<u16>(variableSlots, 0xD2) = -1;
    } while (variableIndex < 16);
    s32 trackIndex = 0;
    s32 trackCount = trackIndex;
    do {
        trackCount += 2;
        s32 trackSlots = (s32)((u8*)this + trackIndex * 4 + 0x4);
        mTracks[trackIndex] = NULL;
        trackIndex += 2;
        field<s32>(trackSlots, 0x90) = 0;
    } while (trackCount < 16);
    mIsCallbackRegistered = false;
    mIsInitialized = true;
}

void nw::snd::internal::driver::SequenceSoundPlayer::updateTick()
{
    s64 q1;
    s64 q2;
    u16 tempo = mTempo;
    s32 v = mTimebase * tempo;
    f32 ticksPerMs = (f32)(u32)v * mTempoRatio * 0.000016666667f;
    if (ticksPerMs != 0.0f) {
        s32 restTimeLow = 0x4E200000;
        s32 restTimeHigh = 0;
        q1 = func_006920B0(bits(mTickFraction * 268111856.0f / ticksPerMs), tempo);
        s64 tickTimeLow = (s32)q1;
        s32 tickTimeHigh = (s32)(q1 >> 32);
        if ((s32)((join(tickTimeHigh, 0) + join(-1, 0) + join(((u32)tickTimeLow >= (u32)restTimeLow), 0)) >> 32) == 0) {
            for (;;) {
                s32 oldRestTimeLow = restTimeLow;
                restTimeLow -= tickTimeLow;
                restTimeHigh = restTimeHigh - tickTimeHigh - (((u32)oldRestTimeLow >= (u32)tickTimeLow) ^ 1);
                s16 counter = mSequenceVolume.mCounter;
                s32 isAnyTrackOpen = 0;
                s32 trackNo = isAnyTrackOpen;
                if (counter < mSequenceVolume.mFrames) mSequenceVolume.mCounter = counter + 1;
                do {
                    if (trackNo <= 0xF) {
                        s32 trackSlot = (s32)((u8*)this + trackNo * 4);
                        nw::snd::internal::driver::SequenceTrack* track = (nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90);
                        if (track) {
                            track->updateChannelLength();
                            if (track->parseNextTick(true) < 0) {
                                nw::snd::internal::driver::SequenceTrack* finishedTrack = (nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90);
                                if (finishedTrack) {
                                    finishedTrack->close();
                                    nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = mTrackAllocator;
                                    trackAllocator->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90));
                                    field<s32>(trackSlot, 0x90) = 0;
                                }
                            }
                            if (track->mIsOpen) isAnyTrackOpen = 1;
                        }
                    }
                    trackNo++;
                } while (trackNo < 16);
                if (isAnyTrackOpen == 0) break;
                mTickCounter = (s32)mTickCounter + 1;
                u16 tempo2 = mTempo;
                v = mTimebase * tempo2;
                ticksPerMs = (f32)(u32)v * 0.000016666667f * mTempoRatio;
                if (ticksPerMs == 0.0f) return;
                q2 = func_006920B0(bits(268111856.0f / ticksPerMs), tempo2);
                tickTimeLow = (s32)q2;
                tickTimeHigh = (s32)(q2 >> 32);
                if ((s32)((join(tickTimeHigh, 0) + join(~restTimeHigh, 0) + join(((u32)tickTimeLow >= (u32)restTimeLow), 0)) >> 32) != 0) goto L5F;
            }
            finishPlayer();
            mIsFinished = true;
            return;
        }
    L5F:;
        v = bits(flt(__aeabi_ul2f(join(tickTimeLow - restTimeLow, tickTimeHigh - restTimeHigh - (((u32)tickTimeLow >= (u32)restTimeLow) ^ 1)))));
        mTickFraction = flt(v) * ticksPerMs * 3.7297867e-9f;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::requestLoad(nw::snd::internal::driver::SequenceSoundStartInfo* startInfo, nw::snd::internal::driver::SequenceSoundLoadInfo* loadInfo)
{
    s32 sequenceOffset = startInfo->mSequenceOffset;
    s32 startOffsetType = field<s32>(startInfo, 0x4);
    mStartInfo.mStartOffset = startInfo->mStartOffset;
    mStartInfo.mSequenceOffset = sequenceOffset;
    field<s32>(this, 0x16C) = startOffsetType;
    f32 soundDataManager = flt((s32)loadInfo->mSoundDataManager);
    f32 soundPlayer = flt((s32)loadInfo->mSoundPlayer);
    f32 itemId = flt(loadInfo->mSequenceFile.mItemId);
    f32 address = flt((s32)loadInfo->mSequenceFile.mAddress);
    f32 itemId2 = flt(loadInfo->mBankFiles[0].mItemId);
    f32 address2 = flt((s32)loadInfo->mBankFiles[0].mAddress);
    f32 itemId3 = flt(loadInfo->mBankFiles[1].mItemId);
    (f32&)mLoadInfo.mSoundArchive = flt((s32)loadInfo->mSoundArchive);
    (f32&)mLoadInfo.mSoundDataManager = soundDataManager;
    (f32&)mLoadInfo.mSoundPlayer = soundPlayer;
    (f32&)mLoadInfo.mSequenceFile.mItemId = itemId;
    (f32&)mLoadInfo.mSequenceFile.mAddress = address;
    (f32&)mLoadInfo.mBankFiles[0].mItemId = itemId2;
    (f32&)mLoadInfo.mBankFiles[0].mAddress = address2;
    (f32&)mLoadInfo.mBankFiles[1].mItemId = itemId3;
    f32 itemId4 = flt(loadInfo->mBankFiles[2].mItemId);
    f32 address3 = flt((s32)loadInfo->mBankFiles[2].mAddress);
    f32 itemId5 = flt(loadInfo->mBankFiles[3].mItemId);
    f32 address4 = flt((s32)loadInfo->mBankFiles[3].mAddress);
    (f32&)mLoadInfo.mBankFiles[1].mAddress = flt((s32)loadInfo->mBankFiles[1].mAddress);
    (f32&)mLoadInfo.mBankFiles[2].mItemId = itemId4;
    (f32&)mLoadInfo.mBankFiles[2].mAddress = address3;
    (f32&)mLoadInfo.mBankFiles[3].mItemId = itemId5;
    (f32&)mLoadInfo.mBankFiles[3].mAddress = address4;
    mPrepareState = 1;
    nw::snd::internal::driver::SoundThread::getInstance()->registerUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::SequenceSoundPlayer_50&)*this));
    mIsCallbackRegistered = true;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackPan(u32 trackFlags, f32 pan)
{
    setTrackParam(trackFlags, sTrackPanSetter.mFunction, sTrackPanSetter.mThisAdjustment, pan);
}

void nw::snd::internal::driver::SequenceSoundPlayer::stop()
{
    finishPlayer();
}

void nw::snd::internal::driver::SequenceSoundPlayer::finishPlayer()
{
    if (mIsCallbackRegistered) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::SequenceSoundPlayer_50&)*this));
        mIsCallbackRegistered = false;
    }
    nw::snd::internal::driver::SequenceTrack* track = (nw::snd::internal::driver::SequenceTrack*)mIsStarted;
    s32 i = 0;
    if (track) mIsStarted = false;
    do {
        if (i <= 0xF) {
            s32 trackSlot = (s32)((u8*)this + i * 4);
            track = (nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90);
            if (track) {
                track->close();
                nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = mTrackAllocator;
                trackAllocator->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90));
                field<s32>(trackSlot, 0x90) = 0;
            }
        }
        i++;
    } while (i < 16);
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackMute(u32 trackFlags, s32 mute)
{
    u32 restFlags = trackFlags;
    s32 i = 0;
    s32 thisAdjustment = sTrackMuteSetter.mThisAdjustment;
    s32 function = sTrackMuteSetter.mFunction;
    while ((s32)restFlags != 0) {
        if ((s32)(restFlags & 1) != 0 && i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) {
                s32 adjustedTrack = (s32)((u8*)track + (thisAdjustment >> 1));
                if ((thisAdjustment & 1) != 0) track = (nw::snd::internal::driver::SequenceTrack*)field<s32>(adjustedTrack, 0x0);
                ((void (*)(s32, s32, s32))((thisAdjustment & 1) == 0 ? function : field<s32>(track, function)))(adjustedTrack, mute, adjustedTrack);
            }
        }
        i++;
        restFlags >>= 1;
        if (i >= 16) break;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackPitch(u32 trackFlags, f32 pitch)
{
    setTrackParam(trackFlags, sTrackPitchSetter.mFunction, sTrackPitchSetter.mThisAdjustment, pitch);
}

nw::snd::internal::driver::SequenceTrack* nw::snd::internal::driver::SequenceSoundPlayer::getPlayerTrack(s32 trackNo)
{
    return trackNo <= 0xF ? mTracks[trackNo] : NULL;
}

s16* nw::snd::internal::driver::SequenceSoundPlayer::getVariable(s32 index)
{
    return index < 16 ? &mLocalVariables[index] : index < 32 ? (s16*)((index << 1) + (s32)&data_007A3DA4) : NULL;
}

void nw::snd::internal::driver::SequenceSoundPlayer::setTrackVolume(u32 trackFlags, f32 volume)
{
    setTrackParam(trackFlags, sTrackVolumeSetter.mFunction, sTrackVolumeSetter.mThisAdjustment, volume);
}

// Nothing to do for a player of sequences: a derived player could look at the channel.
void nw::snd::internal::driver::SequenceSoundPlayer::channelCallback(nw::snd::internal::driver::Channel* channel)
{

}

void nw::snd::internal::driver::SequenceSoundPlayer::pause(bool isPaused)
{
    mIsPaused = isPaused;
    for (s32 i = 0; i < 16; i++) {
        if (i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* track = mTracks[i];
            if (track) track->pauseAllChannels(isPaused);
        }
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::setup(nw::snd::internal::driver::SequenceSoundSetupArg* arg)
{
    s32 v;
    u32 restFlags;
    s32 trackNo;
    nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator2;
    nw::snd::internal::driver::SequenceTrack* track;
    s32 playerTrackNo;
    s32 v4;
L0_0:;
    s32 trackCount = 0;
    mNoteOnCallback = arg->mNoteOnCallback;
    u32 countFlags = arg->mAllocTracks;
    if ((s32)countFlags == 0) goto LD;
L9:;
    if ((s32)(countFlags & 1) != 0) goto LA_1;
LB:;
    v = countFlags & 1;
    countFlags >>= 1;
    if ((s32)countFlags != 0) goto L9_B0;
    goto LD;
L9_B0:;
    if ((s32)(countFlags & 1) != 0) goto LA_1;
    goto LB;
LA_1:;
    trackCount++;
    goto LB;
LD:;
    nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = arg->mTrackAllocator;
    if (trackCount <= trackAllocator->getAllocatableTrackCount()) goto L18;
    goto L13;
L18:;
    restFlags = arg->mAllocTracks;
    trackNo = 0;
    if ((s32)restFlags == 0) goto L30;
L1C:;
    if ((s32)(restFlags & 1) == 0) goto L2D;
L1E:;
    trackAllocator2 = arg->mTrackAllocator;
    track = trackAllocator2->allocTrack(this);
    playerTrackNo = trackNo;
    if (trackNo > 0xF) goto L2D;
L27:;
    mTracks[playerTrackNo] = track;
    track->mPlayerTrackNo = playerTrackNo;
    track->mIsFrontBypass = mIsFrontBypass;
L2D:;
    v4 = restFlags & 1;
    restFlags >>= 1;
    trackNo++;
    if ((s32)restFlags != 0) goto L1C_2D0;
    goto L30;
L1C_2D0:;
    if ((s32)(restFlags & 1) == 0) goto L2D;
    goto L1E;
L30:;
    mTrackAllocator = arg->mTrackAllocator;
    return;
L13:;
    finalize();
}

void nw::snd::internal::driver::SequenceSoundPlayer::start()
{
    mIsStarted = true;
}

void nw::snd::internal::driver::SequenceSoundPlayer::finalize()
{
    mIsFinished = true;
    finishPlayer();
    if (mIsActive) {
        nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&((nw::snd::internal::driver::SequenceSoundPlayer_44&)*this));
        mIsActive = false;
    }
    for (s32 i = 0; (u32)i < 4; i++) {
        mBankReaders[i].finalize();
        mWaveArchiveReaders[i].finalize();
    }
    if (mIsInitialized) {
        nw::snd::internal::driver::BasicSoundPlayer::finalize();
        mIsInitialized = false;
    }
    nw::snd::internal::driver::SequenceSoundLoader* loader = mLoader;
    if (loader) {
        nw::snd::internal::driver::SequenceSoundLoaderManager* loaderManager = mLoaderManager;
        if (!loader->mFinishedEvent.tryWait()) {
            loaderManager->mUsedList.insert(&loaderManager->mUsedList.mNode, (nw::ut::internal::LinkListNode*)((u8*)loader + 0x80));
        } else {
            nw::snd::internal::PlayerHeap* playerHeap = loader->mPlayerHeap;
            if (playerHeap) loader->mSoundPlayer->freePlayerHeap(playerHeap);
            loaderManager->mFreeList.insert(&loaderManager->mFreeList.mNode, (nw::ut::internal::LinkListNode*)((u8*)loader + 0x80));
        }
        mLoader = NULL;
    }
}

void nw::snd::internal::driver::SequenceSoundPlayer::skipTick()
{
    for (s32 i = 0; i < 16; i++) {
        if (i <= 0xF) {
            nw::snd::internal::driver::SequenceTrack* releasedTrack = mTracks[i];
            if (releasedTrack) {
                releasedTrack->releaseAllChannels(0x7F);
                releasedTrack->freeAllChannels();
            }
        }
    }
    s32 skippedTickNum = 0;
    s32 v5 = skippedTickNum;
    for (;;) {
        s32 skipTickCounter = mSkipTickCounter;
        if (skipTickCounter == 0 && (f32)(u32)(mTimebase * mTempo) * mTempoRatio * 0.000016666667f * mSkipTimeCounter < 1.0f) {
            mSkipTimeCounter = 0.0f;
            break;
        }
        if (skippedTickNum >= sMaxSkipTickPerFrame) break;
        if (skipTickCounter != 0) {
            mSkipTickCounter = skipTickCounter - 1;
        } else {
            mSkipTimeCounter = mSkipTimeCounter - 1.0f / ((f32)(u32)(mTimebase * mTempo) * 0.000016666667f * mTempoRatio);
        }
        s16 counter = mSequenceVolume.mCounter;
        s32 isAnyTrackOpen = 0;
        s32 trackNo = isAnyTrackOpen;
        if (counter < mSequenceVolume.mFrames) mSequenceVolume.mCounter = counter + 1;
        do {
            if (trackNo <= 0xF) {
                s32 trackSlot = (s32)((u8*)this + trackNo * 4);
                nw::snd::internal::driver::SequenceTrack* track = (nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90);
                if (track) {
                    track->updateChannelLength();
                    if (track->parseNextTick(false) < 0) {
                        nw::snd::internal::driver::SequenceTrack* finishedTrack = (nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90);
                        if (finishedTrack) {
                            finishedTrack->close();
                            nw::snd::internal::driver::MmlSequenceTrackAllocator* trackAllocator = mTrackAllocator;
                            trackAllocator->freeTrack((nw::snd::internal::driver::SequenceTrack*)field<s32>(trackSlot, 0x90));
                            field<s32>(trackSlot, 0x90) = v5;
                        }
                    }
                    if (track->mIsOpen) isAnyTrackOpen = 1;
                }
            }
            trackNo++;
        } while (trackNo < 16);
        if (isAnyTrackOpen == 0) {
            finishPlayer();
            mIsFinished = true;
            break;
        }
        skippedTickNum++;
        mTickCounter = (s32)mTickCounter + 1;
    }
}

nw::snd::internal::driver::SequenceSoundPlayer::SequenceSoundPlayer()
{
    field<s32>(this, 0x48) = 0;
    field<s32>(this, 0x4C) = 0;
    mPlayerCallbackLink.mNext = NULL;
    mPlayerCallbackLink.mPrev = NULL;
    mSequenceVolume.mFrames = 0;
    mSequenceVolume.mCounter = 0;
    mSequenceVolume.mOrigin = 0x7F;
    mSequenceVolume.mTarget = 0x7F;
    mIsInitialized = false;
    mIsCallbackRegistered = false;
    mLoaderManager = NULL;
    mLoader = NULL;
    mLoadInfo.mSoundArchive = NULL;
    mLoadInfo.mSoundDataManager = NULL;
    mLoadInfo.mSequenceFile.mItemId = -1;
    mLoadInfo.mSoundPlayer = NULL;
    mLoadInfo.mSequenceFile.mAddress = NULL;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mLoadInfo.mBankFiles, (void*)&func_0040FA70, 8, 4);
    s32 trackIndex = 0;
    s32 trackCount = trackIndex;
    do {
        trackCount += 2;
        s32 trackSlots = (s32)((u8*)this + trackIndex * 4 + 0x4);
        mTracks[trackIndex] = NULL;
        trackIndex += 2;
        field<s32>(trackSlots, 0x90) = 0;
    } while (trackCount < 16);
}

nw::snd::internal::driver::SequenceSoundPlayer::~SequenceSoundPlayer()
{
    finalize();
}

nw::snd::internal::driver::DisposeCallbackManager* nw::snd::internal::driver::DisposeCallbackManager::getInstance()
{
    if ((sDisposeCallbackManagerGuard & 1) == 0 && __cxa_guard_acquire(&sDisposeCallbackManagerGuard) != 0) {
        data_007A87DC = (nw::ut::internal::LinkListNode*)&data_007A87DC;
        sDisposeCallbackManager.mCallbackList.mCount = 0;
        data_007A87E0 = (nw::ut::internal::LinkListNode*)&data_007A87DC;
    }
    return &sDisposeCallbackManager;
}

void nw::snd::internal::driver::DisposeCallbackManager::registerDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback)
{
    ((nw::ut::internal::LinkListImpl*)this)->insert(&mCallbackList.mNode, &callback->mDisposeLink);
}

void nw::snd::internal::driver::DisposeCallbackManager::unregisterDisposeCallback(nw::snd::internal::driver::DisposeCallback* callback)
{
    ((nw::ut::internal::LinkListImpl*)this)->erase(&callback->mDisposeLink);
}

void nw::snd::internal::driver::Channel::updateSweep(s32 count)
{
    s32 sweepLength = mSweepLength;
    s32 sweepCounter = count + mSweepCounter;
    mSweepCounter = sweepCounter;
    if (sweepCounter > sweepLength) sweepCounter = sweepLength;
    mSweepCounter = sweepCounter;
}

void nw::snd::internal::driver::Channel::noteOff()
{
    if (!mIgnoresNoteOff) {
        if (mEnvelope.mStatus != cEnvStatus_Release) {
            nw::snd::internal::driver::MultiVoice* voice = mVoice;
            if (voice && !mIsReleasePriorityFix) voice->setPriority(1);
            mEnvelope.mStatus = cEnvStatus_Release;
        }
        mIsPaused = false;
    }
}

void nw::snd::internal::driver::Channel::release()
{
    if (mEnvelope.mStatus != cEnvStatus_Release) {
        nw::snd::internal::driver::MultiVoice* voice = mVoice;
        if (voice && !mIsReleasePriorityFix) voice->setPriority(1);
        mEnvelope.mStatus = cEnvStatus_Release;
    }
    mIsPaused = false;
}

s32 convertU64ToFloat(s32 low, s32 high)
{
    s32 exponent = 0x4E800000;
    s32 used = 32;
    if (high == 0) {
        high = low;
        used = 0;
        if (high == 0) return low;
    }
    s32 zeros = clz(high);
    used -= zeros;
    u32 top = high << zeros;
    if (used >= 0) top |= lsr(low, used);
    u32 rest = used >= 0 ? lsl(low, 32 - used) : 0;
    s32 result = exponent + (used << 23) + (top >> 8);
    u32 below = top << 25 | (rest != 0);                                    // what is cut off: the nearest one, the even one of two
    if (top >> 7 & 1) {
        result++;
        if (below == 0) result &= ~1;
    }
    return result;
}

s32 convertS64ToFloat(s32 low, s32 high)
{
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v = high & (s32)0x80000000;
    if (v >= 0) {
        v3 = high;
        v2 = (1 != 0);
        v4 = v3;
        v5 = (v | 0x3F800000) + 0xF000000;
        if (v4 == 0) goto L8_1;
    } else {
        s32 v6 = low;
        low = -low;
        high = -high - ((0 >= (u32)v6) ^ 1);
        v3 = high;
        v2 = (0 >= (u32)v6);
        v4 = v3;
        v5 = (v | 0x3F800000) + 0xF000000;
        if (v4 == 0) goto L8_1;
    }
    v3 = 32;
    goto LA;
L8_1:;
    high = low;
    if (high == 0) return low;
LA:;
    s32 v7 = v3 - clz(high);
    s32 v8 = lsl(high, clz(high)) | lsr(low, v7);
    s32 v9 = (u32)v8 >> 7 & 1;
    s32 v10 = lsl(low, 32 - v7) | v8 << 0x19;
    s32 v11 = v5 + (v7 << 0x17) + ((u32)v8 >> 8) + (v9 != 0);
    if (v10 != 0) {
        v9 = 0;
        v10 = 0x4000000;
    }
    if (v9 != 0) v11 &= ~1;
    return v11;
}

s32 _frem(s32 x, s32 y)
{
    const u32 cInfinity = 0xFF000000, cNan = 0x7FC00000, cOne = 0x10000;
    u32 sizeX = x << 1, sizeY = y << 1;
    if (sizeX >= cInfinity || sizeY >= cInfinity) {
        if (sizeX >= cInfinity || sizeY > cInfinity) return cNan;
        return sizeX != 0 && sizeX < 0x1000000 ? 0 : x;                      // what is left of dividing by infinity
    }
    s32 exponentY = (u32)y >> 7 & 0xFF0000, exponentX = (u32)x >> 7 & 0xFF0000;
    if (exponentX == 0 || exponentY == 0) {                                 // a zero, or too small for a normal number
        if (exponentY == 0) return cNan;
        return sizeX == 0 ? x : 0;
    }
    bool isNegative = x < 0, wasNegative = x < 0, wasSubtracted = false;
    u32 rest = 0x80000000 | x << 8, divisor = 0x80000000 | y << 8;
    exponentY -= cOne;
    while (exponentX > exponentY) {
        wasSubtracted = false;
        if (rest >= 0x80000000) {
            wasSubtracted = true;
            if (rest < divisor) {
                rest = divisor - rest;
                isNegative = !isNegative;
            } else {
                rest -= divisor;
            }
        }
        rest <<= 1;
        exponentX -= cOne;
    }
    if (exponentX >> 16 >= exponentY >> 16 && (rest > divisor || (rest == divisor && wasSubtracted))) {
        rest = divisor * 2 - rest;
        isNegative = !isNegative;
    }
    bool isWhole = rest >> 31;
    rest <<= 1;
    if (!isWhole) {
        if (rest == 0) return wasNegative ? 0x80000000 : 0;
        s32 shift = clz(rest) + 1;
        rest = rest << (shift - 1) << 1;
        exponentX -= shift << 16;
    }
    if (exponentX <= 0) return 0;
    return exponentX << 7 | rest >> 9 | isNegative << 31;
}

s64 func_006920B0(s32 a0, s32 a1)
{
    s64 q1;
    s64 q2;
    s32 v = (u32)a0 >> 0x16 & 1;
    s32 v2 = a0 << 8;
    if (a0 >> 0x17 != 0) v2 |= (s32)0x80000000;
    if (a0 >> 0x17 < 0) {
        if ((u32)(a0 << 1) < 0x7F000000) return join(0, 0);
        q1 = convertSpecialToU64(a0);
        u64 v3 = (s32)q1;
        s32 v4 = (s32)(q1 >> 32);
        return join(v3, v4);
    }
    s32 v5 = 0xBE - (a0 >> 0x17);
    if (0xBE >= (u32)(a0 >> 0x17)) return join((u32)v5 >= 32 ? lsr(v2, v5 - 32) : lsl(v2, 32 - v5), lsr(v2, v5));
    q2 = convertSpecialToU64(a0);
    u64 v6 = (s32)q2;
    s32 v7 = (s32)(q2 >> 32);
    return join(v6, v7);
}

u64 convertSpecialToU64(s32 raw)
{
    if ((u32)(raw << 1) > 0xFF000000) return 0;                             // not a number
    return saturateToU64(raw);
}
