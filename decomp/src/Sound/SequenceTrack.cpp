#include "Raw.hpp"
#include "Sound/Channel.hpp"
#include "Sound/LfoTarget.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Types.hpp"

void func_0040FAB0();

void nw::snd::internal::driver::SequenceTrack::updateChannelParam()
{
    s32 fxSends[3];
    s32 surroundPan;
    s32 volume;
    s32 volume2;
    s32 sequenceVolume;
    s32 pitchBend;
    s32 pan;
    nw::snd::internal::driver::Channel* isOpen = (nw::snd::internal::driver::Channel*)mIsOpen;
    if (isOpen) {
        isOpen = mChannelList;
        if (isOpen) {
            s16 counter = mVolume.mCounter;
            s16 frames = mVolume.mFrames;
            if (frames <= counter) {
                volume = mVolume.mTarget;
            } else {
                u8 origin = mVolume.mOrigin;
                volume = (u8)((mVolume.mTarget - origin) * counter / frames + origin);
            }
            s16 counter2 = mVolume2.mCounter;
            s16 frames2 = mVolume2.mFrames;
            if (counter2 >= frames2) {
                volume2 = mVolume2.mTarget;
            } else {
                u8 origin2 = mVolume2.mOrigin;
                volume2 = (u8)((mVolume2.mTarget - origin2) * counter2 / frames2 + origin2);
            }
            nw::snd::internal::driver::SequenceSoundPlayer* player = mPlayer;
            s32 volumeProduct = volume * volume2;
            s16 counter3 = player->mSequenceVolume.mCounter;
            s16 frames3 = player->mSequenceVolume.mFrames;
            if (counter3 >= frames3) {
                sequenceVolume = player->mSequenceVolume.mTarget;
            } else {
                u8 origin3 = player->mSequenceVolume.mOrigin;
                sequenceVolume = (u8)((player->mSequenceVolume.mTarget - origin3) * counter3 / frames3 + origin3);
            }
            s16 counter4 = mPitchBend.mCounter;
            s16 frames4 = mPitchBend.mFrames;
            f32 volumeRatio = (f32)(u32)(volumeProduct * sequenceVolume) * 4.881899e-7f;
            f32 userVolume = mExtVolume * player->mVolume * (volumeRatio * volumeRatio);
            if (counter4 >= frames4) {
                pitchBend = mPitchBend.mTarget;
            } else {
                s8 origin4 = mPitchBend.mOrigin;
                pitchBend = (s8)((mPitchBend.mTarget - origin4) * counter4 / frames4 + origin4);
            }
            s16 frames5 = mPan.mFrames;
            f32 userPitchRatio = player->mPitch * mExtPitch;
            s16 counter5 = mPan.mCounter;
            f32 userPitch = (f32)pitchBend * 0.0078125f * (f32)(u32)mBendRange;
            if (counter5 >= frames5) {
                pan = mPan.mTarget;
            } else {
                s8 origin5 = mPan.mOrigin;
                pan = (s8)((mPan.mTarget - origin5) * counter5 / frames5 + origin5);
            }
            f32 panRatio = (f32)pan * 0.015873017f;
            if (panRatio > 1.0f) {
                panRatio = 1.0f;
            } else if (panRatio < -1.0f) {
                panRatio = -1.0f;
            }
            s16 counter6 = mSurroundPan.mCounter;
            s16 frames6 = mSurroundPan.mFrames;
            f32 userPan = mExtPan + player->mPan + panRatio * (mPanRange * player->mPanRange);
            if (counter6 >= frames6) {
                surroundPan = mSurroundPan.mTarget;
            } else {
                s8 origin6 = mSurroundPan.mOrigin;
                surroundPan = (s8)((mSurroundPan.mTarget - origin6) * counter6 / frames6 + origin6);
            }
            f32 surroundPanRatio = (f32)surroundPan * 0.015873017f;
            if (surroundPanRatio > 2.0f) {
                surroundPanRatio = 2.0f;
            } else if (surroundPanRatio < 0.0f) {
                surroundPanRatio = 0.0f;
            }
            s8 biquadFilterType = player->mBiquadFilterType;
            s32 biquadFilterType2 = mBiquadFilterType;
            f32 extSurroundPan = mExtSurroundPan + player->mSurroundPan;
            if (biquadFilterType != -1) biquadFilterType2 = biquadFilterType;
            f32 biquadFilterValue = biquadFilterType != -1 ? player->mBiquadFilterValue : mBiquadFilterValue;
            f32 lowPassFreq = mLowPassFreq + player->mLowPassFreq;
            f32 userSurroundPan = surroundPanRatio + extSurroundPan;
            s32 i = 0;
            f32 userMainSend = (f32)(u32)mMainSend * 0.007874016f - 1.0f + player->mMainSend;
            do {
                f32 fxSend2 = mPlayer->getFxSend((u8)i);
                s32 fxSendSlot = (s32)fxSends + (i << 2);
                isOpen = (nw::snd::internal::driver::Channel*)mFxSends[i];
                i++;
                field<f32>(fxSendSlot, 0x0) = fxSend2 + (f32)(u32)(s32)isOpen * 0.007874016f;
            } while (i < 2);
            nw::snd::internal::driver::Channel* channel = mChannelList;
            while (channel) {
                channel->mUserVolume = userVolume;
                channel->mUserPitch = userPitch;
                channel->mUserPitchRatio = userPitchRatio;
                channel->mUserPan = userPan;
                channel->mUserSurroundPan = userSurroundPan;
                channel->mUserLowPassFreq = lowPassFreq;
                channel->setUserBiquadFilter(biquadFilterType2, biquadFilterValue);
                channel->mUserMainSend = userMainSend;
                channel->mUserFxSends[0] = field<f32>(fxSends, 0x0);
                channel->mUserFxSends[1] = field<f32>(fxSends, 0x4);
                f32 speed = mLfoParams[0].mSpeed;
                f32 delay = flt(mLfoParams[0].mDelay);
                f32 x13 = field<f32>(this, 0xB8);
                channel->mLfos[0].mDepth = mLfoParams[0].mDepth;
                channel->mLfos[0].mSpeed = speed;
                (f32&)channel->mLfos[0].mDelay = delay;
                field<f32>(channel, 0xB8) = x13;
                channel->mLfoTargets[0] = mLfoTargets[0];
                f32 speed2 = mLfoParams[1].mSpeed;
                f32 delay2 = flt(mLfoParams[1].mDelay);
                f32 x14 = field<f32>(this, 0xC8);
                channel->mLfos[1].mDepth = mLfoParams[1].mDepth;
                channel->mLfos[1].mSpeed = speed2;
                (f32&)channel->mLfos[1].mDelay = delay2;
                field<f32>(channel, 0xD8) = x14;
                channel->mLfoTargets[1] = mLfoTargets[1];
                f32 speed3 = mLfoParams[2].mSpeed;
                f32 delay3 = flt(mLfoParams[2].mDelay);
                f32 x15 = field<f32>(this, 0xD8);
                channel->mLfos[2].mDepth = mLfoParams[2].mDepth;
                channel->mLfos[2].mSpeed = speed3;
                (f32&)channel->mLfos[2].mDelay = delay3;
                field<f32>(channel, 0xF8) = x15;
                channel->mLfoTargets[2] = mLfoTargets[2];
                f32 depth = mLfoParams[3].mDepth;
                f32 speed4 = mLfoParams[3].mSpeed;
                u32 delay4 = mLfoParams[3].mDelay;
                field<s32>(channel, 0x118) = field<s32>(this, 0xE8);
                channel->mLfos[3].mDepth = depth;
                channel->mLfos[3].mSpeed = speed4;
                channel->mLfos[3].mDelay = delay4;
                isOpen = (nw::snd::internal::driver::Channel*)mLfoTargets[3];
                channel->mLfoTargets[3] = (LfoTarget)(s32)isOpen;
                channel = channel->mNext;
            }
        }
    }
}

