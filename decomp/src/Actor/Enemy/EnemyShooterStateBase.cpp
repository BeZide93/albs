#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemyShooterStateBase.hpp"
#include "Actor/Enemy/EnemySoldierBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/SoldierBaseState.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKyameron.hpp"
#include "System/StateMachineEnemyRupeeLike.hpp"
#include "System/StateMachineEnemySoldier.hpp"
#include "System/StaticArrays5.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void func_0010BDF0();
extern u8 data_0069A75C[];
extern u8 data_0069A764[];
extern s32 data_0069A768;
extern u8 data_0069A76C[];
extern s32 data_0069A774;
extern s32 data_0069A778;
extern s32 data_0069A77C;
extern s32 data_0069A780;
extern s32 data_0069A784;
extern s32 data_0069A788;
extern s32 data_0069A78C;
extern s32 data_0069A790;
extern s32 data_0069A794;
extern s32 data_0069A798;
extern s32 data_0069A79C;
extern s32 data_0069A7A0;
extern s32 data_0069A7A4;
extern s32 data_0069A7A8;
extern s32 data_0069A7AC;
extern f32 data_0069A7B0;
extern f32 data_0069A7B4;
extern f32 data_0069A7B8;
extern s32 data_0069A7BC;
extern s32 data_0069A7C0;
extern s32 data_0069A7C4;
extern s32 data_0069A7C8;
extern s32 data_0069A7CC;
extern s32 data_0069A7D0;
extern f32 data_0069A7D4;
extern f32 data_0069A7D8;
extern f32 data_0069A7DC;
extern f32 data_0069A7E0;
extern f32 data_0069A7E4;
extern f32 data_0069A7E8;
extern f32 data_0069A7EC;
extern f32 data_0069A7F0;
extern s32 data_0069A7F4;
extern s32 data_0069A7F8;
extern s32 data_0069A7FC;
extern s32 data_0069A800;
extern s32 data_0069A804;
extern s32 data_0069A808;
extern s32 data_0069A80C;
extern s32 data_0069A810;
extern s32 data_0069A814;
extern s32 data_0069A818;
extern s32 data_0069A81C;
extern s32 data_0069A820;
extern s32 data_0069A824;
extern s32 data_0069A828;
extern s32 data_0069A82C;
extern s32 data_0069A830;
extern s32 data_0069A834;
extern s32 data_0069A838;
extern u8 data_00725ED8[];

// Turns and walks to mTarget; says whether it is there or can't get there.
bool EnemySoldierBase::walk()
{
    sead::Vector3f toTarget;
    sead::Vector3f direction;
    f32 x;
    s32 hasArrived = 0;
    s32 targetAngle = mTargetAngle;
    if (mAngle == targetAngle) {
        if (!mIsWalkBlocked) {
            toTarget.setAdd(mPosition, mVelocity);
            toTarget.setSub(mTarget, toTarget);
            makeVector(&direction, getAngle(mVelocity.x, mVelocity.z), 1.0f);
            toTarget.y = 0.0f;
            if (toTarget.x * direction.x + toTarget.z * direction.z < 0.0f) hasArrived = 1;
        } else {
            hasArrived = 1;
            mIsWalkBlocked = false;
        }
    } else if (!chaseRate(&mAngle, targetAngle, 0xB60B60, 0x2222222, 1.0f)) {
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
    } else {
        setVelocity(mAngle, mSpeed);
    }
    return hasArrived;
}

void EnemySoldierBase::lookAround()
{
    s32 v2;
    s32 nextPhase;
    s32 v5;
    s32 v6;
    s32* p = &mLookFrames;
    switch (mLookPhase) {
    case 0:
        p = (s32*)chaseRate(&mJointCallback.mAngle, (s32)(s32)0xE0000000, 0xB60B60, 0x2222222, 0.2f);
        if (!p) return;
        mLookFrames = 0xF;
        mLookPhase = 1;
        return;
    case 1:
        v2 = mLookFrames - 1;
        *p = v2;
        if (v2 != 0) return;
        nextPhase = 2;
        break;
    case 2:
        p = (s32*)chaseRate(&mJointCallback.mAngle, 0x20000000, 0xB60B60, 0x2222222, 0.2f);
        if (!p) return;
        mLookFrames = 0xF;
        mLookPhase = 3;
        return;
    case 3:
        v5 = mLookFrames - 1;
        *p = v5;
        if (v5 != 0) return;
        nextPhase = 4;
        break;
    case 4:
        v6 = chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, 0x2222222, 0.2f);
        if (v6 != 0) {
            v6 = 5;
            mLookPhase = v6;
        }
        return;
    default:
        return;
    }
    mLookPhase = nextPhase;
    return;
}

bool EnemySoldierBase::noticesPlayer()
{
    sead::Vector3f toPlayer;
    s32 b24[2];
    f32 z;
    f32 x;
    if ((u16)mArgs[3] == 0) {
        mIsAlert = false;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        toPlayer.setSub(*playerPosition, mPosition);
        f32 y = toPlayer.y;
        if (!(y > 0.0f)) y = -y;
        if (y < 2.4f) {
            f32 territoryRadius = mTerritoryRadius + 1.0f;
            f32 x6 = mStartPosition.z - playerPosition->z;
            f32 x7 = mStartPosition.x - playerPosition->x;
            if (!(x7 * x7 + x6 * x6 >= territoryRadius * territoryRadius)) {
                f32 x8 = toPlayer.x;
                z = toPlayer.z;
                f32 noticeDistance = mNoticeDistance;
                f32 distanceSq = x8 * x8 + z * z;
                if (distanceSq < noticeDistance * noticeDistance) return true;
                s32 viewAngle = mAngle + mJointCallback.mAngle;
                field<s32>(b24, 0x0) = viewAngle - getAngle(x8, z);
                s32 angleToPlayer = absAngle((s32*)b24);
                if ((u32)angleToPlayer <= (u32)sSoldierViewAngle && distanceSq < 49.0f) {
                    f32 x10 = playerPosition->x - mStartPosition.x;
                    f32 x11 = playerPosition->z - mStartPosition.z;
                    if (x10 * x10 + x11 * x11 < mTerritoryRadiusSq) mIsAlert = true;
                }
                return mIsAlert;
            }
        }
        return false;
    }
    return true;
}

