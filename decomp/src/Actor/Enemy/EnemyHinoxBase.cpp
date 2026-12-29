#include "Actor/Enemy/EnemyHinoxBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyHinoxBaseStates.hpp"
#include "Actor/Enemy/EnemyHinoxType.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Npc/NpcShopManKinSta.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void func_00323DEC();

s32 EnemyHinoxBase::chooseDirection(bool* isTowardPlayer)
{
    sead::Vector3f toPlayer2;
    sead::Vector3f difference2;
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    s32 angleDifference;
    f32 x;
    s32 direction = mBlockedDirections.chooseDirection4(mDirection, getRandom());
    *isTowardPlayer = false;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 offsetX = playerPosition->x - mPosition.x;
    f32 offsetZ = playerPosition->z - mPosition.z;
    if (!sPlayerMgr->isPlayerScaled() && offsetX * offsetX + offsetZ * offsetZ <= 36.0f) {
        difference.setSub(*Actor::getPlayerPosition(), mPosition);
        toPlayer = difference;
        s32 playerAngle = angleOf(toPlayer);
        angleDifference = playerAngle - ((u32)(playerAngle + 0x20000000) >> 0x1E << 0x1E);
        if ((u32)absAngle(&angleDifference) < 0xE38E380) {
            difference2.setSub(*Actor::getPlayerPosition(), mPosition);
            toPlayer2 = difference2;
            s32 playerDirection = (u32)(angleOf(toPlayer2) + 0x20000000) >> 0x1E;
            if (!mBlockedDirections.isBlocked4(playerDirection, NULL)) {
                direction = playerDirection;
                *isTowardPlayer = true;
            }
        }
    }
    return direction;
}

void EnemyHinoxBase::enterAngryThrow()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    HitAttr* hitAttr = getHitAttr(0);
    mAttack->mAttr.mDamage = hitAttr->mAttack;
    playAnim(7, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mHasPlayerComeNear = false;
}

void EnemyHinoxBase::enterRotateWait()
{
    f32 x;
    if ((u8)mStateMachine.mPrevState == cState_Walk) {
        mIsRunning = false;
        mWalkAnim = 1;
    }
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    s32 targetAngle = mTargetAngle;
    easeOutAngle->mStartAngle = mAngle;
    easeOutAngle->mEndAngle = targetAngle;
    easeOutAngle->mFrom = 0.0f;
    easeOutAngle->mValue = 0.0f;
    easeOutAngle->mProgress = 0.0f;
    easeOutAngle->mTo = 1.0f;
    easeOutAngle->mStep = 0.028571429f;
    EaseOutAngle* easeOutAngle2 = mEaseOutAngle;
    easeOutAngle2->mValue = easeOutAngle2->mFrom;
    easeOutAngle2->mProgress = 0.0f;
    s32 targetAngle2 = mTargetAngle;
    makeVector(&mRunVelocity, targetAngle2, 0.14f);
    makeVector(&mVelocity, targetAngle2, 0.04f);
    mWalkVelocity = mVelocity;
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    mTurnSpeed = __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ) * 0.5f;
    s32 turn = mTargetAngle - mStartAngle;
    f32 turnDegrees = (f32)(u32)turn * 8.381903e-8f;
    if (turn < 0) turnDegrees -= 360.0f;
    if (!(turnDegrees > 0.0f)) {
        playAnim(6, 0x18, 0);
        return;
    }
    playAnim(5, 0x18, 0);
}

void EnemyHinoxBase::executeRotateForThrow()
{
    s32 difference[2];
    f32 x;
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mValue = stepEaseOut(&easeOutAngle->mProgress, easeOutAngle->mFrom, easeOutAngle->mTo, easeOutAngle->mStep);
    s32 angle = mEaseOutAngle->getAngle();
    mAngle = angle;
    makeVector(&mVelocity, angle, mTurnSpeed);
    mVelocity.y = 0.0f;
    field<s32>(difference, 0x0) = mAngle - mTargetAngle;
    if ((u32)absAngle((s32*)difference) < 0x2222222) {
        mVelocity.x = mWalkVelocity.x;
        mVelocity.y = mWalkVelocity.y;
        mVelocity.x = 0.0f;
        mVelocity.z = 0.0f;
        mBombsLeft = 3;
        mBombNum = 3;
        mStateMachine.change(cState_AngryThrow);
    }
}

void EnemyHinoxBase::executeRunEdPreRotate()
{
    if (isAnimEnd()) mStateMachine.change(cState_RotateWait);
}

