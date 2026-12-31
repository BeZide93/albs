BossEvent::BossEvent(ActorBase* owner, bool watchesLife)
    : mOwner((Actor*)owner),
      mEnemy(sead::DynamicCast<EnemyBase>(owner)),
      mCameraEvent(new CameraEvent("\203\173\203\130\216\200\226\123\211\211\217\157\203\103\203\170\203\223\203\147" /* ボス死亡演出イベント */, owner->mId, 6, true)),
      mWaitEvent(new WaitEvent(0, 6)),
      mEventCameraParam(15),
      mDieCameraParam(15),
      mCameraParam(15),
      mStartFrames(-1),
      mEndFrames(-1),
      mCameraTarget(NULL),
      mCameraDelegate(NULL),
      mWaitStartDelegate(this, &BossEvent::onWaitStart),
      mWaitEndDelegate(this, &BossEvent::onWaitEnd),
      mDieCameraEndDelegate(this, &BossEvent::onDieCameraEnd),
      mCameraEndDelegate(this, &BossEvent::onCameraEnd),
      mExplosionTimer(385, 1.0f),
      mDieEndTimer(300, 1.0f),
      unkE8(0),
      mDieStep(cBossDieStep_None),
      mStep(cBossEventStep_None),
      mCameraMode(cBossCameraMode_Fixed),
      unkF5(0),
      mIsEndDelayed(false),
      mSkipsExplosion(false),
      mStopsEffects(false),
      mWatchesLife(watchesLife),
      mCanInterrupt(false),
      mIsPlayerStopped(false),
      mHasCheckedEnemies(false)
{
    const f32 cMax = 3.40282347e38f;
    mModelBox.mMin.x = cMax;
    mModelBox.mMin.y = cMax;
    mModelBox.mMin.z = cMax;
    mModelBox.mMax.x = -cMax;
    mModelBox.mMax.y = -cMax;
    mModelBox.mMax.z = -cMax;

    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mIsRegistered = false;
    BossEventCalcDelegate* calcDelegate = new (&mEventReceiver.mDefaultDelegate) BossEventCalcDelegate(this, &BossEvent::onEventCalc);
    mEventReceiver.mDelegate = (EventDelegate*)calcDelegate;

    mWaitEvent->mStartCallback = (EventCallback*)&mWaitStartDelegate;
    mWaitEvent->mEndCallback = (EventCallback*)&mWaitEndDelegate;
    sEventMgr->addReceiver(&mEventReceiver);
}
