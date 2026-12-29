#include "Actor/Enemy/ShadowLinkState.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorHeap.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyDeviland.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyShadowLinkAim.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Library/StringParse.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersAreaPlayerStateCheck.hpp"
#include "Types.hpp"

extern u8 data_006991B0[];
extern u8 data_006F6020[];
extern s32 data_0072789C;

sead::PtrArrayImpl* getActorArray(s32 id)
{
    return sActorArrays[safeIndex(id, 0x280)];
}

static f32 clamp(f32 value, f32 min, f32 max)
{
    return value > max ? max : value > min ? value : min;
}

void EnemyShadowLink::avoidObstacles(s32* angle)
{
    if (mIsSandPillarAhead) {
        mMove = cShadowLinkMove_Toward;
        if (mTouchesCode6) {
            sead::Vector3f toPlayer = *Actor::getPlayerPosition();
            toPlayer.x = clamp(toPlayer.x, -8.0f, 8.0f);
            toPlayer.z = clamp(toPlayer.z, -8.0f, 8.0f);
            toPlayer.setSub(toPlayer, mPosition);
            *angle = angleOf(toPlayer);
            return;
        }
    }

    if (mIsOnSandPillar) {
        if (mPosition.y < 2.0f) {
            bool isFound = false;
            if (mToPlayer.x >= 0.0f) {
                if (sweepAhead(0x40000000, 3.0f, 0.1f)) {
                    *angle = 0x40000000;
                    isFound = true;
                }
            } else if (sweepAhead(0xC0000000, 3.0f, 0.1f)) {
                *angle = 0xC0000000;
                isFound = true;
            }
            if (mToPlayer.z >= 0.0f) {
                if (sweepAhead(0, 3.0f, 0.1f)) {
                    *angle = 0;
                    return;
                }
            } else if (sweepAhead(0x80000000, 3.0f, 0.1f)) {
                *angle = 0x80000000;
                return;
            }
            if (isFound) return;
        }
    } else if (mTouchesSandPillar) {
        mMove = cShadowLinkMove_Toward;
        if (avoidSandPillar(angle)) return;
    }

    if (!mTouchesSandPillar && mIsPushingWall && !mTouchesCode6 && mMove == cShadowLinkMove_Toward) {
        sead::Vector3f alongWall = mMoveDirection;
        alongWall.setAdd(alongWall, mPushedWallNormal);
        *angle = angleOf(alongWall);
    }

    if (mAvoidsPlayer && !isPlayerOpen()) {
        sead::Vector3f center;          // in front of the player
        sead::Vector3f side;
        sead::Vector3f fromCenter;
        sead::Vector3f target;          // stays unset if the danger isn't on this side of the player
        makeVector(&center, *sPlayerMgr->mPlayerAngle, mDangerDistance);
        center.y = 0.0f;
        center.setAdd(center, *Actor::getPlayerPosition());
        makeVector(&side, *sPlayerMgr->mPlayerAngle + 0x40000000, 1.0f);
        side.y = 0.0f;
        fromCenter.setSub(mPosition, center);
        f32 distance = mDangerDistance;
        if (distance <= 0.0f) {
            distance = 5.0f;
            center = *Actor::getPlayerPosition();
        }
        s32 turn = mIsPushingWall || mTouchesCode6 ? 0x238E38E3 : 0x71C71C7;       // 50 or 10 degrees

        bool avoids = true;
        if (mDangerDistance > 0.0f) {
            sead::Vector3f toCenter;
            toCenter.setSub(center, *Actor::getPlayerPosition());
            if (toCenter.x * mFromPlayer.x + toCenter.y * mFromPlayer.y + toCenter.z * mFromPlayer.z >= 0.3f) {
                bool isBeside = side.x * fromCenter.x + side.y * fromCenter.y + side.z * fromCenter.z > 0.0f;
                makeVector(&target, isBeside ? angleOf(fromCenter) + turn : angleOf(fromCenter) - turn, distance);
                target.y = 0.0f;
            }
        } else if ((mWeapons.isFarItem(mWeapons.mItemX) || mWeapons.isFarItem(mWeapons.mItemY)) && ++mAvoidFrames < 300) {
            makeVector(&target, angleOf(fromCenter) + turn, distance);
            target.y = 0.0f;
            ShadowLinkState* state = mStateMgr->mCurrentState;
            if (state == &mStateMgr->mSwordState && (s32)state->getStateMachine()->mTimer >= 10) mWantsOtherWeapon = true;
        } else {
            avoids = false;
        }
        if (avoids) {
            target.setAdd(target, center);
            fromCenter.setSub(target, mPosition);
            *angle = angleOf(fromCenter);
        }
    } else {
        mAvoidFrames = 0;
    }

    if (!avoidActor(cActorId_ObjFirePillar, angle, NULL, 4.0f, NULL) && !avoidActor(cActorId_ObjTornade, angle, NULL, 8.0f, NULL)) {
        if (mStateMgr->mCurrentState == &mStateMgr->mBombState || !avoidActor(cActorId_ObjBombS, angle, NULL, 4.0f, NULL)) avoidBoomerang(angle);
    }
    f32 enemyDistance = 0.0f;
    s32 enemyAngle = 0;
    if (avoidActor(cActorId_EnemyDeviland, angle, &enemyDistance, 4.0f, &enemyAngle)) EnemyDeviland::getRuntimeTypeInfoStatic();
    if (avoidActor(cActorId_EnemyBee, angle, &enemyDistance, 1.0f, &enemyAngle)) {
        if (mWeapons.mCurrentWeapon == cShadowLinkWeapon_Sword) {
            mTargetAngle = enemyAngle;
            mAngle = enemyAngle;
        }
        mIsBeeNear = true;
    }
    avoidActor(cActorId_MojLavaUp, angle, NULL, 3.0f, NULL);

    if (sStageMgr->mLocation.mCourse == cCourse_CrossBattle && sStageMgr->mLocation.mStage == 3) {
        sead::Vector3f ahead;
        makeVector(&ahead, *angle, 2.0f);
        ahead.y = 0.0f;
        ahead.setAdd(ahead, mPosition);
        if (isWithoutGround(&ahead) || mIsIceAhead) *angle += 0x40000000;
        turnFromActor(cActorId_MojBlockBound, angle, 3.0f);
    }
}

