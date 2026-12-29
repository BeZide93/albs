#include "Actor/Boss/DampedSwing.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks1.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyJewelRockDelegate.hpp"
#include "Actor/Boss/EnemyJewelRockMask.hpp"
#include "Actor/Boss/EnemyJewelRockState.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/EnemySubModel.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/BombJump.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojJewelRockCandle.hpp"
#include "Actor/Object/MojSwitchCandle.hpp"
#include "Actor/Object/ObjBombBase.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/DampedSwing.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern u8 data_00697240[];
extern u8 data_00697440[];
extern u8 data_0069744A[];

// Only a bomb that was thrown bounces back; the power goes from 0 to 3.
bool ObjBombBase::startRebound(s32 angle, f32 power)
{
    if (mIsJumpRequested || (u8)mStateMachine.mState != cState_Thrown) return false;
    mAngle = angle;
    if (power < 0.0f) {
        power = 0.0f;
    } else if (power > 3.0f) {
        power = 3.0f;
    }
    mReboundPower = power;
    mIsJumpRequested = true;
    mJumpKind = cBombJump_Rebound;
    return true;
}

void EnemySubModel::startAnim()
{
    Animator* animator = mAnimator;
    if (animator) animator->createBuffers(-1, -1, NULL);
    playAnim(0, 0);
}

void EnemySubModel::loadAnim(s32 index, const sead::SafeString& name)
{
    Animator* animator = mAnimator;
    if (!animator) return;
    animator->loadResource_00169688(index, name, mModelResource);
    mAnimator->bind(index, mModel);
}

void EnemySubModel::update()
{
    if (mIsShown) {
        if ((mOwner->mReaction->mFlags & 1) == 0) {
            Animator* animator = mAnimator;
            if (animator) {
                animator->update();
                mAnimator->apply(mModel, 0);
            }
            Animator* materialAnimator = mMaterialAnimator;
            if (materialAnimator) {
                materialAnimator->update();
                mMaterialAnimator->apply(mModel, 0);
            }
        }
        ActorModel* model = mModel;
        if (model) {
            if (mFollowsOwnerScale) {
                ActorModel* model2 = mOwner->mModel;
                if (model2) {
                    model->mFlags |= 0x40000000;
                    model->mScale = model2->mScale;
                }
            }
            mModel->updateMatrix();
        }
    }
}

void EnemyJewelRock::updateJointAngles()
{
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    s32 v2;
    s8 state = mStateMachine.mState;
    s32 sEnemyJewelRockChestMinStep2 = sEnemyJewelRockChestMinStep;
    s32 sEnemyJewelRockChestMaxStep2 = sEnemyJewelRockChestMaxStep;
    if (state == 2) {
        s32 turn = mTargetAngle - mAngle;
        s32 chestYaw = sEnemyJewelRockChestMaxYaw;
        if (turn <= 0) {
            chestYaw = -chestYaw;
            v2 = turn;
            if (chestYaw >= turn) goto L29;
        } else {
            v2 = turn;
            if (turn > chestYaw) goto L29;
        }
        chestYaw = v2;
    L29:;
        s32 tailYaw = sEnemyJewelRockTailMaxYaw;
        if (turn <= 0) {
            tailYaw = -tailYaw;
            if (tailYaw >= turn) goto L34;
        } else if (turn > tailYaw) {
            goto L34;
        }
        tailYaw = turn;
    L34:;
        chaseRate(&mJointCallback.mChestYaw, chestYaw, sEnemyJewelRockChestMinStep2, sEnemyJewelRockChestMaxStep2, 0.1f);
        chaseRate(&mJointCallback.mTailYaw, tailYaw, sEnemyJewelRockTailMinStep, sEnemyJewelRockTailMaxStep, 0.1f);
    } else if (sEventMgr->mCurrent || state == 8) {
        chaseRate(&mJointCallback.mChestYaw, 0, sEnemyJewelRockChestMinStep2, sEnemyJewelRockChestMaxStep2, 0.1f);
        chaseRate(&mJointCallback.mTailYaw, 0, sEnemyJewelRockTailMinStep, sEnemyJewelRockTailMaxStep, 0.1f);
    }
    if (!mSwings.isStopped(1)) {
        mSwings.update();
        mJointCallback.mHeadYaw = mSwings.mSwings[1].mAngle;
        return;
    }
    s8 state2 = mStateMachine.mState;
    if (state2 != 4 && state2 != 2) {
        chaseRate(&mJointCallback.mHeadYaw, 0, sEnemyJewelRockHeadReturnMinStep, sEnemyJewelRockHeadReturnMaxStep, 0.2f);
        return;
    }
    difference.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = difference;
    s32 playerAngle = angleOf(toPlayer);
    s32 headYaw = playerAngle - mAngle;
    s32 maxHeadYaw = sEnemyJewelRockHeadMaxYaw;
    if (headYaw <= 0) {
        maxHeadYaw = -maxHeadYaw;
        if (headYaw > maxHeadYaw) goto L83;
    } else if (headYaw <= maxHeadYaw) {
        goto L83;
    }
    headYaw = maxHeadYaw;
L83:;
    chaseRate(&mJointCallback.mHeadYaw, headYaw, sEnemyJewelRockHeadMinStep, sEnemyJewelRockHeadMaxStep, 0.2f);
}

// Ten when the part breaks, else three.
void EnemyJewelRock::dropRupees(sead::Vector3f* position, s32 part, bool dropsFew)
{
    f32 sine;
    s32 cosine[2];
    sead::Vector3f velocity;
    f32 x;
    s32 v7;
    u8 rupeeKind;
    sead::Vector3f* vector3f = position;
    s32 i = 0;
    if ((u32)part < 5) position = (sead::Vector3f*)(part * 5);
    s32 life = field<s32>(this, (s32)((u32)part < 5 ? position : NULL) * 4 + 0xB28);
    s32 dropsMany = (life <= 0 ? 1 : 0) & ~dropsFew;
    s32 count = dropsMany != 0 ? 0xA : 3;
    s32 v4 = i;
    do {
        s32 direction = v4;
        switch (part) {
        case 1: case 3:
            direction = 0x40000000;
            break;
        case 2: case 4:
            direction = (s32)(s32)0xC0000000;
            break;
        case 0: default:
            break;
        }
        u32 spread = getRandom()->getU32(0x55555554);
        sinCos(&sine, (f32*)cosine, direction + spread + mAngle + (s32)(s32)0xD5555556);
        f32 speed = getRandom()->getF32() * 0.02f + 0.04f;
        f32 x6 = getRandom()->getF32();
        f32 x7 = speed * field<f32>(cosine, 0x0);
        velocity.x = speed * sine;
        velocity.y = x6 * 0.2f + 0.2f;
        velocity.z = x7;
        if (dropsMany == 0) {
            v7 = (s32)data_00697240;
        } else {
            if (part == 0) {
                rupeeKind = data_00697440[i];
                goto L5A;
            }
            v7 = (s32)data_0069744A;
        }
        rupeeKind = field<u8>(v7, i);
    L5A:;
        spawnRupee(vector3f, rupeeKind, 2, &velocity, -1);
        i++;
    } while (i < count);
}

void EnemyJewelRock::postCalc(s32 result)
{
    sead::Vector3f middle;
    s8 state = mStateMachine.mState;
    if (state != 0xF && state != 0x11 && state != 0x12 && state != 0x14) {
        middle.setAdd(mPosition, *Actor::getPlayerPosition());
        middle.setMul(middle, 0.5f);
        sCameraMgr->mCamera->addFocus(&middle, 1);
    }
    EnemyBase::postCalc(result);
}

