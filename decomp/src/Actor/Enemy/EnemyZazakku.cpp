#include "Actor/Enemy/EnemyZazakkuParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorTableFind.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyParts.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyZazakku.hpp"
#include "Actor/Enemy/EnemyZazakkuJointCallback.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Camera/CameraLimitRail.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/SegmentDistance.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069B1DC;
extern s32 data_0069B1E0;
extern s32 data_0069B1E4;
extern s32 data_0069B1E8;

// One of the four directions at random, not one that it walked in shortly before; -1 if there is none.
s32 EnemyZazakku::chooseDirection()
{
    s32 freeNum = 0;
    s32 direction = -1;
    s32 index = freeNum;
    do {
        u16* timer = &mDirectionTimers[safeIndex(index, 4)];
        if (*timer == 0) {
            freeNum++;
            f32 rate = getRandom()->getF32();
            if (rate * 1.0f < 1.0f / (f32)freeNum) direction = (s8)index;
        }
        index++;
    } while (index < 4);
    return direction;
}

void EnemyZazakku::executeFindNpc()
{
    sead::Vector3f target;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 x = playerPosition->x;
    f32 y = playerPosition->y;
    target.z = playerPosition->z;
    target.x = x;
    target.y = y;
    mSpeed = 0.0f;
    walkToward(&target, 0x2222222, 0.0f);
    if (isAnimEnd()) mStateMachine.change(cState_ChaseNpc);
}

void EnemyZazakku::enterDie()
{
    die(-1);
}

void EnemyZazakku::executeCatchNpc()
{
    chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x4444444, 0.5f);
}

void EnemyZazakku::executeChaseNpc()
{
    sead::Vector3f away2;
    sead::Vector3f target;
    sead::Vector3f away;
    Segment3f path;
    f32 progress;
    sead::Vector3f npcOffset;
    f32* p;
    f32 speed;
    f32 x;
    f32 p3;
    Actor* actor = getTargetNpc();
    if (actor) {
        s32 avoidsPlayer = 0;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        target = actor->mPosition;
        npcOffset.setSub(target, mPosition);
        f32 npcOffsetX = npcOffset.x;
        f32 npcOffsetZ = npcOffset.z;
        path.mStart = mPosition;
        f32 npcDistanceSq = npcOffsetX * npcOffsetX + npcOffsetZ * npcOffsetZ;
        path.mEnd = target;
        f32 pathDistanceSq = calcSegmentDistanceSq(playerPosition, &path, &progress);
        s32 isNpcNear = 0;
        f32 playerAvoidDistance = mPlayerAvoidDistance;
        f32 avoidDistanceSq = playerAvoidDistance * playerAvoidDistance;
        if (avoidDistanceSq > npcDistanceSq) {
            playerAvoidDistance = __builtin_sqrtf(npcDistanceSq);
            avoidDistanceSq = npcDistanceSq;
            isNpcNear = 1;
        }
        if (pathDistanceSq < avoidDistanceSq) {
            f32 pathRate = progress;
            if (0.0f < pathRate && pathRate < 1.0f) {
                f32 x20 = path.mStart.x;
                away.x = x20 + (path.mEnd.x - x20) * pathRate;
                f32 y = path.mStart.y;
                away.y = y + (path.mEnd.y - y) * pathRate;
                f32 z2 = path.mStart.z;
                away.z = z2 + (path.mEnd.z - z2) * pathRate;
                away.setSub(away, *playerPosition);
                f32 x25 = away.x;
                f32 y2 = away.y;
                f32 z3 = away.z;
                f32 length = __builtin_sqrtf(x25 * x25 + y2 * y2 + z3 * z3);
                if (0.0f < length) {
                    f32 scale = playerAvoidDistance / length;
                    away.x = x25 * scale;
                    away.y = y2 * scale;
                    away.z = z3 * scale;
                }
                target.setAdd(away, *playerPosition);
                if (isNpcNear == 0) {
                    p = &mSpeed;
                    f32 p2 = *p;
                    avoidsPlayer = 1;
                    speed = p2 + (0.04f - p2) * 0.125f;
                    goto L69;
                }
            }
        }
        p = &mSpeed;
        p3 = *p;
        speed = p3 + (0.03f - p3) * 0.05f;
    L69:;
        *p = speed;
        walkToward(&target, 0x2222222, mSpeed);
        if (avoidsPlayer != 0) {
            away2.setSub(mPosition, *playerPosition);
            f32 x41 = away2.x;
            f32 z4 = away2.z;
            f32 playerDistance = __builtin_sqrtf(x41 * x41 + z4 * z4);
            if (mPlayerAvoidDistance > playerDistance) {
                away2.normalize();
                f32 playerAvoidDistance2 = mPlayerAvoidDistance;
                away2.setMul(away2, (playerAvoidDistance2 - playerDistance) / playerAvoidDistance2 * 0.1f);
                mVelocity.setAdd(mVelocity, away2);
            }
        }
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
        } else {
            f32 x54 = mPosition.x - target.x;
            f32 x55 = mPosition.z - target.z;
            if (x54 * x54 + x55 * x55 > 156.25f) goto LD8;
            mStateTimer.mDuration = 0xB4;
            mStateTimer.mRate = 0.0055555557f;
            mStateTimer.mTime = 0;
        }
        if (mMinNpcDistanceSq > npcDistanceSq || !mTouchesWall) {
            mNpcTimer = 0;
            mMinNpcDistanceSq = npcDistanceSq;
        } else {
            s32 npcTimer = mNpcTimer + 1;
            mNpcTimer = npcTimer;
            if ((u32)npcTimer > 0x96) {
                mStateMachine.change(cState_ChasePlayer);
                mNpcTimer = 0x258;
            }
        }
        avoidOthers();
        return;
    }
    if (canSee(Actor::getPlayerPosition(), 2.5f)) {
        mStateMachine.change(cState_ChasePlayer);
        return;
    }
