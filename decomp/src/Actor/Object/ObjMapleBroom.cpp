#include "Actor/Object/ObjMapleBroom.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix34.hpp"
#include "Types.hpp"

void ObjMapleBroom::calc()
{

}

ObjMapleBroom::ObjMapleBroom(ActorParam* param)
    : Actor(param)
{
    f32 x;
    mModel = NULL;
    mShadow = createShadow(0);
    mAngleX = 0;
    mAngleZ = 0;
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    mAngleX = param->mAngleX;
    mAngle = param->mAngleY;
    mAngleZ = param->mAngleZ;
    actorModel->mFlags |= 0x40000000;
    makeRotation(&actorModel->mMatrix, mAngleX, mAngle, mAngleZ);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

ObjMapleBroom::~ObjMapleBroom()
{

}
