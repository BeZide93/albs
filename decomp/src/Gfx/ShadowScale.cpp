#include "Actor/Actor.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"

void Shadow::updateScale()
{
    sead::Vector3f* vector3f = &mActor->mStartScale;
    ShadowVolume* volume = mVolume;
    volume->mIsScaleChanged = true;
    multiplyComponents(&volume->mScale, vector3f, &mScale);
}
