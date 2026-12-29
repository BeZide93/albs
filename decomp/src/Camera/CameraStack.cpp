#include "Camera/CameraController.hpp"
#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraStack.hpp"
#include "Net/CrossMgrRequest.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void CameraStack::clear()
{
    while (mNum > 0) {
        CameraController* top = mTop;
        if (top) {
            top->end();
            if (mNum <= 0) goto L12;
        }
        mNum--;
    L12:;
        CameraControllerBuffer* num = (CameraControllerBuffer*)mNum;
        CameraControllerBuffer* cameraControllerBuffer = num;
        if ((s32)cameraControllerBuffer < 0) num = mControllers;
        if (!cameraControllerBuffer) {
            mTop = NULL;
        } else {
            if ((s32)cameraControllerBuffer >= 0) {
                s32 numMax = mNumMax;
                s32 topIndex = (s32)((u8*)num + mFirst - 0x1);
                if (numMax <= topIndex) topIndex -= numMax;
                num = &mControllers[topIndex];
            }
            mTop = (CameraController*)num;
            vcall<void>(num, 0x14);
            s32 viewNum = mViewNum;
            if (viewNum > 0) mViewNum = viewNum - 1;
            s32 stereoParamNum = mStereoParamNum;
            if (stereoParamNum > 0) mStereoParamNum = stereoParamNum - 1;
        }
    }
}

CameraStack::CameraStack()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mNextId = 1;
    mFirst = 0;
    mNum = 0;
    mControllers = &mControllerBuffer[0];
    mNumMax = 5;
    mTop = NULL;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mViewBuffer, (void*)&constructCameraView, 0x1C, 4);
    mFirstView = 0;
    mViewNum = 0;
    mViews = &mViewBuffer[0];
    mViewNumMax = 4;
    mFirstStereoParam = 0;
    mStereoParamNum = 0;
    mStereoParams = &mStereoParamBuffer[0];
    mStereoParamNumMax = 4;
}

CameraStack::~CameraStack()
{
    clear();
}
