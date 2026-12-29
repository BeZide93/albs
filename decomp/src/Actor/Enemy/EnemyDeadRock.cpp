#include "Actor/Enemy/EnemyDeadRock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyTogegomaParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBaseDelegate.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjMeganeLava.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "Types.hpp"

extern s32 data_00695BF4;
extern s32 data_00695BF8;
extern s32 data_00695BFC;
extern s32 data_00695C00;

void EnemyDeadRock::postCalc(s32 result)
{
    EnemyBase::postCalc(result);
    if (result == 0 || isPreloading()) {
        Event* current = sEventMgr->mCurrent;
        RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(current);
        if (roomChangeEvent || isPreloading()) updateMaterialAnim(1);
    }
}

void EnemyDeadRock::enterDie()
{
    die(-1);
}

void EnemyDeadRock::enterStop()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    playAnim(2, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyDeadRock::enterTurn()
{
    f32 x;
    s32 sEnemyDeadRockTurnStep2;
    playAnim(0, -1, 0);
    if (!mHasHitWall) mDirection = getRandom()->getU32(4);
    s32 direction = mDirection;
    if (direction != 0) {
        if (direction == 1) {
            direction = 0x40000000;
        } else if (direction == 2) {
            direction = (s32)(s32)0x80000000;
        } else {
            if (direction != 3) goto L1D;
            direction = (s32)(s32)0xC0000000;
        }
    }
    mTargetAngle = direction;
L1D:;
    s32 angle = mAngle;
    s32 targetAngle = mTargetAngle;
    if (angle == targetAngle) {
        mAngleSpeed = 0;
    } else {
        if ((u32)angle >= (u32)targetAngle) {
            if ((u32)(angle - targetAngle) > (u32)(s32)(s32)0x80000000) goto L31;
        } else if ((u32)(targetAngle - angle) <= (u32)(s32)(s32)0x80000000) {
            goto L31;
        }
        sEnemyDeadRockTurnStep2 = mAngleSpeed - sEnemyDeadRockTurnStep;
        goto L29;
    L31:;
        sEnemyDeadRockTurnStep2 = sEnemyDeadRockTurnStep;
    L29:;
        mAngleSpeed = sEnemyDeadRockTurnStep2;
    }
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
}

void EnemyDeadRock::enterWait()
{
    s32 r1;
    s32 r2;
    func_00205F20((s32)this, r1, r2, 0);
}

void EnemyDeadRock::enterWalk()
{
    f32 x;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    playAnim(1, -1, 0);
    setAnimSpeed(1.0f);
    mWallHitCount = 0;
    if (!mHasHitWall) {
        mStateMachine.mTimer = 0;
        mWalkDuration = (s32)getRandom()->getU32(0x1E) + 0x78;
        mWalkTime = 0;
    }
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    s8 direction = mDirection;
    f32 x5 = 0.125f;
    if (direction != 0) {
        if (direction != 1) {
            x5 = -0.125f;
            if (direction == 2) goto L2D;
            if (direction != 3) return;
        }
        mVelocity.x = x5;
        return;
    }
L2D:;
    mVelocity.z = x5;
}

void EnemyDeadRock::executeReaction()
{
    if (!mIsSpinning) {
        EnemyReaction* reaction = mReaction;
        if ((u8)reaction->mStateMachine.mState == cState_Wait) {
            if ((u8)reaction->mStateMachine.mPrevState == cState_Walk) {
                mStateMachine.change(cState_Kyorokyoro);
            } else {
                mStateMachine.change(cState_PetrifactionStart);
            }
            setLife(getLifeMax());
        }
    } else {
        s32 v6 = mAngleSpeed + mSpinDeceleration;
        mAngleSpeed = v6;
        mAngle = v6 + mAngle;
        if (mAngleSpeed >= 0) {
            mAngleSpeed = 0;
            mStateMachine.change(cState_PetrifactionStart);
            setLife(getLifeMax());
            mIsSpinning = false;
        }
    }
}

void EnemyDeadRock::executeUniqueDie()
{
    sead::Vector3f vector2;
    sead::Vector3f change;
    sead::Vector3f difference;
    sead::Vector3f toPlayer;
    sead::Vector3f targetVelocity;
    sead::Vector3f vector;
    f32 turnRate;
    f32 y;
    s32 playerAngle;
    f32 x;
    bool hitWall = isOnWall();
    if (hitWall) mVelocity.setMul(mVelocity, 0.8f);
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    f32 playerZ = toPlayer.z;
    f32 playerX = toPlayer.x;
    if (playerZ == 0.0f && playerX == 0.0f) {
        playerAngle = 0;
    } else if (!(playerZ >= 0.0f)) {
        if (!(playerX >= 0.0f)) {
            if (!(playerZ <= playerX)) {
                playerAngle = (s32)(s32)0xC0000000 - atanTable(playerZ / playerX);
            } else {
                playerAngle = atanTable(playerX / playerZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-playerZ >= playerX)) {
            playerAngle = atanTable(-playerZ / playerX) + 0x40000000;
        } else {
            playerAngle = (s32)(s32)0x80000000 - atanTable(playerX / -playerZ);
        }
    } else if (!(playerX >= 0.0f)) {
        if (!(playerZ >= -playerX)) {
            playerAngle = atanTable(playerZ / -playerX) + (s32)(s32)0xC0000000;
        } else {
            playerAngle = -atanTable(-playerX / playerZ);
        }
    } else if (!(playerZ >= playerX)) {
        playerAngle = 0x40000000 - atanTable(playerZ / playerX);
    } else {
        playerAngle = atanTable(playerX / playerZ);
    }
    u32 duration = mDieTurnTimer.mDuration;
    if ((s32)duration != 0) {
        u32 time = mDieTurnTimer.mTime;
        if ((s32)time != 0) {
            turnRate = duration <= time ? 1.0f : (f32)(u32)time * mDieTurnTimer.mRate;
            goto L68;
        }
    }
    turnRate = 0.0f;
L68:;
    lerpAngle(&mAngle, mDieStartAngle, playerAngle, turnRate);
    u32 time2 = mDieTimer.mTime;
    u32 duration2 = mDieTimer.mDuration;
    if (time2 < duration2) {
        s32 framesLeft = duration2 - time2;
        if (framesLeft <= 1) framesLeft = 1;
        targetVelocity = mDieVelocity;
        vector.setSub(targetVelocity, mVelocity);
        difference = vector;
        vector2.setMul(difference, 1.0f / (f32)framesLeft);
        y = vector2.y;
        f32 z2 = vector2.z;
        change.x = vector2.x;
        change.y = y;
        change.z = z2;
        mVelocity.setAdd(mVelocity, change);
    } else {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    bool isAnimOver = isAnimEnd();
    if (isAnimOver) {
        mStateMachine.change(cState_Die);
        return;
    }
    u32 time3 = mDieTimer.mTime;
    if (time3 < mDieTimer.mDuration) mDieTimer.mTime = (s32)time3 + 1;
    u32 time4 = mDieTurnTimer.mTime;
    if (time4 < mDieTurnTimer.mDuration) mDieTurnTimer.mTime = (s32)time4 + 1;
}

f32 EnemyDeadRock::getDamageRate(HitInfo* hit)
{
    f32 x = 0.0f;
    if (mHitAttr == mPetrifiedHitAttr) {
        HitKind kind = mHit->mKind;
        if (kind == cHitKind_Hammer || kind == cHitKind_Bomb) x = 1.0f;
    }
    return x;
}

void EnemyDeadRock::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mHitAttr != mPetrifiedHitAttr) {
        s32 state = (u8)mReaction->mStateMachine.mState;
        if (state == 0xF) {
            s8 kind = damage->mKind;
            u8 v = damage->unk26;
            if ((kind != -1 && kind != 0x1F) || v == 0xC) {
                playSE(sead::SafeString("SE_DeadRock_DAMAGE"), NULL);
                if (kind == 5) mIsSpinning = true;
            }
        }
        if (getAnim() != 4 && (u32)(state - 5) > 4 && state != 0 && state != 2 && state != 0xA) {
            playAnim(4, -1, 0);
            setAnimSpeed(1.0f);
            playMaterialAnim(1, 0);
            setMaterialAnimFrame(0.0f);
            setMaterialAnimSpeed(1.0f);
        }
    }
}

void EnemyDeadRock::enterPetrifactionRevive()
{
    playMaterialAnim(0, 0);
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    playAnim(6, 0, 0);
}

EnemyReactionKind EnemyDeadRock::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind v2;
    if (reaction == cRT_AttackBack) {
        setLife(getLifeMax());
        return cRT_None;
    }
    if (reaction == cRT_BoomerangHookshotFreeze || reaction == cRT_HammerFlatDie || reaction == cRT_IceKnockBack) {
        v2 = cRT_SmallKnockBack;
    } else {
        v2 = reaction;
        mStatus |= 128;
    }
    return v2;
}

