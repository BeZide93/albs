void AreaEventTalkEpilogue::onEventCalc(Event* event)
{
    if (isFlagOn(0)) {
        if (!mHasCameraStarted) {
            MainCamera* camera = sCameraMgr->mCamera;
            if (camera != NULL) {
                CameraParam cameraParam = sCameraParams[40];
                sead::Vector3f limit = { -1.0f, 0.0f, -1.0f };
                camera->moveTo(&mCameraRequest, &mCameraStart, &cameraParam, 0, 0, &limit);
            }
            mHasCameraStarted = true;
        }
        AreaEventTalk::onEventCalc(event);
        mAreaTalkEvent.addActiveActor(sActorMgr->mTable.findByPlacementId(mSwordPlacementId, 0)->mId);
    }
    if (mIsPlayRecordWanted) {
        SimpleFader* fader = (SimpleFader*)sead::DynamicCast<FaderBase>(sFaderMgr->startFader(cFaderKind_SimpleBlack));
        if (fader != NULL) {
            fader->setFrames(0xF0, 1, 1);
            sead::TaskClassId scene;
            scene.mType = 2;
            scene.mFactory = (s32)&createTaskPlayRecord;
            sSceneMgr->requestScene(scene, cFaderKind_Loading);
            mIsPlayRecordWanted = false;
            fader->resetFrames();
        }
    }
}
