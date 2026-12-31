#include "Gfx/FrameBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/OrthoProjectionParts.hpp"
#include "Gfx/Viewport.hpp"
#include "Types.hpp"

void sead::Viewport::setByFrameBuffer(sead::FrameBuffer* frameBuffer)
{
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 x3;
    switch (mDevicePosture) {
    case 0: case 3: case 4: case 5:
        x = frameBuffer->mVirtualSize.x;
        y = frameBuffer->mVirtualSize.y;
        x2 = y;
        if (0.0f < x) {
            mMin.x = 0.0f;
        } else {
            mMin.x = x;
            x = 0.0f;
        }
        mMax.x = x;
        if (0.0f < x2) goto L17;
        break;
    case 1: case 2:
        y2 = frameBuffer->mVirtualSize.y;
        y = frameBuffer->mVirtualSize.x;
        x3 = y;
        if (0.0f < y2) {
            mMin.x = 0.0f;
        } else {
            mMin.x = y2;
            y2 = 0.0f;
        }
        mMax.x = y2;
        if (0.0f < x3) goto L17;
        break;
    default:
        return;
    }
    mMin.y = y;
    mMax.y = 0.0f;
    return;
L17:;
    mMin.y = 0.0f;
    mMax.y = y;
}

sead::Viewport::Viewport(sead::FrameBuffer* frameBuffer)
{
    f32 x;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mDevicePosture = sDefaultDevicePosture;
    setByFrameBuffer(frameBuffer);
}

sead::Viewport::Viewport()
{
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    f32 x3;
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    u8 sDefaultDevicePosture2 = sDefaultDevicePosture;
    mDevicePosture = sDefaultDevicePosture2;
    sead::FrameBuffer* sCurrentFrameBuffer2 = sCurrentFrameBuffer;
    if (!sCurrentFrameBuffer2) {
        mMin.x = 0.0f;
        mMax.x = 32.0f;
        mMin.y = 0.0f;
        mMax.y = 32.0f;
        return;
    }
    switch (sDefaultDevicePosture2) {
    case 0: case 3: case 4: case 5:
        x = sCurrentFrameBuffer2->mVirtualSize.x;
        y = sCurrentFrameBuffer2->mVirtualSize.y;
        x2 = y;
        if (0.0f < x) {
            mMin.x = 0.0f;
        } else {
            mMin.x = x;
            x = 0.0f;
        }
        mMax.x = x;
        if (0.0f < x2) goto L2D;
        break;
    case 1: case 2:
        y2 = sCurrentFrameBuffer2->mVirtualSize.y;
        y = sCurrentFrameBuffer2->mVirtualSize.x;
        x3 = y;
        if (0.0f < y2) {
            mMin.x = 0.0f;
        } else {
            mMin.x = y2;
            y2 = 0.0f;
        }
        mMax.x = y2;
        if (0.0f < x3) goto L2D;
        break;
    default:
        return;
    }
    mMin.y = y;
    mMax.y = 0.0f;
    return;
L2D:;
    mMin.y = 0.0f;
    mMax.y = y;
}
