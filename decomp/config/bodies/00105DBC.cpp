SoundMgr::SoundMgr()
    : mRenderer(new GameAudioRenderer()),
      mPlayer(new GameAudioPlayer()),
      mSystemArg(new sead::AudioSystemArg()),
      mResourceLoader(new sead::AudioResourceLoader()),
      mFxMgr(new sead::AudioFxMgr()),
      m3DMgr(new GameAudio3DMgr()),
      mSourceMgr(new SoundSourceMgr()),
      mSndObjPool(new SndObjPool()),
      mSEPlayer(new SEPlayer()),
      mStartQueue(new SoundStartQueue()),
      mGroupMgr(new SoundGroupMgr()),
      mBgmMgr(new BgmMgr()),
      mEnvSoundMgr(new EnvSoundMgr()),
      mEventSoundCommands(new EventSoundCommands()),
      mPlayerActor(NULL),
      mShadowLink(NULL),
      mScreenBasedFlags(0),
      unk64(0),
      mFrame(0),
      unk6C(-1),
      mLastWallStepSound(-1),
      mTalkStartSound(-1),
      mTalkEndSound(-1),
      mIsInitialized(false),
      mIsPaused(false),
      mAreSndObjsPaused(false),
      mHasStageBgm(false),
      mIsTalkByAction(false),
      mWaitsForEventBgm(false),
      mIsDemoSkipped(false),
      mOnlyPreparesStageBgm(false),
      mPlaysSwordPutInSound(false),
      mIsGoingToFileSelect(false),
      mHasLeftStage(false),
      unk83(0)
{
    mSystemArg->mRenderer = mRenderer;
    mSystemArg->mPlayer = mPlayer;
    mResourceLoader->setPath("rom:/World/Sound/Jack.bcsar");
    mSystemArg->addModule(mFxMgr);
    mSystemArg->mResourceLoader = mResourceLoader;
    m3DMgr->attachEngine();
    mSystemArg->addModule(m3DMgr);
    for (s32 i = 0; i < 4; i++) mHeapLevels[i] = -1;
    sMaxVoiceNum = 14;
}
