#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Types.hpp"

void CameraMgr::setNear(f32 near)
{
    MainCamera* camera = sCameraMgr->mCamera;
    if (camera) {
        camera->mProjection.mNear = near;
        camera->mProjection.mIsDirty = true;
    }
}

void CameraAnimPlayer::calc()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 b30[4];
    sead::Vector3f at;
    f32 x;
    s32 isStarted;
    H3dCameraAnimation* isPaused = (H3dCameraAnimation*)mIsPaused;
    if (!isPaused) {
        isPaused = mAnimation;
        if (isPaused) {
            if (!mIsStarted) {
                CameraMgr* sCameraMgr2 = sCameraMgr;
                if (sCameraMgr2) {
                    MainCamera* camera = sCameraMgr2->mCamera;
                    if (camera) {
                        field<f32>(b30, 0x4) = -1.0f;
                        field<f32>(b30, 0x8) = 0.0f;
                        field<f32>(b30, 0xC) = -1.0f;
                        vector.setAdd(mAt, mOffset);
                        f32 y = vector.y;
                        f32 z = vector.z;
                        at.x = vector.x;
                        at.y = y;
                        at.z = z;
                        if (camera->moveTo(&mRequest, &at, &mParam, 0, 0, (sead::Vector3f*)((s32)b30 + 4))) {
                            isStarted = 1;
                            goto L4C;
                        }
                    }
                }
                isStarted = 0;
            L4C:;
                mIsStarted = isStarted;
                return;
            }
            mFrame += mSpeed;
            updateParam();
            isPaused = (H3dCameraAnimation*)sCameraMgr;
            MainCamera* mainCamera = (MainCamera*)field<s32>(isPaused, 0x18);
            if (mainCamera) {
                ((sead::Vector3f*)b30)->setAdd(mAt, mOffset);
                copy<3>(&vector2, b30);
                mainCamera->updateMove(&mRequest, &vector2, &mParam);
                isPaused = (H3dCameraAnimation*)&mainCamera->mLookAtCamera.mUp;
                mainCamera->mLookAtCamera.mUp = mUp;
                ((sead::Vector3f*)isPaused)->normalize();
            }
        }
    }
}