void EnemyShadowLink::updateGoal()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x2;
    f32 y;
    f32 z2;
    f32 x;
    f32 z;
    f32 circleStep = mCircleStep;
    if (mRespawnTimer != 0) {
        x = mPosition.x;
        z = mPosition.z;
        if (x * x + z * z >= 16.0f) {
            mMove = cShadowLinkMove_Toward;
            vector2.x = -x;
            vector2.y = 0.0f;
            vector2.z = -z;
            s32 v6 = angleOf(vector2);
            crossProduct(&vector, &vector2, &mToPlayer);
            makeVector(&vector2, vector2.y < 0.0f ? v6 + 0x20000000 : v6 + (s32)(s32)0xE0000000, 1.0f);
            vector2.y = 0.0f;
            vector2.setAdd(vector2, mPosition);
            mGoalPosition = vector2;
            return;
        }
    }
    ShadowLinkMove move = mMove;
    if (move != cShadowLinkMove_Toward) {
        if (move != cShadowLinkMove_CircleInward) {
            if (move == cShadowLinkMove_Away) {
                vector2 = mPosition;
                vector2.setAdd(vector2, mFromPlayer);
                x2 = vector2.x;
                y = vector2.y;
                z2 = vector2.z;
                goto L72;
            }
            if (move != cShadowLinkMove_CircleOutward) return;
            circleStep = -circleStep;
        }
        vector2 = mPosition;
        vector2.setSub(vector2, mTargetPosition);
        vector2.y = 0.0f;
        f32 x11 = vector2.x;
        f32 z3 = vector2.z;
        f32 x12 = __builtin_sqrtf(x11 * x11 + z3 * z3);
        vector2.x = x11 / x12;
        vector2.z = z3 / x12;
        vector2.setMul(vector2, x12 - circleStep);
        s32 v = angleOf(vector2);
        makeVector(&vector2, mCircleAngle + v, x12 - circleStep);
        vector2.setAdd(vector2, mTargetPosition);
        mGoalPosition = vector2;
        return;
    }
    x2 = mTargetPosition.x;
    y = mTargetPosition.y;
    z2 = mTargetPosition.z;
L72:;
    mGoalPosition.x = x2;
    mGoalPosition.y = y;
    mGoalPosition.z = z2;
    return;
}

bool EnemyShadowLink::avoidBoomerang(s32* angle)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 b28[1];
    sead::Vector3f vector;
    s32* p;
    s32 r0_2;
    f32 x;
    ActorMgr* sActorMgr2 = sActorMgr;
    s32 v = mWeapons.mBoomerang.mThrownNum;
    if (v <= 0) {
        r0_2 = 0;
    } else {
        if (v == 0) {
            p = NULL;
        } else {
            s32 firstThrown = mWeapons.mBoomerang.mFirstThrown;
            s32 thrownNumMax = mWeapons.mBoomerang.mThrownNumMax;
            if (thrownNumMax <= firstThrown) firstThrown -= thrownNumMax;
            p = &mWeapons.mBoomerang.mThrownIds[firstThrown];
        }
        r0_2 = *p;
    }
    Actor* actor = sActorMgr2->mTable.findById(r0_2);
    ObjBoomerangBase* objBoomerangBase = sead::DynamicCast<ObjBoomerangBase>(actor);
    if (objBoomerangBase) {
        vector5.setSub(*Actor::getPlayerPosition(), objBoomerangBase->mPosition);
        vector5.normalize();
        vector5.setMul(vector5, 3.0f);
        vector5.setAdd(vector5, *Actor::getPlayerPosition());
        *angle = getAngleTo(&mPosition, &vector5, mAngle);
        return true;
    }
    field<s32>(b28, 0x0) = (s32)data_006991B0;
    ActorTable* actorTable = &sActorMgr->mTable;
    Actor* actor2 = castToActor(*actorTable->findNextIf(b28, actorTable->mActors));
    if (actor2) {
        vector3.setSub(actor2->mPosition, mPosition);
        f32 x13 = mFaceDirection.x;
        f32 y = mFaceDirection.y;
        f32 z = mFaceDirection.z;
        if (x13 * vector3.x + y * vector3.y + z * vector3.z < -0.8f && actor2->mVelocity.x * x13 + actor2->mVelocity.y * y + actor2->mVelocity.z * z > 0.0f) {
            vector4.setSub(actor2->mPosition, *Actor::getPlayerPosition());
            vector2.setSub(mPosition, *Actor::getPlayerPosition());
            crossProduct(&vector, &vector4, &vector2);
            *angle = angleOf(vector4) + 0x40000000;
        }
    }
    return false;
}

