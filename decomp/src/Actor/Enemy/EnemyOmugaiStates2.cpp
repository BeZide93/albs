#include "Actor/Enemy/EnemyOmugaiStates2.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyOmugai.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/HitKind.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

bool EnemyOmugai::onOwnHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_HookShot) {
        s32 otherId = contact->mOtherId;
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (!actor) return (s32)actor;
        ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>(actor);
        if (objHookShot) mCaughtHookShotId = otherId;
    }
    return onHit(contact);
}

void EnemyOmugai::executeCarry()
{
    s32 v = 0;
    Actor* actor = sActorMgr->mTable.findById(mCaughtHookShotId);
    if (actor && ((ObjHookShot*)actor)->getTipPosition(&mPosition, 1.4985f)) v = 1;
    if (getPlayerDistanceSq() < 2.25f || v == 0) {
        mStateMachine.change(cState_Wait);
        mAngle = mTargetAngle;
        mCaughtHookShotId = 0;
        mHookShotWaitTimer.mDuration = 3;
        mHookShotWaitTimer.mRate = 0.33333334f;
        mHookShotWaitTimer.mTime = 0;
    }
}

void EnemyOmugai::executeFlyUp()
{
    if (isAnimEnd()) mStateMachine.change(cState_FlyWait);
}

void EnemyOmugai::executeReady()
{
    if (!isFlagOn(0)) return;
    turnToShell(false);
    mStateMachine.change(cState_WalkSt);
    playAnim(2, -1, 0);
}
