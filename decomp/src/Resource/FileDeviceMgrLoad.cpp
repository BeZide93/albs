#include "Resource/FileDeviceMgrLoad.hpp"

#include "Actor/Npc/NpcBase.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileHandle.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

u8* sead::FileDeviceMgr::tryLoad(sead::FileLoadArg* arg)
{
    s32 pathNoDrive[3];
    s32 b13c[65];
    sead::FileLoadArg deviceArg;
    field<s32>(pathNoDrive, 0x4) = (s32)b13c;
    field<s32>(pathNoDrive, 0x8) = 0x100;
    field<u8>(field<s32>(pathNoDrive, 0x4), 0xFF) = 0;
    field<u8>(b13c, 0x0) = 0;
    field<s32>(pathNoDrive, 0x0) = (s32)data_006F5BD0;
    sead::FileDevice* result = findDeviceFromPath(arg->mPath, (sead::BufferedSafeString*)pathNoDrive);
    sead::FileDevice* device = result;
    if (device) {
        field<s32>(&deviceArg, 0x0) = (s32)data_006F5988;
        deviceArg.mPath.mStringTop = arg->mPath.mStringTop;
        deviceArg.mBuffer = arg->mBuffer;
        deviceArg.mBufferSize = arg->mBufferSize;
        deviceArg.mHeap = arg->mHeap;
        deviceArg.mAlignment = arg->mAlignment;
        deviceArg.mDivSize = arg->mDivSize;
        deviceArg.mReadSize = arg->mReadSize;
        deviceArg.mRoundupSize = arg->mRoundupSize;
        deviceArg.mNeedUnload = arg->mNeedUnload;
        deviceArg.mPath.mStringTop = ((sead::SafeString*)pathNoDrive)->cstr();
        result = (sead::FileDevice*)device->tryLoad(&deviceArg);
        arg->mReadSize = deviceArg.mReadSize;
        arg->mRoundupSize = deviceArg.mRoundupSize;
        arg->mNeedUnload = deviceArg.mNeedUnload;
    }
    return (u8*)result;
}

sead::FileDevice* sead::FileDeviceMgr::tryOpen(sead::FileHandle* handle, const sead::SafeString& path, s32 openFlag, u32 divSize)
{
    sead::FixedSafeString<256> pathNoDrive;
    sead::FileDevice* fileDevice = findDeviceFromPath(path, &pathNoDrive);
    if (fileDevice) fileDevice = fileDevice->tryOpen(handle, pathNoDrive, openFlag, divSize);
    return fileDevice;
}
