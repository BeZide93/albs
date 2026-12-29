#include "Gfx/DirectProjection.hpp"

#include "Gfx/DevicePosture.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/OrthoProjectionParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/CopyMatrix44.hpp"
#include "Math/SinCos.hpp"
#include "System/StaticInitializersMojBarrier.hpp"

sead::DirectProjection::DirectProjection()
{
    mIsDirty = true;
    mIsDeviceDirty = true;
    mDevicePosture = (DevicePosture)sDefaultDevicePosture;
    mDeviceZScale = sDefaultDeviceZScale;
    mDeviceZOffset = sDefaultDeviceZOffset;
    nn::math::MTX44Copy(&mDirectMatrix, &sIdentityMatrix44);
    mIsDirty = true;
}

void sead::DirectProjection::vf08()
{

}

void sead::DirectProjection::doUpdateMatrix(sead::Matrix44f* matrix)
{
    copyMatrix(matrix, &mDirectMatrix);
}