// Turns away from the actors of this kind that lie ahead; says whether there are any.
bool EnemyShadowLink::avoidActor(s32 actorId, s32* angle, f32* distance, f32 range, s32* actorAngle)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    vector3 = mMoveDirection;
    makeVector(&vector5, *angle, 1.0f);
    s32 v3 = 0;
    vector5.y = 0.0f;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(actorId, sActorMgr2->mTable.mActors);
    f32 x9 = 1000.0f;
    while (sActorMgr->mTable.mEnd != p) {
        ActorBase* p2 = *p;
        p2 = sead::DynamicCast<Actor>(p2);
        if (p2) {
            f32 x10 = mPosition.x - field<f32>(p2, 0x3D0);
            f32 x11 = mPosition.z - field<f32>(p2, 0x3D8);
            f32 x12 = __builtin_sqrtf(x10 * x10 + x11 * x11);
            if (distance) *distance = x12;
            if (x12 <= range) {
                vector4.setSub(*(sead::Vector3f*)((u8*)p2 + 0x3D0), mPosition);
                if (0.0f <= vector5.x * vector4.x + vector5.y * vector4.y + vector5.z * vector4.z) {
                    if ((data_00727898 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00727898) != 0) data_0072789C = (s32)data_006F6020;
                    bool v5 = p2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072789C);
                    if (!v5) p2 = NULL;
                    if ((!p2 || ((u32)(field<s32>(p2, 0x69C) - field<s32>(p2, 0x698)) < 0x3C && field<u8>(p2, 0x4F1) == 0)) && x12 < x9) {
                        x9 = x12;
                        vector.setAdd(vector, vector4);
                        v3 = 1;
                    }
                }
            }
        }
        p = sActorMgr->findNextActor(actorId, &p[1]);
    }
    s32 v8 = v3;
    if (v8 != 0) {
        crossProduct(&vector2, &vector5, &vector);
        s32 v9 = angleOf(vector);
        if (actorAngle) *actorAngle = v9;
        *angle = vector2.y >= 0.0f ? v9 + (s32)(s32)0xC0000000 : v9 + 0x40000000;
        v8 = 1;
    }
    return v8;
}

bool EnemyShadowLink::turnFromActor(s32 actorId, s32* angle, f32 range)
{
    sead::Vector3f direction = mMoveDirection;
    makeVector(&direction, *angle, 1.0f);
    direction.y = 0.0f;
    sead::Vector3f center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    ActorBase** it = sActorMgr->findNextActor(actorId, sActorMgr->mTable.mActors);
    while (it != sActorMgr->mTable.mEnd) {
        Actor* actor = sead::DynamicCast<Actor>(*it);
        if (actor != NULL) {
            sead::Vector3f toActor;
            toActor.setSub(actor->mPosition, mPosition);
            bool isNear = toActor.x * toActor.x + toActor.z * toActor.z < range * range;
            if (isNear && direction.x * toActor.x + direction.y * toActor.y + direction.z * toActor.z >= 0.0f) {
                sead::Vector3f toCenter;
                toCenter.x = center.x - mPosition.x;
                toCenter.y = center.y - mPosition.y;
                toCenter.z = center.z - mPosition.z;
                *angle = angleOf(toCenter);
                return true;
            }
        }
        it = sActorMgr->findNextActor(actorId, it + 1);
    }
    return false;
}

void ShadowLinkState::executeAway()
{
    if (mOwner->mRespawnTimer == 0) {
        StateMachineBase* stateMachine = getStateMachine();
        if ((s32)stateMachine->mTimer >= mWaitTime) {
            if ((s32)getRandom()->getU32(0x65) > 0x32) {
                changeState(0, 1);
                return;
            }
            changeState(1, 1);
            return;
        }
    }
    mOwner->walk();
}