void nw::snd::internal::driver::SequenceTrack::initParam()
{
    mExtVolume = 1.0f;
    mExtPitch = 1.0f;
    mPanRange = 1.0f;
    mCompareFlag = true;
    mIsNoteWait = true;
    mExtPan = 0.0f;
    mExtSurroundPan = 0.0f;
    mBaseAddress = NULL;
    mCurrentAddress = NULL;
    mIsTie = false;
    mIsMonophonic = false;
    mCallStackDepth = 0;
    mWait = 0;
    mIsMuted = false;
    mIsSilent = false;
    mIsNoteFinishWait = false;
    mIsPortamento = false;
    mIsDamper = false;
    mBankIndex = 0;
    s32 i = 0;
    mProgramNo = 0;
    do {
        ((nw::snd::internal::CurveLfo*)&mLfoParams[i])->initializeParam();
        s32 targetSlot = (s32)((u8*)this + i);
        i++;
        field<u8>(targetSlot, 0xEC) = 0;
    } while (i < 4);
    mSweepPitch = 0.0f;
    mVolume.mOrigin = 0x7F;
    mVolume.mTarget = 0x7F;
    mVolume.mFrames = 0;
    mVolume.mCounter = 0;
    mVolume2.mOrigin = 0x7F;
    mVolume2.mTarget = 0x7F;
    mVolume2.mFrames = 0;
    mVolume2.mCounter = 0;
    mPan.mOrigin = 0;
    mPan.mTarget = 0;
    mPan.mFrames = 0;
    mPan.mCounter = 0;
    mSurroundPan.mOrigin = 0;
    mSurroundPan.mTarget = 0;
    mSurroundPan.mFrames = 0;
    mSurroundPan.mCounter = 0;
    mVelocityRange = 0x7F;
    mPitchBend.mOrigin = 0;
    mPitchBend.mTarget = 0;
    mPitchBend.mFrames = 0;
    mPitchBend.mCounter = 0;
    mBendRange = 2;
    mInitPan = 0;
    mTranspose = 0;
    mPriority = 64;
    mPortamentoKey = 0x3C;
    mPortamentoTime = 0;
    mAttack = 0xFF;
    mDecay = 0xFF;
    mSustain = 0xFF;
    mRelease = 0xFF;
    mHold = 0xFF;
    mMainSend = 0x7F;
    mFxSends[0] = 0;
    mFxSends[1] = 0;
    mLowPassFreq = 0.0f;
    mBiquadFilterType = 0;
    mBiquadFilterValue = 0.0f;
    s32 variableIndex = 0;
    do {
        u8* variableSlots = &mFxSends[variableIndex * 2];
        variableIndex += 2;
        field<u16>(variableSlots, 0xC) = -1;
        field<u16>(variableSlots, 0xE) = -1;
    } while (variableIndex < 16);
}

