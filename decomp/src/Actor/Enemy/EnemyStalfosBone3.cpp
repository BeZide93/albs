#include "Actor/Enemy/EnemyStalfosBone.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool EnemyStalfosBone::onWallContact(ContactInfo* contact)
{
    mBounceDirection = contact->mNormal;
    return onCollide(contact);
}

void EnemyStalfosBone::executeDie()
{
    mEnemyFlags |= 0x2000;
}

void EnemyStalfosBone::executeFree()
{
    f32 x;
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer >= 2) {
        if ((s32)timer == 2) {
            mVelocity.x = mBounceDirection.x;
            mVelocity.y = 0.0f;
            mVelocity.z = mBounceDirection.z;
            mVelocity.normalize();
            mVelocity.setMul(mVelocity, 0.06f);
            mVelocity.y = 0.80999994f;
        }
        f32 x8 = mVelocity.z * 0.99f;
        mVelocity.x *= 0.99f;
        mVelocity.z = x8;
        f32 angleSpeed = (f32)mAngleSpeed * 0.98f;
        s32 v2 = toInt(angleSpeed);
        if ((f32)v2 != angleSpeed && !(0.0f <= angleSpeed)) v2--;
        mAngleSpeed = v2;
        f32 pitchSpeed = (f32)mPitchSpeed * 0.98f;
        s32 v3 = toInt(pitchSpeed);
        f32 x11 = (f32)v3;
        f32 x12 = pitchSpeed;
        if (x11 != x12) {
            x11 = 0.0f;
            x12 = pitchSpeed;
        }
        if (!(x11 <= x12)) v3--;
        mPitchSpeed = v3;
        f32 velocityY = mVelocity.y - 0.038999997f;
        if (velocityY < -0.8f) velocityY = -0.8f;
        mVelocity.y = velocityY;
        mScale = 0.25f * (mPosition.y - mBounceHeight - 0.0f) / 4.0f + 1.0f;
        if ((s32)mStateMachine.mTimer > 0x14 && (isOnGround() || isOnWall())) mStateMachine.change(cState_Die);
    }
}
