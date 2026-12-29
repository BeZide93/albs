#include "Actor/Boss/EnemyBlackShueyesBoxHit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BlackShueyesBallFormation.hpp"
#include "Actor/Boss/BlackShueyesFormationState.hpp"
#include "Actor/Boss/EnemyBlackShueyes.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/HookShotReturn.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjIcicle.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool EnemyBlackShueyes::onBoxHit(ContactInfo* contact)
{
    s32 b4c[8];
    f32 restoredScale;
    xlink::UserInstanceELink* effects;
    ActorModel* shadowModel2;
    Actor* actor2;
    ObjIcicle* objIcicle;
    s8 state;
    Actor* actor3;
    ObjFireBall* objFireBall;
    s8 state3;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        switch (otherAttr->mHitKind) {
        case cHitKind_Fire: case cHitKind_Lantern:
            state = mStateMachine.mState;
            if (state != 0xD && state != 16 && state != 0x11 && state != 0x12 && mFireInvincibleTimer == 0) {
                f32 meltStep = 0.005f;
                if (contact->mOtherAttr->mHitKind == cHitKind_Fire && (u32)sPlayerMgr->getItemLevel(8) >= 3) meltStep = 0.0052499995f;
                f32 boxScale = mBoxModel->mScale.x - meltStep;
                f32 x3 = 0.0f;
                mBoxShadowScale = (boxScale - x3) / 1.3f * 1.8f;
                playSE2(sead::SafeString("SE_BlackShueyes_MELT"), NULL);
                if (boxScale >= 0.8f) {
                    s8 state2 = mStateMachine.mState;
                    if (state2 != 0xF) {
                        changeAnim(mIsDamageAnimB ? 0xE : 0xD, 16, 0);
                        if (state2 == 5 || state2 == 6) mStateMachine.change(cState_FireEscape);
                    }
                } else {
                    if ((u8)mReaction->mStateMachine.mState == cState_BodyAttackSt) startReaction(cRT_None);
                    boxScale = 0.01f;
                    mStateMachine.change(cState_Fall);
                }
                xlink::EventELink* event = mMeltEffect.mEvent;
                if (event && event->mId == mMeltEffect.mId) {
                    s32 flags = event->mFlags;
                    if ((flags & 4) != 0 || (flags & 64) != 0) goto L95;
                    nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                    if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) goto L95;
                }
                if (!mEventPlayer.mEffects) {
                    mMeltEffect.mEvent = NULL;
                    mMeltEffect.mId = 0;
                } else {
                    if (event && event->mId == mMeltEffect.mId) event->fade();
                    xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b4c + 4), mEventPlayer.mEffects, "Melt");
                    copy<2>(&mMeltEffect, (void*)((s32)b4c + 4));
                }
            L95:;
                Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
                if (actor) {
                    s32 z = bits(actor->mPosition.z);
                    s32 effectX = bits(actor->mPosition.x);
                    s32 y = bits(actor->mPosition.y);
                    field<s32>(b4c, 0x8) = z;
                    field<s32>(b4c, 0x0) = effectX;
                    field<s32>(b4c, 0x4) = y;
                    f32 distanceX = flt(effectX) - mPosition.x;
                    f32 distanceZ = flt(z) - mPosition.z;
                    f32 distanceSq = distanceX * distanceX + distanceZ * distanceZ;
                    f32 boxRadius = (mBoxModel->mScale.x - x3) / 1.3f * mBoxRadius;
                    if (boxRadius * boxRadius <= distanceSq) {
                        field<s32>(b4c, 0x4) = bits(mPosition.y);
                    } else {
                        if (x3 != boxRadius * boxRadius) x3 = (distanceSq - x3) / (boxRadius * boxRadius - x3);
                        field<f32>(b4c, 0x4) = mPosition.y + (1.0f - x3) * boxRadius * 2.0f;
                    }
                    xlink::EventELink* event2 = mMeltEffect.mEvent;
                    if (event2 && event2->mId == mMeltEffect.mId) event2->setPosition((sead::Vector3f*)b4c);
                }
                mBoxModel->setScale(boxScale);
                ActorModel* shadowModel = mShadowModel;
                if (shadowModel) shadowModel->setScale(boxScale);
                mIsMelting = true;
                return true;
            }
            break;
        case cHitKind_Ice:
            restoredScale = mBoxModel->mScale.x + 0.25f;
            effects = mEventPlayer.mEffects;
            if (restoredScale > 1.3f) restoredScale = 1.3f;
            if (effects) xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((s32)b4c + 4), effects, "Restore");
            mBoxModel->setScale(restoredScale);
            shadowModel2 = mShadowModel;
            if (shadowModel2) shadowModel2->setScale(restoredScale);
            actor2 = sActorMgr->mTable.findById(contact->mOtherId);
            if (!actor2) return true;
            objIcicle = sead::DynamicCast<ObjIcicle>(actor2);
            if (!objIcicle) return true;
            objIcicle->shatter(true);
            return true;
        case cHitKind_Rod:
            actor3 = sActorMgr->mTable.findById(contact->mOtherId);
            if (!actor3) return true;
            objFireBall = sead::DynamicCast<ObjFireBall>(actor3);
            if (!objFireBall) return true;
            objFireBall->breakApart();
            return true;
        case cHitKind_Sword: case cHitKind_Net:
            sPlayerMgr->damageWithIce(-((s16)mHitAttr->mAttack));
            return true;
        case cHitKind_Hammer:
            sPlayerMgr->startHammerRecoil(&mPosition, 0.3f);
            return true;
        case cHitKind_HookShot:
            startHookShotReturn(contact);
            return true;
        case cHitKind_Tornado:
            state3 = mStateMachine.mState;
            if (state3 != 0xD && state3 != 16 && state3 != 0x11 && state3 != 0x12) {
                if (state3 != 5 && state3 != 6) return true;
                mStateMachine.change(cState_FireEscape);
                return true;
            }
            break;
        case cHitKind_Object: case cHitKind_Shield: case cHitKind_SwordBeam: case cHitKind_Arrow: case cHitKind_Boomerang: case cHitKind_ShockWave: default:
            return true;
        }
        return false;
    }
    return true;
}

