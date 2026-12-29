#include "Camera/CameraStackView.hpp"

#include "Actor/ActorModel.hpp"
#include "Camera/CameraController.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/MainCamera.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool CameraStack::getPrevView(CameraView* outView, StereoCameraParam* outStereoParam)
{
    s32 hasView;
    StereoCameraParam* stereoParam;
    s32 viewNum = mViewNum;
    if (viewNum <= 0) {
        hasView = 0;
    } else {
        s32 viewNumMax = mViewNumMax;
        s32 index = viewNum + mFirstView - 1;
        if (viewNumMax <= index) index -= viewNumMax;
        CameraView* view = &mViews[index];
        outView->mPosition = view->mPosition;
        outView->mAt = view->mAt;
        outView->mFovy = view->mFovy;
        s32 stereoParamNum = mStereoParamNum;
        if (stereoParamNum <= 0) {
            stereoParam = mStereoParams;
        } else {
            s32 stereoParamNumMax = mStereoParamNumMax;
            StereoCameraParam* allStereoParams = mStereoParams;
            s32 stereoIndex = stereoParamNum + mFirstStereoParam - 1;
            if (stereoParamNumMax <= stereoIndex) stereoIndex -= stereoParamNumMax;
            stereoParam = &allStereoParams[stereoIndex];
        }
        f32 levelDistance = stereoParam->mLevelDistance;
        f32 factor = stereoParam->mFactor;
        field<s32>(outStereoParam, 0x8) = field<s32>(stereoParam, 0x8);
        outStereoParam->mLevelDistance = levelDistance;
        outStereoParam->mFactor = factor;
        hasView = 1;
    }
    return hasView;
}

f32 MainCamera::getDistance()
{
    return mStack->getDistance();
}

f32 CameraStack::getDistance()
{
    CameraController* top = mTop;
    return top->getDistance();
}

sead::Matrix34f* DemoActor::getNodeMatrix(s32 node)
{
    return &mModel->mSkeletonState->mMatrices[node];
}
