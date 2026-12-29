TaskStaffroll::TaskStaffroll(sead::TaskConstructArg* a1)
    : TaskMainGame(a1, "TaskStaffroll"),
      mCameraAnimResource(NULL),
      mCameraAnimPlayer(new CameraAnimPlayer()),
      mStageIndex(0),
      mNeedsStageChange(false),
      unk148(0)
{
    mStageLocation.mCourse = sStaffrollStages[0].mCourse;
    mStageLocation.mStage = sStaffrollStages[0].mStage;
    mStageLocation.mEntrance = 63;
    mStageLocation.mHasEntrance = true;

    mEventReceiver.mSelf = &mEventReceiver;
    mEventReceiver.mList = NULL;
    mEventReceiver.mIsRegistered = false;
    TaskStaffrollCalcDelegate* calcDelegate = new (&mEventReceiver.mDefaultDelegate) TaskStaffrollCalcDelegate(this, &TaskStaffroll::onEventCalc);
    mEventReceiver.mDelegate = (EventDelegate*)calcDelegate;

    sSleepMgr->startScenePreparation();
    sSceneMgr->mSceneKind = cSceneKind_Staffroll;
    sSleepMgr->startScenePreparation();

    mStateMachine.initialize(this, 8);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TaskStaffroll::enterWait, &TaskStaffroll::executeWait, NULL);
    mStateMachine.registerState(cState_Fadein, "cState_Fadein", &TaskStaffroll::enterFadein, &TaskStaffroll::executeFadein, NULL);
    mStateMachine.registerState(cState_Picture, "cState_Picture", &TaskStaffroll::enterPicture, &TaskStaffroll::executePicture, NULL);
    mStateMachine.registerState(cState_FadeoutWait, "cState_FadeoutWait", NULL, &TaskStaffroll::executeFadeoutWait, NULL);
    mStateMachine.registerState(cState_Fadeout, "cState_Fadeout", &TaskStaffroll::enterFadeout, &TaskStaffroll::executeFadeout, NULL);
    mStateMachine.registerState(cState_Copyright, "cState_Copyright", NULL, &TaskStaffroll::executeCopyright, NULL);
    mStateMachine.registerState(cState_EndWait, "cState_EndWait", NULL, &TaskStaffroll::executeEndWait, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &TaskStaffroll::enterEnd, &TaskStaffroll::executeEnd, NULL);
}
