#include "Camera/CameraMgr.hpp"

#include "Camera/CameraBase.hpp"
#include "Camera/MainCamera.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "Scene/TaskRenderScene.hpp"
#include "Types.hpp"

MainCamera::MainCamera(CameraMgr* a1)
    : CameraBase(0.2f, 40.0f, sMainCameraFovy, (field<f32>((&sTaskRender->mTopViewport->mMin), 0x8) - (&sTaskRender->mTopViewport->mMin)->x) / (field<f32>((&sTaskRender->mTopViewport->mMin), 0xC) - (&sTaskRender->mTopViewport->mMin)->y))
{
    mSceneParam = NULL;
    mTargetLevelDistance = 0.0f;
    mLevelDistanceFrames = 0;
    copy<2>((u8*)this + 0x1E4, (void*)sVector3iZero);
    copy<2>((u8*)this + 0x1EC, (void*)sVector3iZero);
    mSceneParamRequest = 0;
    sWorldRenderer->setProjection(&mProjection);
    sWorldRenderer->setLookAtCamera(&mLookAtCamera);
}

MainCamera::~MainCamera()
{

}