void EnemyBlackShueyes::executeAttackEd()
{
    s32 timer = mTimer;
    if (timer != 0) {
        mTimer = timer - 1;
        if (timer == 1) {
            mMainBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mMainBalls.mOwner);
            mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mSubBalls.mOwner);
            mStateMachine.change(cState_Move);
        }
    }
}

void EnemyBlackShueyes::executeAttackSt()
{
    if (mMainBalls.mFormation.mIsActive && !mMainBalls.mFormation.mIsDone) return;
    if (mSubBalls.mFormation.mIsActive && !mSubBalls.mFormation.mIsDone) return;
    mStateMachine.change(cState_Attack);
}

void EnemyBlackShueyes::exitFall(s32 nextState)
{
    if (nextState == 0xE) return;
    enterEscape();
}

void EnemyBlackShueyes::enterFall()
{
    sead::Vector3f direction;
    f32 x;
    mEnemyFlags |= 2;
    mParts.showShadows(true);
    mBoxShadowScale = 1.0f;
    setMoveKind(0);
    changeAnim(8, 8, 0);
    playMaterialAnim(1, 0);
    mMainBalls.destroyBalls();
    mSubBalls.destroyBalls();
    f32 ownDistanceSqMin = 100000000.0f;
    Rail* escapeRail = mEscapeRail;
    f32 nearestDistanceSq = ownDistanceSqMin;
    s32 nearestPoint = -1;
    s32 ptrNum = escapeRail->mPoints.mPtrNum;
    s32 secondPoint = nearestPoint;
    f32 secondDistanceSq = nearestDistanceSq;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    s32 i = 0;
    if (ptrNum > 0) {
        RailPoint** p = escapeRail->mPoints.ptrs();
        do {
            if (p && (u32)ptrNum > (u32)i) {
                RailPoint* p2 = p[i];
                if (p2) {
                    f32 distanceX = p2->mPosition.x - playerPosition->x;
                    f32 distanceZ = p2->mPosition.z - playerPosition->z;
                    f32 distanceSq = distanceX * distanceX + distanceZ * distanceZ;
                    if (!(nearestDistanceSq > distanceSq)) {
                        if (distanceSq < secondDistanceSq) {
                            secondDistanceSq = distanceSq;
                            secondPoint = i;
                        }
                    } else {
                        secondDistanceSq = nearestDistanceSq;
                        nearestDistanceSq = distanceSq;
                        secondPoint = nearestPoint;
                        nearestPoint = i;
                    }
                }
            }
            i++;
        } while (i < ptrNum);
    }
    s32 targetPoint = -1;
    for (s32 j = 0; j < ptrNum; j++) {
        if (j != nearestPoint && j != secondPoint) {
            RailPoint** p3 = escapeRail->mPoints.ptrs();
            if (p3) {
                s32 v16 = j;
                RailPoint* railPoint = (u32)ptrNum > (u32)v16 ? p3[j] : NULL;
                if (railPoint) {
                    f32 ownDistanceX = railPoint->mPosition.x - mPosition.x;
                    f32 ownDistanceZ = railPoint->mPosition.z - mPosition.z;
                    f32 ownDistanceSq = ownDistanceX * ownDistanceX + ownDistanceZ * ownDistanceZ;
                    if (ownDistanceSqMin > ownDistanceSq) {
                        ownDistanceSqMin = ownDistanceSq;
                        targetPoint = v16;
                    }
                }
            }
        }
    }
    RailPoint** p4 = escapeRail->mPoints.ptrs();
    if (p4) p4 = (u32)ptrNum > (u32)targetPoint ? (RailPoint**)p4[targetPoint] : NULL;
    direction.setSub(*(sead::Vector3f*)&p4[6], mPosition);
    direction.normalize();
    direction.setMul(direction, 0.12f);
    mVelocity = direction;
    mVelocity.y = 0.6f;
    field<f32>(this, 0xC4C) = 0.6f;
    mTiltsWithGround = false;
    mTargetAngle = angleOf(mVelocity);
}

