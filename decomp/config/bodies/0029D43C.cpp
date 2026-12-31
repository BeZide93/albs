TaskFileSelect::TaskFileSelect(sead::TaskConstructArg* a1)
    : TaskMainGame(a1, "TaskFileSelect"),
      mTriForce(NULL),
      mStep(cFileSelectStep_Open),
      mCameraAnim(new CameraAnimPlayer()),
      mCameraResource(NULL),
      mFile(0),
      unk140(1),
      mCameraKind(cFileSelectCamera_SmallNormal),
      unk142(0),
      mIsStageRequested(false),
      mIsFileChanged(false),
      mFaderKind(5)
{
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 17;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = true;

    mReceiver.mSelf = &mReceiver;
    mReceiver.mList = NULL;
    mReceiver.mIsRegistered = false;
    TaskFileSelectCalcDelegate* calcDelegate = new (&mReceiver.mDefaultDelegate) TaskFileSelectCalcDelegate(this, &TaskFileSelect::requestStage);
    mReceiver.mDelegate = (EventDelegate*)calcDelegate;

    mBackground = new FileSelectBackground(this);
    sSceneMgr->mSceneKind = cSceneKind_FileSelect;
    sSleepMgr->startScenePreparation();

    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Stanby, "cState_Stanby", &TaskFileSelect::enterStanby, &TaskFileSelect::executeStanby, NULL);
    mStateMachine.registerState(cState_TriForce, "cState_TriForce", &TaskFileSelect::enterTriForce, &TaskFileSelect::executeTriForce, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TaskFileSelect::enterWait, &TaskFileSelect::executeWait, NULL);
    mStateMachine.registerState(cState_LogoFadeOut, "cState_LogoFadeOut", &TaskFileSelect::enterLogoFadeOut, &TaskFileSelect::executeLogoFadeOut, NULL);
    mStateMachine.registerState(cState_FileSelect, "cState_FileSelect", &TaskFileSelect::enterFileSelect, &TaskFileSelect::executeFileSelect, NULL);
    mStateMachine.change(cState_Stanby);

    sSaveMgr->start(sSceneMgr->mSaveThread);
}