// 0 the player is in view, 1 not in view, 2 outside the territory.
s32 EnemySoldierBase::checkPlayer(s32* angleOut)
{
    s32 b30;
    sead::Vector3f toPlayer;
    s32 b20[2];
    f32 x;
    s32 result;
    f32 z;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    toPlayer.setSub(*playerPosition, mPosition);
    s32 viewAngle = mAngle + mJointCallback.mAngle;
    s32 playerAngle = getAngle(toPlayer.x, toPlayer.z);
    if (angleOut) {
        b30 = viewAngle - playerAngle;
        *angleOut = absAngle(&b30);
    }
    if ((u16)mArgs[3] == 0) {
        f32 territoryRadius = mTerritoryRadius + 1.0f;
        f32 x6 = mStartPosition.z - playerPosition->z;
        f32 x7 = mStartPosition.x - playerPosition->x;
        if (x7 * x7 + x6 * x6 >= territoryRadius * territoryRadius) {
            result = 2;
        } else {
            f32 heightDiff = toPlayer.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff <= 2.4f) {
                f32 x8 = toPlayer.x;
                z = toPlayer.z;
                if (x8 * x8 + z * z < 64.0f) {
                    field<s32>(b20, 0x0) = viewAngle - playerAngle;
                    if ((u32)absAngle((s32*)b20) < 0x271C71C7) return 0;
                }
            }
            result = 1;
        }
        return result;
    }
    return 0;
}

// Chooses the next place, one step away in one of four directions and within the territory: a random free one, else straight ahead or back to where it started.
bool EnemySoldierBase::chooseTarget(bool isRandom)
{
    sead::Vector3f target;
    sead::Vector3f stepAhead;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f position;
    s32 query[15];
    s32 baseQuery[11];
    s32 start[3];
    sead::Vector3f step;
    f32 x;
    s32 directionX;
    f32 z3;
    f32 z4;
    bool isBlockedX;
    s32 directionZ;
    bool isBlockedZ;
    s32 result;
    s32 v = isRandom;
    position = mPosition;
    field<s32>(baseQuery, 0x0) = 0;
    field<s16>(baseQuery, 0x10) = -1;
    field<s32>(baseQuery, 0x4) = 0;
    field<s32>(baseQuery, 0x8) = 0;
    field<s32>(baseQuery, 0xC) = 0;
    field<s32>(baseQuery, 0x14) = 0xFF;
    field<s32>(baseQuery, 0x18) = 0;
    field<s32>(baseQuery, 0x1C) = 0;
    field<s32>(baseQuery, 0x20) = 0;
    field<f32>(baseQuery, 0x24) = 0.0f;
    field<u8>(baseQuery, 0x28) = 0;
    field<u8>(baseQuery, 0x29) = 1;
    memcpy(query, baseQuery, 0x2A);
    s32 v3 = v;
    vector2 = *&sead::Vector3f::zero;
    s32 y = bits(position.y);
    s32 z = bits(position.z);
    s32 i = (s32)start;
    field<s32>(start, 0x0) = bits(position.x);
    field<s32>(start, 0x4) = y;
    field<s32>(start, 0x8) = z;
    if (v3 != 0) {
        i = 0;
        v = i;
    }
    field<f32>(start, 0x4) = flt(y) + 0.7f;
    field<f32>(query, 0x2C) = 0.69f;
    field<s32>(query, 0x30) = bits(sead::Vector3f::zero.x);
    field<s32>(query, 0x34) = bits(sead::Vector3f::zero.y);
    s32 z2 = bits(sead::Vector3f::zero.z);
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x38) = z2;
    field<s32>(query, 0x20) = (s32)start;
    s32 direction = -1;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0x59;
    vector = position;
    if (v3 == 0) {
        direction = (u32)(mAngle + 0x20000000) >> 0x1E;
        stepAhead.setAdd(position, sSoldierWalkSteps[direction]);
        f32 x5 = stepAhead.x - mStartPosition.x;
        f32 x6 = stepAhead.z - mStartPosition.z;
        if (x5 * x5 + x6 * x6 >= mTerritoryRadiusSq) goto L8C;
    } else {
        do {
            target.setAdd(position, sSoldierWalkSteps[v]);
            field<s32>(query, 0x1C) = (s32)&target;
            bool isBlocked = sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
            if (!isBlocked) {
                f32 x15 = target.x - mStartPosition.x;
                f32 x16 = target.z - mStartPosition.z;
                if (x15 * x15 + x16 * x16 < mTerritoryRadiusSq) {
                    i++;
                    u32 v7 = getRandom()->getU32(i);
                    if ((s32)v7 == 0) direction = v;
                }
            }
            v++;
        } while (v < 4);
    }
    if ((u32)direction < 4) goto LE1;
L8C:;
    directionX = mStartPosition.x < position.x ? 3 : 1;
    target.setAdd(position, sSoldierWalkSteps[directionX]);
    field<s32>(query, 0x1C) = (s32)&target;
    isBlockedX = sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
    z3 = mStartPosition.z;
    z4 = position.z;
    if (isBlockedX) directionX = 4;
    directionZ = z3 < z4 ? 2 : 0;
    target.setAdd(position, sSoldierWalkSteps[directionZ]);
    field<s32>(query, 0x1C) = (s32)&target;
    isBlockedZ = sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
    if (!isBlockedZ) {
        if (directionX != 4) {
            f32 distanceX = mStartPosition.x - position.x;
            f32 z5 = mStartPosition.z;
            f32 z6 = position.z;
            if (!(distanceX > 0.0f)) distanceX = -distanceX;
            f32 distanceZ = z5 - z6;
            if (!(distanceZ > 0.0f)) distanceZ = -distanceZ;
            if (!(distanceX < distanceZ)) goto LB9;
        }
        direction = directionZ;
        goto LCD;
    }
    if (directionX == 4) {
        result = 0;
        return result;
    }
