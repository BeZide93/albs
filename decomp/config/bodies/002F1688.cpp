void EnemyMediumGanon::enterAppear2nd()
{
    mFlags |= 2;
    mCameraStep = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mAppearCameraDelegate;
    mEvent.mCameraEvent->mPriority = 12;
    mEvent.setActorsActive(cActorId_ObjMediumGanonTrident);
    mEvent.startEntry(0, 30);
    mEvent.mCanInterrupt = true;
    mStep = 0;
    mStateTimer.start(0);
    playAnim(26, 0, false);
    changeMaterialAnim(2, false);
    mEnemyFlags |= 0x200;
    startQuake(250, 0.15f, 100.0f);
}