void EnemyShadowLink::walk()
{
    AnimRequest animRequest;
    sead::Vector3f vector;
    s32 b5c[8];
    f32 y;
    f32 x;
    updateMove();
    updateGoal();
    field<s32>(b5c, 0x0) = getAngleTo(&mPosition, &mGoalPosition, mAngle);
    avoidObstacles((s32*)b5c);
    f32 x9 = 0.0f;
    makeVector(&vector, field<s32>(b5c, 0x0), 0.07f);
    vector.y = 0.0f;
    mMoveInput.setAdd(mMoveInput, vector);
    f32 x18 = mMoveInput.x;
    y = mMoveInput.y;
    f32 z = mMoveInput.z;
    f32 x19 = __builtin_sqrtf(x18 * x18 + y * y + z * z);
    if (x19 > 1.0f) {
        mMoveInput.normalize();
        x19 = 1.0f;
    }
    ShadowLinkStance stance = mStance;
    s32 moveAngle = mMoveAngle;
    if (stance == cShadowLinkStance_Still) {
        mLinkModel.mUpperAnimator->mTracks->mSpeed = 1.0f;
        mLinkModel.mLowerAnimator->mTracks->mSpeed = 1.0f;
    } else if (stance == cShadowLinkStance_Brace) {
        x9 = x19 * 0.0452f;
        f32 x24 = playStrafeAnim();
        mLinkModel.mLowerAnimator->mTracks->mSpeed = mStopsMove ? 1.0f : x24 * x19;
        chaseRate(&mAngle, mTargetAngle, 0x1C71C71C >> 2, 0x1C71C71C, 0.5f);
        approach(&mMoveAngle, field<s32>(b5c, 0x0), 0.15f);
        moveAngle = mMoveAngle;
    } else if (stance == cShadowLinkStance_Aim) {
        x9 = circlePlayer(x19);
        chaseRate(&mAngle, mTargetAngle, 0x1C71C71C >> 2, 0x1C71C71C, 0.5f);
        approach(&mMoveAngle, field<s32>(b5c, 0x0), 0.15f);
        moveAngle = mMoveAngle;
    } else {
        x9 = x19 * 0.113f;
        f32 x39 = mStopsMove ? 1.0f : x9 * 20.0f;
        mLinkModel.mUpperAnimator->mTracks->mSpeed = x39;
        mLinkModel.mLowerAnimator->mTracks->mSpeed = x39;
        approach(&mAngle, field<s32>(b5c, 0x0), 0.15f);
        approach(&mMoveAngle, field<s32>(b5c, 0x0), 0.15f);
        moveAngle = mAngle;
    }
    if (mStopsMove) {
        x9 = 0.0f;
        mMoveInput.x = 0.0f;
        mMoveInput.y = 0.0f;
        mMoveInput.z = 0.0f;
    }
    bool v21 = mLinkModel.isAnim(0x59);
    if (v21 || mLinkModel.isAnim(0x58)) {
        Actor* actor = sActorMgr->mTable.findById(mStateMgr->mBombState.mBombId);
        ObjBombS* objBombS = sead::DynamicCast<ObjBombS>(actor);
        if (objBombS) x9 = objBombS->getCarrySpeedRate() * x9;
        s32 animIndex = mLinkModel.getAnimIndex(7);
        if (mLinkModel.mLowerAnimator->mTracks->mAnim != animIndex) {
            s32 animIndex3 = mLinkModel.getAnimIndex(7);
            s32 animIndex5 = mLinkModel.getAnimIndex(animIndex3);
            s32 v23 = mLinkModel.mLowerAnimator->mTracks->mAnim == animIndex5 ? 1 : 0;
            if ((v23 & 1) == 0) {
                animRequest.mTrackNumMax = 3;
                animRequest.mTracks = &animRequest.mTrackBuffer[0];
                animRequest.mTrackNum = 1;
                animRequest.mBlendFrames = 0xA;
                animRequest.mKeepsPrevMoving = false;
                animRequest.mTrackBuffer[0].mAnim = animIndex3;
                animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
                animRequest.mTrackBuffer[0].mSpeed = 1.0f;
                animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
                animRequest.mTrackBuffer[0].mWeight = 1.0f;
                animRequest.mTrackBuffer[0].mLoops = -1;
                mLinkModel.mLowerAnimator->play(&animRequest);
            }
        }
    }
    if (mIsOnGround && mClashTimer == 0) {
        makeVector(&mWalkVelocity, moveAngle, x9);
        mWalkVelocity.y = 0.0f;
        if (mGroundMaterial == 9) {
            mVelocity.setMulAdd(0.05f, mWalkVelocity, mVelocity);
            return;
        }
        f32 friction = mFriction;
        mVelocity.setMulAdd(friction + (1.0f - friction) * 0.015625f, mWalkVelocity, mVelocity);
    }
}

void EnemyShadowLink::startBrace(u16 frames, s32 isFourWay)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (mStance == cShadowLinkStance_Normal) {
        mStance = cShadowLinkStance_Brace;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        vector3 = *sPlayerMgr2->mPlayerPosition;
        vector2 = *sPlayerMgr2->mPlayerVelocity;
        vector2.setMul(vector2, 5.0f);
        vector3.setAdd(vector3, vector2);
        vector.setSub(vector3, mPosition);
        s32 v = angleOf(vector);
        mTargetAngle = v;
        if (isFourWay == 0) {
            mTargetAngle = (u32)(degToAngle(22.5f) + v) >> 0x1D << 0x1D;
        } else {
            mTargetAngle = (u32)(v + 0x20000000) >> 0x1E << 0x1E;
        }
        mStanceTimer = frames;
    }
}