LB9:;
    direction = directionX;
LCD:;
    if (mLastDirection == direction) {
        if (direction != directionX) {
            if (directionX != 4) direction = directionX;
        } else if (directionZ != 4) {
            direction = directionZ;
        }
    }
    mLastDirection = direction;
LE1:;
    step.x = 0.0f;
    step.y = 0.0f;
    step.z = 1.0f;
    rotateY(&step, direction << 0x1E);
    step.setAdd(step, position);
    mTarget = step;
    result = 1;
    return result;
}

void EnemyShooterStateBase::exitFind(s32 next)
{
    changeHitAttr(mDefaultHitAttr);
}

void exitState(StateMachine<EnemyShooter>* machine, s32 next)
{
    s8 state = machine->mState;
    if (state == -1) return;
    StateMachine<EnemyShooter>::Exit* exit = machine->mExit;
    if (field<s32>(exit, state * 8) == 0) {
        s32 v = field<s32>(exit, state * 8 + 0x4);
        if ((v & 1) == 0 || v == 0) return;
    }
    (machine->mOwner->*exit[state])(next);
}

void enterState(StateMachine<EnemyShooter>* machine)
{
    s8 state = machine->mState;
    StateMachine<EnemyShooter>::Enter* enter = machine->mEnter;
    s32 function = field<s32>(enter, state * 8);
    s32 adjustment = field<s32>(enter, state * 8 + 0x4);
    if (function == 0 && ((adjustment & 1) == 0 || adjustment == 0)) return;
    s32 object = (s32)((u8*)machine->mOwner + (adjustment >> 1));
    if ((adjustment & 1) != 0) {
        adjustment = field<s32>(object, 0x0);
        function = field<s32>(function, adjustment);
    }
    ((void (*)(s32, s32))function)(object, adjustment);
}

void EnemyShooterStateBase::executeAppear()
{
    if (mWaitFrames != 0) return;
    if ((mFlags & 2) != 0) {
        mStateMachine.change(cSoldierBaseState_AppearAfter);
        return;
    }
    void (EnemyShooter::*onFound)() = (void (EnemyShooter::*&)())mOnFound;
    if (onFound != NULL) {
        EnemyShooter* shooter = sead::DynamicCast<EnemyShooter>(this);
        if (shooter != NULL) {
            (shooter->*onFound)();
            return;
        }
    }
    mStateMachine.change(cSoldierBaseState_Find);
}

