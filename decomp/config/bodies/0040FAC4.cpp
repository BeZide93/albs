// What the commands hold, by what they are for
struct DriverCommand
{
    nw::snd::internal::Command* mNext; // 0
    DriverCommandId mId; // 4
    s32 mTag; // 8
    u32 mEndIndex; // C
};

struct ReplyCommand : DriverCommand
{
    bool* mIsReplied; // 10
};

struct PlayerCommand : DriverCommand
{
    nw::snd::internal::driver::BasicSoundPlayer* mPlayer; // 10
};

struct PlayerInitializeCommand : PlayerCommand
{
    bool* mIsAvailable; // 14
};

struct PlayerFlagCommand : PlayerCommand
{
    bool mFlag; // 14
};

struct PlayerParamCommand : PlayerCommand
{
    f32 mVolume; // 14
    f32 mPitch; // 18
    f32 mPan; // 1C
    f32 mSurroundPan; // 20
    f32 mLowPassFreq; // 24
    s32 mBiquadFilterType; // 28
    f32 mBiquadFilterValue; // 2C
    f32 mMainSend; // 30
    f32 mFxSend[2]; // 34
};

struct PlayerPanCommand : PlayerCommand
{
    u8 mPanMode; // 14
    u8 mPanCurve; // 15
};

struct SequenceCommand : DriverCommand
{
    nw::snd::internal::driver::SequenceSoundPlayer* mPlayer; // 10
};

struct SequenceSetupCommand : SequenceCommand
{
    nw::snd::internal::driver::SequenceSoundSetupArg mSetupArg; // 14
    u8 mChannelPriority; // 20
    bool mIsReleasePriorityFix; // 21
    void* mUserProcCallback; // 24
    void* mUserProcCallbackArg; // 28
};

struct SequenceLoadCommand : SequenceCommand
{
    nw::snd::internal::driver::SequenceSoundStartInfo mStartInfo; // 14
    nw::snd::internal::driver::SequenceSoundLoadInfo mLoadInfo; // 20
};

struct SequencePrepareCommand : SequenceCommand
{
    nw::snd::internal::driver::SequenceSoundFileSet mFileSet; // 14
};

struct SequenceSkipCommand : SequenceCommand
{
    s32 mOffsetType; // 14
    s32 mOffset; // 18
};

struct SequenceTempoRatioCommand : SequenceCommand
{
    f32 mTempoRatio; // 14
};

struct SequencePriorityCommand : SequenceCommand
{
    u8 mPriority; // 14
};

struct SequenceVariableCommand : SequenceCommand
{
    s32 mTrackNo; // 14
    s32 mIndex; // 18
    s32 mValue; // 1C
};

struct SequenceTrackCommand : SequenceCommand
{
    u32 mTrackFlags; // 14
};

struct SequenceTrackMuteCommand : SequenceTrackCommand
{
    s32 mMute; // 18
};

struct SequenceTrackSilenceCommand : SequenceTrackCommand
{
    bool mIsSilent; // 18
    s32 mFadeTime; // 1C
};

struct SequenceTrackParamCommand : SequenceTrackCommand
{
    f32 mValue; // 18
};

struct SequenceTrackBiquadFilterCommand : SequenceTrackCommand
{
    s32 mType; // 18
    f32 mValue; // 1C
};

struct SequenceTrackBankIndexCommand : SequenceTrackCommand
{
    s32 mBankIndex; // 18
};

struct SequenceTrackTransposeCommand : SequenceTrackCommand
{
    s8 mTranspose; // 18
};

struct SequenceTrackVelocityRangeCommand : SequenceTrackCommand
{
    u8 mRange; // 18
};

struct WaveSoundCommand : DriverCommand
{
    nw::snd::internal::driver::WaveSoundPlayer* mPlayer; // 10
};

struct WaveSoundPrepareCommand : WaveSoundCommand
{
    nw::snd::internal::driver::WaveSoundStartInfo mStartInfo; // 14
    nw::snd::internal::driver::WaveSoundFileSet mFileSet; // 20
};

struct WaveSoundLoadCommand : WaveSoundCommand
{
    nw::snd::internal::driver::WaveSoundStartInfo mStartInfo; // 14
    nw::snd::internal::driver::WaveSoundLoadInfo mLoadInfo; // 20
};

struct WaveSoundPriorityCommand : WaveSoundCommand
{
    u8 mPriority; // 14
};

struct StreamCommand : DriverCommand
{
    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 10
};

