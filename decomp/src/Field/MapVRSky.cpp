#include "Field/MapVRSky.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "Types.hpp"

void MapVRSky::postCalc(s32 result)
{
    sead::Matrix33f rotation;
    s32 angle = mRotation + sMapVRSkyTurnSpeed;
    mRotation = angle;
    makeRotationXYZ(&rotation, 0, angle, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, &rotation, &mPosition);
    mModel->updateMatrix();
    Actor::postCalc(result);
}

MapVRSky::~MapVRSky()
{

}