LD8:;
    mStateMachine.change(cState_Wait);
}

void EnemyZazakku::enterHide()
{
    mEnemyFlags &= ~0xB7;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyZazakku::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mJointCallback.mSwingTimer.mDuration = 0x78;
    mJointCallback.mSwingTimer.mRate = 0.008333334f;
    mJointCallback.mSwingTimer.mTime = 0;
    mJointCallback.mMode = 1;
    s32 duration = (s32)sPadMgr->mRandom.getU32(0xF0) + 0x3C;
    mStateTimer.mDuration = duration;
    if (duration == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mStateTimer.mTime = 0;
    changeAnim(0, -1, 0);
}

void EnemyZazakku::enterWalk()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    s32 duration = (s32)sPadMgr->mRandom.getU32(0x78) + 0x78;
    mStateTimer.mDuration = duration;
    if (duration == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mStateTimer.mTime = 0;
    changeAnim(2, -1, 0);
    s32 i = 0;
    s32 v4 = i;
    mWalkStep = i;
    do {
        u16* p = &mDirectionTimers[i];
        i++;
        *p = v4;
    } while (i != 4);
    mIsBlocked = v4;
}

void EnemyZazakku::avoidOthers()
{
    sead::Vector3f away;
    f32 x;
    void** ptrs = mOtherIds.mPtrs;
    ActorMgr* sActorMgr2 = sActorMgr;
    void** end = &ptrs[mOtherIds.mPtrNum];
    if (ptrs != end) {
        ActorTable* actorTable = &sActorMgr2->mTable;
        do {
            sActorMgr2 = (ActorMgr*)*ptrs;
            s32 otherId = field<s32>(sActorMgr2, 0x0);
            if (otherId != 0) {
                sActorMgr2 = (ActorMgr*)actorTable->findById(otherId);
                if (sActorMgr2) {
                    away.setSub(mPosition, *(sead::Vector3f*)&sActorMgr2->unk38[1].mLinks[61]);
                    f32 x5 = away.x;
                    f32 z = away.z;
                    f32 distanceSq = x5 * x5 + z * z;
                    sActorMgr2 = (ActorMgr*)bits(distanceSq);
                    if (0x40C80000 > (s32)sActorMgr2) {
                        sActorMgr2 = (ActorMgr*)bits(distanceSq);
                        if ((s32)sActorMgr2 > 0x34000000) {
                            f32 y = away.y;
                            f32 length = __builtin_sqrtf(x5 * x5 + y * y + z * z);
                            if (length > 0.0f) {
                                f32 scale = (2.5f - __builtin_sqrtf(distanceSq)) * 0.4f * 0.1f / length;
                                away.x = x5 * scale;
                                away.y = y * scale;
                                away.z = z * scale;
                            }
                            sActorMgr2 = (ActorMgr*)&mVelocity;
                            ((sead::Vector3f*)sActorMgr2)->setAdd(*(sead::Vector3f*)sActorMgr2, away);
                        }
                    }
                }
            }
            ptrs = &ptrs[1];
        } while (ptrs != end);
    }
}

void EnemyZazakku::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u32)((u8)reaction - 0x15) > 7) return;
    playAnim(5, -1, 0);
}

