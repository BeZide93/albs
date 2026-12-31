#include "Camera/CameraStackPush.hpp"

#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraController.hpp"
#include "Camera/CameraControllerBuffer.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCamera.hpp"
#include "Camera/RequestedCamera.hpp"
#include "Field/Course.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

bool CameraStack::push(CameraRequest* request, CameraView* view, sead::Vector3f* target, f32 distance, f32 addDistance, CameraParam* param, StereoCameraParam* stereoParam, f32* levelDistance, s32 addAngleX)
{
    s32 id;
    s32 isPushed;
    RequestedCamera* requestedCamera;
    s32 viewNum = mViewNum;
    s32 viewNumMax = mViewNumMax;
    if (viewNum >= viewNumMax) {
        isPushed = 0;
    } else {
        mViewNum = viewNum + 1;
        s32 viewIndex = viewNum + mFirstView;
        if (viewIndex >= viewNumMax) viewIndex -= viewNumMax;
        CameraView* keptView = &mViews[viewIndex];
        keptView->mPosition = view->mPosition;
        keptView->mAt = view->mAt;
        keptView->mFovy = view->mFovy;
        s32 stereoParamNum = mStereoParamNum;
        s32 stereoParamNumMax = mStereoParamNumMax;
        if (stereoParamNum < stereoParamNumMax) {
            mStereoParamNum = stereoParamNum + 1;
            f32 levelDistance2 = stereoParam->mLevelDistance;
            f32 factor = stereoParam->mFactor;
            f32 x = field<f32>(stereoParam, 0x8);
            s32 stereoParamIndex = stereoParamNum + mFirstStereoParam;
            if (stereoParamIndex >= stereoParamNumMax) stereoParamIndex -= stereoParamNumMax;
            StereoCameraParam* keptStereoParam = &mStereoParams[stereoParamIndex];
            keptStereoParam->mLevelDistance = levelDistance2;
            keptStereoParam->mFactor = factor;
            field<f32>(keptStereoParam, 0x8) = x;
        }
        s32 num = mNum;
        s32 numMax = mNumMax;
        if (num < numMax) {
            mNum = num + 1;
            s32 controllerIndex = num + mFirst;
            if (controllerIndex >= numMax) controllerIndex -= numMax;
            CameraControllerBuffer* controllers = mControllers;
            s32 v5 = controllerIndex * 0xF * 3;
            requestedCamera = (RequestedCamera*)((u8*)controllers + v5 * 16);
            if ((s32)((u8*)controllers + v5 * 16) != 0) {
                (f32&)id = flt(mNextId);
                new (requestedCamera) RequestedCamera(&id, target, param, distance, addDistance, levelDistance, addAngleX);
                goto L4E;
            }
        }
        requestedCamera = NULL;
    L4E:;
        mTop = requestedCamera;
        request->mId = mNextId;
        mNextId++;
        isPushed = 1;
    }
    return isPushed;
}

void CameraStack::start(CameraView* view, s32 angleY, PlayerCameraInfo* player)
{
    s32 id;
    PlayerCamera* playerCamera2;
    clear();
    s32 num = mNum;
    s32 numMax = mNumMax;
    if (num < numMax) {
        mNum = num + 1;
        s32 controllerIndex = num + mFirst;
        if (controllerIndex >= numMax) controllerIndex -= numMax;
        CameraControllerBuffer* controllers = mControllers;
        s32 v4 = controllerIndex * 0xF * 3;
        PlayerCamera* playerCamera = (PlayerCamera*)((u8*)controllers + v4 * 16);
        if ((s32)((u8*)controllers + v4 * 16) != 0) {
            id = mNextId;
            new (playerCamera) PlayerCamera(&id, true);
            playerCamera2 = playerCamera;
            goto L1C;
        }
    }
    playerCamera2 = NULL;
L1C:;
    mTop = playerCamera2;
    mNextId++;
    playerCamera2->start(view, angleY, player);
    mBlendFrames = -1;
    Course course = sStageMgr->mLocation.mCourse;
    mIsBattleStart = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
}

void MainCamera::updateMove(CameraRequest* request, sead::Vector3f* at, CameraParam* param)
{
    mStack->updateMove(request, at, param);
}

bool CameraStack::updateMove(CameraRequest* request, sead::Vector3f* at, CameraParam* param)
{
    CameraControllerBuffer* requestedCamera;
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        for (;;) {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            if (controller->unk4 == request->mId) {
                CameraControllerBuffer* cameraControllerBuffer2 = controller;
                controller = (CameraControllerBuffer*)sead::DynamicCast<RequestedCamera>((CameraController*)controller);
                requestedCamera = controller;
                if (requestedCamera) break;
            }
            index--;
            if (index < 0) return false;
        }
        ((RequestedCamera*)requestedCamera)->updateMove(at, param);
        return true;
    }
    return false;
}

void MainCamera::updateTopMove(sead::Vector3f* target, CameraParam* param)
{
    mStack->updateTopMove(target, param);
}

// Moves the camera on top if it is a requested one.
bool CameraStack::updateTopMove(sead::Vector3f* target, CameraParam* param)
{
    CameraControllerBuffer* requestedCamera;
    s32 num = mNum;
    if (num != 0) {
        s32 index = num - 1;
        s32 v2 = (num - 1) * 0xF;
        if (num - 1 >= 0) {
            for (;;) {
                CameraControllerBuffer* controller = &mControllerBuffer[index];
                if (controller->unk4 == field<s32>(this, v2 * 48 + 0x18)) {
                    CameraControllerBuffer* cameraControllerBuffer2 = controller;
                    controller = (CameraControllerBuffer*)sead::DynamicCast<RequestedCamera>((CameraController*)controller);
                    requestedCamera = controller;
                    if (requestedCamera) break;
                }
                index--;
                if (index < 0) return false;
            }
            ((RequestedCamera*)requestedCamera)->updateMove(target, param);
            return true;
        }
    }
    return false;
}

void MainCamera::addFocus(sead::Vector3f* position, s32 priority)
{
    mStack->addFocus(position, priority);
}

void CameraStack::addFocus(sead::Vector3f* position, s32 priority)
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            CameraControllerBuffer* cameraControllerBuffer2 = controller;
            controller = (CameraControllerBuffer*)sead::DynamicCast<PlayerCamera>((CameraController*)controller);
            CameraControllerBuffer* playerCamera = controller;
            if (playerCamera) ((PlayerCamera*)playerCamera)->addFocus(position, priority);
            index--;
        } while (index >= 0);
    }
}

void MainCamera::addFocusInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance)
{
    mStack->addFocusInDistance(position, priority, maxDistance);
}

void CameraStack::addFocusInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance)
{
    s32 num = mNum;
    s32 index = num - 1;
    if (num - 1 >= 0) {
        do {
            CameraControllerBuffer* controller = &mControllerBuffer[index];
            CameraControllerBuffer* cameraControllerBuffer2 = controller;
            controller = (CameraControllerBuffer*)sead::DynamicCast<PlayerCamera>((CameraController*)controller);
            CameraControllerBuffer* playerCamera = controller;
            if (playerCamera) ((PlayerCamera*)playerCamera)->addFocusInDistance(position, priority, maxDistance);
            index--;
        } while (index >= 0);
    }
}
