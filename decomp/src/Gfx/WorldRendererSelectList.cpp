#include "Camera/DirectCamera.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void WorldRenderer::selectList(s32 list)
{
    sead::ListImpl* listImpl;
    StereoRenderCamera* cameras = mCameras[safeIndex(list, 3)];
    mRenderContext.mViewMatrix = &((s32)(cameras->mFlags & 1) != 0 ? &cameras->mDirectCamera : (sead::DirectCamera*)&cameras->mLookAtCamera)->mMatrix;
    if (list == 0) {
        mCurrentDrawables = (sead::PtrArrayImpl*)&mDrawables;
    } else {
        if (list == 1) {
            listImpl = &mAfterEffectDrawables;
        } else {
            if (list != 2) goto L1E;
            listImpl = &mAfterLayoutDrawables;
        }
        mCurrentList = listImpl;
    }
L1E:;
    mCurrentCommandList = mCommandLists[safeIndex(list, 3)];
}
