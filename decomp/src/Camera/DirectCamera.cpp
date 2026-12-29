#include "Camera/DirectCamera.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"

void sead::DirectCamera::doUpdateMatrix(sead::Matrix34f* matrix)
{
    copyMatrix(matrix, &mDirectMatrix);
}