s32 EnemyJewelRock::reflect(s32 attackKind, bool isThrown)
{
    f32 x = 0.8f;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (attackKind == 5) {
        if (!isThrown) x = 0.2f;
        sPlayerMgr2->startSwordRecoil(&mPosition, false, x);
    } else if (attackKind == 8) {
        if (!isThrown) x = 0.2f;
        sPlayerMgr2->startHammerRecoil(&mPosition, x);
    } else if (attackKind == 0xE) {
        if (!isThrown) x = 0.2f;
        sPlayerMgr2->startNetRecoil(&mPosition, x);
    }
    s32 v7 = isPlayingSE("SE_EN_DAMAGE");
    if ((v7 ^ 1) != 0) v7 = playReflectSound(attackKind, 0);
    return v7;
}

void EnemyJewelRock::exitBreak(s32 next)
{
    mEvent.mCameraMode = cBossCameraMode_Fixed;
    mEvent.clearActorsActive(cActorId_ObjRupee);
    mEvent.clearActorsActive(cActorId_ObjBombS);
    mEvent.clearActorsActive(cActorId_ObjJewelRockBullet);
    mEvent.clearActorsActive(cActorId_ObjPotSkull);
    mEvent.clearActorsActive(cActorId_ObjSwordBeam);
    mEnemyFlags = (mEnemyFlags | 128) & ~0x4000;
}

void EnemyJewelRock::exitShift(s32 next)
{

}

void EnemyJewelRock::enterBreak()
{
    mMasks[1]->mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mBreakTimer.mDuration = 0x3C;
    mBreakTimer.mRate = 0.016666668f;
    mBreakTimer.mTime = 0;
    mBreakEndTimer.mDuration = 0x1E;
    mBreakEndTimer.mRate = 0.033333335f;
    mBreakEndTimer.mTime = 0;
}

void EnemyJewelRock::enterShift()
{
    playAnim(0x13, -1, 0);
    mCandleTimer.mDuration = 0x3C;
    mCandleTimer.mRate = 0.016666668f;
    mCandleTimer.mTime = 0;
    mShiftTimer.mDuration = 0x1E;
    mShiftTimer.mRate = 0.033333335f;
    mShiftTimer.mTime = 0;
    mMasks[1]->getOwnerPosition();
    fadeOutCandles(0);
}

void EnemyJewelRock::enterSight()
{
    playAnim(0xB, -1, 0);
}

f32 EnemyJewelRock::getDamageRate(HitInfo* hit)
{
    HitKind kind = hit->mKind;
    mIsHitEffective = false;
    if (getShapeCode(mHitBody == 0 ? mBodyShape : mBody2Shape) == 7) return 0.0f;
    if (sEventMgr->mCurrent != NULL) return 0.0f;

    if (kind == 16) {
        if (mJewelParts[0].mLife > 0) {
            damagePart(0, 48, cHitKind_Bomb, false);
            for (s32 i = 0; i < 2; i++) mMasks[safeIndex(i, 2)]->mModel->setVisible(i == 1);
            mBlinkTimer.start(12);
            return 0.0f;
        }
        if (!isLit()) {
            mSwings.start();
            return 0.0f;
        }
        mSwings.start();
        if (mJewelParts[0].mLife <= 0 && mHeadDamage < 24) mHeadDamage += hit->mDamage;
        mIsHitEffective = true;
        mIsHurt = true;
        return 1.0f;
    }

    sead::Vector3f position;
    if (mJewelParts[0].mLife > 0) {
        getHitPosition(&position, &hit->mAttackerId, kind, &hit->mPosition);
        s32 part = findNearestPart(&position);
        if (mJewelParts[safeIndex(part, 5)].mLife > 0) {
            if (kind == cHitKind_Bomb || kind == 0) {
                damagePart(part, hit->mDamage, kind, false);
                mIsHitEffective = true;
                mBlinkTimer.start(12);
                return 0.0f;
            }
            if (kind == cHitKind_Hammer || kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) {
                reflect(kind, false);
                setInvincible(kind, (s8)hit->mElement);
                return 0.0f;
            }
        } else if (mJewelParts[0].mLife <= 0) {
            mIsHitEffective = true;
            return 1.0f;
        }
        reflect(kind, false);
        return 0.0f;
    }

    if (isLit()) {
        getHitPosition(&position, &hit->mAttackerId, kind, &hit->mPosition);
        if (isNearHead(&position)) {
            mHitCount++;
            mSwings.start();
            if (mJewelParts[0].mLife <= 0 && mHeadDamage < 24) mHeadDamage += kind != 0 ? hit->mDamage : 4;
            if (kind == 0) {
                mIsHitEffective = true;
                mIsHurt = true;
                return 0.34f;
            }
            if (kind == cHitKind_Bomb || kind == cHitKind_Ice) {
                mIsHitEffective = true;
                mIsHurt = true;
                return 1.0f;
            }
            if (kind == cHitKind_Hammer || kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) {
                mIsHitEffective = true;
                mIsHurt = true;
                setInvincible(kind, (s8)hit->mElement);
                return 1.0f;
            }
            mBlinkTimer.start(12);
            reflect(kind, false);
            setInvincible(kind, (s8)hit->mElement);
            return 1.0f;
        }
    }
    reflect(kind, true);
    setInvincible(kind, (s8)hit->mElement);
    return 0.0f;
}

