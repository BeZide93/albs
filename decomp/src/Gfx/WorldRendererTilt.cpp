#include "Gfx/WorldRendererTilt.hpp"

#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The models lean back, so that more than their heads is seen from above: how much depends on the pitch of the camera.
void WorldRenderer::updateTilt(sead::LookAtCamera* camera)
{
    s32 buffer[10];
    s32 pitch;
    s32 isTilted = 0;
    camera->getLookVectorByMatrix((sead::Vector3f*)((s32)buffer + 0x14));
    f32 lookX = field<f32>(buffer, 0x14);
    f32 x2 = field<f32>(buffer, 0x18);
    f32 x3 = field<f32>(buffer, 0x1C);
    f32 x4 = __builtin_sqrtf(lookX * lookX + x3 * x3);
    if (x4 == 0.0f && x2 == 0.0f) {
        pitch = 0;
    } else if (!(x4 >= 0.0f)) {
        if (!(x2 >= 0.0f)) {
            if (!(x4 <= x2)) {
                pitch = (s32)(s32)0xC0000000 - atanTable(x4 / x2);
            } else {
                pitch = atanTable(x2 / x4) + (s32)(s32)0x80000000;
            }
        } else if (!(-x4 >= x2)) {
            pitch = atanTable(-x4 / x2) + 0x40000000;
        } else {
            pitch = (s32)(s32)0x80000000 - atanTable(x2 / -x4);
        }
    } else if (!(x2 >= 0.0f)) {
        if (!(x4 >= -x2)) {
            pitch = atanTable(x4 / -x2) + (s32)(s32)0xC0000000;
        } else {
            pitch = -atanTable(-x2 / x4);
        }
    } else if (!(x4 >= x2)) {
        pitch = 0x40000000 - atanTable(x4 / x2);
    } else {
        pitch = atanTable(x2 / x4);
    }
    s32 startPitch = sTiltStartPitch;
    s32 angleMax = sTiltAngleMax;
    s32 endPitch = sTiltEndPitch;
    s32 angle = 0;
    if (pitch > startPitch) {
        if (endPitch <= pitch) {
            angle = angleMax;
        } else if (endPitch != startPitch) {
            angle = toInt((f32)angleMax * (f32)(pitch - startPitch) / (f32)(endPitch - startPitch));
        }
    }
    sead::Matrix33f* matrix33f = (sead::Matrix33f*)-angle;
    mTiltAngle = (s32)matrix33f;
    if (0 == angle) {
        mTiltMatrix.m[0][0] = 1.0f;
        mTiltMatrix.m[0][1] = 0.0f;
        mTiltMatrix.m[0][2] = 0.0f;
        mTiltMatrix.m[1][0] = 0.0f;
        mTiltMatrix.m[1][1] = 1.0f;
        mTiltMatrix.m[1][2] = 0.0f;
        mTiltMatrix.m[2][0] = 0.0f;
        mTiltMatrix.m[2][1] = 0.0f;
        mTiltMatrix.m[2][2] = 1.0f;
    } else {
        camera->getUpVectorByMatrix(&mTiltFront);
        mTiltFront.y = 0.0f;
        mTiltFront.normalize();
        camera->getRightVectorByMatrix(&mTiltAxis);
        makeQuat((sead::Quatf*)buffer, &mTiltAxis, mTiltAngle);
        matrix33f = &mTiltMatrix;
        makeMatrix(matrix33f, (sead::Quatf*)buffer);
        isTilted = 1;
    }
    mIsTilted = isTilted;
}
