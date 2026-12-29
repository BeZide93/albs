#include "Actor/Object/ObjWirtBeam.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* ObjWirtBeam::getScale()
{
    return &mScale;
}

f32* ObjWirtBeam::getMatrix()
{
    return (f32*)&mMatrix;
}
