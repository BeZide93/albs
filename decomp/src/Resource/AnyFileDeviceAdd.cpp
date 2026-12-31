#include "Resource/AnyFileDeviceAdd.hpp"

#include "Resource/AnyFileDevice.hpp"
#include "Resource/FileDevice.hpp"
#include "Types.hpp"

bool AnyFileDevice::addDevice(sead::FileDevice* device)
{
    s32 v;
    s32 ptrNum = mDevices.mPtrNum;
    if (ptrNum >= mDevices.mPtrNumMax) {
        v = 0;
    } else {
        mDevices.ptrs()[ptrNum] = device;
        mDevices.mPtrNum++;
        v = 1;
    }
    return v;
}
