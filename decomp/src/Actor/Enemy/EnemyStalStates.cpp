#include "Actor/Enemy/EnemyStalStates.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyStal.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/HitKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EnemyStal::executeAttack()
{
    f32 animFrame3 = getAnimFrame();
    if ((u32)(bits(animFrame3) + (s32)(s32)0xBF800000) <= 0x1100000) {
        f32 jumpPhase = (animFrame3 - 4.0f) * 0.071428575f * 2.0f - 1.0f;
        mModelOffset.y = (1.0f - jumpPhase * jumpPhase) * 2.2f;
        f32 speed = mSpeed;
        mSpeed = speed + (0.05f - speed) * 0.5f;
    } else {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        walkTo(playerPosition, sEnemyStalTurnSpeed, mSpeed, 0.1f);
        f32 speed2 = mSpeed;
        mSpeed = speed2 + -speed2 * 0.5f;
    }
    setVelocity(mAngle, mSpeed);
    applyGravity(&mVelocity.y, true, getGravity());
}

void EnemyStal::enterDie()
{
    die(-1);
}

void EnemyStal::enterFake()
{
    disableAttack();
    mEnemyFlags &= ~2;
    playAnim(5, -1, 0);
    mHitCallback = (EnemyBaseDelegate*)&mWakeDelegate;
}

void EnemyStal::enterMove()
{
    mEnemyFlags |= 2;
    playAnim(2, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyStal::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Fake) {
        mStateMachine.change(mLife <= 0 ? 4 : 2);
        return;
    }
    f32 y = mModelOffset.y;
    mModelOffset.y = y + -y * 0.1f;
}

bool EnemyStal::onWakeContact(ContactInfo* contact)
{
    s32 isWoken;
    if (contact->mOtherAttr->mHitKind != cHitKind_Body) {
        isWoken = 0;
    } else {
        if ((u8)mStateMachine.mState == cState_Fake) mStateMachine.change(cState_Move);
        isWoken = 1;
    }
    return isWoken;
}