void EnemyJewelRock::updateShapeSizes()
{
    s32 b6c[16];
    f32 z;
    f32 x;
    f32 y;
    sead::Vector3f* vector3f;
    f32 x14;
    f32 y3;
    f32 z3;
    f32 x18;
    f32 y4;
    f32 z4;
    sead::Vector3f* vector3f2;
    s32 life = mJewelParts[2].mLife;
    s32 life2 = mJewelParts[3].mLife;
    s32 life3 = mJewelParts[1].mLife;
    s32 v = mJewelParts[0].mLife <= 0 ? 1 : 0;
    s32 v2 = life3 <= 0 ? 1 : 0;
    s32 v3 = life <= 0 ? 1 : 0;
    s32 life4 = mJewelParts[4].mLife;
    s32 v4 = life2 <= 0 ? 1 : 0;
    s32 v5 = life4 <= 0 ? 1 : 0;
    if (v == 0) {
        if ((v2 & v3) == 0) {
            if ((v2 | v3) == 0) {
                z = sEnemyJewelRockFrontSize.z;
                x = sEnemyJewelRockFrontSize.x;
                y = sEnemyJewelRockFrontSize.y;
            } else {
                ((sead::Vector3f*)((s32)b6c + 0x34))->setMul(sEnemyJewelRockFrontSize, 0.95f);
                z = field<f32>(b6c, 0x3C);
                x = field<f32>(b6c, 0x34);
                y = field<f32>(b6c, 0x38);
            }
            mAttackSize.z = z;
            mAttackSize.x = x;
            mAttackSize.y = y;
            if ((v2 | v3) == 0) {
                vector3f = &sEnemyJewelRockFrontSize;
            } else {
                ((sead::Vector3f*)((s32)b6c + 0xC))->setMul(sEnemyJewelRockFrontSize, 0.95f);
                vector3f = (sead::Vector3f*)((s32)b6c + 0xC);
            }
            f32 y2 = vector3f->y;
            f32 z2 = vector3f->z;
            mBodySize.x = vector3f->x;
            mBodySize.y = y2;
            mBodySize.z = z2;
        } else {
            ((sead::Vector3f*)((s32)b6c + 0x30))->setMul(sEnemyJewelRockFrontSize, 1.0f);
            copy<3>(&mAttackSize, (void*)((s32)b6c + 0x30));
            ((sead::Vector3f*)((s32)b6c + 0xC))->setMul(sEnemyJewelRockFrontSize, 1.0f);
            copy<3>(&mBodySize, (void*)((s32)b6c + 0xC));
        }
        if ((v4 & v5) == 0) {
            if ((v4 | v5) == 0) {
                x14 = sEnemyJewelRockHipSize.x;
                y3 = sEnemyJewelRockHipSize.y;
                z3 = sEnemyJewelRockHipSize.z;
            } else {
                ((sead::Vector3f*)((s32)b6c + 0x2C))->setMul(sEnemyJewelRockHipSize, 0.95f);
                x14 = field<f32>(b6c, 0x2C);
                y3 = field<f32>(b6c, 0x30);
                z3 = field<f32>(b6c, 0x34);
            }
            mAttack2Size.x = x14;
            mAttack2Size.y = y3;
            mAttack2Size.z = z3;
            if ((v4 | v5) == 0) {
                x18 = sEnemyJewelRockHipSize.x;
                y4 = sEnemyJewelRockHipSize.y;
                z4 = sEnemyJewelRockHipSize.z;
            } else {
                ((sead::Vector3f*)((s32)b6c + 0xC))->setMul(sEnemyJewelRockHipSize, 0.95f);
                x18 = field<f32>(b6c, 0xC);
                y4 = field<f32>(b6c, 0x10);
                z4 = field<f32>(b6c, 0x14);
            }
            vector3f2 = &mBody2Size;
        } else {
            ((sead::Vector3f*)((s32)b6c + 0xC))->setMul(sEnemyJewelRockHipSize, 0.9f);
            copy<3>(&mAttack2Size, (void*)((s32)b6c + 0xC));
            ((sead::Vector3f*)((s32)b6c + 0xC))->setMul(sEnemyJewelRockHipSize, 0.9f);
            vector3f2 = &mBody2Size;
            x18 = field<f32>(b6c, 0xC);
            y4 = field<f32>(b6c, 0x10);
            z4 = field<f32>(b6c, 0x14);
        }
        vector3f2->x = x18;
        vector3f2->y = y4;
        vector3f2->z = z4;
    } else {
        mAttackSize = sEnemyJewelRockBareFrontSize;
        mBodySize = sEnemyJewelRockBareFrontSize;
        mAttack2Size = sEnemyJewelRockBareHipSize;
        mBody2Size = sEnemyJewelRockBareHipSize;
    }
    s32 headJoint = mJointCallback.mHeadJoint;
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[headJoint];
    field<s32>(b6c, 0x0) = bits(matrix34f->m[0][3]);
    field<s32>(b6c, 0x4) = bits(matrix34f->m[1][3]);
    field<s32>(b6c, 0x8) = bits(matrix34f->m[2][3]);
    ((sead::Vector3f*)b6c)->setSub(*(sead::Vector3f*)b6c, mPosition);
    mAttackOffset.x = field<f32>(b6c, 0x0);
    mAttackOffset.y = field<f32>(b6c, 0x4);
    mAttackOffset.z = field<f32>(b6c, 0x8);
    mBodyOffset.x = field<f32>(b6c, 0x0);
    mBodyOffset.y = field<f32>(b6c, 0x4);
    mBodyOffset.z = field<f32>(b6c, 0x8);
    s32 v6 = mModel->findJoint("hip");
    sead::Matrix34f* matrix34f2 = &mModel->mSkeletonState->mMatrices[v6];
    field<s32>(b6c, 0x0) = bits(matrix34f2->m[0][3]);
    field<s32>(b6c, 0x4) = bits(matrix34f2->m[1][3]);
    field<s32>(b6c, 0x8) = bits(matrix34f2->m[2][3]);
    ((sead::Vector3f*)b6c)->setSub(*(sead::Vector3f*)b6c, mPosition);
    mAttack2Offset.x = field<f32>(b6c, 0x0);
    mAttack2Offset.y = field<f32>(b6c, 0x4);
    mAttack2Offset.z = field<f32>(b6c, 0x8);
    mBody2Offset.x = field<f32>(b6c, 0x0);
    mBody2Offset.y = field<f32>(b6c, 0x4);
    mBody2Offset.z = field<f32>(b6c, 0x8);
}

// In the dark the beast is wrapped in four effects of darkness, which end when it is lit.
void EnemyJewelRock::updateDarkEffects()
{
    s32 effect[3];
    s32 i = 0;
    s32 v = i;
    do {
        bool v2 = isLit();
        if (!v2) {
            xlink::HandleELink* handleELink = &mDarkEffects[safeIndex(i, 4)];
            const char* p = sEnemyJewelRockDarkEffectNames[i].cstr();
            if (!mEventPlayer.mEffects) {
                handleELink->mEvent = (xlink::EventELink*)v;
                handleELink->mId = v;
            } else {
                xlink::EventELink* event = handleELink->mEvent;
                if (event && event->mId == handleELink->mId) event->fade();
                xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, p);
                *handleELink = (*(xlink::HandleELink*)effect);
            }
        } else {
            xlink::HandleELink* handleELink2 = &mDarkEffects[safeIndex(i, 4)];
            xlink::EventELink* event2 = handleELink2->mEvent;
            if (event2 && event2->mId == handleELink2->mId) {
                nw::eft::EmitterSet* emitterSet = event2->mEffect.mEmitterSet;
                if (emitterSet && event2->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
                event2->mFlags = event2->mFlags & ~4 | 8;
            }
        }
        i++;
    } while (i < 4);
}

bool EnemyJewelRock::onMoveContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MojSwitchCandle || actorId == cActorId_MassPotSkull) return false;
    }
    return onCollide(contact);
}

void EnemyJewelRock::enterInterval()
{

}

void EnemyJewelRock::enterReaction()
{

}

void EnemyJewelRock::onHitContact(ContactInfo* contact)
{
    sead::Vector3f toPlayer;
    sead::Vector3f hitPosition;
    sead::Vector3f difference;
    s32 shapeCode = getShapeCode(mHitBody == 0 ? mBodyShape : mBody2Shape);
    if (shapeCode == 7 && contact->mOtherAttr) {
        getHitPosition(&hitPosition, &contact->mOtherId, 0xF, &contact->mPosition);
        if (contact->mOtherAttr->mHitKind == cHitKind_Bomb) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) {
                s32 actorId = actor->getActorId();
                if (actorId == cActorId_ObjBombS) {
                    difference.setSub(*Actor::getPlayerPosition(), mPosition);
                    toPlayer = difference;
                    ((ObjBombBase*)actor)->startRebound(angleOf(toPlayer), 0.8f);
                }
            }
        }
    }
    onHit(contact);
}