void ShadowLinkState::exitAway()
{
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        mOwner->mMove = cShadowLinkMove_Toward;
        return;
    }
    EnemyShadowLink* owner = mOwner;
    owner->mMove = cShadowLinkMove_CircleInward;
    owner->chooseCircle();
}

void EnemyShadowLink::aimAtPlayer()
{
    sead::Vector3f vector;
    if (mStance == cShadowLinkStance_Normal) {
        vector.setSub(*sPlayerMgr->mPlayerPosition, mPosition);
        mTargetAngle = angleOf(vector);
    }
}

void EventPlayerHost::createEventPlayer(Actor* actor)
{
    s32 b38[9];
    if (field<s32>(this, 0x24) == 0) {
        sead::SafeString* eventPlayerName = getEventPlayerName();
        if (*eventPlayerName->mStringTop != 0) {
            new (b38) EventPlayerArg(eventPlayerName->cstr(), this);
            field<s32>(b38, 0x8) = (s32)getMatrix();
            field<s32>(b38, 0x10) = (s32)getScale();
            if (field<s32>(b38, 0x8) == 0) field<s32>(b38, 0xC) = (s32)&actor->mPosition;
            if (field<s32>(b38, 0x10) == 0) field<s32>(b38, 0x10) = (s32)&actor->mStartScale;
            sead::PtrArrayImpl* actorArray = getActorArray(actor->getActorId());
            if (actorArray) field<u16>(this, 0x3C) = actorArray->mPtrNum;
            ((EventPlayer*)((u8*)this + 0x4))->initialize((EventPlayerArg*)b38, actor->mSoundSourceFactory);
        }
    }
}

// Some animations have other versions, for example while a shield is held.
s32 ShadowLinkModel::getAnimIndex(s32 anim)
{
    s32 v = anim;
    if (v == 0) {
        v = 4;
        if (mOwner->isLifeLow() && !isAnim(0x50)) v = 0x4F;
    } else if (v == 1) {
        v = 4;
    } else {
        EnemyShadowLink* owner = mOwner;
        if ((u8)owner->mEntry->mShieldLevel == 0) {
            if (owner->mWeapons.hasWeapon(cShadowLinkWeapon_Kandelaar)) {
                if (v == 7) {
                    v = 9;
                } else if (v == 0xA) {
                    v = 0xC;
                }
            }
        } else {
            s32 v5 = v;
            s32 v6 = v;
            if (v5 == 0x18) {
                v = 0x19;
            } else if (v5 > 0x18) {
                if (v6 == 0x1A) {
                    v = 0x1B;
                } else if (v6 == 0x1C) {
                    v = 0x1D;
                } else if (v6 == 0x1E) {
                    v = 0x1F;
                } else if (v == 32) {
                    v = 0x21;
                }
            } else if (v6 == 0) {
                v = 1;
            } else if (v6 == 7) {
                v = 8;
            } else if (v6 == 0xA) {
                v = 0xB;
            } else if (v == 0x16) {
                v = 0x17;
            }
        }
    }
    return v;
}

