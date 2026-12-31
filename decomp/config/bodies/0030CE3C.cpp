FlowPlayer::FlowPlayer()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap), mSpeaker(NULL), mMainTalker(NULL), mEventTalker(NULL),
      mStartCameraRequest(0), mCameraRequest(0), mFade(3)
{
    mFlowchart = NULL;
    mNodeNum = 0;
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x5C) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0x6C) = 0;
    mCameraFrames = 0;
    mCameraOffsetX = 0.0f;
    mCameraOffsetZ = 0.0f;
    mNodeFrames = 0;
    unk7E = 0;
    mCameraActor = NULL;
    mWalkSpeed = -1.0f;
    mWalkParam = 0;
    mMessagePosition = 0;
    field<s32>(this, 0x94) = (s32)data_006EC888;
    mIsFadeDone = false;
    mCameraTrailId = 0;
    mCameraFollowsWalk = false;
    mIsCameraWaitSkipped = false;
    mIsTrailWaitSkipped = false;
    mIsItemRequested = false;
    mIsItemGiven = false;
    mHasFlowchart = false;
    mIsSceneChangeRequested = false;
    mIsSceneChangeStarted = false;
    mIsSingleMessageShown = false;
    mIsStarted = false;
    unkE0 = 0;
    unkE4 = 0;
    mFlowData = NULL;
    mStartNode = 0;
    mNodeIndex = 0;
    f32 x5 = data_0069E8F4;
    f32 x6 = data_0069E8F8;
    mEventReceiver.mListNode.mPrev = NULL;
    mEventReceiver.mListNode.mNext = NULL;
    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mDelegate = NULL;
    mEventReceiver.mIsRegistered = false;
    if (&mEventReceiver.mDefaultDelegate) {
        mEventReceiver.mDefaultDelegate.mObject = (ActorBase*)this;
        (f32&)mEventReceiver.mDefaultDelegate.mFunction = x5;
        (f32&)mEventReceiver.mDefaultDelegate.mAdjust = x6;
        field<s32>(this, 0x118) = (s32)data_006F7B24;
    }
    mEventReceiver.mDelegate = &mEventReceiver.mDefaultDelegate;
    mBranchHandler = NULL;
    mEventHandler = NULL;
    mNextScene = 0;
    mNextSceneArg1 = 0;
    mNextSceneArg2 = 0;
    unk142 = 0;
    unk144 = 0;
    mNode = NULL;
    sEventMgr->addReceiver(&mEventReceiver);
}
