#include "Field/MapVRSimple.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MapVRSimple::postCalc(s32 result)
{
    if (field<s32>(this, 0x414) == 0) {
        sead::Vector3f* position = sCameraMgr->getPosition();
        f32 x = position->x;
        f32 z = position->z;
        ActorModel* model = mModel;
        f32 height = mHeight;
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][0] = 1.0f;
        model->mMatrix.m[0][1] = 0.0f;
        model->mMatrix.m[0][2] = 0.0f;
        model->mMatrix.m[1][0] = 0.0f;
        model->mMatrix.m[1][1] = 1.0f;
        model->mMatrix.m[1][2] = 0.0f;
        model->mMatrix.m[2][0] = 0.0f;
        model->mMatrix.m[0][3] = x;
        model->mMatrix.m[1][3] = height;
        model->mMatrix.m[2][3] = z;
        model->mMatrix.m[2][1] = 0.0f;
        model->mMatrix.m[2][2] = 1.0f;
        mModel->updateMatrix();
    }
    Actor::postCalc(result);
}

MapVRSimple::~MapVRSimple()
{

}
