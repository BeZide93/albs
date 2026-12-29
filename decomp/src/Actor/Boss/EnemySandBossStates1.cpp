#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemySandBoss.hpp"
#include "Actor/Boss/EnemySandBossChild.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/SandBossPhase.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

void EnemySandBoss::executeBeamEnd()
{
    if (isAnimEnd()) mStateMachine.change(cState_DiveGroundStart);
}

void EnemySandBoss::enterDie()
{
    playAnim(0x16, 0, 0);
    playMaterialAnim(0, 0);
    mCameraTarget = mPosition;
    mCameraTarget.y = 4.5f;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mCameraTarget;
    mBossEvent.startDie();
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** entry = sActorMgr2->findNextActor(cActorId_EnemySandBossChild, sActorMgr2->mTable.mActors);
    while (sActorMgr->mTable.mEnd != entry) {
        ActorBase* p2 = *entry;
        ActorBase* actorBase = p2;
        p2 = sead::DynamicCast<EnemySandBossChild>(p2);
        ActorBase* child = p2;
        if (child) ((EnemySandBossChild*)child)->startDie();
        entry = sActorMgr->findNextActor(cActorId_EnemySandBossChild, &entry[1]);
    }
    ((ActorParam*)&mParamProfile)->markRemoved();
    if (!sPlayerMgr->isPlayerScaled()) return;
    sPlayerMgr->requestWallOut(true);
}

bool EnemySandBoss::filterHit(ContactInfo* contact)
{
    return EnemyBase::filterHit(contact);
}

void EnemySandBoss::exitBeam(s32 next)
{
    mBeamAttack->mIsEnabled = false;
}

void EnemySandBoss::exitStay(s32 next)
{

}

void EnemySandBoss::exitStun(s32 next)
{

}

void EnemySandBoss::enterBeam()
{
    playAnim(8, -1, 0);
    mBeamAttack->mIsEnabled = true;
    mBeamLength = 0.0f;
}

void EnemySandBoss::enterStay()
{
    f32 x;
    playAnim(0x1B, 0, 0);
    mPoint = 1;
    Rail* fightRail = mFightRail;
    RailPoint** p = fightRail->mPoints.ptrs();
    RailPoint* railPoint = p && (u32)fightRail->mPoints.mPtrNum > 1 ? p[1] : NULL;
    f32 x5 = railPoint->mPosition.x;
    f32 y = railPoint->mPosition.y;
    mPosition.z = railPoint->mPosition.z;
    mPosition.x = x5;
    mPosition.y = y;
    mPosition.y = mLowerHeight;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    Rail* fightRail2 = mFightRail;
    RailPoint** p2 = fightRail2->mPoints.ptrs();
    RailPoint* railPoint2 = p2 && (u32)fightRail2->mPoints.mPtrNum > 4 ? p2[4] : NULL;
    f32 x6 = railPoint2->mPosition.x;
    f32 y2 = railPoint2->mPosition.y;
    mCameraTarget.z = railPoint2->mPosition.z;
    mCameraTarget.x = x6;
    mCameraTarget.y = y2;
    mCameraTarget.y = 4.5f;
}

void EnemySandBoss::enterStun()
{
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 0.0f;
    mStateTimer.mTime = 0;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) mRoundStartLife = mLife;
}

void EnemySandBoss::enterWait()
{
    sead::Vector3f toPlayer;
    f32 x;
    if (mPhase == cSandBossPhase_Dive) {
        if (getAnim() == 0x11) {
            changeAnim(16, 0xC, 0);
        } else {
            changeAnim(16, 0, 0);
        }
    }
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        if (mPhase == cSandBossPhase_Dive) {
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            f32 x13 = toPlayer.x;
            f32 y = toPlayer.y;
            f32 z = toPlayer.z;
            f32 distanceRate = (x13 * x13 + y * y + z * z) * 0.01f;
            if (distanceRate > 1.0f) distanceRate = 1.0f;
            f32 waitFrames = distanceRate * 240.0f;
            if (waitFrames < 100.0f) waitFrames = 100.0f;
            s32 duration = toInt(waitFrames);
            mStateTimer.mDuration = duration;
            if (duration == 0) {
                mStateTimer.mRate = 0.0f;
            } else {
                mStateTimer.mRate = 1.0f / (f32)(u32)duration;
            }
            mStateTimer.mTime = 0;
            return;
        }
        mStateTimer.mDuration = 0;
        mStateTimer.mRate = 0.0f;
        mStateTimer.mTime = 0;
    }
}

void EnemySandBoss::executeReaction()
{
    s8 prevState;
    if ((u8)mReaction->mStateMachine.mState == cState_Stay) {
        if (mLife > 0) {
            if (!mDivesAfterReaction) {
                SandBossPhase phase = mPhase;
                if (phase == cSandBossPhase_Dive) {
                    prevState = mStateMachine.mPrevState;
                    if (prevState == 5) goto L10;
                } else {
                    prevState = mStateMachine.mPrevState;
                    if (phase != cSandBossPhase_Beam) {
                        mStateMachine.change(prevState);
                        return;
                    }
                    if (prevState == 5 || prevState == 6 || prevState == 7 || prevState == 8) {
                        mStateMachine.change(cState_ChargeStart);
                        return;
                    }
                }
                mStateMachine.change(prevState);
                return;
            }
        L10:;
            mStateMachine.change(cState_DiveGroundStart);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}