void EnemyZazakku::walkToward(sead::Vector3f* target, s32 maxTurn, f32 speed)
{
    s32 turned;
    s32 angle = mAngle;
    f32 pushVelocity = mPushVelocity.x;
    f32 sidePush = pushVelocity;
    f32 zero_ = 0.0f;
    if (sidePush == zero_) pushVelocity = mPushVelocity.z;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    if (sidePush == zero_) {
        sidePush = pushVelocity;
        zero_ = 0.0f;
    }
    if (sidePush != zero_) speed *= 0.25f;
    walkTo(target, maxTurn, speed, 0.1f);
    if (mJointCallback.mAngle != 0) {
        turned = mAngle - angle;
        s32 turn = absAngle(&turned);
        if (turn < 0xB60B60) turn = 0xB60B60;
        chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, turn, 1.0f);
    }
}

void EnemyZazakku::onFocusEnd()
{
    mIsFocused = false;
}

void EnemyZazakku::onFocusStart()
{
    mIsFocused = true;
}

EnemyReactionKind EnemyZazakku::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    return reaction;
}

bool EnemyZazakku::onCollide(ContactInfo* contact)
{
    f32 x;
    s32 isKept = EnemyBase::onCollide(contact);
    if (isKept != 0 && (((lsl(1, contact->mAttribute & 0x1F) & 0x78) != 0 && 0x3F34FDF4 > bits(contact->mNormal.y)) || 0x3DCCCCCD > bits(contact->mNormal.y))) {
        mContactNormal = contact->mNormal;
        mTouchesWall = true;
        if (!mIsBlocked && (u8)mStateMachine.mState == cState_Walk) {
            s32 angle = mAngle;
            f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
            if (contact->mNormal.x * (*sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) + contact->mNormal.y * 0.0f + contact->mNormal.z * (sinCos[2] + sinCos[3] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f)) < 0.0f) mIsBlocked = true;
        }
    }
    return isKept;
}