// Lets attacks glance off where the armor is whole or the beast is in the dark.
void EnemyJewelRock::filterHitContact(ContactInfo* contact)
{
    sead::Vector3f hitPosition2;
    sead::Vector3f hitPosition;
    CollisionShape* body2Shape;
    s32 v6;
    s32 v7;
    s32 v8;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        HitKind hitKind = otherAttr->mHitKind;
        EnemyJewelRockPart* enemyJewelRockPart = &mJewelParts[0];
        if (hitKind == cHitKind_Bomb) {
            if (enemyJewelRockPart->mLife > 0) {
                getHitPosition(&hitPosition, &contact->mOtherId, 0xF, &contact->mPosition);
                s32 part = findNearestPart(&hitPosition);
                if ((u32)part < 5) enemyJewelRockPart = &enemyJewelRockPart[part];
                if (enemyJewelRockPart->mLife > 0) goto L51;
            } else if (isLit()) {
                getHitPosition(&hitPosition2, &contact->mOtherId, 0xF, &contact->mPosition);
                if (isNearHead(&hitPosition2)) goto L51;
            }
            setShapeAttribute(mBodyShape, 0, 7, 1);
            body2Shape = mBody2Shape;
            v6 = 1;
            v7 = 7;
            v8 = 0;
        } else {
            if (hitKind == cHitKind_Arrow) {
                if (enemyJewelRockPart->mLife <= 0 && isLit() && isNearHead(&contact->mPosition)) goto L51;
            } else if (hitKind != cHitKind_HookShot && hitKind != cHitKind_Boomerang) {
                goto L51;
            }
            setShapeAttribute(mBodyShape, 5, 0, 1);
            body2Shape = mBody2Shape;
            v6 = 1;
            v7 = 0;
            v8 = 5;
        }
        setShapeAttribute(body2Shape, v8, v7, v6);
    }
L51:;
    filterHit(contact);
}

void EnemyJewelRock::damagePart(s32 part, s32 damage, s32 attackKind, bool dropsFew)
{
    s32 effect[3];
    xlink::UserInstanceELink* effects;
    const char* p3;
    s32 v8;
    s32 v9;
    s32 isBomb = attackKind == 0xF ? 1 : 0;
    EnemyJewelRockPart* enemyJewelRockPart = &mJewelParts[0];
    EnemyJewelRockPart* enemyJewelRockPart2 = &mJewelParts[part];
    if ((u32)part < 5) enemyJewelRockPart = enemyJewelRockPart2;
    s32 loss = damage;
    s32 life = enemyJewelRockPart->mLife;
    if (isBomb == 0) loss = 4;
    if ((u32)part < 5) {
        s32* p = &enemyJewelRockPart2->mLife;
        s32 v3 = enemyJewelRockPart2->mLife - loss;
        enemyJewelRockPart2->mLife = v3;
        if (v3 < 0) *p = 0;
    }
    s32 isHead = part == 0 ? 1 : 0;
    if ((u32)part >= 5) enemyJewelRockPart2 = &mJewelParts[0];
    s32 isBroken = enemyJewelRockPart2->mLife <= 0 ? 1 : 0;
    if (isHead == 0) {
        if ((u8)mStateMachine.mState == 0xA) {
            const char* p2 = sEnemyJewelRockLimbBreakEffectNames[part + 3].cstr();
            effects = mEventPlayer.mEffects;
            p3 = p2;
            if (!effects) goto L56;
        } else {
            const char* p4 = sEnemyJewelRockPartJointNames[part + 4].cstr();
            effects = mEventPlayer.mEffects;
            p3 = p4;
            if (!effects) goto L56;
        }
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, p3);
    L56:;
        v8 = isBroken;
        v9 = 0;
        if (v8 != v9) {
            s32 mesh = mModel->findMesh(sEnemyJewelRockMaskJointNames[part + 1]);
            mModel->setMeshVisible(false, mesh);
        }
    } else {
        if (life > 0x18) {
            xlink::UserInstanceELink* effects2 = mEventPlayer.mEffects;
            if (effects2) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects2, "BreakHead");
        }
        v8 = isBroken;
        v9 = 0;
        if (v8 == v9) {
            s32 life2 = mJewelParts[0].mLife;
            s32 shownMask = 0;
            if (life2 <= 0) {
                shownMask = 2;
            } else if (life2 <= 0x18) {
                shownMask = 1;
            }
            s32 i = 0;
            do {
                mMasks[safeIndex(i, 2)]->mModel->setVisible(i == shownMask ? 1 : 0);
                i++;
                v8 = i;
                v9 = 2;
            } while (v8 < v9);
        }
    }
    s32 isHeadBombed = isHead & isBomb & ~isBroken;
    if (isHeadBombed != 0 || ((isBomb | isBroken) & ~isHead) != 0) {
        getPartPosition((sead::Vector3f*)((xlink::HandleELink*)effect), part);
        dropRupees((sead::Vector3f*)((xlink::HandleELink*)effect), part, dropsFew);
    }
    mIsHurt = true;
}

// One: the nearest that burns.
void EnemyJewelRock::putOutCandles(bool all)
{
    ActorBase* nearest = NULL;
    ActorMgr* sActorMgr2 = sActorMgr;
    f32 minDistance = 3.40282347e38f;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_MojSwitchCandle, sActorMgr2->mTable.mActors);
    while (sActorMgr->mTable.mEnd != p) {
        ActorBase* candle = *p;
        if (candle) {
            if (!all) {
                if (field<u8>(candle, 0x478) != 0) {
                    f32 x6 = mPosition.x - field<f32>(candle, 0x3D0);
                    f32 x7 = mPosition.z - field<f32>(candle, 0x3D8);
                    f32 distance = x6 * x6 + x7 * x7;
                    if (minDistance > distance) {
                        minDistance = distance;
                        nearest = candle;
                    }
                }
            } else {
                ((MojSwitchCandle*)candle)->putOut();
            }
        }
        p = sActorMgr->findNextActor(cActorId_MojSwitchCandle, &p[1]);
    }
    if (all || !nearest) return;
    ((MojSwitchCandle*)nearest)->putOut();
}

void EnemyJewelRock::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mIsHurt && playAnim(0x17, -1, 0)) {
        s32 v2 = toUInt(getAnimFrameMax());
        mBlinkTimer.mDuration = v2;
        if (v2 == 0) {
            mBlinkTimer.mRate = 0.0f;
        } else {
            mBlinkTimer.mRate = 1.0f / (f32)(u32)v2;
        }
        mBlinkTimer.mTime = 0;
    }
}

EnemyReactionKind EnemyJewelRock::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    s32 turn;
    EnemyReactionKind v3;
    f32 x;
    if (mLife > 0) {
        if (reaction == cRT_DalianFaint || (mJewelParts[0].mLife <= 0 && reaction == cRT_DrinkPurple && !isLit())) {
            mSwings.start();
        } else if ((u32)((u8)reaction - 5) > 4) {
            if (mIsMaskBreakStarted || mJewelParts[0].mLife > 0) {
                if (!mHasShifted && mHeadDamage >= 0x18) {
                    mIsHurt = false;
                    mHasShifted = true;
                    mCanWeaken = true;
                    mHitCount = 0;
                    mStateMachine.change(0xB);
                    showHit(mHit, 0xC, 1, 1);
                    return cRT_None;
                }
                if (mJewelParts[0].mLife <= 0 && mIsHitEffective && (u8)damage->mKind == 2) {
                    v3 = reaction;
                    mHitCount = 0;
                    return v3;
                }
                if (mHitCount > 0) {
                    sead::Vector3f* vector3f = Actor::getPlayerPosition();
                    s8 state = mStateMachine.mState;
                    if (state != 8 && state != 0xE && !sEventMgr->mCurrent) {
                        s32 sEnemyJewelRockBiteMaxAngle2 = sEnemyJewelRockBiteMaxAngle;
                        difference.setSub(*vector3f, mPosition);
                        toPlayer = difference;
                        s32 playerAngle = angleOf(toPlayer);
                        turn = mAngle - playerAngle;
                        if ((u32)absAngle(&turn) < (u32)sEnemyJewelRockBiteMaxAngle2) {
                            f32 x12 = mPosition.x - vector3f->x;
                            f32 x13 = mPosition.z - vector3f->z;
                            if (x12 * x12 + x13 * x13 <= 36.0f && checkChance(0x32)) {
                                mIsHurt = false;
                                mStateMachine.change(8);
                                goto LB1;
                            }
                        }
                    }
                    mHitCount = 0;
                }
                if (reaction == cRT_AttackBack) return cRT_None;
                if (reaction != cRT_DrinkPurple && (u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) {
                    mStatus |= 128;
                    return reaction;
                }
                if (mIsHitEffective) {
                    v3 = cRT_ZeroKnockBack;
                    return v3;
                }
            } else {
                mIsHurt = false;
                mHitCount = 0;
                mStateMachine.change(9);
            }
        LB1:;
            showHit(mHit, 0xC, 1, 1);
        }
        return cRT_None;
    }
    mEnemyFlags |= 0x4000;
    showHit(mHit, 0xC, 1, 1);
    v3 = cRT_None;
    return v3;
}