struct StreamSetupCommand : StreamCommand
{
    nw::snd::internal::driver::StreamBufferPool* mBufferPool; // 14
    u32 mChannelCount; // 18
    u16 mTrackFlags; // 1C
    nw::snd::internal::driver::StreamTrackParam mTrackParams[4]; // 1E
    u8 mStreamType; // 52
    bool mIsLoop; // 53
    s32 mLoopStart; // 54
    s32 mLoopEnd; // 58
    f32 mPitch; // 5C
    u8 mMainSend; // 60
    u8 mFxSends[2]; // 61
};

struct StreamPrepareCommand : StreamCommand
{
    nw::snd::internal::driver::StreamSoundLoader* mLoader; // 14
    s32 mStartOffsetType; // 18
    s32 mStartOffset; // 1C
};

struct StreamTrackParamCommand : StreamCommand
{
    u32 mTrackFlags; // 14
    f32 mValue; // 18
};

struct StreamTrackInitialVolumeCommand : StreamCommand
{
    u32 mTrackFlags; // 14
    s32 mVolume; // 18
};

struct DisposeCommand : DriverCommand
{
    void* mStart; // 10
    u32 mSize; // 14
};

struct DisposeCallbackCommand : DriverCommand
{
    nw::snd::internal::driver::DisposeCallback* mCallback; // 10
};

template <class Effect, class Param>
struct EffectCommand : DriverCommand
{
    u8 mBus; // 10
    Effect* mEffect; // 14
    Param mParam; // 18
};

struct SyncVoicesCommand : DriverCommand
{
    s32 mFlags; // 10
};

