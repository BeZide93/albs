#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundLink.hpp"
#include "Types.hpp"

sead::OrthoCamera::OrthoCamera(sead::OrthoProjection* projection)
{
    f32 right = projection->mRight;
    f32 near = projection->mNear;
    f32 centerX = (projection->mLeft + right) * 0.5f;
    f32 centerY = (projection->mTop + projection->mBottom) * 0.5f;
    f32 top = projection->mTop;
    f32 bottom = projection->mBottom;
    f32 width = projection->mLeft + right;
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix);
    mPosition.z = near;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mPosition.x = centerX;
    mPosition.y = centerY;
    mAt.x = width * 0.5f;
    mAt.y = (top + bottom) * 0.5f;
    mAt.z = near - 1.0f;
    mUp.normalize();
}

sead::OrthoCamera::OrthoCamera(sead::Vector2f* position, f32 z)
{
    f32 x = position->x;
    f32 y = position->y;
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix);
    mPosition.x = x;
    mPosition.y = y;
    mPosition.z = z;
    mAt.x = x;
    mAt.y = y;
    mAt.z = z - 1.0f;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mUp.normalize();
}

sead::OrthoCamera::OrthoCamera()
{
    f32 x;
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix);
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 1.0f;
    mAt.x = 0.0f;
    mAt.y = 0.0f;
    mAt.z = 0.0f;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mUp.normalize();
}
