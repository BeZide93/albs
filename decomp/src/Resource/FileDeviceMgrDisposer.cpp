#include "Resource/FileDeviceMgrDisposer.hpp"

#include "Heap/DeleteArray.hpp"
#include "Library/Applet.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Resource/FileDevice.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "Types.hpp"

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