void EnemyShooterStateBase::executeSearch()
{
    lookAround();
    if ((u32)mLookPhase >= 5) {
        exitState(&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState(&mStateMachine);
    }
}

void EnemyShooterStateBase::enterDie()
{
    die((u16)mArgs[2] != 1 ? -1 : 0x12);
}

void EnemyShooterStateBase::exitWalk(s32 next)
{
    if (next != 1) {
        mIsWalkBlocked = false;
        if (next != 2) mLastDirection = 4;
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mIsBlocked = false;
}

void EnemyShooterStateBase::enterFind()
{
    s32 headAngle;
    sead::Vector3f toPlayer;
    f32 x;
    s8 prevState = mStateMachine.mPrevState;
    if (prevState == 6 || prevState == 8) {
        mEnemyFlags &= ~0x100;
    } else {
        setAnim(3, 5, false);
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mWaitFrames = 0x1E;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    s32 angle = getAngle(toPlayer.x, toPlayer.z);
    headAngle = angle;
    headAngle = angle - mAngle;
    clampAngle(&headAngle, (s32)(s32)0xE0000000, 0x20000000);
    mTargetAngle = headAngle;
    if (mAttackWaitFrames != 0) disableAttack();
}

void EnemyShooterStateBase::enterWait()
{
    setAnim(0, -1, false);
    mWaitFrames = 0x78;
}

void EnemyShooterStateBase::enterWalk()
{
    sead::Vector3f toTarget;
    f32 x;
    setAnim(1, -1, true);
    mStuckFrames = 0;
    if (!mIsWalkBlocked) {
        mWaitFrames = 0x12C;
    } else {
        mWaitFrames = 0;
    }
    if (!chooseTarget(true)) {
        exitState(&mStateMachine, 0);
        ((StateMachineBase*)&mStateMachine)->setState(0);
        enterState(&mStateMachine);
    } else {
        toTarget.setSub(mTarget, mPosition);
        s32 angle = getAngle(toTarget.x, toTarget.z);
        mTargetAngle = angle;
        s32 angle6 = mAngle;
        if (angle6 == angle) {
            setVelocity(angle6, mSpeed);
        } else {
            mVelocity.x = 0.0f;
            mVelocity.z = 0.0f;
        }
    }
    mIsBlocked = false;
    mTurnsFast = true;
    mIsStuck = false;
}

void EnemyShooterStateBase::executeReaction()
{
    EnemyShooterStateBase* shooter;
    if ((u8)mReaction->mStateMachine.mState == 0) {
        if (mLife > 0) {
            mEnemyFlags |= 128;
            if (mLife > 0) {
                if (mOnReactionEnd[0] == 0) {
                    s32 onReactionEnd = mOnReactionEnd[1];
                    if ((onReactionEnd & 1) == 0 || onReactionEnd == 0) goto L3B;
                }
                shooter = (EnemyShooterStateBase*)checkDerivedRuntimeTypeInfo(EnemyShooter::getRuntimeTypeInfoStatic());
                if (shooter) shooter = this;
                if (shooter) {
                    s32 onReactionEnd2 = mOnReactionEnd[1];
                    s32 object = (s32)((u8*)shooter + (onReactionEnd2 >> 1));
                    ((void (*)(s32))((onReactionEnd2 & 1) == 0 ? mOnReactionEnd[0] : field<s32>(field<s32>(object, 0x0), mOnReactionEnd[0])))(object);
                    return;
                }
            L3B:;
                exitState(&mStateMachine, 1);
                ((StateMachineBase*)&mStateMachine)->setState(1);
                enterState(&mStateMachine);
                return;
            }
        }
        exitState(&mStateMachine, 5);
        ((StateMachineBase*)&mStateMachine)->setState(5);
        enterState(&mStateMachine);
    }
}

void EnemyShooterStateBase::exitAppear(s32 next)
{
    s32 flags = mEnemyFlags | 0x130;
    mEnemyFlags = flags;
    if (next != 8) {
        mEnemyFlags = flags | 128;
        mWatchesForPlayer = true;
        mIsAppearing = false;
        mIsAlert = true;
    }
}

void EnemyShooterStateBase::enterAppear()
{
    sead::Vector3f startPosition;
    f32 x;
    if ((u16)mArgs[2] == 1) {
        makeVector(&startPosition, mAngle, -2.0f);
        startPosition.setAdd(startPosition, mPosition);
        mPrevPosition = startPosition;
        mPosition = startPosition;
        mWaitFrames = 0x1E;
        ActorShapeParam* shape = mProfile->mShapeTable.getShape(0);
        makeVector(&mVelocity, mAngle, (shape->mSize.x * 0.5f + 2.0f) * 0.033333335f);
    } else {
        mWaitFrames = 0;
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    setAnim(2, 0, false);
    updateAnim();
    mEnemyFlags &= ~0x1B0;
    mWatchesForPlayer = false;
    mIsAppearing = true;
}

void EnemyShooterStateBase::enterSearch()
{
    f32 x;
    mLookPhase = 0;
    mIsAlert = false;
    setAnim(0, -1, false);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    stopSE(sead::SafeString("SE_Soldier_DASH"), 0);
    mTurnsFast = true;
}

void EnemyShooterStateBase::executeAppearAfter()
{
    EnemyShooterStateBase* shooter;
    if (!sEventMgr->mCurrent) {
        if (mOnFound[0] == 0) {
            s32 onFound = mOnFound[1];
            if ((onFound & 1) == 0 || onFound == 0) goto L30;
        }
        shooter = (EnemyShooterStateBase*)checkDerivedRuntimeTypeInfo(EnemyShooter::getRuntimeTypeInfoStatic());
        if (shooter) shooter = this;
        if (shooter) {
            s32 onFound2 = mOnFound[1];
            s32 object = (s32)((u8*)shooter + (onFound2 >> 1));
            ((void (*)(s32))((onFound2 & 1) == 0 ? mOnFound[0] : field<s32>(field<s32>(object, 0x0), mOnFound[0])))(object);
            return;
        }
    L30:;
        exitState(&mStateMachine, 3);
        ((StateMachineBase*)&mStateMachine)->setState(3);
        enterState(&mStateMachine);
    }
}

void EnemyShooterStateBase::executeGrassAppear()
{
    EnemyShooterStateBase* shooter;
    bool hasAnimEnded = isAnimEnd();
    if (hasAnimEnded) {
        if (mOnFound[0] == 0) {
            s32 onFound = mOnFound[1];
            if ((onFound & 1) == 0 || onFound == 0) goto L2E;
        }
        shooter = (EnemyShooterStateBase*)checkDerivedRuntimeTypeInfo(EnemyShooter::getRuntimeTypeInfoStatic());
        if (shooter) shooter = this;
        if (shooter) {
            s32 onFound2 = mOnFound[1];
            s32 object = (s32)((u8*)shooter + (onFound2 >> 1));
            ((void (*)(s32))((onFound2 & 1) == 0 ? mOnFound[0] : field<s32>(field<s32>(object, 0x0), mOnFound[0])))(object);
            return;
        }
    L2E:;
        exitState(&mStateMachine, 3);
        ((StateMachineBase*)&mStateMachine)->setState(3);
        enterState(&mStateMachine);
    }
}

void EnemyShooterStateBase::enterReaction()
{

}

void EnemyShooterStateBase::updateModelAndShadow()
{
    sead::Vector3f shadowPosition;
    f32 x;
    updateModel(NULL, 0);
    s32 shadowJoint = mShadowJoint;
    sead::Matrix34f* jointMatrix = &mModel->mSkeletonState->mMatrices[shadowJoint];
    shadowPosition.x = jointMatrix->m[0][3];
    shadowPosition.y = jointMatrix->m[1][3];
    shadowPosition.z = jointMatrix->m[2][3];
    mShadow->setPosition(&shadowPosition);
}

void EnemyShooterStateBase::exitAppearAfter(s32 next)
{
    mFlags &= ~2;
    mEnemyFlags |= 0x130;
    if (next != cSoldierBaseState_AppearAfter) {
        mEnemyFlags |= 0x80;
        mWatchesForPlayer = true;
        mIsAppearing = false;
        mIsAlert = true;
    }
}

void EnemyShooterStateBase::exitGrassAppear(s32 next)
{
    mWatchesForPlayer = true;
    mIsAppearing = false;
    mIsAlert = true;
}

void EnemyShooterStateBase::enterAppearAfter()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyShooterStateBase::enterGrassAppear()
{
    s32 appearAnim = mAppearAnim;
    if (appearAnim < 0) {
        mIsDead = true;
    } else {
        setAnim(appearAnim, -1, false);
        updateAnim();
        mWatchesForPlayer = false;
        mIsAppearing = true;
    }
}

void EnemyShooterStateBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        stopSE(sead::SafeString("SE_Soldier_DASH"), 0);
        if (!mIsAlert) func_00150DEC("SE_Soldier_DASH", 0);
        setAnim(5, -1, false);
    } else if ((u32)((u8)reaction - 0x15) <= 7) {
        setAnim(0xA, -1, false);
    }
}

EnemyReactionKind EnemyShooterStateBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (mLife <= 0 && ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3)) {
        if (!damage->isFromBehind(0)) {
            setDieKnockBack(6, 7, -1, 0.2f, 0.0f, 0x14, false, 0x7FFF);
        } else {
            setDieKnockBack(8, 9, -1, 0.2f, 0.0f, 0x14, true, 0x7FFF);
        }
    }
    mStatus |= 128;
    return reaction;
}

