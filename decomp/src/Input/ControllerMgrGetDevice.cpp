#include "Input/ControllerMgr.hpp"
#include "Input/CtrDevice.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

sead::CtrDevice* sead::ControllerMgr::getControlDevice(s32 id)
{
    s32 device;
    sead::ListNode* next = mDevices.mStartEnd.mNext;
    s32 devicesOffset = mDevicesOffset;
    for (;;) {
        device = (s32)((u8*)next + -devicesOffset);
        if (device == (s32)((u8*)this + -mDevicesOffset + 0xC0)) break;
        if (field<u8>(device, 0xC) != id) {
            next = (sead::ListNode*)field<s32>(device, devicesOffset + 0x4);
            continue;
        }
        return (sead::CtrDevice*)device;
    }
    device = 0;
    return (sead::CtrDevice*)device;
}
