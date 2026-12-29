#include "Sound/BasicSoundParts.hpp"

#include "Library/LinkListConstructors.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Library/Sound/ExternalSoundPlayer.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

extern u32 sNextSoundInstanceId;

void nw::snd::internal::BasicSound::initialize()
{
    u32 sNextSoundInstanceId2 = sNextSoundInstanceId;
    mInstanceId = sNextSoundInstanceId2;
    sNextSoundInstanceId = (s32)sNextSoundInstanceId2 + 1;
    mPlayerHeap = NULL;
    mGeneralHandle = NULL;
    mTempGeneralHandle = NULL;
    mSoundPlayer = NULL;
    mSoundActor = NULL;
    mExternalSoundPlayer = NULL;
    mSoundId = -1;
    mAmbientInfo.mParamUpdateCallback = NULL;
    mAmbientInfo.mArgUpdateCallback = NULL;
    mAmbientInfo.mArgAllocatorCallback = NULL;
    mAmbientInfo.mArg = NULL;
    mAmbientInfo.mArgSize = 0;
    mPlayerState = 0;
    mPauseState = 0;
    mMuteState = 0;
    mUnpauseFlag = false;
    mStartFlag = false;
    mStartedFlag = false;
    mAutoStopFlag = false;
    mFadeOutFlag = false;
    mPlayerAvailableFlag = false;
    mAutoStopCounter = 0;
    mUpdateCounter = 0;
    mPlayingCounter = 0;
    mFadeVolume.mOrigin = 1.0f;
    mFadeVolume.mTarget = 1.0f;
    mFadeVolume.mFrames = 0;
    mFadeVolume.mCounter = 0;
    mPauseFadeVolume.mOrigin = 1.0f;
    mPauseFadeVolume.mTarget = 1.0f;
    mPauseFadeVolume.mFrames = 0;
    mPauseFadeVolume.mCounter = 0;
    mMuteFadeVolume.mOrigin = 1.0f;
    mMuteFadeVolume.mTarget = 1.0f;
    mMuteFadeVolume.mFrames = 0;
    mMuteFadeVolume.mCounter = 0;
    mInitialVolume = 1.0f;
    mExtPitch = 1.0f;
    mExtPan = 0.0f;
    mExtMoveVolume.mOrigin = 1.0f;
    mExtMoveVolume.mTarget = 1.0f;
    mExtMoveVolume.mFrames = 0;
    mExtMoveVolume.mCounter = 0;
    mLowPassFilterFrequency = 0.0f;
    mBiquadFilterType = -1;
    mBiquadFilterValue = 0.0f;
    mExtSurroundPan = 0.0f;
    mMainSend = 0.0f;
    mFxSend[0] = 0.0f;
    mFxSend[1] = 0.0f;
    mAmbientParam.mVolume = 1.0f;
    mAmbientParam.mPitch = 1.0f;
    mAmbientParam.mPan = 0.0f;
    mAmbientParam.mSurroundPan = 0.0f;
    mAmbientParam.mFxSend = 0.0f;
    mAmbientParam.mLowPassFilterFrequency = 0.0f;
    mAmbientParam.mBiquadFilterValue = 0.0f;
    mAmbientParam.mPriority = 0;
    mAmbientParam.mBiquadFilterType = -1;
    mAmbientParam.mUserData = 0;
    mActorPitch = 1.0f;
    mActorVolume = 1.0f;
    mActorPan = 0.0f;
    u32 userParamSize = mUserParamSize;
    if ((s32)userParamSize != 0) __aeabi_memclr(mUserParam, userParamSize);
    nw::snd::internal::driver::BasicSoundPlayer* basicSoundPlayer6 = getBasicSoundPlayer();
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_PlayerInitialize;
    command->unk14 = (s32)&mPlayerAvailableFlag;
    field<s32>(command, 0x10) = (s32)basicSoundPlayer6;
    instance->pushCommand(command);
    basicSoundPlayer6->mFinalizedEvent.clearSignal();
    mInitState = 1;
}