bool EnemyShooterStateBase::onWallContact(ContactInfo* contact)
{
    sead::Vector3f toMass;
    s32 relativeAngle;
    f32 x;
    f32 z;
    f32 y;
    s32 isHit = onCollide(contact);
    if (isHit != 0) {
        if ((lsl(1, contact->mAttribute & 0x1F) & 7) != 0 || contact->mNormal.y > 0.707f) mVelocity.y = getGroundVelocityY();
        if (((lsl(1, contact->mAttribute & 0x1F) & 0x78) != 0 && 0x3F353F7D > bits(contact->mNormal.y)) || 0x3DCCCCCD > bits(contact->mNormal.y)) {
            mHitWallNormal = contact->mNormal;
            if (mIsBlocked || (u8)mStateMachine.mState != 1) return isHit;
            s32 wallAngle = getAngle(contact->mNormal.x, contact->mNormal.z);
            relativeAngle = mTargetAngle - wallAngle;
            s32 angleDiff = absAngle(&relativeAngle);
            if ((u32)angleDiff >= 0x60000000) {
                mIsBlocked = true;
                return isHit;
            }
        }
        if (!mIsBlocked && (u8)mStateMachine.mState == 1) {
            Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
            MassBase* massBase = sead::DynamicCast<MassBase>(actor);
            if (massBase) {
                y = massBase->mPosition.y;
                if (mPosition.y - 0.1f <= y) {
                    z = massBase->mPosition.z;
                    toMass.x = massBase->mPosition.x;
                    toMass.y = y;
                    toMass.z = z;
                    toMass.setSub(toMass, mPosition);
                    s32 massAngle = getAngle(toMass.x, toMass.z);
                    mIsBlocked = (s32)((u32)(massAngle + 0x20000000) >> 0x1E) == (s32)((u32)(mAngle + 0x20000000) >> 0x1E) ? 1 : 0;
                }
            }
        }
    }
    return isHit;
}

void EnemyShooterStateBase::calc()
{
    sead::Vector3f shadowPosition;
    f32 x;
    f32 z;
    s32 isStuck;
    s8 state2;
    bool v = updateDamage();
    if (!v) {
        mIsUpdated = v;
    } else {
        s32 waitFrames = mWaitFrames;
        if (waitFrames != 0) mWaitFrames = waitFrames - 1;
        s32 attackWaitFrames = mAttackWaitFrames;
        if (attackWaitFrames != 0) {
            mAttackWaitFrames = attackWaitFrames - 1;
            if (attackWaitFrames == 1) {
                mAttack->mIsEnabled = true;
                s8 state = mStateMachine.mState;
                if (state == 6 || state == 8) goto L25;
                mEnemyFlags |= 128;
            }
        }
        state2 = mStateMachine.mState;
        if (state2 == 4 || state2 == 5) goto L4C;
    L25:;
        if (!checkReaction(0, NULL)) {
            if ((u8)mStateMachine.mState != 3 && mWatchesForPlayer && noticesPlayer()) {
                exitState(&mStateMachine, 3);
                ((StateMachineBase*)&mStateMachine)->setState(3);
                enterState(&mStateMachine);
            }
        } else {
            exitState(&mStateMachine, 4);
            ((StateMachineBase*)&mStateMachine)->setState(4);
            enterState(&mStateMachine);
        }
    L4C:;
        mStateMachine.execute();
        mIsUpdated = true;
        s8 state3 = mStateMachine.mState;
        if (state3 != 6 && state3 != 8) applyGravity(&mVelocity.y, true, getGravity());
        stopFall(&mVelocity.y);
        move();
        updateCollision();
        updateModel(NULL, 0);
        s32 shadowJoint = mShadowJoint;
        sead::Matrix34f* jointMatrix = &mModel->mSkeletonState->mMatrices[shadowJoint];
        shadowPosition.x = jointMatrix->m[0][3];
        shadowPosition.y = jointMatrix->m[1][3];
        shadowPosition.z = jointMatrix->m[2][3];
        mShadow->setPosition(&shadowPosition);
        if ((u8)mStateMachine.mState == 1) {
            f32 x62 = mVelocity.x;
            if (x62 != 0.0f || mVelocity.z != 0.0f) {
                f32 movedX = mPosition.x - mPrevPosition.x;
                f32 movedZ = mPosition.z - mPrevPosition.z;
                z = mVelocity.z;
                if ((x62 * x62 + z * z) * 0.25f > movedX * movedX + movedZ * movedZ) {
                    isStuck = 1;
                    goto LA9;
                }
            }
            isStuck = 0;
        LA9:;
            mIsStuck = isStuck;
        }
    }
}