void nw::snd::internal::driver::SequenceTrack::setVolume(f32 volume)
{
    mExtVolume = volume;
}

nw::snd::internal::driver::SequenceTrack::SequenceTrack()
{
    mIsOpen = false;
    mVolume.mOrigin = 0;
    mVolume.mTarget = 0;
    mVolume.mFrames = 0;
    mVolume.mCounter = 0;
    mVolume2.mOrigin = 0;
    mVolume2.mTarget = 0;
    mVolume2.mFrames = 0;
    mVolume2.mCounter = 0;
    mPan.mOrigin = 0;
    mPan.mTarget = 0;
    mPan.mFrames = 0;
    mPan.mCounter = 0;
    mSurroundPan.mOrigin = 0;
    mSurroundPan.mTarget = 0;
    mSurroundPan.mFrames = 0;
    mSurroundPan.mCounter = 0;
    mPitchBend.mOrigin = 0;
    mPitchBend.mTarget = 0;
    mPitchBend.mFrames = 0;
    mPitchBend.mCounter = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mLfoParams, (void*)&func_0040FAB0, 16, 4);
    mPlayer = NULL;
    mChannelList = NULL;
    initParam();
}

nw::snd::internal::driver::SequenceTrack::~SequenceTrack()
{
    updateChannelParam();
    nw::snd::internal::driver::Channel* channel = mChannelList;
    while (channel) {
        if (channel->mIsActive) channel->release();
        channel = channel->mNext;
    }
    nw::snd::internal::driver::Channel* attachedChannel = mChannelList;
    while (attachedChannel) {
        nw::snd::internal::driver::Channel::detachCallback(attachedChannel);
        attachedChannel = attachedChannel->mNext;
    }
    mChannelList = NULL;
    mIsOpen = false;
}