void nw::snd::internal::BasicSound::setLowPassFilterFrequency(f32 frequency)
{
    mLowPassFilterFrequency = frequency;
}

void nw::snd::internal::BasicSound::setMainSend(f32 mainSend)
{
    mMainSend = mainSend;
}

void nw::snd::internal::BasicSound::setPanCurve(u8 panCurve)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_PlayerPanCurve;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<u8>(command, 0x15) = panCurve;
    instance->pushCommand(command);
}

void nw::snd::internal::BasicSound::updateParam()
{
    f32 x5;
    onUpdateParam();
    if (mMuteState == 2) {
        x5 = 0.0f;
    } else {
        f32 x6 = mSoundPlayer->mVolume * (mInitialVolume * 1.0f);
        f32 x7 = mExtMoveVolume.getValue() * x6;
        f32 x8 = mFadeVolume.getValue() * x7;
        f32 x9 = mPauseFadeVolume.getValue() * x8;
        f32 value14 = mMuteFadeVolume.getValue();
        x5 = mActorVolume * (mAmbientParam.mVolume * (value14 * x9));
    }
    nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
    s32 biquadFilterType = mBiquadFilterType;
    f32 x10 = mAmbientParam.mSurroundPan + mExtSurroundPan;
    f32 lowPassFilterFrequency = soundPlayer->mLowPassFilterFrequency + (mAmbientParam.mLowPassFilterFrequency + mLowPassFilterFrequency);
    f32 biquadFilterValue = mBiquadFilterValue;
    f32 pitch = mActorPitch * (mAmbientParam.mPitch * mExtPitch);
    f32 pan = mActorPan + (mAmbientParam.mPan + mExtPan);
    if (biquadFilterType == -1) {
        biquadFilterType = soundPlayer->mBiquadFilterType;
        biquadFilterValue = soundPlayer->mBiquadFilterValue;
        if (biquadFilterType == -1) {
            biquadFilterType = mAmbientParam.mBiquadFilterType;
            biquadFilterValue = mAmbientParam.mBiquadFilterValue;
        }
    }
    f32 mainSend = soundPlayer->mMainSend + mMainSend;
    f32 fxSendB = 0.0f + mFxSend[1] + soundPlayer->mFxSend[1];
    f32 fxSendA = 0.0f + mFxSend[0] + soundPlayer->mFxSend[0] + mAmbientParam.mFxSend;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(0xF);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_PlayerParam;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    (f32&)command->unk14 = x5;
    command->unk18 = pitch;
    command->unk24 = lowPassFilterFrequency;
    command->unk1C = pan;
    command->unk20 = x10;
    command->unk28 = flt(biquadFilterType);
    command->unk2C = biquadFilterValue;
    command->unk30 = mainSend;
    command->unk34 = fxSendA;
    (f32&)command->unk38 = fxSendB;
    instance->pushCommand(command);
}

void nw::snd::internal::BasicSound::onUpdateParam()
{

}

void nw::snd::internal::BasicSound::start()
{
    mStartFlag = true;
}

void nw::snd::internal::BasicSound::setFrontBypass(bool isFrontBypass)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_PlayerFrontBypass;
    field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
    field<u8>(command, 0x14) = isFrontBypass;
    instance->pushCommand(command);
}

void nw::snd::internal::BasicSound::setSurroundPan(f32 surroundPan)
{
    mExtSurroundPan = surroundPan;
}

void nw::snd::internal::BasicSound::updateMoveValue()
{
    s32 counter = mFadeVolume.mCounter;
    if (counter < mFadeVolume.mFrames) mFadeVolume.mCounter = counter + 1;
    s32 counter2 = mMuteFadeVolume.mCounter;
    if (counter2 < mMuteFadeVolume.mFrames) mMuteFadeVolume.mCounter = counter2 + 1;
    s32 counter3 = mExtMoveVolume.mCounter;
    if (counter3 < mExtMoveVolume.mFrames) mExtMoveVolume.mCounter = counter3 + 1;
}