// The bones of the bare head stay tiny until the mask breaks.
void EnemyJewelRock::shrinkHeadJoints()
{
    f32 x;
    if (!mIsMaskBroken) {
        s32 i = 0;
        do {
            s32 v = mModel->findJoint(sEnemyJewelRockHeadJointNames[i]);
            i++;
            H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v];
            h3dBoneTransform->mScale.x = 0.1f;
            h3dBoneTransform->mScale.y = 0.1f;
            h3dBoneTransform->mScale.z = 0.1f;
            h3dBoneTransform->mFlags &= ~0x2800000;
        } while (i < 2);
    }
}

void EnemyJewelRock::startDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStateMachine.change(0x14);
}

void EnemyJewelRock::calc()
{
    sead::Vector3f shadowOffset;
    sead::Vector3f sphereOffset;
    s32 pulseKind;
    sead::Vector3f* vector3f;
    s32 isHeadBare;
    s32 isHipBare;
    setShapeAttribute(mBodyShape, 0, 0, 1);
    setShapeAttribute(mBody2Shape, 0, 0, 1);
    mIsHurt = false;
    mPrevLitCandleNum = mLitCandleNum;
    ActorMgr* sActorMgr2 = sActorMgr;
    s32 litCandleNum = 0;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_MojSwitchCandle, sActorMgr2->mTable.mActors);
    while (sActorMgr->mTable.mEnd != p) {
        ActorBase* candle = *p;
        ActorBase** p3 = &p[1];
        ActorMgr* sActorMgr3 = sActorMgr;
        ActorBase* actorBase = candle;
        s32 v5 = 0;
        if ((u32)(s32)actorBase != (u32)v5) {
            actorBase = (ActorBase*)field<u8>(candle, 0x478);
            v5 = 0;
        }
        s32 cActorId_MojSwitchCandle2 = cActorId_MojSwitchCandle;
        if ((u32)(s32)actorBase != (u32)v5) litCandleNum++;
        p = sActorMgr3->findNextActor(cActorId_MojSwitchCandle2, p3);
    }
    mLitCandleNum = litCandleNum;
    mWasLit = mIsLit;
    bool v7 = isLit();
    mIsLit = v7;
    if (!v7) {
        pulseKind = 0;
    } else {
        s16 life = mLife;
        if (life <= 16) {
            mPulseKind = life <= 0 ? 0 : 2;
            goto L44;
        }
        if (life > 32) goto L44;
        pulseKind = 1;
    }
    mPulseKind = pulseKind;
L44:;
    bool v10 = updateDamage();
    if (v10) {
        s8 state = mStateMachine.mState;
        if (state != 0x13 && state != 0x14 && checkReaction(0, NULL)) mStateMachine.change(0x13);
        if (mJewelParts[0].mLife <= 0 && mHeadDamage >= 0x18) {
            if (mHasDarkEffects && mIsLit != mWasLit) updateDarkEffects();
            if (!mIsLit) {
                mLitTimer.mDuration = 0x258;
                mLitTimer.mRate = 0.0016666667f;
                mLitTimer.mTime = 0;
                mHasWeakened = false;
            } else {
                if (!sEventMgr->mCurrent && !isAnyCandleLit()) igniteCandles();
                u32 time = mLitTimer.mTime;
                if (time < mLitTimer.mDuration) mLitTimer.mTime = (s32)time + 1;
            }
        }
        mStateMachine.execute();
        stopFall(&mVelocity.y);
        updateJointAngles();
        move();
        updateShapeSizes();
        if (mJewelParts[0].mLife <= 0) {
            vector3f = &sEnemyJewelRockBareFrontSphereOffset;
            isHeadBare = 1;
        } else {
            vector3f = &sEnemyJewelRockFrontSphereOffset;
            isHeadBare = 0;
        }
        rotateOffset(&sphereOffset, vector3f);
        setExtraSphere(&sphereOffset, 0, 1.2f);
        s32 v33 = mJewelParts[3].mLife;
        s32 v34 = 0;
        if (v33 <= v34) {
            v33 = mJewelParts[4].mLife;
            v34 = 0;
            if (v33 <= v34) {
                isHipBare = 1;
                goto LBF;
            }
        }
        isHipBare = 0;
    LBF:;
        rotateOffset(&sphereOffset, (isHeadBare | isHipBare) != 0 ? &sEnemyJewelRockBareHipSphereOffset : &sEnemyJewelRockHipSphereOffset);
        setExtraSphere(&sphereOffset, 1, (isHeadBare | isHipBare) != 0 ? 1.5f : 2.0f);
        updateCollision();
        rotateOffset(&shadowOffset, &mRestShadowOffset);
        mShadowOffset = shadowOffset;
        updateModel(NULL, 0);
        for (s32 i = 0; i < 2; i++) {
            EnemyJewelRockMask** p4 = &mMasks[safeIndex(i, 2)];
            if (*p4) mMasks[safeIndex(i, 2)]->update(NULL, NULL, NULL);
        }
        ActorModel* model = mBreakMask->mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &mPosition);
        mBreakMask->update();
    }
}

