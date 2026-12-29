#include "Cutscene/DemoMgr.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LightTables.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CameraAnimPlayer::startDemoAnimation(s32 index)
{
    f32 x;
    mFrame = 0.0f;
    ModelResource* resource = sDemoMgr->mResource;
    if (resource) {
        H3dCamera* cameras = resource->mH3dResource->mContents->mCameras[index];
        if (cameras) {
            f32 y = cameras->mPosition.y;
            f32 z = cameras->mPosition.z;
            mBasePosition.x = cameras->mPosition.x;
            mBasePosition.y = y;
            mBasePosition.z = z;
            u8 viewType = cameras->mViewType;
            if (viewType == 0) {
                memcpy((void*)mBaseView, cameras->mView, 16);
            } else if (viewType != 1 && viewType == 2) {
                memcpy((void*)mBaseView, cameras->mView, 0xC);
            }
            memcpy((void*)mBaseProjection, cameras->mProjection, 16);
        }
        mAnimation = resource->mH3dResource->mContents->mCameraAnims[index];
        mFrame = 0.0f;
    }
    updateParam();
    mIsPaused = false;
}
