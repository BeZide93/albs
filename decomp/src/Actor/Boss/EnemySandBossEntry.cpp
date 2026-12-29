#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Types.hpp"

// Only a hit during the beam stuns it.
bool EnemySandBoss::onHit(ContactInfo* contact)
{
    if ((u8)mStateMachine.mState == cState_Beam) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr && otherAttr->mDamage != 0 && mStateTimer.mTime > 0x3C) mStateMachine.change(cState_Stun);
    }
    return EnemyBase::onHit(contact);
}

void EnemySandBoss::executeEntry()
{
    mBossEvent.updateEntry();
    setAnimSpeed(1.0f);
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else if (isAnimEnd()) {
        mStateMachine.change(cState_EntryWait);
    }
    s32 framesLeft = mStateTimer.mDuration - mStateTimer.mTime;
    if (framesLeft <= 1) framesLeft = 1;
    f32 y = mPosition.y;
    mPosition.y = y + (mUpperHeight - y) * (1.0f / (f32)framesLeft);
}