void nw::snd::internal::DriverCommandManager::processCommandList(nw::snd::internal::Command* command)
{
    // cDriverCommandId_WaveSoundChannelPriority comes, too, but the game does nothing with it.
    for (; command; command = command->mNext) {
        switch (command->mId) {
        case cDriverCommandId_Reply:
            *((ReplyCommand*)command)->mIsReplied = true;
            break;
        case cDriverCommandId_PlayerInitialize: {
            PlayerInitializeCommand* c = (PlayerInitializeCommand*)command;
            c->mPlayer->initialize();
            *c->mIsAvailable = true;
            break;
        }
        case cDriverCommandId_PlayerFinalize:
            ((PlayerCommand*)command)->mPlayer->finalize();
            break;
        case cDriverCommandId_PlayerStart:
            ((PlayerCommand*)command)->mPlayer->start();
            break;
        case cDriverCommandId_PlayerStop: {
            PlayerFlagCommand* c = (PlayerFlagCommand*)command;
            if (c->mFlag) c->mPlayer->mVolume = 0.0f;
            c->mPlayer->stop();
            break;
        }
        case cDriverCommandId_PlayerPause: {
            PlayerFlagCommand* c = (PlayerFlagCommand*)command;
            c->mPlayer->pause(c->mFlag);
            break;
        }
        case cDriverCommandId_PlayerParam: {
            PlayerParamCommand* c = (PlayerParamCommand*)command;
            c->mPlayer->mVolume = c->mVolume;
            c->mPlayer->mPitch = c->mPitch;
            c->mPlayer->mPan = c->mPan;
            c->mPlayer->mSurroundPan = c->mSurroundPan;
            c->mPlayer->mLowPassFreq = c->mLowPassFreq;
            c->mPlayer->setBiquadFilter(c->mBiquadFilterType, c->mBiquadFilterValue);
            c->mPlayer->mMainSend = c->mMainSend;
            for (s32 i = 0; i < 2; i++) c->mPlayer->setFxSend(i, c->mFxSend[i]);
            break;
        }
        case cDriverCommandId_PlayerPanMode: {
            PlayerPanCommand* c = (PlayerPanCommand*)command;
            c->mPlayer->mPanMode = c->mPanMode;
            break;
        }
        case cDriverCommandId_PlayerPanCurve: {
            PlayerPanCommand* c = (PlayerPanCommand*)command;
            c->mPlayer->mPanCurve = c->mPanCurve;
            break;
        }
        case cDriverCommandId_PlayerFrontBypass: {
            PlayerFlagCommand* c = (PlayerFlagCommand*)command;
            c->mPlayer->mIsFrontBypass = c->mFlag;
            break;
        }
        case cDriverCommandId_PlayerClearResourceFlag:
            ((PlayerCommand*)command)->mPlayer->unk10 = 0;
            break;

        case cDriverCommandId_SequenceSetup: {
            SequenceSetupCommand* c = (SequenceSetupCommand*)command;
            c->mPlayer->setup(&c->mSetupArg);
            c->mPlayer->mPriority = c->mChannelPriority;
            c->mPlayer->mIsReleasePriorityFix = c->mIsReleasePriorityFix;
            c->mPlayer->setUserProcCallback(c->mUserProcCallback, c->mUserProcCallbackArg);
            break;
        }
        case cDriverCommandId_SequenceLoad: {
            SequenceLoadCommand* c = (SequenceLoadCommand*)command;
            c->mPlayer->requestLoad(&c->mStartInfo, &c->mLoadInfo);
            break;
        }
        case cDriverCommandId_SequencePrepare: {
            SequencePrepareCommand* c = (SequencePrepareCommand*)command;
            c->mPlayer->prepare(&c->mFileSet);
            break;
        }
        case cDriverCommandId_SequenceSkip: {
            SequenceSkipCommand* c = (SequenceSkipCommand*)command;
            c->mPlayer->skip((u8)c->mOffsetType, c->mOffset);
            break;
        }
        case cDriverCommandId_SequenceTempoRatio: {
            SequenceTempoRatioCommand* c = (SequenceTempoRatioCommand*)command;
            c->mPlayer->mTempoRatio = c->mTempoRatio;
            break;
        }
        case cDriverCommandId_SequenceChannelPriority: {
            SequencePriorityCommand* c = (SequencePriorityCommand*)command;
            c->mPlayer->mPriority = c->mPriority;
            break;
        }
        case cDriverCommandId_SequenceLocalVariable: {
            SequenceVariableCommand* c = (SequenceVariableCommand*)command;
            c->mPlayer->setLocalVariable(c->mIndex, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceGlobalVariable: {
            SequenceVariableCommand* c = (SequenceVariableCommand*)command;
            nw::snd::internal::driver::setGlobalSequenceVariable(c->mIndex, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackVariable: {
            SequenceVariableCommand* c = (SequenceVariableCommand*)command;
            nw::snd::internal::driver::SequenceTrack* track = c->mPlayer->getPlayerTrack(c->mTrackNo);
            if (track) track->setTrackVariable(c->mIndex, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackMute: {
            SequenceTrackMuteCommand* c = (SequenceTrackMuteCommand*)command;
            c->mPlayer->setTrackMute(c->mTrackFlags, (u8)c->mMute);
            break;
        }
        case cDriverCommandId_SequenceTrackSilence: {
            SequenceTrackSilenceCommand* c = (SequenceTrackSilenceCommand*)command;
            c->mPlayer->setTrackSilence(c->mTrackFlags, c->mIsSilent, c->mFadeTime);
            break;
        }
        case cDriverCommandId_SequenceTrackVolume: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackVolume(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackPitch: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackPitch(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackPan: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackPan(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackSurroundPan: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackSurroundPan(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackLowPassFreq: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackLowPassFreq(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackPanRange: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackPanRange(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackBiquadFilter: {
            SequenceTrackBiquadFilterCommand* c = (SequenceTrackBiquadFilterCommand*)command;
            c->mPlayer->setTrackBiquadFilter(c->mTrackFlags, c->mType, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackBankIndex: {
            SequenceTrackBankIndexCommand* c = (SequenceTrackBankIndexCommand*)command;
            c->mPlayer->setTrackBankIndex(c->mTrackFlags, c->mBankIndex);
            break;
        }
        case cDriverCommandId_SequenceTrackTranspose: {
            SequenceTrackTransposeCommand* c = (SequenceTrackTransposeCommand*)command;
            c->mPlayer->setTrackTranspose(c->mTrackFlags, c->mTranspose);
            break;
        }
        case cDriverCommandId_SequenceTrackVelocityRange: {
            SequenceTrackVelocityRangeCommand* c = (SequenceTrackVelocityRangeCommand*)command;
            c->mPlayer->setTrackVelocityRange(c->mTrackFlags, c->mRange);
            break;
        }

        case cDriverCommandId_WaveSoundPrepare: {
            WaveSoundPrepareCommand* c = (WaveSoundPrepareCommand*)command;
            c->mPlayer->prepare(&c->mStartInfo, &c->mFileSet);
            break;
        }
        case cDriverCommandId_WaveSoundLoad: {
            WaveSoundLoadCommand* c = (WaveSoundLoadCommand*)command;
            c->mPlayer->requestLoad(&c->mStartInfo, &c->mLoadInfo);
            break;
        }
        case cDriverCommandId_WaveSoundPriority: {
            WaveSoundPriorityCommand* c = (WaveSoundPriorityCommand*)command;
            c->mPlayer->mPriority = c->mPriority;
            break;
        }

        case cDriverCommandId_StreamSetup: {
            StreamSetupCommand* c = (StreamSetupCommand*)command;
            c->mPlayer->setup(c->mBufferPool, c->mChannelCount, c->mTrackFlags, c->mPitch, c->mTrackParams, c->mStreamType, c->mIsLoop, c->mLoopStart, c->mLoopEnd, c->mMainSend, c->mFxSends);
            break;
        }
        case cDriverCommandId_StreamPrepare: {
            StreamPrepareCommand* c = (StreamPrepareCommand*)command;
            c->mPlayer->prepare(c->mLoader, c->mStartOffsetType, c->mStartOffset);
            break;
        }
        case cDriverCommandId_StreamHeaderLoaded: {
            nw::snd::internal::driver::StreamHeaderLoadedCommand* c = (nw::snd::internal::driver::StreamHeaderLoadedCommand*)command;
            c->mPlayer->loadHeader(c->mIsSucceeded, (nn::snd::AdpcmParam**)c->mAdpcmInfos, c->mAssignNumber);
            break;
        }
        case cDriverCommandId_StreamDataLoaded: {
            nw::snd::internal::driver::StreamDataLoadedCommand* c = (nw::snd::internal::driver::StreamDataLoadedCommand*)command;
            c->mPlayer->loadStreamData(c->mIsSucceeded, c->mBlockIndex, c->mSampleCount, c->mStartSample, c->mStartOffset, c->mAdpcmContexts, c->mLoopCount, c->mIsLastBlock);
            break;
        }
        case cDriverCommandId_StreamTrackVolume: {
            StreamTrackParamCommand* c = (StreamTrackParamCommand*)command;
            c->mPlayer->setTrackVolume(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_StreamTrackInitialVolume: {
            StreamTrackInitialVolumeCommand* c = (StreamTrackInitialVolumeCommand*)command;
            c->mPlayer->setTrackInitialVolume(c->mTrackFlags, c->mVolume);
            break;
        }
        case cDriverCommandId_StreamTrackPan: {
            StreamTrackParamCommand* c = (StreamTrackParamCommand*)command;
            c->mPlayer->setTrackPan(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_StreamTrackSurroundPan: {
            StreamTrackParamCommand* c = (StreamTrackParamCommand*)command;
            c->mPlayer->setTrackSurroundPan(c->mTrackFlags, c->mValue);
            break;
        }

        case cDriverCommandId_Dispose: {
            DisposeCommand* c = (DisposeCommand*)command;
            nw::snd::internal::driver::DisposeCallbackManager::getInstance()->dispose(c->mStart, c->mSize);
            break;
        }
        case cDriverCommandId_RegisterDisposeCallback:
            nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback(((DisposeCallbackCommand*)command)->mCallback);
            break;
        case cDriverCommandId_UnregisterDisposeCallback:
            nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback(((DisposeCallbackCommand*)command)->mCallback);
            break;

        case cDriverCommandId_AppendEffect: {
            EffectCommand<nw::snd::FxBase, s32>* c = (EffectCommand<nw::snd::FxBase, s32>*)command;
            sHardwareManager.appendEffect(c->mBus, c->mEffect);
            break;
        }
        case cDriverCommandId_AppendSoftwareDelay: {
            EffectCommand<nn::snd::SoftwareDelay, s32>* c = (EffectCommand<nn::snd::SoftwareDelay, s32>*)command;
            sHardwareManager.appendSoftwareDelay(c->mBus, c->mEffect);
            break;
        }
        case cDriverCommandId_AppendSoftwareReverb: {
            EffectCommand<nn::snd::SoftwareReverb, s32>* c = (EffectCommand<nn::snd::SoftwareReverb, s32>*)command;
            sHardwareManager.appendSoftwareReverb(c->mBus, c->mEffect);
            break;
        }
        case cDriverCommandId_AppendDelay: {
            EffectCommand<nn::snd::FxDelay, nn::snd::FxDelayParam>* c = (EffectCommand<nn::snd::FxDelay, nn::snd::FxDelayParam>*)command;
            sHardwareManager.appendDelay(c->mBus, c->mEffect, &c->mParam);
            break;
        }
        case cDriverCommandId_AppendReverb: {
            EffectCommand<nn::snd::FxReverb, nn::snd::FxReverbParam>* c = (EffectCommand<nn::snd::FxReverb, nn::snd::FxReverbParam>*)command;
            sHardwareManager.appendReverb(c->mBus, c->mEffect, &c->mParam);
            break;
        }
        case cDriverCommandId_ClearEffects: {
            EffectCommand<void, s32>* c = (EffectCommand<void, s32>*)command; // the parameter is the time to fade
            sHardwareManager.clearEffects(c->mBus, c->mParam);
            break;
        }

        case cDriverCommandId_SyncVoices:
            nw::snd::internal::driver::MultiVoiceManager::getInstance()->requestSync(((SyncVoicesCommand*)command)->mFlags);
            break;
        }
    }
}
