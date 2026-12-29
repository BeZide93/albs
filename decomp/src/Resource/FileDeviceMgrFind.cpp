#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/Path.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::FileDevice* sead::FileDeviceMgr::findDevice(const sead::SafeString& driveName)
{
    sead::ListNode* next = mDevices.mStartEnd.mNext;
    while ((s32)next != (s32)&mDevices) {
        if (((sead::SafeString*)(field<s32>(next, 0x8) + 32))->isEqual(driveName)) return (sead::FileDevice*)field<s32>(next, 0x8);
        next = next->mNext;
    }
    return NULL;
}

sead::FileDevice* sead::FileDeviceMgr::findDeviceFromPath(const sead::SafeString& path, sead::BufferedSafeString* outPathNoDrive)
{
    sead::FileDevice* defaultDevice;
    sead::FileDevice* fileDevice;
    sead::FixedSafeString<32> string;
    if (!sead::Path::getDriveName(&string, path)) {
        defaultDevice = mDefaultDevice;
        if (!defaultDevice) {
            fileDevice = NULL;
            return fileDevice;
        }
    } else {
        defaultDevice = findDevice(string);
    }
    if (outPathNoDrive) sead::Path::getPathExceptDrive(outPathNoDrive, path);
    fileDevice = defaultDevice;
    return fileDevice;
}