void spawnEnemyDeadRock(sead::Vector3f* position, s16 kind)
{
    s32 actorParam[178];
    f32 x;
    if ((u32)kind >= 2) return;
    ((ActorParam*)actorParam)->mAngleY = 0;
    ((ActorParam*)actorParam)->mAngleZ = 0;
    ((ActorParam*)actorParam)->mAngleX = 0;
    ((ActorParam*)actorParam)->mPlacementType = 0;
    ((ActorParam*)actorParam)->mParentId = 0;
    field<s32>(((ActorParam*)actorParam), 0x2C0) = 0;
    ((ActorParam*)actorParam)->reset();
    ((ActorParam*)actorParam)->mProfile = ActorProfile::get(cActorId_EnemyDeadRock);
    ((ActorParam*)actorParam)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)actorParam)->mArgs[1] = kind;
    ((ActorParam*)actorParam)->mPosition.x = position->x;
    ((ActorParam*)actorParam)->mPosition.y = position->y;
    ((ActorParam*)actorParam)->mPosition.z = position->z;
    ((ActorParam*)actorParam)->mAngleY = 0;
    sActorMgr->requestSpawn(((ActorParam*)actorParam));
}

bool EnemyDeadRock::onCollide(ContactInfo* contact)
{
    f32 y = contact->mNormal.y;
    if (!(y > 0.0f)) y = -y;
    if (y < 0.1f) mWallNormalSum.setAdd(mWallNormalSum, contact->mNormal);
    return EnemyBase::onCollide(contact);
}

