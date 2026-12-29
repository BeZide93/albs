#include "Actor/Enemy/EnemyZoraStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Enemy/EnemyZoraBase.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyZoraBase::executeAttackWait()
{
    if ((s32)mStateMachine.mTimer == 0xC8) mStateMachine.change(cState_Disappear);
}

void EnemyZoraBase::enterAppear()
{
    mEnemyFlags |= 2;
    mParts.showShadows(true);
    playAnim(1, -1, 0);
    EaseOutAngle* ease = mEase;
    ease->mFrom = 0.0f;
    ease->mTo = 1.0f;
    ease->mStep = 0.07f;
    ease->mValue = 0.0f;
    ease->mProgress = 0.0f;
    EaseOutAngle* ease2 = mEase;
    ease2->mValue = ease2->mFrom;
    ease2->mProgress = 0.0f;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyKu) {
        playSE(sead::SafeString("SE_Zora_APPEAR"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Ku_APPEAR"), NULL);
}

void EnemyZoraBase::enterAttack()
{
    playAnim(4, -1, 0);
}

void EnemyZoraBase::enterRotate()
{
    sead::Vector3f toTarget;
    sead::Vector3f delta;
    sead::Vector3f* target;
    playAnim(2, -1, 0);
    if (!mTargetsPlayer) {
        target = &mTargetPoint;
    } else {
        target = Actor::getPlayerPosition();
    }
    delta.setSub(*target, mPosition);
    toTarget = delta;
    s32 targetAngle = angleOf(toTarget);
    mTargetAngle = targetAngle;
    EaseOutAngle* ease = mEase;
    s32 angle = mAngle;
    ease->mEndAngle = targetAngle;
    ease->mStartAngle = angle;
    ease->mFrom = 0.0f;
    ease->mTo = 1.0f;
    ease->mStep = 0.059999995f;
    ease->mValue = 0.0f;
    ease->mProgress = 0.0f;
    EaseOutAngle* ease2 = mEase;
    ease2->mValue = ease2->mFrom;
    ease2->mProgress = 0.0f;
}

void EnemyZoraBase::enterPreWait()
{
    playAnim(1, -1, 0);
    setAnimFrame(0.0f);
    setAnimSpeed(0.0f);
}

void EnemyZoraBase::enterReRotate()
{
    sead::Vector3f toTarget;
    sead::Vector3f delta;
    sead::Vector3f* target;
    playAnim(3, -1, 0);
    if (!mTargetsPlayer) {
        target = &mTargetPoint;
    } else {
        target = Actor::getPlayerPosition();
    }
    delta.setSub(*target, mPosition);
    toTarget = delta;
    s32 targetAngle = angleOf(toTarget);
    mTargetAngle = targetAngle;
    EaseOutAngle* ease = mEase;
    s32 angle = mAngle;
    ease->mEndAngle = targetAngle;
    ease->mStartAngle = angle;
    ease->mFrom = 0.0f;
    ease->mTo = 1.0f;
    ease->mStep = 0.059999995f;
    ease->mValue = 0.0f;
    ease->mProgress = 0.0f;
    EaseOutAngle* ease2 = mEase;
    ease2->mValue = ease2->mFrom;
    ease2->mProgress = 0.0f;
}

void EnemyZoraBase::enterReaction()
{
    if (mLife > 0) {
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyKu) {
            playSE(sead::SafeString("SE_Zora_V_DAMAGE"), NULL);
            return;
        }
        playSE(sead::SafeString("SE_Ku_V_DAMAGE"), NULL);
        return;
    }
    s32 actorId2 = getActorId();
    if (actorId2 != cActorId_EnemyKu) {
        playSE(sead::SafeString("SE_Zora_V_DIE"), NULL);
        return;
    }
    playSE(sead::SafeString("SE_Ku_V_DIE"), NULL);
}

void EnemyZoraBase::enterDisappear()
{
    playAnim(6, -1, 0);
    EaseOutAngle* ease = mEase;
    ease->mFrom = 0.0f;
    ease->mTo = 1.0f;
    ease->mStep = 0.07f;
    ease->mValue = 0.0f;
    ease->mProgress = 0.0f;
    EaseOutAngle* ease2 = mEase;
    ease2->mValue = ease2->mTo;
    ease2->mProgress = 0.0f;
    mEnemyFlags = (mEnemyFlags | 128) & ~4;
    playSE(sead::SafeString("SE_Zora_DISAPPEAR"), NULL);
}

void EnemyZoraBase::enterAttackWait()
{
    playAnim(0, -1, 0);
}