void EnemyZazakku::calc()
{
    if (!mHasFoundOthers) {
        ActorMgr* sActorMgr2 = sActorMgr;
        ActorBase** actors = sActorMgr2->mTable.mActors;
        ActorBase** end = sActorMgr2->mTable.mEnd;
        while (actors != end) {
            ActorBase* actors2 = *actors;
            if (actors2) {
                s32 actorId = ((Actor*)actors2)->getActorId();
                if (actorId != cActorId_EnemyZazakku) {
                    s32 actorId2 = ((Actor*)actors2)->getActorId();
                    if (actorId2 != cActorId_EnemyZazakkuRed) goto L36;
                }
                if (actors2 != this) {
                    s32 id = actors2->mId;
                    if (mOtherIds.mPtrNumMax > mOtherIds.mPtrNum) {
                        void* freeIds = mFreeIds;
                        if (freeIds) {
                            mFreeIds = (void*)field<s32>(freeIds, 0x0);
                            field<s32>(freeIds, 0x0) = id;
                        }
                        s32 ptrNum = mOtherIds.mPtrNum;
                        if (ptrNum < mOtherIds.mPtrNumMax) {
                            mOtherIds.mPtrs[ptrNum] = freeIds;
                            mOtherIds.mPtrNum++;
                        }
                    }
                }
            }
        L36:;
            actors = &actors[1];
        }
        mHasFoundOthers = true;
    }
    if (!updateDamage()) return;
    s8 state = mStateMachine.mState;
    if (state != 7 && state != 8 && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
    mStateMachine.execute();
    if ((u8)mStateMachine.mState != cState_Reaction) {
        mJointCallback.update();
        u32 time = mBlockedTimer.mTime;
        if (mBlockedTimer.mDuration > time) mBlockedTimer.mTime = (s32)time + 1;
    }
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
    move();
    mTouchesWall = false;
    updateCollision();
    updateModel(NULL, 0);
}

void EnemyZazakku::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyZazakku::executeHide()
{
    if (!isFlagOn(0)) {
        mPosition = mStartPosition;
        return;
    }
    mStateMachine.change(cState_Appear);
}

void EnemyZazakku::executeWait()
{
    u32 time = mStateTimer.mTime;
    if (time >= mStateTimer.mDuration) {
        mTargetAngle = (u32)(mAngle + 0x20000000) >> 0x1E << 0x1E;
        mStateMachine.change(cState_Walk);
        return;
    }
    mStateTimer.mTime = (s32)time + 1;
    if (!canSee(Actor::getPlayerPosition(), 0.0f)) {
        Actor* targetNpc = getTargetNpc();
        if (targetNpc && canSee(&targetNpc->mPosition, 0.0f)) mStateMachine.change(cState_FindNpc);
    } else {
        mStateMachine.change(cState_FindPlayer);
    }
}

void EnemyZazakku::executeWalk()
{
    sead::Vector3f target;
    f32 x;
    s32 walkStep = mWalkStep;
    if (walkStep == 0) {
        bool isDone = chaseRate(&mAngle, mTargetAngle, 0xB60B60, 0x4444444, 0.5f);
        if (isDone) mWalkStep++;
    } else if (walkStep == 1) {
        mSpeed = 0.02f;
        s32 angle = mAngle;
        f32* sinCos = &sSinCosTable[((u32)angle >> 0x18) * 4];
        f32 p2 = sinCos[3];
        f32 p3 = sinCos[2];
        target.x = *sinCos + sinCos[1] * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f);
        target.y = 0.0f;
        target.z = p3 + p2 * ((f32)(u32)(angle & 0xFFFFFF) * 5.9604645e-8f);
        target.setAdd(target, mPosition);
        walkToward(&target, 0x38E38E3, mSpeed);
        s32 direction = (u32)(mAngle + 0x20000000) >> 0x1E;
        mDirectionTimers[safeIndex(direction, 4)] = 0x78;
        s32 i = 0;
        do {
            u16* timer = &mDirectionTimers[i];
            i++;
            s32 p42 = (s16)*timer;
            if (p42 > 0) *timer = p42 - 1;
        } while (i != 4);
        if (mIsBlocked && mBlockedTimer.mTime >= mBlockedTimer.mDuration) {
            mIsBlocked = false;
            mBlockedTimer.mDuration = 0x3C;
            mBlockedTimer.mRate = 0.016666668f;
            mBlockedTimer.mTime = 0;
            mTargetAngle = chooseDirection() << 0x1E;
            enterWalk();
            return;
        }
        u32 time = mStateTimer.mTime;
        if (time < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time + 1;
        } else {
            u32 chance = sPadMgr->mRandom.getU32(0x64);
            if ((s32)chance >= 0x3C) {
                mStateMachine.change(cState_Wait);
            } else {
                s32 duration = (s32)sPadMgr->mRandom.getU32(0x78) + 0x78;
                mStateTimer.mDuration = duration;
                if (duration == 0) {
                    mStateTimer.mRate = 0.0f;
                } else {
                    mStateTimer.mRate = 1.0f / (f32)(u32)duration;
                }
                mStateTimer.mTime = 0;
                mTargetAngle = chooseDirection() << 0x1E;
                mStateMachine.change(cState_Walk);
            }
        }
    }
    bool seesPlayer = canSee(Actor::getPlayerPosition(), 0.0f);
    if (seesPlayer) {
        mStateMachine.change(cState_FindPlayer);
        return;
    }
    Actor* targetNpc = getTargetNpc();
    if (targetNpc && canSee(&targetNpc->mPosition, 0.0f)) mStateMachine.change(cState_FindNpc);
}