void ShadowLinkModel::updateColors()
{
    s32 b18[2];
    s32 v5;
    bool v = mOwner->isFrozen();
    ActorModel* model = mModel;
    if (v) {
        setModelFrozen(model);
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x10000;
        return;
    }
    resetModelFrozen(model);
    bool v3 = mOwner->isInvincible();
    ActorModel* model2 = mModel;
    s32 v4 = 1;
    u32 flags = model2->mFlags;
    if (v3) {
        v5 = flags | 0x10000;
    } else {
        model2->mFlags = flags | 0x4000;
        v5 = (flags | 0x4000) & ~0x10000;
    }
    model2->mFlags = v5;
    if (mOwner->mLinkModel.mBlinkTimer == 0) {
        v4 = 0;
        mFlashAngle = 0;
    }
    field<s32>(b18, 0x0) = -1;
    u8 sShadowLinkAmbientColor2 = sShadowLinkAmbientColor[2];
    u8 sShadowLinkAmbientColor3 = sShadowLinkAmbientColor[1];
    u8 sShadowLinkAmbientColor4 = sShadowLinkAmbientColor[0];
    field<u8>(b18, 0x4) = sShadowLinkAmbientColor[3];
    field<u8>(b18, 0x5) = sShadowLinkAmbientColor2;
    field<u8>(b18, 0x6) = sShadowLinkAmbientColor3;
    field<u8>(b18, 0x7) = sShadowLinkAmbientColor4;
    if (!mOwner->isInvincible()) {
        if (v4 == 0 || mFlashTimer == 0) {
            field<u8>(b18, 0x0) = sShadowLinkFlashColor[3];
            field<u8>(b18, 0x1) = sShadowLinkFlashColor[2];
            field<u8>(b18, 0x2) = sShadowLinkFlashColor[1];
            field<u8>(b18, 0x3) = 0xFF;
        } else {
            field<u8>(b18, 0x0) = sShadowLinkFlashColor[3];
            field<u8>(b18, 0x1) = sShadowLinkFlashColor[2];
            field<u8>(b18, 0x2) = sShadowLinkFlashColor[1];
            s32 flashAngle = mFlashAngle;
            f32* p = &sSinCosTable[((u32)flashAngle >> 0x18) * 4];
            field<u8>(b18, 0x3) = toUInt(200.0f + (f32)(u32)(sShadowLinkFlashColor[0] - 0xC8) * (*p + p[1] * ((f32)(u32)(flashAngle & 0xFFFFFF) * 5.9604645e-8f)));
        }
    } else {
        field<u8>(b18, 0x0) = sShadowLinkInvincibleColor[3];
        field<u8>(b18, 0x1) = sShadowLinkInvincibleColor[2];
        field<u8>(b18, 0x2) = sShadowLinkInvincibleColor[1];
        s32 invincibleFlashAngle = mInvincibleFlashAngle;
        f32* p2 = &sSinCosTable[((u32)invincibleFlashAngle >> 0x18) * 4];
        field<u8>(b18, 0x3) = toUInt(200.0f + (f32)(u32)(sShadowLinkInvincibleColor[0] - 0xC8) * (*p2 + p2[1] * ((f32)(u32)(invincibleFlashAngle & 0xFFFFFF) * 5.9604645e-8f)));
    }
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; num > i; i++) {
        mModel->setConstantColor(i, 1, (u32*)((s32)b18 + 4));
        mModel->setConstantColor(i, 2, (u32*)b18);
    }
    mInvincibleFlashAngle = sShadowLinkInvincibleFlashSpeed + mInvincibleFlashAngle;
    mFlashAngle = sShadowLinkFlashSpeed + mFlashAngle;
}

void ShadowLinkModel::resetAnim(s32 anim)
{
    s32 animIndex = getAnimIndex(anim);
    AnimRequest animRequest(animIndex, 1, false);
    mUpperAnimator->play(&animRequest);
    AnimRequest animRequest2(animIndex, 1, false);
    mLowerAnimator->play(&animRequest2);
    mUpperAnimator->update();
    mUpperAnimator->apply(mModel, 0);
    mLowerAnimator->update();
    mLowerAnimator->apply(mModel, 0);
}

void func_00383E8C(ShadowLinkModel* a0)
{
    if (a0->isAnim(0x4F)) {
        AnimTrack* tracks = a0->mUpperAnimator->mTracks;
        if (!tracks->mIsLoop) {
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(tracks->mFrame <= 0.0f)) return;
            } else if (tracks->mFrame != tracks->mEndFrame) {
                return;
            }
            a0->playAnim(0x50, 0xA, 1);
        }
    }
}

bool ShadowLinkModel::isAnim(s32 anim)
{
    s32 v;
    s32 anim2 = mUpperAnimator->mTracks->mAnim;
    if (anim2 == getAnimIndex(anim)) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

s32 func_00384478(ActorHeap* a0)
{
    bool v4;
    if (!((ShadowLinkModel*)a0)->isAnim(0) && !((ShadowLinkModel*)a0)->isAnim(1) && !((ShadowLinkModel*)a0)->isAnim(0x50)) {
        v4 = ((ShadowLinkModel*)a0)->isAnim(0x4F);
        if (!v4) return v4;
    }
    v4 = true;
    return v4;
}

void ShadowLinkState::onBeeNear()
{
    onDanger();
}

void ShadowLinkState::onDanger()
{

}

void ShadowLinkState::init()
{
    getStateMachine()->mEvents = &mEventPlayer;
    createEventPlayer(mOwner);
}

void ShadowLinkState::executeAttack()
{

}

void ShadowLinkState::executePiyori()
{

}

void ShadowLinkState::chooseNextState(u16 braceFrames)
{
    mOwner->startBrace(braceFrames, 0);
    EnemyShadowLink* owner = mOwner;
    if (owner->mAngle == owner->mTargetAngle && (isState(0) || isState(2) || isState(1))) {
        StateMachineBase* stateMachine = getStateMachine();
        if (stateMachine->mTimer < 0x1E || !mOwner->isPlayerBehindAim()) {
            s32 v7 = (s16)((u16)mActionFrames - 1);
            mActionFrames = v7;
            if (v7 <= 0) {
                mActionFrames = (s32)getRandom()->getU32(0x3D) + 0x3C;
                if ((s32)getRandom()->getU32(0x65) >= 0x32) goto L57;
            }
            if (!isInAttackRange()) {
                StateMachineBase* stateMachine7 = getStateMachine();
                if ((s32)stateMachine7->mTimer < mWaitTime) return;
                u32 v9 = getRandom()->getU32(0x65);
                if ((s32)v9 <= 0x1E) {
                    changeState(1, 0);
                    return;
                }
                if ((s32)v9 > 0x5A) {
                    changeState(2, 0);
                    return;
                }
            } else {
                StateMachineBase* stateMachine13 = getStateMachine();
                if ((s32)stateMachine13->mTimer < 0xA || (s32)getRandom()->getU32(0x65) > 0xA) return;
            }
        }
    L57:;
        changeState(5, 0);
    }
}

void ShadowLinkState::postUpdate()
{

}

void ShadowLinkState::resetHoldTimer()
{
    s32 r0_12;
    s32* p;
    mHoldTimer = (s32)getRandom()->getU32(0x3D) + 0x3C;
    EnemyShadowLink* owner = mOwner;
    if (owner->mWeapons.mBoomerang.mLevel >= 2 && owner->mWeapons.mBoomerang.canThrow()) {
        ActorMgr* sActorMgr2 = sActorMgr;
        EnemyShadowLink* owner2 = mOwner;
        s32 v2 = owner2->mWeapons.mBoomerang.mThrownNum;
        if (v2 <= 0) {
            r0_12 = 0;
        } else {
            if (v2 == 0) {
                p = NULL;
            } else {
                s32 firstThrown = owner2->mWeapons.mBoomerang.mFirstThrown;
                s32 thrownNumMax = owner2->mWeapons.mBoomerang.mThrownNumMax;
                s32* thrownIds = owner2->mWeapons.mBoomerang.mThrownIds;
                if (thrownNumMax <= firstThrown) firstThrown -= thrownNumMax;
                p = &thrownIds[firstThrown];
            }
            r0_12 = *p;
        }
        if (sActorMgr2->mTable.findById(r0_12)) mHoldTimer = (s32)getRandom()->getU32(0x3D) + 0xA;
    }
}

void ShadowLinkState::exitDie()
{

}

void ShadowLinkState::enterDie()
{
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(4, 1);
}

void ShadowLinkState::playMoveAnim()
{
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace || owner->mLinkModel.isAnim(0xA)) return;
    mOwner->mLinkModel.playAnim(0xA, 0xA, 1);
}