void EnemyHinoxBase::enterRotateForThrow()
{
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    difference.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = difference;
    s32 playerAngle = angleOf(toPlayer);
    mTargetAngle = playerAngle;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) mTargetAngle = (u32)(playerAngle + 0x20000000) >> 0x1E << 0x1E;
    s32 angle = mAngle;
    mStartAngle = angle;
    mIsRunning = false;
    mWalkAnim = 1;
    EaseOutAngle* easeOutAngle = mEaseOutAngle;
    easeOutAngle->mEndAngle = mTargetAngle;
    easeOutAngle->mStartAngle = angle;
    easeOutAngle->mFrom = 0.0f;
    easeOutAngle->mValue = 0.0f;
    easeOutAngle->mProgress = 0.0f;
    easeOutAngle->mTo = 1.0f;
    easeOutAngle->mStep = 0.071428575f;
    EaseOutAngle* easeOutAngle2 = mEaseOutAngle;
    easeOutAngle2->mValue = easeOutAngle2->mFrom;
    easeOutAngle2->mProgress = 0.0f;
    s32 targetAngle = mTargetAngle;
    makeVector(&mRunVelocity, targetAngle, 0.14f);
    makeVector(&mVelocity, targetAngle, 0.04f);
    mWalkVelocity = mVelocity;
    f32 velocityX = mVelocity.x;
    f32 velocityZ = mVelocity.z;
    mTurnSpeed = __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ) * 0.5f;
    s32 turn = mTargetAngle - mStartAngle;
    f32 turnDegrees = (f32)(u32)turn * 8.381903e-8f;
    if (turn < 0) turnDegrees -= 360.0f;
    if (!(turnDegrees > 0.0f)) {
        playAnim(6, -1, 0);
        return;
    }
    playAnim(5, -1, 0);
}

void EnemyHinoxBase::enterRunEdPreRotate()
{
    f32 x;
    mAttack->mAttr.mDamageKind = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(4, -1, 0);
    setAnimSpeed(1.0f);
}

void EnemyHinoxBase::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(8, -1, 0);
}

EnemyReactionKind EnemyHinoxBase::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    s32 knockBackIndex = (u8)reaction - 0xE;
    if (mLife <= 0 && ((u8)reaction == 0x1E || (u32)knockBackIndex <= 3)) {
        bool isFromBehind = damage->isFromBehind(0);
        if (!isFromBehind) {
            setDieKnockBack(0xB, 0xC, -1, 0.4f, 0.0f, 16, false, 0x7FFF);
        } else {
            setDieKnockBack(9, 0xA, -1, 0.4f, 0.0f, 16, true, 0x7FFF);
        }
    }
    s32 v6 = (u8)reaction;
    s32 v7 = 0x1E;
    if (v6 != v7) {
        v6 = knockBackIndex;
        v7 = 3;
    }
    return (EnemyReactionKind)((u32)v6 > (u32)v7 ? reaction : 0xF);
}