void nw::snd::SoundPlayer::removeSound(nw::snd::internal::BasicSound* sound)
{
    mPriorityList.erase(&sound->mSoundPlayerPriorityLink);
    ((nw::ut::internal::LinkListImpl*)this)->erase(&sound->mSoundPlayerPlayLink);
    sound->mSoundPlayer = NULL;
}

void nw::snd::internal::BasicSound::onUpdatePlayerPriority()
{

}

void nw::snd::internal::BasicSound::detachTempGeneralHandle()
{
    mTempGeneralHandle->detachSound();
}

void nw::snd::internal::ExternalSoundPlayer::removeSound(nw::snd::internal::BasicSound* sound)
{
    ((nw::ut::internal::LinkListImpl*)this)->erase(&sound->mExternalSoundPlayerLink);
    sound->detachExternalSoundPlayer();
}

void nw::snd::internal::BasicSound::detachExternalSoundPlayer()
{
    mExternalSoundPlayer = NULL;
}

bool nw::snd::internal::BasicSound::isAttachedTempGeneralHandle()
{
    s32 tempGeneralHandle = (s32)mTempGeneralHandle;
    if (tempGeneralHandle != 0) tempGeneralHandle = 1;
    return tempGeneralHandle;
}

void nw::snd::internal::BasicSound::pause(bool flag, s32 fadeFrames)
{
    nw::snd::internal::MoveValue* pauseState = (nw::snd::internal::MoveValue*)mPauseState;
    if (!flag) {
        if (pauseState && ((u32)(s32)pauseState == (u32)1 || (u32)(s32)pauseState == (u32)2 || (u32)(s32)pauseState == (u32)3)) {
            s32 remainingFrames = toInt((1.0f - mPauseFadeVolume.getValue()) * (f32)fadeFrames);
            if (remainingFrames <= 0) remainingFrames = 1;
            mPauseFadeVolume.mOrigin = mPauseFadeVolume.getValue();
            mPauseFadeVolume.mTarget = 1.0f;
            mPauseFadeVolume.mFrames = remainingFrames;
            mPauseFadeVolume.mCounter = 0;
            mPauseState = 3;
            mUnpauseFlag = true;
        }
    } else if (!pauseState || (u32)(s32)pauseState == (u32)1 || ((u32)(s32)pauseState != (u32)2 && (u32)(s32)pauseState == (u32)3)) {
        pauseState = &mPauseFadeVolume;
        s32 pauseFrames = toInt(mPauseFadeVolume.getValue() * (f32)fadeFrames);
        if (pauseFrames <= 0) pauseFrames = 1;
        mPauseFadeVolume.mOrigin = pauseState->getValue();
        mPauseFadeVolume.mTarget = 0.0f;
        mPauseFadeVolume.mFrames = pauseFrames;
        mPauseFadeVolume.mCounter = 0;
        mPauseState = 1;
        mUnpauseFlag = false;
    }
}

void nw::snd::internal::BasicSound::setPan(f32 pan)
{
    mExtPan = pan;
}

