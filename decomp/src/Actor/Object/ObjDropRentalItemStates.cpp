#include "Actor/ActorModel.hpp"
#include "Actor/Object/ObjDropRentalItem.hpp"
#include "Types.hpp"

void ObjDropRentalItem::exitDrop(s32 next)
{

}

void ObjDropRentalItem::enterDrop()
{
    f32 speed;
    f32 speedY;
    mModel->setVisible(true);
    mDropTimer.mDuration = 0x46;
    mDropTimer.mRate = 0.014285714f;
    mDropTimer.mTime = 0;
    if ((u16)mArgs[1] == 0) {
        speed = 0.075f;
        speedY = 0.25f;
    } else {
        speed = 0.03f;
        speedY = 0.2f;
    }
    mSpeed = speed;
    mVelocity.y = speedY;
    mBounceNum = 0;
}