void EnemyDeadRock::calc()
{
    f32 y;
    f32 x;
    s32 hitWaitFrames = mHitWaitFrames - 1;
    if (hitWaitFrames < 0) hitWaitFrames = 0;
    mHitWaitFrames = hitWaitFrames;
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 4 && state != 5 && state != 0xB) {
        HitInfo* hit = mHit;
        if (hit->mKindMask == 0 || mHitAttr != mPetrifiedHitAttr) {
            if (mHitAttr != mPetrifiedHitAttr && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        } else {
            HitKind kind = hit->mKind;
            if (kind == cHitKind_Hammer || kind == cHitKind_Bomb) {
                mStateMachine.change(cState_UniqueDie);
            } else if (mHitWaitFrames <= 0 && (kind == cHitKind_Sword || kind == cHitKind_Net)) {
                startReaction(cRT_ZeroKnockBack);
                mHitWaitFrames = 0x1E;
                if (mHit->mKind == cHitKind_Sword) {
                    sPlayerMgr->startSwordRecoil(&mPosition, false, 0.5f);
                } else {
                    sPlayerMgr->startNetRecoil(&mPosition, 0.5f);
                }
                playReflectSound(mHit->mKind, 0);
            }
        }
    }
    mStateMachine.execute();
    f32 fallSpeed = mVelocity.y - 0.03f;
    if (fallSpeed < -0.04f) fallSpeed = -0.04f;
    mVelocity.y = fallSpeed;
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    if (mPetrifiedBody.mIsEnabled) {
        CollisionShape* petrifiedShape = mPetrifiedShape;
        f32 x47 = mPosition.x;
        y = mPosition.y;
        petrifiedShape->mPosition.z = mPosition.z;
        petrifiedShape->mPosition.x = x47;
        petrifiedShape->mPosition.y = y;
        f32 x48 = mPosition.x;
        f32 y2 = mPosition.y;
        CollisionShape* petrifiedShape2 = mPetrifiedShape;
        petrifiedShape2->mPrevPosition.z = mPosition.z;
        petrifiedShape2->mPrevPosition.x = x48;
        petrifiedShape2->mPrevPosition.y = y2;
        mPetrifiedShape->update();
    }
    mWallNormalSum.x = 0.0f;
    mWallNormalSum.y = 0.0f;
    mWallNormalSum.z = 0.0f;
    updateCollision();
    if (isOnWall()) mWallNormalSum.normalize();
    updateModel(NULL, 0);
}

void EnemyDeadRock::executeDie()
{
    mEnemyFlags |= 0x1000;
}