// Another enemy or object in front of it blocks its way.
bool EnemyShooterStateBase::onBodyContact(ContactInfo* contact)
{
    sead::Vector3f toActor;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 angleDiff;
    f32 x;
    if (mIsAppearing) return false;
    if ((u8)mStateMachine.mState == 1 && mAngle == mTargetAngle) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        actor = sead::DynamicCast<Actor>(actor);
        if (actor) {
            HitAttr* hitAttr = actor->mHitAttr;
            if (hitAttr) {
                s32 layer = (u8)hitAttr->mLayer;
                if (layer == 1 || layer == 2 || layer == 4 || layer == 5) {
                    actor = sead::DynamicCast<Actor>(actor);
                    if (actor) {
                        vector.setSub(actor->mPosition, mPosition);
                        vector2 = vector;
                        toActor.setSub(actor->mPosition, mPosition);
                        s32 angle = getAngle(toActor.x, toActor.z);
                        angleDiff = angle - mAngle;
                        if ((u32)absAngle(&angleDiff) <= 0x15555555) mIsBlocked = true;
                    }
                }
            }
        }
    }
    return onGuardContact(contact);
}

void EnemyShooterStateBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyShooterStateBase::executeFind()
{
    EnemyShooterStateBase* shooter;
    chaseRate(&mJointCallback.mAngle, mTargetAngle, 0xB60B60, 0x38E38E3, 0.4f);
    if (mWaitFrames == 0) {
        mEnemyFlags |= 0x100;
        if (mOnFound[0] == 0) {
            s32 onFound = mOnFound[1];
            if ((onFound & 1) == 0 || onFound == 0) goto L38;
        }
        shooter = (EnemyShooterStateBase*)checkDerivedRuntimeTypeInfo(EnemyShooter::getRuntimeTypeInfoStatic());
        if (shooter) shooter = this;
        if (shooter) {
            s32 onFound2 = mOnFound[1];
            s32 object = (s32)((u8*)shooter + (onFound2 >> 1));
            ((void (*)(s32))((onFound2 & 1) == 0 ? mOnFound[0] : field<s32>(field<s32>(object, 0x0), mOnFound[0])))(object);
            return;
        }
    L38:;
        exitState(&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState(&mStateMachine);
    }
}

void EnemyShooterStateBase::executeWait()
{
    if (mWaitFrames == 0) {
        if (getRandom()->getU32(0x64) >= 0x32) {
            exitState(&mStateMachine, 2);
            ((StateMachineBase*)&mStateMachine)->setState(2);
            enterState(&mStateMachine);
            return;
        }
        exitState(&mStateMachine, 1);
        ((StateMachineBase*)&mStateMachine)->setState(1);
        enterState(&mStateMachine);
    }
}

void EnemyShooterStateBase::executeWalk()
{
    sead::Vector3f toTarget;
    f32 x;
    if (walk()) {
        s32 waitFrames = mWaitFrames;
        mLastDirection = 4;
        if (waitFrames == 0) {
            exitState(&mStateMachine, 2);
            ((StateMachineBase*)&mStateMachine)->setState(2);
            enterState(&mStateMachine);
            return;
        }
        if (chooseTarget(false)) {
            toTarget.setSub(mTarget, mPosition);
            mTargetAngle = getAngle(toTarget.x, toTarget.z);
        }
    }
    if (!mIsStuck) {
        mStuckFrames = 0;
    } else {
        s32 stuckFrames = mStuckFrames + 1;
        mStuckFrames = stuckFrames;
        if ((u32)stuckFrames <= 0xA) {
            mIsBlocked = false;
        } else {
            f32 fromStartX = mPosition.x - mStartPosition.x;
            f32 fromStartZ = mPosition.z - mStartPosition.z;
            if (!(mTerritoryRadiusSq > fromStartX * fromStartX + fromStartZ * fromStartZ)) goto L3B;
            mIsBlocked = true;
        }
    }
    if (!mIsBlocked) return;
    mIsWalkBlocked = true;
L3B:;
    exitState(&mStateMachine, 1);
    ((StateMachineBase*)&mStateMachine)->setState(1);
    enterState(&mStateMachine);
}

EnemyShooterStateBase::EnemyShooterStateBase(ActorParam* param, s32 stateNum, EnemyShooter* owner)
    : EnemySoldierBase(param)
{
    s32 b3c;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    copy<2>((void*)mUpdateModelDelegate.mFunction, (void*)data_0069A76C);
    mUpdateModelDelegate.mOwner = this;
    mAttackWaitFrames = 0x14;
    mWaitFrames = 0;
    mAppearAnim = -1;
    mStuckFrames = 0;
    mIsUpdated = false;
    mIsBlocked = false;
    mIsAppearing = false;
    mTurnsFast = false;
    mIsStuck = false;
    s32 v = data_0069A774;
    s32 v2 = data_0069A778;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    mCollideDelegate.mFunction[1] = v2;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    s32 v3 = data_0069A77C;
    s32 v4 = data_0069A780;
    mGuardContactDelegate.mOwner = this;
    mGuardContactDelegate.mFunction[0] = v3;
    mGuardContactDelegate.mFunction[1] = v4;
    b3c = mId;
    initCollider(mAttack, mAttackShape, mHitAttr, &b3c, mRoom, (ContactDelegate*)&mGuardContactDelegate, 0xFFFF);
    s32 v7 = (u8)stateNum << 1;
    mAttack->mIsEnabled = false;
    mEnemyFlags &= ~128;
    mStateMachine.mOwner = owner;
    mStateMachine.mStateNum = stateNum;
    void* p = operator new[]((u8)stateNum << 4);
    s32 v9 = (s32)((u8*)p + mStateMachine.mStateNum * 8);
    mStateMachine.mEnter = (StateMachine<EnemyShooter>::Enter*)p;
    mStateMachine.mExecute = (StateMachine<EnemyShooter>::Execute*)v9;
    if (v7 > 0) {
        s32 v10 = (s32)((u8*)p + -0x8);
        s32 v11 = v7 >> 1;
        if (v11 != 0) {
            do {
                s32 v12 = v10 + 8;
                v10 += 16;
                v11--;
                copy<2>((void*)v12, (void*)data_0069A75C);
                copy<2>((void*)v10, (void*)data_0069A75C);
            } while (v11 != 0);
        }
    }
    u8 stateNum2 = mStateMachine.mStateNum;
    void* p2 = operator new[](stateNum2 << 3);
    mStateMachine.mExit = (StateMachine<EnemyShooter>::Exit*)p2;
    if (stateNum2 > 0) {
        s32 v14 = (s32)((u8*)p2 + -0x8);
        if ((stateNum2 & 1) != 0) {
            v14 += 8;
            copy<2>((void*)v14, (void*)data_0069A764);
        }
        s32 v15 = stateNum2 >> 1;
        if (v15 != 0) {
            do {
                s32 v16 = v14 + 8;
                v14 += 16;
                v15--;
                copy<2>((void*)v16, (void*)data_0069A764);
                copy<2>((void*)v14, (void*)data_0069A764);
            } while (v15 != 0);
        }
    }
    if ((u8)stateNum > 0) {
        void* p3 = operator new[]((u8)stateNum * 0x24 + 8, NULL, 4);
        if (p3) {
            field<s32>(p3, 0x0) = 0x24;
            field<s32>(p3, 0x4) = (u8)stateNum;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p3 + 0x8, (void*)&func_0010BDF0, 0x24, (u8)stateNum);
            p3 = (u8*)p3 + 0x8;
        }
        if (p3) {
            field<s32>(this, 0x918) = (s32)p3;
            field<s32>(this, 0x914) = (u8)stateNum;
        }
    }
    owner->mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    owner->mEventPlayer.mStateNum = stateNum;
    copyText((sead::BufferedSafeString*)field<s32>(this, 0x918), sead::SafeString("cBaseState_Wait"), -1);
    StateMachine<EnemyShooter>::Enter* enter = mStateMachine.mEnter;
    s32 v21 = (s32&)data_0069A764;
    s32 v22 = data_0069A78C;
    s32 v23 = data_0069A788;
    s32 v24 = data_0069A790;
    s32 v25 = data_0069A768;
    field<s32>(enter, 0x0) = data_0069A784;
    field<s32>(enter, 0x4) = v23;
    StateMachine<EnemyShooter>::Execute* execute = mStateMachine.mExecute;
    field<s32>(execute, 0x0) = v22;
    field<s32>(execute, 0x4) = v24;
    StateMachine<EnemyShooter>::Exit* exit = mStateMachine.mExit;
    field<s32>(exit, 0x0) = v21;
    field<s32>(exit, 0x4) = v25;
    sead::BufferedSafeString* bufferedSafeString = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 1) bufferedSafeString = (sead::BufferedSafeString*)((u8*)bufferedSafeString + 0x24);
    copyText(bufferedSafeString, sead::SafeString("cBaseState_Walk"), -1);
    StateMachine<EnemyShooter>::Enter* enter2 = mStateMachine.mEnter;
    s32 v28 = data_0069A79C;
    s32 v29 = data_0069A7A0;
    s32 v30 = data_0069A798;
    s32 v32 = data_0069A7A4;
    s32 v31 = data_0069A7A8;
    field<s32>(enter2, 0x8) = data_0069A794;
    field<s32>(enter2, 0xC) = v30;
    StateMachine<EnemyShooter>::Execute* execute2 = mStateMachine.mExecute;
    field<s32>(execute2, 0x8) = v28;
    field<s32>(execute2, 0xC) = v29;
    StateMachine<EnemyShooter>::Exit* exit2 = mStateMachine.mExit;
    field<s32>(exit2, 0x8) = v32;
    field<s32>(exit2, 0xC) = v31;
    sead::BufferedSafeString* bufferedSafeString2 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 2) bufferedSafeString2 = (sead::BufferedSafeString*)((u8*)bufferedSafeString2 + 0x48);
    copyText(bufferedSafeString2, sead::SafeString("cBaseState_Search"), -1);
    StateMachine<EnemyShooter>::Enter* enter3 = mStateMachine.mEnter;
    f32 x30 = (f32&)data_0069A764;
    f32 x31 = data_0069A7B4;
    f32 x32 = data_0069A7B0;
    s32 v35 = data_0069A768;
    f32 x33 = data_0069A7B8;
    field<s32>(enter3, 0x10) = data_0069A7AC;
    field<f32>(enter3, 0x14) = x32;
    StateMachine<EnemyShooter>::Execute* execute3 = mStateMachine.mExecute;
    field<f32>(execute3, 0x10) = x31;
    field<f32>(execute3, 0x14) = x33;
    StateMachine<EnemyShooter>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x30;
    field<s32>(exit3, 0x14) = v35;
    sead::BufferedSafeString* bufferedSafeString3 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 3) bufferedSafeString3 = (sead::BufferedSafeString*)((u8*)bufferedSafeString3 + 0x6C);
    copyText(bufferedSafeString3, sead::SafeString("cBaseState_Find"), -1);
    StateMachine<EnemyShooter>::Enter* enter4 = mStateMachine.mEnter;
    s32 v39 = data_0069A7C4;
    s32 v38 = data_0069A7C8;
    s32 v40 = data_0069A7CC;
    s32 v41 = data_0069A7D0;
    s32 v42 = data_0069A7C0;
    field<s32>(enter4, 0x18) = data_0069A7BC;
    field<s32>(enter4, 0x1C) = v42;
    StateMachine<EnemyShooter>::Execute* execute4 = mStateMachine.mExecute;
    field<s32>(execute4, 0x18) = v39;
    field<s32>(execute4, 0x1C) = v38;
    StateMachine<EnemyShooter>::Exit* exit4 = mStateMachine.mExit;
    field<s32>(exit4, 0x18) = v40;
    field<s32>(exit4, 0x1C) = v41;
    sead::BufferedSafeString* bufferedSafeString4 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 4) bufferedSafeString4 = (sead::BufferedSafeString*)((u8*)bufferedSafeString4 + 0x90);
    copyText(bufferedSafeString4, sead::SafeString("cBaseState_Reaction"), -1);
    StateMachine<EnemyShooter>::Enter* enter5 = mStateMachine.mEnter;
    f32 x42 = (f32&)data_0069A764;
    f32 x43 = data_0069A7DC;
    f32 x44 = data_0069A7D8;
    f32 x45 = data_0069A7E0;
    f32 x46 = (f32&)data_0069A768;
    field<f32>(enter5, 0x20) = data_0069A7D4;
    field<f32>(enter5, 0x24) = x44;
    StateMachine<EnemyShooter>::Execute* execute5 = mStateMachine.mExecute;
    field<f32>(execute5, 0x20) = x43;
    field<f32>(execute5, 0x24) = x45;
    StateMachine<EnemyShooter>::Exit* exit5 = mStateMachine.mExit;
    field<f32>(exit5, 0x20) = x42;
    field<f32>(exit5, 0x24) = x46;
    sead::BufferedSafeString* bufferedSafeString5 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 5) bufferedSafeString5 = (sead::BufferedSafeString*)((u8*)bufferedSafeString5 + 0xB4);
    copyText(bufferedSafeString5, sead::SafeString("cBaseState_Die"), -1);
    StateMachine<EnemyShooter>::Enter* enter6 = mStateMachine.mEnter;
    f32 x51 = data_0069A7E8;
    f32 x52 = data_0069A7EC;
    f32 x53 = data_0069A7F0;
    field<f32>(enter6, 0x28) = data_0069A7E4;
    field<f32>(enter6, 0x2C) = x51;
    StateMachine<EnemyShooter>::Execute* execute6 = mStateMachine.mExecute;
    field<f32>(execute6, 0x28) = x52;
    field<f32>(execute6, 0x2C) = x53;
    StateMachine<EnemyShooter>::Exit* exit6 = mStateMachine.mExit;
    field<f32>(exit6, 0x28) = x42;
    field<f32>(exit6, 0x2C) = x46;
    sead::BufferedSafeString* bufferedSafeString6 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 6) bufferedSafeString6 = (sead::BufferedSafeString*)((u8*)bufferedSafeString6 + 0xD8);
    copyText(bufferedSafeString6, sead::SafeString("cBaseState_Appear"), -1);
    StateMachine<EnemyShooter>::Enter* enter7 = mStateMachine.mEnter;
    s32 v49 = data_0069A7FC;
    s32 v50 = data_0069A800;
    s32 v51 = data_0069A804;
    s32 v52 = data_0069A808;
    s32 v53 = data_0069A7F8;
    field<s32>(enter7, 0x30) = data_0069A7F4;
    field<s32>(enter7, 0x34) = v53;
    StateMachine<EnemyShooter>::Execute* execute7 = mStateMachine.mExecute;
    field<s32>(execute7, 0x30) = v49;
    field<s32>(execute7, 0x34) = v50;
    StateMachine<EnemyShooter>::Exit* exit7 = mStateMachine.mExit;
    field<s32>(exit7, 0x30) = v51;
    field<s32>(exit7, 0x34) = v52;
    sead::BufferedSafeString* bufferedSafeString7 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 7) bufferedSafeString7 = (sead::BufferedSafeString*)((u8*)bufferedSafeString7 + 0xFC);
    copyText(bufferedSafeString7, sead::SafeString("cBaseState_GrassAppear"), -1);
    StateMachine<EnemyShooter>::Enter* enter8 = mStateMachine.mEnter;
    s32 v56 = data_0069A810;
    s32 v57 = data_0069A814;
    s32 v58 = data_0069A818;
    s32 v59 = data_0069A81C;
    s32 v60 = data_0069A820;
    field<s32>(enter8, 0x38) = data_0069A80C;
    field<s32>(enter8, 0x3C) = v56;
    StateMachine<EnemyShooter>::Execute* execute8 = mStateMachine.mExecute;
    field<s32>(execute8, 0x38) = v57;
    field<s32>(execute8, 0x3C) = v58;
    StateMachine<EnemyShooter>::Exit* exit8 = mStateMachine.mExit;
    field<s32>(exit8, 0x38) = v59;
    field<s32>(exit8, 0x3C) = v60;
    sead::BufferedSafeString* bufferedSafeString8 = (sead::BufferedSafeString*)field<s32>(this, 0x918);
    if ((u32)field<s32>(this, 0x914) > 8) bufferedSafeString8 = (sead::BufferedSafeString*)((u8*)bufferedSafeString8 + 0x120);
    copyText(bufferedSafeString8, sead::SafeString("cBaseState_AppearAfter"), -1);
    StateMachine<EnemyShooter>::Enter* enter9 = mStateMachine.mEnter;
    s32 v63 = data_0069A82C;
    s32 v64 = data_0069A830;
    s32 v65 = data_0069A828;
    s32 v66 = data_0069A834;
    s32 v67 = data_0069A838;
    field<s32>(enter9, 0x40) = data_0069A824;
    field<s32>(enter9, 0x44) = v65;
    StateMachine<EnemyShooter>::Execute* execute9 = mStateMachine.mExecute;
    field<s32>(execute9, 0x40) = v63;
    field<s32>(execute9, 0x44) = v64;
    StateMachine<EnemyShooter>::Exit* exit9 = mStateMachine.mExit;
    field<s32>(exit9, 0x40) = v66;
    field<s32>(exit9, 0x44) = v67;
    setLaunchAnim(0xA, -1);
    mStunAnim = 0xB;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    mOwnUpdateModel = &mUpdateModelDelegate;
}
