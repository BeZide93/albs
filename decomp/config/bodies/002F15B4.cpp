void EnemyMediumGanon::enterAppear1st()
{
    mFlags |= 2;
    mCameraStep = 0;
    mEvent.mCameraMode = cBossCameraMode_Delegate;
    mEvent.mCameraDelegate = (BossCameraDelegate*)&mAppearCameraDelegate;
    mEvent.setActorsActive(cActorId_ObjMediumGanonTrident);
    mEvent.startEntry(30, 30);
    mStep = 0;
    mStateTimer.start(0);
    playAnim(2, 0, false);
    playMaterialAnim(1, false);
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    mEnemyFlags |= 0x200;
}