bool EnemyDeadRock::filterPush(ContactInfo* contact)
{
    s32 otherId = contact->mOtherId;
    if (otherId != 0) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_ObjVolcanicBomb) return EnemyBase::filterPush(contact);
        }
        return false;
    }
    return EnemyBase::filterPush(contact);
}

void EnemyDeadRock::executeStop()
{
    if (isAnimEnd()) mStateMachine.change(cState_Kyorokyoro);
}

void EnemyDeadRock::executeTurn()
{
    s32 b10;
    if (mAngleSpeed != 0) {
        b10 = mAngle - mTargetAngle;
        s32 v = absAngle(&b10);
        if ((u32)v > (u32)sEnemyDeadRockTurnStep) return;
        mAngle = mTargetAngle;
        mAngleSpeed = 0;
    }
    mStateMachine.change(cState_Walk);
}

void EnemyDeadRock::executeWait()
{
    if (mStateMachine.mTimer >= 0x78) mStateMachine.change(cState_Kyorokyoro);
}

void EnemyDeadRock::executeWalk()
{
    f32 x;
    s32 newAngle;
    s32 walkTime = mWalkTime + 1;
    mWalkTime = walkTime;
    if (walkTime < mWalkDuration) {
        bool hitWall = isOnWall();
        if (hitWall) {
            mHasHitWall = true;
            s32 wallHitCount = (u8)(mWallHitCount + 1);
            mWallHitCount = wallHitCount;
            if ((u32)wallHitCount < 2) {
                s8 direction = mDirection;
                s32 newDirection = (u32)direction < 4 ? direction + 2 & 3 : -1;
                mDirection = newDirection;
                if (newDirection != 0) {
                    if (newDirection != 1) {
                        if (newDirection == 2) goto L50;
                        if (newDirection != 3) goto L57;
                    }
                    mVelocity.x = -mVelocity.x;
                    goto L57;
                }
            L50:;
                mVelocity.z = -mVelocity.z;
            L57:;
                newAngle = mAngle + (s32)(s32)0x80000000;
            } else {
                mWallHitCount = 0;
                mDirection = (u8)mDirection + 1 & 3;
                mVelocity.z = 0.0f;
                mVelocity.x = 0.0f;
                s8 direction2 = mDirection;
                if (direction2 == 0) {
                    mVelocity.z = 0.125f;
                } else if (direction2 == 1) {
                    mVelocity.x = 0.125f;
                } else if (direction2 == 2) {
                    mVelocity.z = -0.125f;
                } else if (direction2 == 3) {
                    mVelocity.x = -0.125f;
                }
                s8 direction3 = mDirection;
                if (direction3 == 0) {
                    mAngle = 0;
                    return;
                }
                if (direction3 == 1) {
                    newAngle = 0x40000000;
                } else if (direction3 == 2) {
                    newAngle = (s32)(s32)0x80000000;
                } else {
                    if (direction3 != 3) return;
                    newAngle = (s32)(s32)0xC0000000;
                }
            }
            mAngle = newAngle;
        }
    } else {
        mHasHitWall = false;
        mStateMachine.change(cState_Stop);
    }
}

