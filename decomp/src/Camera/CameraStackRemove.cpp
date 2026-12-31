#include "Camera/CameraController.hpp"
#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CameraStack::hold()
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            if (controller) vcall<void>(controller, 0x18);
            index--;
        } while (index >= 0);
    }
}

void MainCamera::release()
{
    mStack->release();
}

void CameraStack::release()
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            if (controller) vcall<void>(controller, 0x1C);
            index--;
        } while (index >= 0);
    }
}

bool CameraStack::remove(bool* outWasTop, CameraRequest* request)
{
    CameraControllerBuffer* controller;
    f32 x;
    if (request->mId != 0) {
        if (mIsBattleStart && mTop) {
            mIsBattleStart = false;
            mBlendFrames = 0x41;
            sead::Vector3f* at = sCameraMgr->getAt();
            mBlendAt.x = at->x;
            mBlendAt.y = at->y;
            mBlendAt.z = at->z;
        }
        s32 index = mNum - 1;
        if (index >= 0) {
            s32 id = request->mId;
            for (;;) {
                controller = &mControllerBuffer[index];
                if (controller->unk4 == id) break;
                index--;
                if (index < 0) goto LCF;
            }
            vcall<void>(controller, 0x8);
            *outWasTop = mNum - 1 == index ? 1 : 0;
            s32 num = mNum;
            s32 controllerIndex = index;
            if (num > 0 && controllerIndex >= 0 && controllerIndex < num) {
                if (num - 1 > controllerIndex) {
                    do {
                        s32 first = mFirst;
                        s32 numMax = mNumMax;
                        s32 nextControllerIndex = controllerIndex + 1;
                        s32 toController = first + controllerIndex;
                        if (numMax <= toController) toController -= numMax;
                        s32 fromController = first + nextControllerIndex;
                        if (numMax <= fromController) fromController -= numMax;
                        CameraControllerBuffer* controllers = mControllers;
                        memcpy(&controllers[toController], &controllers[fromController], 0x2D0);
                        controllerIndex++;
                    } while (mNum - 1 > controllerIndex);
                }
                mNum--;
            }
            CameraControllerBuffer* num2 = (CameraControllerBuffer*)mNum;
            CameraControllerBuffer* cameraControllerBuffer2 = num2;
            if ((s32)cameraControllerBuffer2 < 0) num2 = mControllers;
            if (!cameraControllerBuffer2) {
                mTop = NULL;
            } else {
                if ((s32)cameraControllerBuffer2 > 0) {
                    s32 numMax2 = mNumMax;
                    s32 topIndex = (s32)((u8*)num2 + mFirst - 0x1);
                    if (numMax2 <= topIndex) topIndex -= numMax2;
                    num2 = &mControllers[topIndex];
                }
                mTop = (CameraController*)num2;
                CameraController* top = mTop;
                top->resume();
                s32 viewIndex = index - 1;
                if (viewIndex >= 0) {
                    s32 viewNum = mViewNum;
                    if (viewNum > viewIndex) {
                        s32 stereoParamNum = mStereoParamNum;
                        s32 stereoParamIndex = viewNum > viewIndex + 1 ? viewIndex + 1 : viewIndex;
                        if (stereoParamNum > 0 && stereoParamIndex >= 0 && stereoParamIndex < stereoParamNum) {
                            if (stereoParamNum - 1 > stereoParamIndex) {
                                do {
                                    s32 firstStereoParam = mFirstStereoParam;
                                    s32 stereoParamNumMax = mStereoParamNumMax;
                                    s32 nextStereoParamIndex = stereoParamIndex + 1;
                                    s32 toStereoParam = firstStereoParam + stereoParamIndex;
                                    if (stereoParamNumMax <= toStereoParam) toStereoParam -= stereoParamNumMax;
                                    s32 fromStereoParam = firstStereoParam + nextStereoParamIndex;
                                    if (stereoParamNumMax <= fromStereoParam) fromStereoParam -= stereoParamNumMax;
                                    s32 v18 = toStereoParam * 3;
                                    StereoCameraParam* stereoParams = mStereoParams;
                                    stereoParamIndex++;
                                    StereoCameraParam* stereoCameraParam = &stereoParams[fromStereoParam];
                                    s32 factor = bits(stereoCameraParam->mFactor);
                                    s32 v19 = field<s32>(stereoCameraParam, 0x8);
                                    field<s32>(stereoParams, v18 * 4) = bits(stereoCameraParam->mLevelDistance);
                                    s32 v20 = (s32)((u8*)stereoParams + v18 * 4);
                                    field<s32>(v20, 0x4) = factor;
                                    field<s32>(v20, 0x8) = v19;
                                } while (mStereoParamNum - 1 > stereoParamIndex);
                            }
                            mStereoParamNum--;
                        }
                        s32 viewNum2 = mViewNum;
                        if (viewNum2 > 0 && viewIndex >= 0 && viewNum2 > viewIndex) {
                            if (viewNum2 - 1 > viewIndex) {
                                do {
                                    s32 firstView = mFirstView;
                                    s32 viewNumMax = mViewNumMax;
                                    s32 nextViewIndex = viewIndex + 1;
                                    s32 toViewIndex = firstView + viewIndex;
                                    if (viewNumMax <= toViewIndex) toViewIndex -= viewNumMax;
                                    s32 fromViewIndex = firstView + nextViewIndex;
                                    if (viewNumMax <= fromViewIndex) fromViewIndex -= viewNumMax;
                                    CameraView* views = mViews;
                                    CameraView* fromView = &views[fromViewIndex];
                                    CameraView* toView = &views[toViewIndex];
                                    viewIndex++;
                                    toView->mPosition = fromView->mPosition;
                                    toView->mAt = fromView->mAt;
                                    toView->mFovy = fromView->mFovy;
                                } while (mViewNum - 1 > viewIndex);
                            }
                            mViewNum--;
                        }
                    }
                }
            }
            request->mId = 0;
            return true;
        }
    LCF:;
        request->mId = 0;
    }
    return false;
}
