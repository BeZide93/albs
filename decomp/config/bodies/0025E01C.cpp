void TaskStaffroll::enterEnd()
{
    SaveFile* file = sSaveMgr->mFile;
    StageLocation& location = sSceneMgr->mStartLocation;
    location.mCourse = cCourse_FieldLight;
    location.mStage = file != NULL && file->mPlayerInfo.mIsHardMode ? 43 : 40;
    location.mEntrance = 0;
    location.mHasEntrance = true;

    sead::TaskClassId scene;
    scene.mType = 2;
    scene.mFactory = (s32)&createTaskMainGame;
    sSceneMgr->requestScene(scene, cFaderKind_SimpleBlack);
}
