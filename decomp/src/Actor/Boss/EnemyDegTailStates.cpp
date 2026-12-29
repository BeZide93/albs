#include "Actor/Boss/EnemyDegTailStates.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/ActorStageWork.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyDegTail.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

EnemyDegTailTrailPoint::EnemyDegTailTrailPoint()
{
    mAngle = 0;
}

void EnemyDegTail::executeEvent()
{
    if (!mWaitsForFlag) {
        if (!mHasLanded) {
            u32 timerTime = mTimer.mTime;
            if (timerTime >= mTimer.mDuration) {
                playPartAnims(2);
                mHasLanded = true;
                return;
            }
            mTimer.mTime = (s32)timerTime + 1;
        } else if (isAnimEnd()) {
            mStateMachine.change(cState_EventEnd);
        }
    } else if (isFlagOn(0)) {
        mEventPosition.setAdd(mPosition, sEnemyDegTailEventOffset);
        mBossEvent.mCameraMode = cBossCameraMode_Target;
        mBossEvent.mCameraTarget = &mEventPosition;
        mBossEvent.startEntry(-1, -1);
        mTimer.mDuration = 3;
        mTimer.mRate = 0.33333334f;
        mTimer.mTime = 0;
        mWaitsForFlag = false;
    }
}

bool EnemyDegTail::onSegmentCollide(ContactInfo* contact)
{
    return true;
}

void EnemyDegTail::enterDie()
{
    s32 effect[2];
    mSpacingRate = 0.73f;
    mHasLanded = false;
    mShakeSize = 0.0f;
    mShakeTimer.mDuration = 0;
    mShakeTimer.mRate = 0.0f;
    mShakeTimer.mTime = 0;
    mVelocity.y = 0.0f;
    mPosition.y = mStartPosition.y;
    s32 v = 0;
    do {
        s32 v2 = v * 9;
        v++;
        field<s32>(this, v2 * 8 + 0xA14) = bits(mPosition.y);
    } while (v != 4);
    if (!mHasDeathEvent) {
        mTimer.mDuration = 0x1E;
        mTimer.mRate = 0.033333335f;
        mTimer.mTime = 0;
    } else {
        mBossEvent.mCameraMode = cBossCameraMode_Models;
        mBossEvent.startDie();
    }
    if (mHasDeathFlag) setFlag(1, true);
    mExplodingSegment = 3;
    mExplosionTimer.mDuration = 0xBE;
    mExplosionTimer.mRate = 0.005263158f;
    mExplosionTimer.mTime = 0;
    if (!mEventPlayer.mEffects) {
        mDeathEffect.mEvent = NULL;
        mDeathEffect.mId = 0;
    } else {
        xlink::EventELink* event = mDeathEffect.mEvent;
        if (event && event->mId == mDeathEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "DeathBomb");
        mDeathEffect = (*(xlink::HandleELink*)effect);
    }
    s8 explodingSegment = mExplodingSegment;
    xlink::EventELink* event2 = mDeathEffect.mEvent;
    if (event2 && event2->mId == mDeathEffect.mId) event2->setPosition(&mSegmentPositions[explodingSegment]);
    s8 explodingSegment2 = mExplodingSegment;
    playSEAt("SE_EN_BOSS_DIE_EXPLODE", &mSegmentPositions[explodingSegment2], NULL);
    sActorMgr->mStageWork->mDegTailLife = -1;
    playPartAnims(6);
    ActorModel* actorModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    actorModel->mFlags |= 0x90000;
    s32 i = 0;
    do {
        s32 v16 = i * 9;
        i++;
        s32 v17 = field<s32>(this, v16 * 8 + 0xA1C);
        field<s32>(v17, 0x164) |= 0x90000;
    } while (i != 4);
}
