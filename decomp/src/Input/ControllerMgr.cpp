#include "Input/Controller.hpp"
#include "Input/ControllerAccelerometerAddon.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/ControllerMgrInstance.hpp"
#include "Input/ControllerMgrParameter.hpp"
#include "Input/CtrController.hpp"
#include "Input/CtrDevice.hpp"
#include "Library/CameraActivate.hpp"
#include "Raw.hpp"
#include "Sound/TaskParameter.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void sead::ControllerMgr::calc()
{
    sead::ListNode* next = mDevices.mStartEnd.mNext;
    s32 devicesOffset = mDevicesOffset;
    for (;;) {
        s32 device = (s32)((u8*)next + -devicesOffset);
        if (device == (s32)((u8*)this + -mDevicesOffset + 0xC0)) break;
        vcall<void>(device, 0x10);
        next = (sead::ListNode*)field<s32>(device, devicesOffset + 0x4);
    }
    void** ptrs = mControllers.mPtrs;
    while (ptrs != &mControllers.mPtrs[mControllers.mPtrNum]) {
        void* ptrs2 = *ptrs;
        vcall<void>(ptrs2, 0x10);
        ptrs = &ptrs[1];
    }
}

void sead::ControllerMgr::prepare()
{
    sead::CtrController* newController;
    s32 parameter = mParameter;
    sead::ControllerMgrParameter* controllerMgrParameter = sead::DynamicCast<sead::ControllerMgrParameter>((sead::TaskParameter*)parameter);
    if (!controllerMgrParameter) {
        sead::allocatePtrArrayBuffer(&mControllers, 1, NULL, 4);
        sead::CtrDevice* device = new (NULL, 4) sead::CtrDevice(this);
        mDevices.mStartEnd.insertFront((sead::ListNode*)((u8*)device + mDevicesOffset));
        mDevices.mCount++;
        newController = new (NULL, 4) sead::CtrController(this);
        s32 ptrNum = mControllers.mPtrNum;
        if (ptrNum < mControllers.mPtrNumMax) {
            mControllers.mPtrs[ptrNum] = newController;
            mControllers.mPtrNum++;
        }
        sead::ListNode* addons = (sead::ListNode*)((u8*)newController + 0x13C);
        sead::ControllerAccelerometerAddon* addon = new (NULL, 4) sead::ControllerAccelerometerAddon((sead::Controller*)newController);
        addons->insertFront((sead::ListNode*)((u8*)addon + field<s32>(addons, 0xC)));
        field<s32>(addons, 0x8)++;
    } else {
        sead::allocatePtrArrayBuffer(&mControllers, controllerMgrParameter->mControllerNumMax, NULL, 4);
        void* setUpDelegate = controllerMgrParameter->mSetUpDelegate;
        if (setUpDelegate) vcall<void>(setUpDelegate, 0x0, (s32)this);
    }
}

sead::ControllerMgr::ControllerMgr(sead::TaskConstructArg* arg)
    : sead::CalculateTask(arg, "sead::ControllerMgr")
{
    mIsInstance = false;
    mDevices.mStartEnd.mNext = &mDevices.mStartEnd;
    mDevices.mCount = 0;
    mDevicesOffset = -1;
    mDevices.mStartEnd.mPrev = &mDevices.mStartEnd;
    mControllers.mPtrNum = 0;
    mControllers.mPtrNumMax = 0;
    mDevicesOffset = 4;
    mControllers.mPtrs = NULL;
}

sead::ControllerMgr::~ControllerMgr()
{
    if (mIsInstance) sControllerMgr = NULL;
}
