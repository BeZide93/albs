sead::FileDeviceMgrDisposer::~FileDeviceMgrDisposer()
{
    if (this != sFileDeviceMgrDisposer) return;
    sFileDeviceMgrDisposer = NULL;
    sead::FileDeviceMgr* mgr = sFileDeviceMgr;
    if (mgr->mMainDevice != NULL) {
        delete mgr->mMainDevice;
        mgr->mMainDevice = NULL;
    }
    nn::fs::unmount("rom");
    deleteArray(mgr->mRomArchiveBuffer);
    sFileDeviceMgr = NULL;
}