void ShadowLinkState::playWaitAnim()
{
    AnimRequest animRequest;
    EnemyShadowLink* owner = mOwner;
    if (owner->mStance == cShadowLinkStance_Brace) {
        s32 animIndex = owner->mLinkModel.getAnimIndex(0);
        s32 animIndex3 = owner->mLinkModel.getAnimIndex(animIndex);
        s32 v = owner->mLinkModel.mLowerAnimator->mTracks->mAnim == animIndex3 ? 1 : 0;
        if ((v & 1) == 0) {
            animRequest.mTrackNumMax = 3;
            animRequest.mTracks = &animRequest.mTrackBuffer[0];
            animRequest.mBlendFrames = 0xA;
            animRequest.mKeepsPrevMoving = false;
            animRequest.mTrackNum = 1;
            animRequest.mTrackBuffer[0].mAnim = animIndex;
            animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
            animRequest.mTrackBuffer[0].mSpeed = 1.0f;
            animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
            animRequest.mTrackBuffer[0].mWeight = 1.0f;
            animRequest.mTrackBuffer[0].mLoops = -1;
            owner->mLinkModel.mLowerAnimator->play(&animRequest);
        }
    } else {
        s32 v4 = func_00384478(&owner->mLinkModel.mUpperAnimatorHeap);
        if (v4 == 0) mOwner->mLinkModel.playAnim(0, 0xA, 1);
    }
}

void ShadowLinkState::executeApproach()
{

}

void ShadowLinkState::exitWait()
{

}

void ShadowLinkState::enterAway()
{
    chooseAttackDistance();
    playMoveAnim();
    mWaitTime = (s32)getRandom()->getU32(0x1F) + 0x1E;
    if ((s32)getRandom()->getU32(0x65) <= 0x32) {
        mOwner->mMove = cShadowLinkMove_Away;
        return;
    }
    EnemyShadowLink* owner = mOwner;
    owner->mMove = cShadowLinkMove_CircleOutward;
    owner->chooseCircle();
}

void ShadowLinkState::enterWait()
{
    f32 x;
    f32 y;
    playWaitAnim();
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mWaitTime = (s32)getRandom()->getU32(0x33) + 0xA;
    if (isShadowLinkIceStage()) {
        u16* p = &mOwner->mFrame;
        if (field<u8>(p, 0x37) != 0 || field<u8>(p, 0x35) != 0) mWaitTime = 5;
    }
    EnemyShadowLink* owner = mOwner;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 x5 = playerPosition->x;
    y = playerPosition->y;
    owner->mGoalPosition.z = playerPosition->z;
    owner->mGoalPosition.x = x5;
    owner->mGoalPosition.y = y;
    mOwner->aimAtPlayer();
    chooseAttackDistance();
}

void ShadowLinkState::executeReaction()
{

}

void ShadowLinkState::startEventResult()
{
    if (isState(0) || isState(1) || isState(2)) {
        ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
        if (stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) {
            ShadowLinkState* currentState = stateMgr->mCurrentState;
            currentState->changeState(9, 1);
        }
    }
}

bool ShadowLinkState::reactToSwordBeam()
{
    onDanger();
    return true;
}