void EnemyBlackShueyes::enterHide()
{
    f32 y = mPosition.y;
    mTiltsWithGround = true;
    mPosition.y = y - 40.0f;
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mBoxModel->setVisible(false);
    ActorModel* shadowModel = mShadowModel;
    if (shadowModel) shadowModel->setVisible(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
}

void EnemyBlackShueyes::enterMove()
{
    s32 pointOffset[5];
    s32 angleDiff[2];
    f32 x;
    s32 pointAngle;
    s32 sBlackShueyesRingSpeedFast2 = sBlackShueyesRingSpeedFast;
    mMainBalls.mFormation.mTargetTurnSpeed = sBlackShueyesRingSpeedFast2;
    mSubBalls.mFormation.mTargetTurnSpeed = sBlackShueyesRingSpeedFast2;
    changeAnim(5, 16, 0);
    mIdleAnim = 5;
    mTiltsWithGround = true;
    field<s32>(pointOffset, 0x10) = getAngleToPlayer();
    s32 candidateNum = 0;
    s32 newPoint = -1;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    field<s32>(pointOffset, 0xC) = (s32)&mPosition;
    s32 point = 1;
    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
    s32 ptrNum = mMoveRail->mPoints.mPtrNum;
    if (ptrNum > 1) {
        do {
            if (mRailPoint != point) {
                Rail* moveRail = mMoveRail;
                RailPoint** p = moveRail->mPoints.ptrs();
                if (p) {
                    RailPoint* railPoint = (u32)moveRail->mPoints.mPtrNum > (u32)point ? p[point] : NULL;
                    if (railPoint) {
                        copy<3>(pointOffset, &railPoint->mPosition);
                        ((sead::Vector3f*)pointOffset)->setSub(*(sead::Vector3f*)pointOffset, *(sead::Vector3f*)field<s32>(pointOffset, 0xC));
                        f32 offsetZ = field<f32>(pointOffset, 0x8);
                        f32 offsetX = field<f32>(pointOffset, 0x0);
                        if (offsetZ == 0.0f && offsetX == 0.0f) {
                            pointAngle = 0;
                        } else if (!(offsetZ >= 0.0f)) {
                            if (!(offsetX >= 0.0f)) {
                                if (!(offsetZ <= offsetX)) {
                                    pointAngle = (s32)(s32)0xC0000000 - atanTable(offsetZ / offsetX);
                                } else {
                                    pointAngle = atanTable(offsetX / offsetZ) + (s32)(s32)0x80000000;
                                }
                            } else if (!(-offsetZ >= offsetX)) {
                                pointAngle = atanTable(-offsetZ / offsetX) + 0x40000000;
                            } else {
                                pointAngle = (s32)(s32)0x80000000 - atanTable(offsetX / -offsetZ);
                            }
                        } else if (!(offsetX >= 0.0f)) {
                            if (!(offsetZ >= -offsetX)) {
                                pointAngle = atanTable(offsetZ / -offsetX) + (s32)(s32)0xC0000000;
                            } else {
                                pointAngle = -atanTable(-offsetX / offsetZ);
                            }
                        } else if (!(offsetZ >= offsetX)) {
                            pointAngle = 0x40000000 - atanTable(offsetZ / offsetX);
                        } else {
                            pointAngle = atanTable(offsetX / offsetZ);
                        }
                        field<s32>(angleDiff, 0x0) = field<s32>(pointOffset, 0x10) - pointAngle;
                        s32 absAngleDiff = absAngle((s32*)angleDiff);
                        if ((u32)absAngleDiff > (u32)sBlackShueyesMinPointAngle) {
                            f32 x35 = field<f32>(pointOffset, 0x0) - playerPosition->x;
                            f32 x36 = field<f32>(pointOffset, 0x8) - playerPosition->z;
                            if (x35 * x35 + x36 * x36 >= 16.0f) {
                                candidateNum++;
                                u32 v14 = getRandom()->getU32(candidateNum);
                                if ((s32)v14 == 0) newPoint = point;
                            }
                        }
                    }
                }
            }
            point++;
        } while (ptrNum > point);
        if (newPoint >= 0) {
            mRailPoint = newPoint;
            Rail* moveRail2 = mMoveRail;
            RailPoint** p2 = moveRail2->mPoints.ptrs();
            RailPoint* railPoint2 = p2 && (u32)moveRail2->mPoints.mPtrNum > (u32)newPoint ? p2[newPoint] : NULL;
            f32 x41 = railPoint2->mPosition.x;
            f32 y = railPoint2->mPosition.y;
            mTargetPosition.z = railPoint2->mPosition.z;
            mTargetPosition.x = x41;
            mTargetPosition.y = y;
            mTargetPosition.y = mStartPosition.y + 3.0f;
            return;
        }
    }
    mStateMachine.change(cState_Wait);
}

void EnemyBlackShueyes::enterWait()
{
    u32 randomFrames = getRandom()->getU32(0x1E);
    mTimer = (s32)((mIsSecondPhase ? 0 : 0x1E) + randomFrames) + 1;
    mTiltsWithGround = true;
}

void EnemyBlackShueyes::executeReaction()
{
    f32 x;
    BlackShueyesBallFormation* state = (BlackShueyesBallFormation*)(u8)mReaction->mStateMachine.mState;
    if (!state) {
        if (mLife <= 0) {
            f32 bodyScale = mBodyScale;
            mModelScale.x = bodyScale;
            mModelScale.y = bodyScale;
            mModelScale.z = bodyScale;
            mBounceTimer = 0;
            mIsBounceBig = false;
            mBossEvent.startDie();
            return;
        }
        s32 enemyFlags = mEnemyFlags;
        if (enemyFlags << 0x18 < 0) {
            mStateMachine.change(cState_Escape);
            return;
        }
        state = (BlackShueyesBallFormation*)mMainBalls.mShotBallNum;
        if (!state) {
            state = (BlackShueyesBallFormation*)mSubBalls.mShotBallNum;
            if (!state) {
                state = &mMainBalls.mFormation;
                if ((!mMainBalls.mFormation.mIsActive || state->mIsDone) && (!mSubBalls.mFormation.mIsActive || mSubBalls.mFormation.mIsDone)) {
                    state->changeState(cBlackShueyesFormationState_Ring, mMainBalls.mOwner);
                    mSubBalls.mFormation.changeState(cBlackShueyesFormationState_Ring, mSubBalls.mOwner);
                    mStateMachine.change(cState_Move);
                }
            }
        }
    }
}