void EnemyHinoxBase::calc()
{
    sead::Matrix33f rotation;
    f32 x;
    bool isUpdated = updateDamage();
    if (isUpdated) {
        if ((u8)mStateMachine.mState != cState_Reaction) {
            GuardContact* guardContact = mGuardContact;
            if (guardContact->mActorId != 0) {
                s32 playerId = sPlayerMgr->getPlayerId();
                if (guardContact->mActorId != playerId) mHasHitActor = true;
            }
            bool hasReaction = checkReaction(0, NULL);
            if (hasReaction) mStateMachine.change(cState_Reaction);
        }
        mStateMachine.execute();
        bool isInValley = touchesValley();
        if (!isInValley) {
            bool isGrounded = isOnGround();
            if (!isGrounded) {
                s8 state = mStateMachine.mState;
                if (state != 7) {
                    if (mAirFrames > 0xA && state != 0 && state != 8) mStateMachine.change(cState_Fall);
                    mAirFrames++;
                    f32 gravity = getGravity();
                    f32 velocityY = mVelocity.y - gravity;
                    if (velocityY < -0.2f) velocityY = -0.2f;
                    mVelocity.y = velocityY;
                }
            } else {
                mAirFrames = 0;
                mVelocity.y = getGroundVelocityY();
            }
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        makeRotationXYZ(&rotation, 0, mAngle, 0);
        mShadow->setRotation(&rotation);
        EnemyJointModel* bombModel = mBombModel;
        if (bombModel) {
            s8 state2 = mStateMachine.mState;
            if ((state2 != 6 && state2 != 0xB) || (s32)mStateMachine.mTimer > 0x22) {
                bombModel->mModel->setVisible(false);
            } else {
                bombModel->mModel->setVisible(true);
                u32 timer = mStateMachine.mTimer;
                f32 bombScale = (s32)timer >= 0x14 ? 1.0f : (f32)(s32)timer * 0.05f;
                ActorModel* model = mBombModel->mModel;
                model->mFlags |= 0x40000000;
                model->mScale.x = bombScale;
                model->mScale.y = bombScale;
                model->mScale.z = bombScale;
            }
            mBombModel->update(NULL, NULL, NULL);
        }
    }
}

void EnemyHinoxBase::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyHinoxBase::executeFall()
{
    if (isOnGround()) mStateMachine.change(cState_Wait);
}

void EnemyHinoxBase::executeWait()
{
    s32 walkAnim;
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) mTimer.mTime = (s32)time + 1;
    if (mStateMachine.mTimer <= 0x1E || !isPlayerInFront()) {
        if (mTimer.mTime >= mTimer.mDuration) {
            s32 newDirection = chooseDirection(&mIsRunning);
            mDirection = newDirection;
            mTargetAngle = newDirection << 0x1E;
            mStartAngle = mAngle;
            if (!mIsRunning) {
                mTimer.mDuration = 0x96;
                mTimer.mRate = 0.006666667f;
                mTimer.mTime = 0;
                s32 targetAngle = mTargetAngle;
                makeVector(&mRunVelocity, targetAngle, 0.14f);
                makeVector(&mVelocity, targetAngle, 0.04f);
                walkAnim = 1;
            } else {
                mTimer.mDuration = 0x3C;
                mTimer.mRate = 0.016666668f;
                mTimer.mTime = 0;
                s32 targetAngle2 = mTargetAngle;
                makeVector(&mRunVelocity, targetAngle2, 0.14f);
                makeVector(&mVelocity, targetAngle2, 0.04f);
                walkAnim = 3;
            }
            mWalkAnim = walkAnim;
            if (mDirection != (s32)((u32)(mAngle + 0x20000000) >> 0x1E)) {
                mStateMachine.change(cState_RotateWait);
                return;
            }
            if (!mIsRunning) {
                mStateMachine.change(cState_Walk);
                return;
            }
            mStateMachine.change(cState_RunSt);
        }
    } else {
        mStateMachine.change(cState_RotateForThrow);
    }
}

void EnemyHinoxBase::executeWalk()
{
    sead::Vector3f move;
    s32 difference;
    f32 x;
    u32 time;
    u32 duration;
    f32 velocityZ;
    s32 isBlocked = mBlockedDirections.update(&mPosition, &mVelocity);
    if (!mIsRunning) {
        velocityZ = mVelocity.z * 0.997f;
        mVelocity.x *= 0.997f;
    } else {
        EaseOutAngle* easeOutAngle = mEaseOutAngle;
        easeOutAngle->mValue = stepEaseOut(&easeOutAngle->mProgress, easeOutAngle->mFrom, easeOutAngle->mTo, easeOutAngle->mStep);
        EaseOutAngle* easeOutAngle2 = mEaseOutAngle;
        if (bits(easeOutAngle2->mProgress) == 0x3F800000) {
            mVelocity.x = mRunVelocity.x;
            mVelocity.z = mRunVelocity.z;
            goto L26;
        }
        mVelocity.x = mRunVelocity.x * easeOutAngle2->mValue;
        velocityZ = mRunVelocity.z * easeOutAngle2->mValue;
    }
    mVelocity.z = velocityZ;
L26:;
    if ((s32)mStateMachine.mTimer > 3) {
        if (isBlocked == 0) {
            if (!mHasHitActor) {
                mBlockedDirections.getLastMove(&move);
                s32 moveAngle = angleOf(move);
                if (move.x != 0.0f || move.z != 0.0f) {
                    angleOf(mVelocity);
                    difference = mTargetAngle - moveAngle;
                    if ((u32)absAngle(&difference) > 0x1C71C71C) {
                        mStartAngle = mAngle;
                        mTargetAngle = moveAngle;
                        if (!mIsRunning) goto LB0;
                        goto LAA;
                    }
                }
                approach(&mAngle, moveAngle, 0.3f);
                mTargetAngle = mAngle;
            } else {
                mDirectionSelector->clear();
                for (s32 i = 0; i < 4; i++) {
                    if (mDirection != i || mBlockedDirections.isBlocked4((s8)i, NULL)) mDirectionSelector->add(i, 1.0f);
                }
                s32 freeDirection = (s8)mDirectionSelector->select(getRandom());
                mDirection = freeDirection;
                mHasHitActor = false;
                mTargetAngle = freeDirection << 0x1E;
                s32 angle = mAngle;
                mStartAngle = angle;
                if (freeDirection != (s32)((u32)(angle + 0x20000000) >> 0x1E)) {
                    if (mIsRunning) goto LAA;
                    goto LB0;
                }
            }
        } else {
            f32 walkedX = mPosition.x - mWalkStartPosition.x;
            f32 walkedZ = mPosition.z - mWalkStartPosition.z;
            if (walkedX * walkedX + walkedZ * walkedZ > 1.5f) {
                if (mIsRunning) goto LC7;
                if (isPlayerInFront()) goto LD2;
                goto LD8;
            }
            sead::Random* random = getRandom();
            s32 turnedDirection = mBlockedDirections.chooseDirection4(mDirection, random);
            mDirection = turnedDirection;
            mHasHitActor = false;
            mTargetAngle = turnedDirection << 0x1E;
            s32 angle2 = mAngle;
            mStartAngle = angle2;
            if (turnedDirection != (s32)((u32)(angle2 + 0x20000000) >> 0x1E)) {
                if (mIsRunning) goto LAA;
                goto LB0;
            }
        }
        time = mTimer.mTime;
        duration = mTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mTimer.mTime = time;
        }
        if (time < duration) return;
        if (mIsRunning) goto LC7;
        if (!isPlayerInFront()) goto LD8;
        goto LD2;
    LAA:;
        mStateMachine.change(cState_RunEd_PreRotate);
        return;
    LB0:;
        mStateMachine.change(cState_RotateWait);
        return;
    LC7:;
        mStateMachine.change(cState_RunEd);
        return;
    LD2:;
        mStateMachine.change(cState_RotateForThrow);
        return;
    LD8:;
        mStateMachine.change(cState_Wait);
    }
}