EnemyJewelRock::EnemyJewelRock(ActorParam* param)
    : EnemyBase(param, &sEnemyJewelRockParam),
      mBreakMask(NULL),
      mHasBarkedAtHalfLife(false),
      mTargetAngle(mAngle),
      mRunStartPosition(mPosition),
      mTargetPosition(mPosition),
      mMoveSpeed(0.0f),
      mRunCount(0),
      mCornerIndex(0),
      mRunsForward(false),
      mTurnsBack(false),
      mHasSkippedCorner(false),
      mBiteShape(createShape(1)),
      mBiteAttack(new Collider()),
      mHitCount(0),
      mEvent(this, true, &EnemyJewelRock::startDie),
      mCameraTarget(sead::Vector3f::zero),
      mAppearTimer(90, 1.0f),
      mShakeCount(0),
      mHasAppearStarted(false),
      mIsSufferLooping(false),
      mIsMaskBroken(false),
      mHasDarkEffects(false),
      mChestOffset(sead::Vector3f::zero),
      mRestShadowOffset(mShadow->mOffset),
      mLitCandleNum(0),
      mPrevLitCandleNum(0),
      mNextState(cEnemyJewelRockState_Wait),
      mHeadDamage(0),
      mIsHitEffective(false),
      mIsHurt(false),
      mIsMaskBreakStarted(false),
      mHasShifted(false),
      mIsLit(false),
      mWasLit(false),
      mCanWeaken(false),
      mHasWeakened(false),
      mHasShownWeaken(false),
      mHitContactFilter(this, (bool (EnemyJewelRock::*)(ContactInfo *))&EnemyJewelRock::filterHitContact),
      mHitContactDelegate(this, (bool (EnemyJewelRock::*)(ContactInfo *))&EnemyJewelRock::onHitContact),
      mMoveContactDelegate(this, &EnemyJewelRock::onMoveContact),
      mUpdateModelDelegate(this, &EnemyJewelRock::shrinkHeadJoints)
{
    mJointCallback.mOwner = this;
    mJointCallback.mHeadJoint = 0;
    mJointCallback.mChestJoint = 0;
    mJointCallback.mTailJoint = 0;
    mJointCallback.mHeadYaw = 0;
    mJointCallback.mChestYaw = 0;
    mJointCallback.mTailYaw = 0;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    createAnim(25);
    for (s32 i = 0; i < 25; i++) addAnim(i, sEnemyJewelRockAnimNames[i]);
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyJewelRockMaterialAnimNames[0]);
    startMaterialAnim();
    playMaterialAnim(0, 0);
    setMaterialAnimSpeed(0.0f);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    s32 headJoint = mModel->findJoint("head");
    s32 chestJoint = mModel->findJoint("chest");
    s32 tailJoint = mModel->findJoint("tail1");
    mJointCallback.mHeadJoint = headJoint;
    mJointCallback.mChestJoint = chestJoint;
    mJointCallback.mTailJoint = tailJoint;
    mModel->mSkeletonState->mTransforms[headJoint].mFlags |= 0x10;
    mModel->mSkeletonState->mTransforms[chestJoint].mFlags |= 0x10;
    mModel->mSkeletonState->mTransforms[tailJoint].mFlags |= 0x10;
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    const sead::Matrix34f& chest = mModel->mSkeletonState->mMatrices[chestJoint];
    mChestOffset.x = chest.m[0][3];
    mChestOffset.y = chest.m[1][3];
    mChestOffset.z = chest.m[2][3];
    mSwings.init(1, &sEnemyJewelRockSwingAmplitude, &sEnemyJewelRockSwingMinStep, 0.5f, 0.7f, &sEnemyJewelRockSwingMaxStep, &sEnemyJewelRockSwingStopAmplitude);

    mMaskHeap.create(false);
    sead::Heap* maskHeap = mMaskHeap.mHeap;
    previousHeap = maskHeap != NULL ? sHeapMgr->setCurrentHeap(maskHeap) : cUnchanged;
    mMasks[0] = new EnemyJewelRockMask(this, sEnemyJewelRockMaskModelNames[0], NULL, 0);
    mMasks[1] = new EnemyJewelRockMask(this, sEnemyJewelRockMaskModelNames[1], sEnemyJewelRockSecondMaskNames, 1);
    mBreakMask = new EnemySubModel(this, 1, "JewelRockMask", -1.0f, 1, 0, 2, true);
    mBreakMask->loadAnim(0, "JewelRockMask");
    mBreakMask->startAnim();
    mBreakMask->playAnim(0, -1);
    mBreakMask->mAnimator->mTracks->mSpeed = 0.0f;
    mBreakMask->mModel->setVisible(false);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    for (s32 i = 0; i < 2; i++) mMasks[safeIndex(i, 2)]->mModel->setVisible(i == 0);

    mBiteShape->mFlags |= 8;
    mBiteAttack->mIsEnabled = false;
    HitAttr* biteHitAttr = getHitAttr(1);
    s32 ownerId = mId;
    initCollider(mBiteAttack, mBiteShape, biteHitAttr, &ownerId, param->mRoom, NULL, 0xFFFF);
    mBiteShape->update();

    for (s32 i = 0; i < 4; i++) mModel->setMeshVisible(true, mModel->findMesh(sEnemyJewelRockLimbMeshNames[i]));
    updateModel(NULL, 0);
    for (s32 i = 0; i < 2; i++) {
        if (mMasks[safeIndex(i, 2)] != NULL) mMasks[safeIndex(i, 2)]->update(NULL, NULL, NULL);
    }
    ActorModel* breakMaskModel = mBreakMask->mModel;
    breakMaskModel->mFlags |= 0x40000000;
    makeMatrixY(&breakMaskModel->mMatrix, mAngle, &mPosition);
    mBreakMask->update();
    loadSquareRoute(mCorners, param->mRails[0]);

    for (s32 i = 0; i < 5; i++) {
        mJewelParts[safeIndex(i, 5)].mOffset = sEnemyJewelRockPartOffsets[i];
        mJewelParts[safeIndex(i, 5)].mJoint = mModel->findJoint(sEnemyJewelRockPartJointNames[i]);
        mJewelParts[safeIndex(i, 5)].mLife = i == 0 ? 48 : 24;
    }

    mHitFilter = (EnemyBaseDelegate*)&mHitContactFilter;
    mHitCallback = (EnemyBaseDelegate*)&mHitContactDelegate;
    mContactDelegate = (ContactDelegate*)&mMoveContactDelegate;
    mAfterAnim = &mUpdateModelDelegate;
    setShapeAttribute(mBodyShape, 5, 0, 1);
    setShapeAttribute(mBody2Shape, 5, 0, 1);
    mAttackSize = sEnemyJewelRockFrontSize;
    mAttack2Size = sEnemyJewelRockHipSize;
    mBodySize = sEnemyJewelRockFrontSize;
    mBody2Size = sEnemyJewelRockHipSize;
    setCollisionRadius(1.5f);

    mStateHeap.create(false);
    sead::Heap* stateHeap = mStateHeap.mHeap;
    previousHeap = stateHeap != NULL ? sHeapMgr->setCurrentHeap(stateHeap) : cUnchanged;
    mStateMachine.initialize(this, 21);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 21;
    mStateMachine.registerState(cEnemyJewelRockState_Wait, "cState_Wait", &EnemyJewelRock::enterWait, &EnemyJewelRock::executeWait, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Turn, "cState_Turn", &EnemyJewelRock::enterTurn, &EnemyJewelRock::executeTurn, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Run, "cState_Run", &EnemyJewelRock::enterRun, &EnemyJewelRock::executeRun, &EnemyJewelRock::exitRun);
    mStateMachine.registerState(cEnemyJewelRockState_Sight, "cState_Sight", &EnemyJewelRock::enterSight, &EnemyJewelRock::executeSight, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_TailSt, "cState_TailSt", &EnemyJewelRock::enterTailSt, &EnemyJewelRock::executeTailSt, &EnemyJewelRock::exitTailSt);
    mStateMachine.registerState(cEnemyJewelRockState_Tail, "cState_Tail", &EnemyJewelRock::enterTail, &EnemyJewelRock::executeTail, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_PreBark, "cState_PreBark", &EnemyJewelRock::enterPreBark, &EnemyJewelRock::executePreBark, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Bark, "cState_Bark", &EnemyJewelRock::enterBark, &EnemyJewelRock::executeBark, &EnemyJewelRock::exitBark);
    mStateMachine.registerState(cEnemyJewelRockState_Bite, "cState_Bite", &EnemyJewelRock::enterBite, &EnemyJewelRock::executeBite, &EnemyJewelRock::exitBite);
    mStateMachine.registerState(cEnemyJewelRockState_Suffer, "cState_Suffer", &EnemyJewelRock::enterSuffer, &EnemyJewelRock::executeSuffer, &EnemyJewelRock::exitSuffer);
    mStateMachine.registerState(cEnemyJewelRockState_Break, "cState_Break", &EnemyJewelRock::enterBreak, &EnemyJewelRock::executeBreak, &EnemyJewelRock::exitBreak);
    mStateMachine.registerState(cEnemyJewelRockState_ShiftSt, "cState_ShiftSt", &EnemyJewelRock::enterShiftSt, &EnemyJewelRock::executeShiftSt, &EnemyJewelRock::exitShiftSt);
    mStateMachine.registerState(cEnemyJewelRockState_Shift, "cState_Shift", &EnemyJewelRock::enterShift, &EnemyJewelRock::executeShift, &EnemyJewelRock::exitShift);
    mStateMachine.registerState(cEnemyJewelRockState_ShiftEd, "cState_ShiftEd", &EnemyJewelRock::enterShiftEd, &EnemyJewelRock::executeShiftEd, &EnemyJewelRock::exitShiftEd);
    mStateMachine.registerState(cEnemyJewelRockState_Weaken, "cState_Weaken", &EnemyJewelRock::enterWeaken, &EnemyJewelRock::executeWeaken, &EnemyJewelRock::exitWeaken);
    mStateMachine.registerState(cEnemyJewelRockState_Hide, "cState_Hide", &EnemyJewelRock::enterHide, &EnemyJewelRock::executeHide, &EnemyJewelRock::exitHide);
    mStateMachine.registerState(cEnemyJewelRockState_Interval, "cState_Interval", &EnemyJewelRock::enterInterval, &EnemyJewelRock::executeInterval, &EnemyJewelRock::exitInterval);
    mStateMachine.registerState(cEnemyJewelRockState_Fall, "cState_Fall", &EnemyJewelRock::enterFall, &EnemyJewelRock::executeFall, &EnemyJewelRock::exitFall);
    mStateMachine.registerState(cEnemyJewelRockState_Land, "cState_Land", &EnemyJewelRock::enterLand, &EnemyJewelRock::executeLand, &EnemyJewelRock::exitLand);
    mStateMachine.registerState(cEnemyJewelRockState_Reaction, "cState_Reaction", &EnemyJewelRock::enterReaction, &EnemyJewelRock::executeReaction, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Die, "cState_Die", &EnemyJewelRock::enterDie, &EnemyJewelRock::executeDie, NULL);
    mStateMachine.change(cEnemyJewelRockState_Hide);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mEnemyFlags |= 0x100000;
    mIceReaction = 4;
    setFreezeFrames(-1, -1);
    disablePush();
    sSoundMgr->prepareBossBgm(60);
    setEffectHeight(2.5f);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    mRestShadowOffset.y = 0.0f;
}

