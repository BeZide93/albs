AreaEventTalkEpilogue::~AreaEventTalkEpilogue()
{
    if (sCameraMgr->mCamera != NULL) sCameraMgr->mCamera->CameraBase::release(&mCameraRequest, 0, 0);
    sPlayerMgr->setItemLevel(cItem_Sword, mSavedSwordLevel);
    sPlayerMgr->setItemLevel(cItem_Shield, mSavedShieldLevel);
    sPlayerMgr->setItemLevel(cItem_PackageSword, 2);
    sPlayerMgr->setItemLevel(cItem_Clothes, mSavedClothesLevel);
}