s32 ShadowLinkState::preExecute()
{
    return 1;
}

void ShadowLinkState::exitAttack()
{

}

void ShadowLinkState::exitPiyori()
{

}

void ShadowLinkState::enterAttack()
{
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(0, 1);
}

// Piyori: dizzy.
void ShadowLinkState::enterPiyori()
{
    dropItem();
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(6, 1);
}

void ShadowLinkState::dropItem()
{

}

void ShadowLinkState::postExecute()
{

}

void ShadowLinkState::executeEventResult()
{

}

void ShadowLinkState::exitApproach()
{

}

void ShadowLinkState::exitReaction()
{

}

void ShadowLinkState::enterApproach()
{
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(0, 1);
}

void ShadowLinkState::enterReaction()
{
    dropItem();
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(3, 1);
}

bool ShadowLinkState::returnToWait(s8 state, s32 isForced)
{
    return changeState(state, isForced);
}

void ShadowLinkState::executeBoomerangPull()
{

}

void ShadowLinkState::executeTornadoPiyori()
{

}

void ShadowLinkState::changeAfterHold()
{

}

void ShadowLinkState::chooseAttackDistance()
{
    mAttackDistance = getRandom()->getF32() * 2.0f + 2.0f;
}

void ShadowLinkState::exitEventResult()
{

}

void ShadowLinkState::enterEventResult()
{
    mOwner->mIsInvincible = false;
    dropItem();
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(9, 1);
}

void ShadowLinkState::exitBoomerangPull()
{

}

void ShadowLinkState::exitTornadoPiyori()
{

}

void ShadowLinkState::enterBoomerangPull()
{
    dropItem();
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(8, 1);
}

void ShadowLinkState::enterTornadoPiyori()
{
    dropItem();
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    if (!stateMgr->changeWeapon(cShadowLinkWeapon_Sword, 1)) return;
    ShadowLinkState* currentState = stateMgr->mCurrentState;
    currentState->changeState(7, 1);
}

void ShadowLinkState::update()
{
    mCanChangeWeapon = true;
    mCanChangeState = true;
    if (canRespawn() && mOwner->checkReaction(0, NULL)) {
        changeState(3, 1);
        return;
    }
    if (mOwner->mStateMgr->mCurrentState == this) preExecute();
    if (mOwner->mStateMgr->mCurrentState == this) execute();
    if (mOwner->mStateMgr->mCurrentState == this) postExecute();
    if (mOwner->mStateMgr->mCurrentState == this && mCanChangeWeapon) {
        s32 v9 = (s16)((u16)mHoldTimer - 1);
        mHoldTimer = v9;
        if (v9 <= 0) {
            resetHoldTimer();
            changeAfterHold();
        }
    }
}

void ShadowLinkState::end()
{

}

void ShadowLinkState::onHit()
{

}

void ShadowLinkState::executeDie()
{

}

void ShadowLinkState::executeWait()
{
    f32 x;
    sead::Vector3f* vector3f = &mOwner->mMoveInput;
    vector3f->x = 0.0f;
    vector3f->y = 0.0f;
    vector3f->z = 0.0f;
    mOwner->mStopsMove = true;
    func_00383E8C(&mOwner->mLinkModel);
    EnemyShadowLink* owner = mOwner;
    approach(&owner->mAngle, owner->mTargetAngle, 0.15f);
    StateMachineBase* stateMachine = getStateMachine();
    if ((s32)stateMachine->mTimer < mWaitTime) {
        EnemyShadowLink* owner2 = mOwner;
        if (owner2->isInvincible() || !owner2->mIsInDanger) return;
    }
    if ((s32)getRandom()->getU32(0x65) < 0x50) {
        changeState(1, 1);
        return;
    }
    changeState(2, 1);
}

ShadowLinkState::ShadowLinkState(EnemyShadowLink* a1, const char* a2)
    : mEventPlayerName(a2)
{
    mWaitTime = 0;
    unk44 = 0;
    mOwner = a1;
    mAttackDistance = 0.0f;
    mCutCount = 0;
    mCutNum = 0;
    mStep = 0;
    mHoldTimer = 0;
    mActionFrames = 0;
    mCanChangeWeapon = false;
    mCanChangeState = true;
}

bool ShadowLinkState::canChangeState(s32 state, s32 isForced)
{
    bool canChangeState;
    if (!isState(4) && !isState(9)) {
        if ((isState(3) || state != 3) && isForced == 0) {
            canChangeState = mCanChangeState;
            if (!canChangeState) return canChangeState;
        }
        return true;
    }
    canChangeState = false;
    return canChangeState;
}

bool ShadowLinkState::isInAttackRange()
{
    EnemyShadowLink* owner = mOwner;
    return owner->mIsOnGround && owner->mPlayerDistance <= mAttackDistance ? 1 : 0;
}

sead::SafeString* ShadowLinkState::getEventPlayerName()
{
    return &mEventPlayerName;
}

bool ShadowLinkState::canRespawn()
{
    s32 v3;
    if (!isState(3) && !isState(4)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}
