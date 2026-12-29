#include "Actor/Object/ObjZoraFire.hpp"
#include "Collision/CollisionShape.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjZoraFire::executeErase()
{

}

void ObjZoraFire::enterErase()
{
    mIsDead = true;
    playSE(sead::SafeString("SE_ZoraFire_DISAPPEAR"), NULL);
}

void ObjZoraFire::executeAttackPlayer()
{
    f32 x;
    mPosition.setAdd(mPosition, mStep);
    f32 y = mPosition.y;
    f32 targetHeight = mTargetHeight;
    if (y < targetHeight) {
        f32 height = y + 0.16f;
        if (height > targetHeight) height = targetHeight;
        mPosition.y = height;
    }
    checkMove();
    CollisionShape* shape = mShape;
    f32 y2 = mPosition.y;
    f32 x10 = field<f32>(shape, 0x5C);
    f32 z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = y2 - x10 * 0.5f;
    shape->mPosition.z = z;
    mShape->update();
    if ((s32)mStateMachine.mTimer > 0xF0) mStateMachine.change(cState_Erase);
    playSE2(sead::SafeString("SE_ZoraFire_FLY"), NULL);
}
