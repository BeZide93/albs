#include "Actor/Object/ObjKinSta10.hpp"

void ObjKinSta10::executeErase()
{

}

void ObjKinSta10::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjKinSta10::enterErase()
{
    mIsDead = true;
}