EnemyJewelRock::~EnemyJewelRock()
{

}

// Takes the four corners from a rail; the middles of the four edges and the center follow from them.
void loadSquareRoute(sead::Vector3f* points, s32 rail)
{
    MapMgr* sMapMgr2 = sMapMgr;
    bool v = sMapMgr2->hasRails();
    if ((v ^ 1) == 0) {
        sead::PtrArrayImpl* rails = sMapMgr2->getRails();
        if ((u32)rails->mPtrNum > (u32)rail) {
            void* ptrs = rails->mPtrs[rail];
            if (ptrs) {
                for (s32 i = 0; i < 4; i++) {
                    s32 v2 = field<s32>(ptrs, 0x28);
                    if (v2 != 0 && (u32)field<s32>(ptrs, 0x20) > (u32)i) {
                        s32 v3 = field<s32>(v2, i * 4);
                        if (v3 != 0) {
                            sead::Vector3f* vector3f = &points[safeIndex(i, 4)];
                            f32 x = field<f32>(v3, 0x1C);
                            f32 x2 = field<f32>(v3, 0x18);
                            vector3f->z = field<f32>(v3, 0x20);
                            vector3f->y = x;
                            vector3f->x = x2;
                        }
                    }
                }
            }
        }
    }
    for (s32 j = 0; j < 4; j++) {
        s32 v4 = (s32)(j - ((s32)(j + ((u32)(j + 1 >> 0x1F) >> 0x1E)) + 1 & ~3)) + 1;
        points[safeIndex(j, 4) + 4].setAdd(points[safeIndex(j, 4)], points[safeIndex(v4, 4)]);
        sead::Vector3f* vector3f2 = &points[safeIndex(j, 4) + 4];
        vector3f2->setMul(*vector3f2, 0.5f);
    }
    ((sead::Vector3f*)((u8*)points + 0x60))->setAdd(*points, *(sead::Vector3f*)((u8*)points + 0x18));
    ((sead::Vector3f*)((u8*)points + 0x60))->setMul(*(sead::Vector3f*)((u8*)points + 0x60), 0.5f);
}

bool isAnyCandleBurning()
{
    sIsCandleBurning = false;
    sActorMgr->mTable.forEach((void*)&checkCandleBurning, NULL);
    return sIsCandleBurning;
}

void DampedSwings::update()
{
    s32 r12;
    s32* r6;
    DampedSwing* dampedSwing2;
    DampedSwings* dampedSwings2;
    s32 v6;
    DampedSwing* dampedSwing3;
    s32 i = 0;
    s32 v = i;
    do {
        DampedSwing* dampedSwing = &mSwings[safeIndex(i, 3)];
        if (dampedSwing->mIsOn) {
            s32 v2 = i;
            s32* p = &mSwings[((u32)v2 < 3 ? i : 0)].mTarget;
            s32* p2 = &mSwings[((u32)v2 < 3 ? i : 0)].mMinStep;
            DampedSwings* dampedSwings = this;
            if ((u32)v2 < 3) {
                r6 = (s32*)(i * 9);
                dampedSwing2 = &mSwings[i];
                r12 = i * 9;
            } else {
                dampedSwing2 = &mSwings[0];
            }
            s32* p3 = &dampedSwing2->mMaxStep;
            if ((u32)v2 < 3) {
                dampedSwings = (DampedSwings*)((u8*)this + (s32)r6 * 4);
                dampedSwings2 = (DampedSwings*)((u8*)this + r12 * 4);
            } else {
                dampedSwings2 = this;
            }
            bool v3 = chaseRate((s32*)dampedSwings2, *p, *p2, *p3, dampedSwings->mSwings[0].mRate);
            if (v3) {
                s32 v5 = i;
                if ((u32)v5 < 3) {
                    v6 = i * 9;
                    dampedSwing3 = &mSwings[i];
                } else {
                    dampedSwing3 = &mSwings[0];
                }
                s32* p4 = &dampedSwing3->mTarget;
                f32 x3 = (f32)*p4 * -field<f32>(this, ((u32)v5 < 3 ? v6 : 0) * 4 + 0x1C);
                s32 v7 = toInt(x3);
                if ((f32)v7 != x3 && !(0.0f <= x3)) v7--;
                *p4 = v7;
                r6 = &mSwings[safeIndex(i, 3)].mStopAmplitude;
                s32 v8 = absAngle(&mSwings[safeIndex(i, 3)].mTarget);
                if ((u32)v8 < (u32)*r6) mSwings[safeIndex(i, 3)].mTarget = v;
            }
        }
        i++;
    } while (i < 3);
}

DampedSwing::DampedSwing()
{
    mAngle = 0;
    mTarget = 0;
    mAmplitude = 0;
    mMinStep = 0;
    mMaxStep = 0;
    mStopAmplitude = 0;
}

bool DampedSwings::isStopped(s32 axis)
{
    DampedSwings* self = this;
    s32 v;
    DampedSwings* dampedSwings = self;
    DampedSwing* dampedSwing = &self->mSwings[axis];
    if ((u32)axis < 3) dampedSwings = (DampedSwings*)dampedSwing;
    if (dampedSwings->mSwings[0].mTarget == 0) {
        if ((u32)axis < 3) self = (DampedSwings*)dampedSwing;
        if (self->mSwings[0].mAngle == 0) {
            v = 1;
            return v;
        }
    }
    v = 0;
    return v;
}

