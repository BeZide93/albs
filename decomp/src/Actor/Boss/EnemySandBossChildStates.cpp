#include "Actor/Boss/EnemySandBossChild.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"

bool EnemySandBossChild::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mLayer == 3) return false;
    return EnemyBase::onHit(contact);
}

void EnemySandBossChild::enterDie()
{
    die(-1);
}

void EnemySandBossChild::enterMove()
{
    sead::Vector3f velocity;
    mMovePitch = mPitch;
    velocity.setMul(mForward, 0.14f);
    mVelocity = velocity;
    setAnimSpeed(1.0f);
    mStateTimer.mDuration = 0x1F4;
    mStateTimer.mRate = 0.002f;
    mStateTimer.mTime = 0;
}
