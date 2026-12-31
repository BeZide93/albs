#include "Input/ControllerAccelerometerAddon.hpp"

#include "Input/Controller.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/CtrDevice.hpp"
#include "Types.hpp"

bool sead::ControllerAccelerometerAddon::calc()
{
    sead::CtrDevice* controlDevice = mController->mMgr->getControlDevice(2);
    sead::CtrDevice* device = sead::DynamicCast<sead::CtrDevice>(controlDevice);
    s32 isValid = device->mReadFlags & 4;
    if (isValid != 0) {
        f32 x = device->mAcceleration.x;
        f32 y = device->mAcceleration.y;
        mAcceleration.z = device->mAcceleration.z;
        mAcceleration.x = x;
        mAcceleration.y = y;
        isValid = 1;
        s32 rawY = (u16)device->mAccelerometerStatus.mY;
        s32 rawZ = (u16)device->mAccelerometerStatus.mZ;
        mRaw[0] = (u16)device->mAccelerometerStatus.mX;
        mRaw[1] = rawY;
        mRaw[2] = rawZ;
    }
    mIsValid = isValid;
    return false;
}

sead::ControllerAccelerometerAddon::ControllerAccelerometerAddon(sead::Controller* controller)
{
    mListNode.mPrev = NULL;
    mController = controller;
    mListNode.mNext = NULL;
    mIsValid = false;
    mAcceleration.x = 0.0f;
    mAcceleration.y = 0.0f;
    mAcceleration.z = 0.0f;
    unkC = 1;
    mRaw[0] = 0;
    mRaw[1] = 0;
    mRaw[2] = 0;
}
