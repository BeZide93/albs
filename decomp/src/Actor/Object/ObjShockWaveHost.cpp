#include "Actor/Object/ObjShockWave.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

sead::Vector3f* ObjShockWave::getScale()
{
    return &mScale;
}

f32* ObjShockWave::getMatrix()
{
    return (f32*)&mMatrix;
}