EnemyHinoxBase::EnemyHinoxBase(ActorParam* param)
    : EnemyHinoxType(param, &sEnemyIceHinoxParam)
{
    f32 x;
    s32 bombModelIndex;
    mStateMachine.mOwner = NULL;
    mDirection = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    __aeabi_vec_ctor_nocookie_nodtor(&mBlockedDirections, (void*)&func_00323DEC, 16, 8);
    mBlockedDirections.mPositions = NULL;
    mBlockedDirections.mPositionNumMax = 0;
    mBlockedDirections.mFirstPosition = 0;
    mBlockedDirections.mPositionNum = 0;
    if (mBlockedDirections.mPositionBuffer) {
        mBlockedDirections.mPositions = &mBlockedDirections.mPositionBuffer[0];
        mBlockedDirections.mPositionNumMax = 0xA;
    }
    mBlockedDirections.mRadius = 0.0f;
    mBlockedDirections.mSpeed = 0.0f;
    mHasHitActor = false;
    mDirectionSelector = NULL;
    mAirFrames = 0;
    mStartAngle = 0;
    mTargetAngle = 0;
    mEaseOutAngle = NULL;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mWalkAnim = 0;
    mWalkVelocity.x = x5;
    mWalkVelocity.y = y;
    mWalkVelocity.z = z;
    mTurnSpeed = 0.0f;
    mWalkStartPosition = *&sead::Vector3f::zero;
    mBombNum = 0;
    mBombsLeft = 0;
    mBombJoint = 0;
    mBombModel = NULL;
    mIsRunning = false;
    f32 x6 = sead::Vector3f::zero.x;
    f32 y2 = sead::Vector3f::zero.y;
    mRunVelocity.z = sead::Vector3f::zero.z;
    mRunVelocity.x = x6;
    mRunVelocity.y = y2;
    mHasPlayerComeNear = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    void* easeOutAngle = operator new(0x1C);
    if (easeOutAngle) {
        field<f32>(easeOutAngle, 0x8) = 0.1f;
        field<f32>(easeOutAngle, 0x0) = 0.0f;
        field<f32>(easeOutAngle, 0x4) = 1.0f;
        field<f32>(easeOutAngle, 0xC) = 0.0f;
        field<f32>(easeOutAngle, 0x10) = 0.0f;
        field<s32>(easeOutAngle, 0x14) = 0;
        field<s32>(easeOutAngle, 0x18) = 0;
    }
    mEaseOutAngle = (EaseOutAngle*)easeOutAngle;
    createAnim(0xF);
    for (s32 i = 0; i < 0xF; i++) {
        addAnim(i, sEnemyHinoxAnimNames[i]);
    }
    startAnim();
    playAnim(7, -1, 0);
    setAnimSpeed(1.0f);
    Animator* anim = mAnim;
    u32 randomFrame = sGlobalRandom->getU32(toUInt(anim->mTracks->mEndFrame));
    AnimTrack* tracks = anim->mTracks;
    f32 startFrame = (f32)(u32)randomFrame;
    if (tracks->mFrame != startFrame) {
        tracks->mFrame = startFrame;
        tracks->mIsFrameSet = true;
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xC;
    mStateMachine.initialize(this, 12);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyHinoxBase::enterFall, &EnemyHinoxBase::executeFall, NULL);
    mStateMachine.registerState(cState_RunSt, "cState_RunSt", &EnemyHinoxBase::enterRunSt, &EnemyHinoxBase::executeRunSt, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyHinoxBase::enterWalk, &EnemyHinoxBase::executeWalk, NULL);
    mStateMachine.registerState(cState_RunEd, "cState_RunEd", &EnemyHinoxBase::enterRunEd, &EnemyHinoxBase::executeRunEd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyHinoxBase::enterWait, &EnemyHinoxBase::executeWait, NULL);
    mStateMachine.registerState(cState_RotateWait, "cState_RotateWait", &EnemyHinoxBase::enterRotateWait, &EnemyHinoxBase::executeRotateWait, NULL);
    mStateMachine.registerState(cState_Throw, "cState_Throw", &EnemyHinoxBase::enterThrow, &EnemyHinoxBase::executeThrow, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHinoxBase::enterReaction, &EnemyHinoxBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHinoxBase::enterDie, &EnemyHinoxBase::executeDie, NULL);
    mStateMachine.registerState(cState_RunEd_PreRotate, "cState_RunEd_PreRotate", &EnemyHinoxBase::enterRunEdPreRotate, &EnemyHinoxBase::executeRunEdPreRotate, NULL);
    mStateMachine.registerState(cState_RotateForThrow, "cState_RotateForThrow", &EnemyHinoxBase::enterRotateForThrow, &EnemyHinoxBase::executeRotateForThrow, NULL);
    mStateMachine.registerState(cState_AngryThrow, "cState_AngryThrow", &EnemyHinoxBase::enterAngryThrow, &EnemyHinoxBase::executeAngryThrow, NULL);
    mBlockedDirections.initialize(1.7f, 0.04f);
    mDirectionSelector = new RandomSelector(4);
    mStateMachine.change(cState_Wait);
    mScale = 1.1f;
    ModelResource* modelResources = mProfile->mModelResources[1];
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyHinox) {
        bombModelIndex = modelResources->findModelIndex("BombIce");
    } else {
        bombModelIndex = modelResources->findModelIndex("BombEnemy");
    }
    EnemyJointModel* bombModel = new EnemyJointModel(this, sEnemyHinoxBombJointName, 1, bombModelIndex, NULL, 0, NULL, 0, 0xB);
    mBombModel = bombModel;
    if (bombModel) {
        s32 bombActorModel = field<s32>(bombModel, 0x18);
        if (bombActorModel != 0) {
            field<s32>(bombActorModel, 0x164) |= 0x40000000;
            field<f32>(bombActorModel, 0x74) = 0.01f;
            field<f32>(bombActorModel, 0x78) = 0.01f;
            field<f32>(bombActorModel, 0x7C) = 0.01f;
            mBombModel->mFollowsOwnerScale = false;
            mBombModel->mModel->setVisible(false);
            mBombModel->update(NULL, NULL, NULL);
            mBombJoint = mModel->findJoint(sEnemyHinoxBombJointName);
            mPushRate = 0.4f;
            setLaunchAnim(0xD, -1);
            mStunAnim = 0xE;
            mStunSwing = 0xFF;
            mFloatsWhileStunned = false;
            setFallAnim(0xD);
            return;
        }
    }
    mIsDead = true;
}

bool EnemyHinoxBase::isPlayerInFront()
{
    s32 difference2;
    sead::Vector3f toPlayer;
    sead::Vector3f difference;
    f32 x;
    s32 isInFront;
    difference.setSub(*Actor::getPlayerPosition(), mPosition);
    toPlayer = difference;
    s32 playerAngle = angleOf(toPlayer);
    f32 toPlayerX = toPlayer.x;
    f32 toPlayerZ = toPlayer.z;
    s32 v3 = playerAngle;
    if (toPlayerX * toPlayerX + toPlayerZ * toPlayerZ < 49.0f) {
        difference2 = v3 - mAngle;
        if ((u32)absAngle(&difference2) < 0x40000000) {
            isInFront = 1;
            return isInFront;
        }
    }
    isInFront = 0;
    return isInFront;
}