void nw::snd::internal::BasicSound::finalize()
{
    u8 initState = mInitState;
    if (initState != 0 && initState < 2) {
        mSoundId = -1;
        nw::snd::SoundHandle* generalHandle = mGeneralHandle;
        if (generalHandle) generalHandle->detachSound();
        nw::snd::SoundHandle* tempGeneralHandle = mTempGeneralHandle;
        if (tempGeneralHandle) tempGeneralHandle->detachSound();
        if (isAttachedTempSpecialHandle()) detachTempSpecialHandle();
        nw::snd::SoundPlayer* soundPlayer = mSoundPlayer;
        if (soundPlayer) soundPlayer->removeSound(this);
        nw::snd::internal::ExternalSoundPlayer* externalSoundPlayer = mExternalSoundPlayer;
        if (externalSoundPlayer) externalSoundPlayer->removeSound(this);
        void* argAllocatorCallback = mAmbientInfo.mArgAllocatorCallback;
        if (argAllocatorCallback) {
            vcall<void>(argAllocatorCallback, 0xC, (s32)mAmbientInfo.mArg, (s32)this);
            mAmbientInfo.mArg = NULL;
        }
        if (mStartedFlag) {
            nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
            nw::snd::internal::Command* command = instance->allocCommand(6);
            command->mEndIndex = instance->mWriteIndex;
            command->mId = cDriverCommandId_PlayerStop;
            field<s32>(command, 0x10) = (s32)getBasicSoundPlayer();
            field<u8>(command, 0x14) = mFadeOutFlag;
            instance->pushCommand(command);
            mStartedFlag = false;
        }
        mPlayerAvailableFlag = false;
        mPlayerState = 2;
        nw::snd::internal::DriverCommandManager* instance7 = nw::snd::internal::DriverCommandManager::getInstance();
        nw::snd::internal::Command* command2 = instance7->allocCommand(6);
        command2->mEndIndex = instance7->mWriteIndex;
        command2->mId = cDriverCommandId_PlayerFinalize;
        field<s32>(command2, 0x10) = (s32)getBasicSoundPlayer();
        instance7->pushCommand(command2);
        void* stopCallback = mStopCallback;
        if (stopCallback) {
            ((void (*)())stopCallback)();
            mStopCallback = NULL;
        }
        mFadeOutFlag = false;
        mInitState = 2;
    }
}

void nw::snd::internal::BasicSound::setPitch(f32 pitch)
{
    mExtPitch = pitch;
}

void nw::snd::internal::BasicSound::setFxSend(s32 bus, f32 fxSend)
{
    mFxSend[bus] = fxSend;
}

void nw::snd::internal::BasicSound::moveVolume(s32 frames, f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    mExtMoveVolume.mOrigin = mExtMoveVolume.getValue();
    mExtMoveVolume.mTarget = volume;
    mExtMoveVolume.mFrames = frames;
    mExtMoveVolume.mCounter = 0;
}

nw::snd::internal::BasicSound::BasicSound()
{
    mAmbientParam.mVolume = 1.0f;
    mAmbientParam.mPitch = 1.0f;
    mAmbientParam.mPan = 0.0f;
    mAmbientParam.mSurroundPan = 0.0f;
    mAmbientParam.mFxSend = 0.0f;
    mAmbientParam.mLowPassFilterFrequency = 0.0f;
    mAmbientParam.mBiquadFilterValue = 0.0f;
    mAmbientParam.mBiquadFilterType = 0;
    mAmbientParam.mPriority = 0;
    mAmbientParam.mUserData = 0;
    mActorVolume = 1.0f;
    mActorPitch = 1.0f;
    mActorPan = 0.0f;
    mFadeVolume.mOrigin = 0.0f;
    mFadeVolume.mTarget = 0.0f;
    mFadeVolume.mFrames = 0;
    mFadeVolume.mCounter = 0;
    mPauseFadeVolume.mOrigin = 0.0f;
    mPauseFadeVolume.mTarget = 0.0f;
    mPauseFadeVolume.mFrames = 0;
    mPauseFadeVolume.mCounter = 0;
    mMuteFadeVolume.mOrigin = 0.0f;
    mMuteFadeVolume.mTarget = 0.0f;
    mMuteFadeVolume.mFrames = 0;
    mMuteFadeVolume.mCounter = 0;
    mInitState = 0;
    mExtMoveVolume.mOrigin = 0.0f;
    mExtMoveVolume.mTarget = 0.0f;
    mExtMoveVolume.mFrames = 0;
    mExtMoveVolume.mCounter = 0;
    mUserParam = NULL;
    mUserParamSize = 0;
    mStopCallback = NULL;
    mPriorityLink.mNext = NULL;
    mPriorityLink.mPrev = NULL;
    mSoundPlayerPlayLink.mNext = NULL;
    mSoundPlayerPlayLink.mPrev = NULL;
    mSoundPlayerPriorityLink.mNext = NULL;
    mSoundPlayerPriorityLink.mPrev = NULL;
    mExternalSoundPlayerLink.mNext = NULL;
    mExternalSoundPlayerLink.mPrev = NULL;
}
