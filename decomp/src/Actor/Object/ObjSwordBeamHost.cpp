#include "Actor/Object/ObjSwordBeam.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* ObjSwordBeam::getScale()
{
    return &mScale;
}

f32* ObjSwordBeam::getMatrix()
{
    return (f32*)&mMatrix;
}