void DampedSwings::start()
{
    DampedSwing* dampedSwing;
    DampedSwing* dampedSwing2;
    s32 i = 0;
    do {
        if ((u32)i < 3) {
            dampedSwing = &mSwings[i];
            dampedSwing2 = &mSwings[i];
        } else {
            dampedSwing2 = &mSwings[0];
            dampedSwing = &mSwings[0];
        }
        i++;
        dampedSwing->mTarget = dampedSwing2->mAmplitude;
    } while (i < 3);
}

void DampedSwings::init(s32 axis, s32* amplitude, s32* minStep, f32 rate, f32 damping, s32* maxStep, s32* stopAmplitude)
{
    DampedSwings* self = this;
    DampedSwing* dampedSwing = &self->mSwings[axis];
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mAngle = 0;
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mTarget = 0;
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mAmplitude = *amplitude;
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mMinStep = *minStep;
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mMaxStep = *maxStep;
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mStopAmplitude = *stopAmplitude;
    ((u32)axis < 3 ? dampedSwing : &self->mSwings[0])->mRate = rate;
    DampedSwings* dampedSwings = self;
    if ((u32)axis < 3) {
        dampedSwings = (DampedSwings*)dampedSwing;
        self = (DampedSwings*)dampedSwing;
    }
    dampedSwings->mSwings[0].mDamping = damping;
    self->mSwings[0].mIsOn = true;
}

DampedSwings::DampedSwings()
{
    DampedSwings* dampedSwings;
    DampedSwing* dampedSwing;
    s32 i = 0;
    s32 v2 = i;
    do {
        s32 v3 = i;
        if ((u32)v3 < 3) {
            dampedSwing = &mSwings[i];
        } else {
            dampedSwings = this;
            dampedSwing = &mSwings[0];
        }
        dampedSwing->mAngle = v2;
        if ((u32)v3 < 3) dampedSwings = (DampedSwings*)&mSwings[i];
        dampedSwings->mSwings[0].mTarget = v2;
        mSwings[((u32)v3 < 3 ? i : 0)].mAmplitude = v2;
        mSwings[((u32)v3 < 3 ? i : 0)].mMinStep = v2;
        mSwings[((u32)v3 < 3 ? i : 0)].mMaxStep = v2;
        mSwings[((u32)v3 < 3 ? i : 0)].mStopAmplitude = v2;
        mSwings[((u32)v3 < 3 ? i : 0)].mRate = 0.0f;
        mSwings[((u32)v3 < 3 ? i : 0)].mDamping = 0.0f;
        dampedSwings = (DampedSwings*)&mSwings[((u32)v3 < 3 ? i : 0)];
        i++;
        dampedSwings->mSwings[0].mIsOn = v2;
    } while (i < 3);
}

// For bombs the place of the bomb counts, for a stab the part next to the hit.
void EnemyJewelRock::getHitPosition(sead::Vector3f* out, s32* attackerId, s32 attackKind, sead::Vector3f* hitPosition)
{
    if (attackKind == 0xF) {
        Actor* actor = sActorMgr->mTable.findById(*attackerId);
        if (actor) {
            f32 x = actor->mPosition.x;
            f32 y = actor->mPosition.y;
            out->z = actor->mPosition.z;
            out->x = x;
            out->y = y;
            return;
        }
    } else if (attackKind == 2) {
        getPartPosition(out, findNearestPart(hitPosition));
        return;
    }
    *out = *hitPosition;
}

sead::Vector3f* EnemyJewelRock::getPartPosition(sead::Vector3f* out, s32 part)
{
    sead::Vector3f offset;
    f32 x;
    EnemyJewelRockPart* enemyJewelRockPart = &mJewelParts[part];
    H3dSkeletonState* skeletonState = mModel->mSkeletonState;
    s32 joint = ((u32)part < 5 ? enemyJewelRockPart : &mJewelParts[0])->mJoint;
    if ((u32)part >= 5) enemyJewelRockPart = &mJewelParts[0];
    sead::Matrix34f* matrix34f = &skeletonState->mMatrices[joint];
    out->x = matrix34f->m[0][3];
    out->y = matrix34f->m[1][3];
    out->z = matrix34f->m[2][3];
    rotateOffset(&offset, &enemyJewelRockPart->mOffset);
    out->setAdd(*out, offset);
    return out;
}

sead::Vector3f* EnemyJewelRock::rotateOffset(sead::Vector3f* out, sead::Vector3f* offset)
{
    *out = *offset;
    rotateY(out, mAngle);
    if (!(offset->z > mChestOffset.z)) return (sead::Vector3f*)&mOwnUpdateCollision;
    out->setSub(*out, mChestOffset);
    rotateY(out, mJointCallback.mChestYaw);
    out->setAdd(*out, mChestOffset);
    return out;
}

bool EnemyJewelRock::isNearHead(sead::Vector3f* position)
{
    f32 x;
    s32 joint = mModel->findJoint("nose");
    sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[joint];
    f32 distanceX = matrix34f->m[0][3] - position->x;
    f32 distanceZ = matrix34f->m[2][3] - position->z;
    return distanceX * distanceX + distanceZ * distanceZ <= 2.25f ? 1 : 0;
}

// Prefers a part that still has its jewels if one is within two units.
s32 EnemyJewelRock::findNearestPart(sead::Vector3f* position)
{
    sead::Vector3f partPosition;
    sead::Vector3f offset;
    s32 v4;
    s32 nearest = 5;
    s32 nearestWithLife = nearest;
    f32 minDistance = 3.40282347e38f;
    EnemyJewelRockPart* enemyJewelRockPart = &mJewelParts[0];
    f32 minLifeDistance = minDistance;
    for (s32 i = 0; i < 5; i++) {
        s32 joint = enemyJewelRockPart[safeIndex(i, 5)].mJoint;
        EnemyJewelRockPart* enemyJewelRockPart2 = enemyJewelRockPart;
        sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[joint];
        partPosition.x = matrix34f->m[0][3];
        partPosition.y = matrix34f->m[1][3];
        partPosition.z = matrix34f->m[2][3];
        if ((u32)i < 5) enemyJewelRockPart2 = &enemyJewelRockPart2[i];
        rotateOffset(&offset, &enemyJewelRockPart2->mOffset);
        partPosition.setAdd(partPosition, offset);
        f32 x11 = position->x - partPosition.x;
        f32 x12 = position->z - partPosition.z;
        f32 distance = x11 * x11 + x12 * x12;
        if (distance < minDistance) {
            minDistance = distance;
            nearest = i;
        }
        if (distance < 4.0f && distance < minLifeDistance) {
            EnemyJewelRockPart* enemyJewelRockPart3 = &enemyJewelRockPart[safeIndex(i, 5)];
            if (enemyJewelRockPart3->mLife > 0) {
                minLifeDistance = distance;
                nearestWithLife = i;
            }
        }
    }
    if (nearestWithLife != 5) {
        if ((u32)nearest < 5) enemyJewelRockPart = &enemyJewelRockPart[nearest];
        if (enemyJewelRockPart->mLife <= 0) {
            v4 = nearestWithLife;
            return v4;
        }
    }
    v4 = nearest;
    return v4;
}

// Two burning candles are enough; without its mask, one that still burns is.
bool EnemyJewelRock::isLit()
{
    if (mLitCandleNum < 2 && !isAnyCandleLit() && (mJewelParts[0].mLife > 0 || mHeadDamage < 0x18 || !isAnyCandleBurning())) return false;
    return true;
}