EnemyZazakku::EnemyZazakku(ActorParam* param)
    : EnemyBase(param, &sEnemyZazakkuParam)
{
    mStateMachine.mOwner = NULL;
    EnemyParts* model = &mParts;
    u8 modelNum = model->mModelNum;
    if (modelNum != 0) model = (EnemyParts*)model->mModels[0].mModel;
    mJointCallback.mOwner = this;
    if (modelNum == 0) model = NULL;
    mJointCallback.mModel = (ActorModel*)model;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mAngle = 0;
    mJointCallback.mTargetAngle = 0;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mSwingTimer.mTime = 0;
    mJointCallback.mSwingTimer.mDuration = 0;
    mJointCallback.mSwingTimer.mRate = 1.0f;
    mJointCallback.mTargetId = 0;
    mJointCallback.mMode = 0;
    s32 v2 = data_0069B1DC;
    s32 v3 = data_0069B1E0;
    mAttackDelegate.mOwner = this;
    mAttackDelegate.mFunction[0] = v2;
    mAttackDelegate.mFunction[1] = v3;
    s32 v5 = data_0069B1E4;
    s32 v4 = data_0069B1E8;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v5;
    mCollideDelegate.mFunction[1] = v4;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
    mWalkStep = 0;
    mCatchJoint = -1;
    mNpcTimer = 0;
    mSpeed = 0.0f;
    mMinNpcDistanceSq = 3.40282347e38f;
    mPlayerAvoidDistance = 3.5f;
    mTargetAngle = 0;
    mBlockedTimer.mTime = 0;
    mBlockedTimer.mDuration = 0;
    mBlockedTimer.mRate = 1.0f;
    mContactNormal = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mAppearPosition.z = sead::Vector3f::zero.z;
    mAppearPosition.x = x;
    mAppearPosition.y = y;
    mIsBlocked = false;
    mHasFoundOthers = false;
    mIsFocused = false;
    mTouchesWall = false;
    mTargetNpcId = 0;
    mOtherIds.mPtrNum = 0;
    mOtherIds.mPtrNumMax = 0;
    mOtherIds.mPtrs = NULL;
    mFreeIds = NULL;
    mIdWork = NULL;
    if (mIdBuffer) {
        s32 v6 = 0;
        s32 i = 0xF;
        mFreeIds = (void*)mIdBuffer;
        do {
            i--;
            mIdBuffer[v6] = (s32)&mIdBuffer[v6 + 1];
            v6++;
        } while (i != 0);
        mIdBuffer[15] = 0;
        mIdWork = (void*)mIdBuffer;
        mOtherIds.setBuffer(16, (void*)mOtherIdBuffer);
    }
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    setAttackDelegate((ContactDelegate*)&mAttackDelegate);
    createAnim(0xC);
    for (s32 j = 0; j < 0xC; j++) {
        addAnim(j, sEnemyZazakkuAnimNames[j]);
    }
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyZazakkuMaterialAnimNames[0]);
    startMaterialAnim();
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyZazakku) {
        setMaterialAnimSpeed(1.0f);
    } else {
        setMaterialAnimSpeed(0.0f);
    }
    s32 headJoint = mModel->findJoint("head0");
    if (headJoint != 0xFFFF) {
        mJointCallback.mHeadJoint = headJoint;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 chestJoint = mModel->findJoint("chest");
    if (chestJoint != 0xFFFF) {
        mJointCallback.mChestJoint = chestJoint;
        H3dBoneTransform* h3dBoneTransform2 = &mModel->mSkeletonState->mTransforms[chestJoint];
        h3dBoneTransform2->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
    s32 catchJoint = mModel->findJoint("loc_catch");
    if (catchJoint != 0xFFFF) mCatchJoint = catchJoint;
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xB;
    mStateMachine.initialize(this, 11);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyZazakku::enterWait, &EnemyZazakku::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyZazakku::enterWalk, &EnemyZazakku::executeWalk, NULL);
    mStateMachine.registerState(cState_FindPlayer, "cState_FindPlayer", &EnemyZazakku::enterFindPlayer, &EnemyZazakku::executeFindPlayer, NULL);
    mStateMachine.registerState(cState_ChasePlayer, "cState_ChasePlayer", &EnemyZazakku::enterChasePlayer, &EnemyZazakku::executeChasePlayer, NULL);
    mStateMachine.registerState(cState_FindNpc, "cState_FindNpc", &EnemyZazakku::enterFindNpc, &EnemyZazakku::executeFindNpc, NULL);
    mStateMachine.registerState(cState_ChaseNpc, "cState_ChaseNpc", &EnemyZazakku::enterChaseNpc, &EnemyZazakku::executeChaseNpc, NULL);
    mStateMachine.registerState(cState_CatchNpc, "cState_CatchNpc", &EnemyZazakku::enterCatchNpc, &EnemyZazakku::executeCatchNpc, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyZazakku::enterReaction, &EnemyZazakku::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyZazakku::enterDie, &EnemyZazakku::executeDie, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyZazakku::enterHide, &EnemyZazakku::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyZazakku::enterAppear, &EnemyZazakku::executeAppear, NULL);
    if (mFlagNums[0] == 0) {
        mEnemyFlags |= (s32)0x80000000;
        mStateMachine.change(cState_Wait);
    } else {
        if (isFlagOn(0)) {
            mIsDead = true;
            return;
        }
        mStateMachine.change(cState_Hide);
    }
    mEnemyFlags |= 0x8000;
    setExtraSphere(&sEnemyZazakkuExtraOffset, 0, 0.5f);
    setLaunchAnim(5, -1);
    mStunAnim = 6;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(7, -1, 0x7FFF);
    setDieKnockBack(8, 9, -1, 0.3f, 0.05f, 0xC, false, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    mMinHeightDiff = -1.0f;
    mMaxHeightDiff = 2.4f;
}

EnemyZazakku::~EnemyZazakku()
{

}

void EnemyZazakkuJointCallback::update()
{
    sead::Vector3f target;
    PlayerMgr* sPlayerMgr2;
    f32 x;
    f32 y;
    s32 mode = mMode;
    if (mode == 0) {
        mTargetAngle = mode;
    } else if (mode == 1) {
        u32 time = mSwingTimer.mTime;
        u32 duration = mSwingTimer.mDuration;
        if (time < duration) mSwingTimer.mTime = (s32)time + 1;
        u32 time2 = mSwingTimer.mTime;
        f32* sinCos = &sSinCosTable[(time2 * 0x2222222 >> 0x18) * 4];
        mTargetAngle = toInt((*sinCos + sinCos[1] * ((f32)(u32)(time2 * 0x2222222 & 0xFFFFFF) * 5.9604645e-8f)) * (f32)sEnemyZazakkuHeadAngleMax);
        if (time2 >= duration) mMode = 0;
    } else if (mode == 2) {
        s32 targetId = mTargetId;
        if (targetId != 0) {
            Actor* actor = sActorMgr->mTable.findById(targetId);
            if (actor) {
                target = actor->mPosition;
                goto L4B;
            }
        }
        sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2) {
            EnemyZazakku* owner = mOwner;
            x = owner->mPosition.x;
            y = owner->mPosition.y;
            target.z = owner->mPosition.z;
            target.x = x;
            target.y = y;
        } else {
            sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
            f32 x2 = playerPosition->x;
            f32 y2 = playerPosition->y;
            target.z = playerPosition->z;
            target.x = x2;
            target.y = y2;
        }
    L4B:;
        target.setSub(target, mOwner->mPosition);
        s32 angle = angleOf(target);
        mTargetAngle = angle - mOwner->mAngle;
        s32 sEnemyZazakkuHeadAngleMax2 = sEnemyZazakkuHeadAngleMax;
        clampAngle(&mTargetAngle, -sEnemyZazakkuHeadAngleMax2, sEnemyZazakkuHeadAngleMax2);
    }
    approach(&mAngle, mTargetAngle, 0.25f);
}

