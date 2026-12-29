EnvSoundMgr::EnvSoundMgr()
    : mKind(cStageSoundKind_None),
      mPrevKind(cStageSoundKind_None),
      mRoomKind(-1),
      mPrevRoomKind(-1),
      mFloor(-1),
      mPrevFloor(-1),
      mIsForestSoundPlaying(0),
      mFxHeap(NULL),
      mReverb(new sead::AudioFxObjectCtr),
      mReverbParam(new sead::ReverbParamDsp),
      mDelay(new sead::AudioFxObjectCtr),
      mDelayParam(new sead::DelayParamDsp),
      mIsInitialized(false),
      mIsOutdoors(false),
      mIsOutdoorsChanged(false),
      mIsFrontBypassed(true)
{
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 0;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = false;
    mPrevLocation.mCourse = cCourse_FieldLight;
    mPrevLocation.mStage = 0;
    mPrevLocation.mEntrance = 0;
    mPrevLocation.mHasEntrance = false;

    mStateMachine.initialize(this, 19);
    mStateMachine.registerState(cEnvSoundState_Exit, "cState_Exit", NULL, &EnvSoundMgr::executeExit, NULL);
    mStateMachine.registerState(cEnvSoundState_Normal, "cState_Normal", NULL, &EnvSoundMgr::executeNormal, NULL);
    mStateMachine.registerState(cEnvSoundState_Demo, "cState_Demo", NULL, &EnvSoundMgr::executeDemo, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonEast, "cState_DungeonEast", NULL, &EnvSoundMgr::executeDungeonEast, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonWind, "cState_DungeonWind", NULL, &EnvSoundMgr::executeDungeonWind, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonHera, "cState_DungeonHera", NULL, &EnvSoundMgr::executeDungeonHera, NULL);
    mStateMachine.registerState(cEnvSoundState_DungeonCastle, "cState_DungeonCastle", NULL, &EnvSoundMgr::executeDungeonCastle, NULL);
    mStateMachine.registerState(cEnvSoundState_CastleHyrule, "cState_CastleHyrule", NULL, &EnvSoundMgr::executeCastleHyrule, NULL);
    mStateMachine.registerState(cEnvSoundState_WalkwayHyrule, "cState_WalkwayHyrule", NULL, &EnvSoundMgr::executeWalkwayHyrule, NULL);
    mStateMachine.registerState(cEnvSoundState_WalkwayLowrule, "cState_WalkwayLowrule", NULL, &EnvSoundMgr::executeWalkwayLowrule, NULL);
    mStateMachine.registerState(cEnvSoundState_ForestSword, "cState_ForestSword", NULL, &EnvSoundMgr::executeForestSword, NULL);
    mStateMachine.registerState(cEnvSoundState_ForestSwordEpilogue, "cState_ForestSwordEpilogue", &EnvSoundMgr::enterForestSwordEpilogue, &EnvSoundMgr::executeForestSwordEpilogue, &EnvSoundMgr::exitForestSwordEpilogue);
    mStateMachine.registerState(cEnvSoundState_HolyPlace, "cState_HolyPlace", NULL, &EnvSoundMgr::executeHolyPlace, NULL);
    mStateMachine.registerState(cEnvSoundState_ZoraSpring, "cState_ZoraSpring", NULL, &EnvSoundMgr::executeZoraSpring, NULL);
    mStateMachine.registerState(cEnvSoundState_WaterFallPre, "cState_WaterFallPre", NULL, &EnvSoundMgr::executeWaterFallPre, NULL);
    mStateMachine.registerState(cEnvSoundState_WaterFall, "cState_WaterFall", NULL, &EnvSoundMgr::executeWaterFall, NULL);
    mStateMachine.registerState(cEnvSoundState_Mountain, "cState_Mountain", NULL, &EnvSoundMgr::executeMountain, NULL);
    mStateMachine.registerState(cEnvSoundState_Volcano, "cState_Volcano", NULL, &EnvSoundMgr::executeVolcano, NULL);
    mStateMachine.registerState(cEnvSoundState_UnderBridge, "cState_UnderBridge", NULL, &EnvSoundMgr::executeUnderBridge, NULL);
    mStateMachine.change(cEnvSoundState_Exit);

    mKeptCourses[0].mBits = 0;
    mKeptCourses[1].mBits = 0;
    mKeptCourses[2].mBits = 0;
}