EnemyDeadRock::EnemyDeadRock(ActorParam* param)
    : EnemyBase(param, &sEnemyDeadRockParam), mPetrifiedShape(createShape(0))
{
    s32 b34[2];
    mStateMachine.mOwner = NULL;
    s32 v = data_00695BF4;
    s32 v2 = data_00695BF8;
    mOwnCollisionDelegate.mOwner = this;
    mOwnCollisionDelegate.mFunction[0] = v;
    mOwnCollisionDelegate.mFunction[1] = v2;
    mWalkDuration = 0;
    mWalkTime = 0;
    mDirection = 0;
    mHasHitWall = false;
    mTargetAngle = 0;
    mSpinDeceleration = 0;
    mShakeCount = 0;
    mWallHitCount = 0;
    mHitWaitFrames = 0;
    mPetrifiedFrames = 0;
    mIsSpinning = false;
    mPetrifiedHitAttr = NULL;
    mDieTimer.mTime = 0;
    mDieTimer.mDuration = 0;
    mDieTimer.mRate = 1.0f;
    mDieTurnTimer.mTime = 0;
    mDieTurnTimer.mDuration = 0;
    mDieTurnTimer.mRate = 1.0f;
    mDieStartAngle = 0;
    mDieVelocity = *&sead::Vector3f::zero;
    s32 v4 = data_00695BFC;
    s32 v5 = data_00695C00;
    mOwnPushFilterDelegate.mOwner = this;
    mOwnPushFilterDelegate.mFunction[0] = v4;
    mOwnPushFilterDelegate.mFunction[1] = v5;
    if ((u16)param->mArgs[2] == 1) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        if (playerPosition->y < 10.0f) {
            mIsDead = true;
            return;
        }
    }
    mContactDelegate = (ContactDelegate*)&mOwnCollisionDelegate;
    createAnim(9);
    for (s32 i = 0; i < 9; i++) {
        addAnim(i, sEnemyDeadRockAnimNames[i]);
    }
    startAnim();
    setAnimFrame(0.0f);
    setAnimBlend(5);
    createMaterialAnim(3);
    for (s32 j = 0; j < 3; j++) {
        addMaterialAnim(j, sEnemyDeadRockMaterialAnimNames[j]);
    }
    startMaterialAnim();
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
    updateMaterialAnim(0);
    mPetrifiedHitAttr = getHitAttr(1);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xC;
    mStateMachine.initialize(this, 12);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyDeadRock::enterWait, &EnemyDeadRock::executeWait, NULL);
    mStateMachine.registerState(cState_Kyorokyoro, "cState_Kyorokyoro", &EnemyDeadRock::enterKyorokyoro, &EnemyDeadRock::executeKyorokyoro, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyDeadRock::enterWalk, &EnemyDeadRock::executeWalk, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &EnemyDeadRock::enterStop, &EnemyDeadRock::executeStop, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyDeadRock::enterReaction, &EnemyDeadRock::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyDeadRock::enterDie, &EnemyDeadRock::executeDie, NULL);
    mStateMachine.registerState(cState_PetrifactionStart, "cState_PetrifactionStart", &EnemyDeadRock::enterPetrifactionStart, &EnemyDeadRock::executePetrifactionStart, NULL);
    mStateMachine.registerState(cState_PetrifactionStop, "cState_PetrifactionStop", &EnemyDeadRock::enterPetrifactionStop, &EnemyDeadRock::executePetrifactionStop, NULL);
    mStateMachine.registerState(cState_PetrifactionShake, "cState_PetrifactionShake", &EnemyDeadRock::enterPetrifactionShake, &EnemyDeadRock::executePetrifactionShake, NULL);
    mStateMachine.registerState(cState_PetrifactionRevive, "cState_PetrifactionRevive", &EnemyDeadRock::enterPetrifactionRevive, &EnemyDeadRock::executePetrifactionRevive, NULL);
    mStateMachine.registerState(cState_Turn, "cState_Turn", &EnemyDeadRock::enterTurn, &EnemyDeadRock::executeTurn, NULL);
    mStateMachine.registerState(cState_UniqueDie, "cState_UniqueDie", &EnemyDeadRock::enterUniqueDie, &EnemyDeadRock::executeUniqueDie, NULL);
    if ((u16)param->mArgs[1] == 0) {
        mStateMachine.change(cState_Kyorokyoro);
    } else {
        mPetrifiedFrames = 0x32;
        changeHitAttr(mPetrifiedHitAttr);
        mStateMachine.change(cState_PetrifactionStop);
    }
    mBodyOffset.y = 0.5f;
    mStaysStunned = true;
    setKnockBackTurn(-1, 128);
    mStunAnim = 8;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    mPetrifiedShape->mPosition = mPosition;
    mPetrifiedShape->mAttribute = 0xA4;
    mPetrifiedBody.mShape = mPetrifiedShape;
    field<s32>(b34, 0x0) = mId;
    mPetrifiedBody.setOwner((s32*)b34);
    mPetrifiedBody.mRoom = (u16)mRoom;
    sCollisionMgr->addBody(&mPetrifiedBody, 2);
    mPetrifiedBody.mIsEnabled = false;
    mPushFilter = (EnemyBaseDelegate*)&mOwnPushFilterDelegate;
}

EnemyDeadRock::~EnemyDeadRock()
{

}

f32 func_00205F20(s32 a0, s32 a1, s32 a2, s32 a3)
{
    ((EnemyBase*)a0)->playAnim(a3, -1, a3);
    ((EnemyBase*)a0)->setAnimSpeed(1.0f);
    return 1.0f;
}