bool EnemyZazakku::canSee(sead::Vector3f* position, f32 extraRange)
{
    sead::Vector3f direction;
    sead::Vector3f offset;
    f32 x;
    s32 isSeen;
    offset.setSub(*position, mPosition);
    direction = offset;
    direction.normalize();
    s32 headAngle = mAngle + mJointCallback.mAngle;
    f32* sinCos = &sSinCosTable[((u32)headAngle >> 0x18) * 4];
    f32 headX = *sinCos + sinCos[1] * ((f32)(u32)(headAngle & 0xFFFFFF) * 5.9604645e-8f);
    f32 headZ = sinCos[2] + sinCos[3] * ((f32)(u32)(headAngle & 0xFFFFFF) * 5.9604645e-8f);
    if (isInHeight(position->y, 0.0f)) {
        f32 z = offset.z;
        f32 range = extraRange + 10.0f;
        f32 x16 = offset.x;
        if (range * range > x16 * x16 + z * z) {
            s32 sEnemyZazakkuSightAngle2 = sEnemyZazakkuSightAngle;
            f32* sightSinCos = &sSinCosTable[((u32)sEnemyZazakkuSightAngle2 >> 0x18) * 4];
            if (headX * direction.x + 0.0f * direction.y + headZ * direction.z > sightSinCos[2] + sightSinCos[3] * ((f32)(u32)(sEnemyZazakkuSightAngle2 & 0xFFFFFF) * 5.9604645e-8f)) {
                isSeen = 1;
                return isSeen;
            }
        }
    }
    isSeen = 0;
    return isSeen;
}

Actor* EnemyZazakku::getTargetNpc()
{
    Actor* result;
    s32 targetNpcId = mTargetNpcId;
    if (targetNpcId != 0) {
        Actor* actor = sActorMgr->mTable.findById(targetNpcId);
        Actor* actor2 = sead::DynamicCast<Actor>(actor);
        if (actor2) {
            result = actor2;
            return result;
        }
    }
    result = NULL;
    return result;
}
