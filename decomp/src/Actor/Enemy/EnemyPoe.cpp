#include "Actor/Enemy/EnemyPoe.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPoeStates.hpp"
#include "Actor/Enemy/EnemyPoeType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Event/ActorEventTypes.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "Types.hpp"

extern s32 data_006987C4;
extern s32 data_006987C8;
extern u8 data_006987D4[];
extern f32 sEnemyPoeTargetOffsets0[16];
extern f32 sEnemyPoeTargetOffsets1[16];
extern f32 sEnemyPoeTargetOffsets2[16];

void EnemyPoe::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(3, -1, 0);
}

EnemyReactionKind EnemyPoe::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_AttackBack) {
        s32 actorId = getActorId();
        if (actorId == cActorId_EnemyGraveyardPoe && isTouchingPlayer()) {
            sSoundMgr->stopSound(sead::SafeString("SE_Poe_LAUGH_FLY"), 0);
            playSE(sead::SafeString("SE_Poe_LAUGH_ATTACK"), NULL);
        }
    }
    return reaction;
}

void EnemyPoe::calc()
{
    s32 eyeAngle;
    f32 x;
    f32 z;
    s32 moveAngle;
    s32 angleToPlayer;
    s32 sEnemyPoeEyeAngleMax2;
    f32 y;
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 0xB && state != 0xC) {
            if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
            s8 state2 = mStateMachine.mState;
            if (state2 != 0xB && state2 != 0xC && state2 != 1) {
                s32 newFloatAngle = mFloatAngle + 0x2D82D80;
                mFloatAngle = newFloatAngle;
                f32* p = &sSinCosTable[((u32)newFloatAngle >> 0x18) * 4 + 2];
                mModelOffset.y = 1.5f + (*p + p[1] * ((f32)(u32)(newFloatAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.4f;
            }
        }
        mStateMachine.execute();
        y = mPrevPosition.y;
        mVelocity.y = 0.0f;
        mPosition.y = y;
        move();
        updateCollision();
        s32 actorId = getActorId();
        if (actorId != cActorId_EnemyForestPoe) {
            s8 state3 = mStateMachine.mState;
            if (state3 != 0xB && state3 != 0xC) {
                f32 velocityX = mVelocity.x;
                if (!(velocityX > 0.0f)) {
                    if (velocityX < 0.0f) chase(&mAngle, -sEnemyPoeSideAngle, sEnemyPoeTurnSpeed);
                } else {
                    chase(&mAngle, sEnemyPoeSideAngle, sEnemyPoeTurnSpeed);
                }
            }
        } else {
            f32 velocityX2 = mVelocity.x;
            if (velocityX2 != 0.0f || mVelocity.y != 0.0f || mVelocity.z != 0.0f) {
                z = mVelocity.z;
                if (z == 0.0f && velocityX2 == 0.0f) {
                    moveAngle = 0;
                } else if (!(z >= 0.0f)) {
                    if (!(velocityX2 >= 0.0f)) {
                        if (!(z <= velocityX2)) {
                            moveAngle = (s32)(s32)0xC0000000 - atanTable(z / velocityX2);
                        } else {
                            moveAngle = atanTable(velocityX2 / z) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-z >= velocityX2)) {
                        moveAngle = atanTable(-z / velocityX2) + 0x40000000;
                    } else {
                        moveAngle = (s32)(s32)0x80000000 - atanTable(velocityX2 / -z);
                    }
                } else if (!(velocityX2 >= 0.0f)) {
                    if (!(z >= -velocityX2)) {
                        moveAngle = atanTable(z / -velocityX2) + (s32)(s32)0xC0000000;
                    } else {
                        moveAngle = -atanTable(-velocityX2 / z);
                    }
                } else if (!(z >= velocityX2)) {
                    moveAngle = 0x40000000 - atanTable(z / velocityX2);
                } else {
                    moveAngle = atanTable(velocityX2 / z);
                }
                chase(&mAngle, moveAngle, sEnemyPoeTurnSpeed);
            }
        }
        updateModel(NULL, 0);
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyGhini) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_EnemyLightGhini) goto LF5;
        }
        angleToPlayer = getAngleToPlayer();
        eyeAngle = angleToPlayer;
        eyeAngle = angleToPlayer - mAngle;
        if ((u32)absAngle(&eyeAngle) >= 0x40000000) eyeAngle = (s32)(s32)0x80000000 - eyeAngle;
        sEnemyPoeEyeAngleMax2 = sEnemyPoeEyeAngleMax;
        clampAngle(&eyeAngle, -sEnemyPoeEyeAngleMax2, sEnemyPoeEyeAngleMax2);
        chase(&mEyeAngle, eyeAngle, sEnemyPoeEyeTurnSpeed);
        mJointCallback.mAngle = mEyeAngle;
    LF5:;
        mShadowScale = mAlpha;
    }
}

void EnemyPoe::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyPoe::executeHide()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Appear);
}

EnemyPoe::EnemyPoe(ActorParam* param)
    : EnemyPoeType(param, &sEnemyPoeParam)
{
    s32 spawnParam2[177];
    f32 x;
    f32* offsets;
    s32 eyeJoint;
    f32 y;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mEyeJoint = -1;
    mJointCallback.mAngle = 0;
    mFloatAngle = 0;
    mTargetAngle = 0;
    mCurveRate = 0.0f;
    mMoveTimer.mDuration = (u32)-1 >> 16;
    mMoveTimer.mRate = 0.000015259022f;
    mMoveTimer.mTime = 0;
    mShuffleCounter.mDuration = (u32)-1 >> 16;
    mShuffleCounter.mRate = 0.000015259022f;
    mShuffleCounter.mTime = 0;
    mTurnTimer.mDuration = (u32)-1 >> 16;
    mTurnTimer.mRate = 0.000015259022f;
    mTurnTimer.mTime = 0;
    mAppearTimer.mDuration = (u32)-1 >> 16;
    mAppearTimer.mRate = 0.000015259022f;
    mRoundSpeed = 0;
    mAppearTimer.mTime = 0;
    mRoundAngle = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mMemberIds, (void*)&constructActorHandle, 4, 8);
    mShuffleFrames = 0x2D;
    mShuffleLevel = 0;
    mEventDelegate.mOwner = NULL;
    copy<2>((void*)mEventDelegate.mFunction, (void*)data_006987D4);
    mAlpha = 1.0f;
    mEyeAngle = 0;
    s32 flagNums = param->mFlagNums[0];
    s16 arrangement = mArgs[2];
    if (flagNums != 0) flagNums = 1;
    mWaitsHidden = flagNums;
    if (arrangement == 0) {
        mTargetOffsets = &sEnemyPoeTargetOffsets0[0];
        if (sEventMgr->isFlagOn(0x17E)) {
            mShuffleLevel = 2;
        } else if (sEventMgr->isFlagOn(0x17D)) {
            mShuffleLevel = 1;
        }
    } else {
        if (arrangement == 1) {
            if (sEventMgr->isFlagOn(0x181)) {
                mShuffleLevel = 2;
            } else if (sEventMgr->isFlagOn(0x180)) {
                mShuffleLevel = 1;
            }
            offsets = &sEnemyPoeTargetOffsets1[0];
        } else {
            if (arrangement != 2) goto L7C;
            if (sEventMgr->isFlagOn(0x184)) {
                mShuffleLevel = 2;
            } else if (sEventMgr->isFlagOn(0x183)) {
                mShuffleLevel = 1;
            }
            offsets = &sEnemyPoeTargetOffsets2[0];
        }
        mTargetOffsets = offsets;
    }
L7C:;
    s32 actorId = getActorId();
    if (actorId != cActorId_EnemyGhini) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_EnemyLightGhini) goto L9F;
    }
    eyeJoint = mModel->findJoint("eye_1");
    if (eyeJoint != (s32)((u32)-1 >> 16)) {
        mJointCallback.mEyeJoint = eyeJoint;
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[eyeJoint];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mJointCallback;
    }
L9F:;
    s32 actorId3 = getActorId();
    if (actorId3 == cActorId_EnemyGhini) {
        ActorModel* model = mModel;
        model->setPriority(0xD2);
    }
    mFloatAngle = 0;
    s32 actorId4 = getActorId();
    if (actorId4 == cActorId_EnemyForestPoe) {
        mTargetAngle = 0;
        mAngle = 0;
    } else {
        s32 sEnemyPoeSideAngle2 = sEnemyPoeSideAngle;
        mAngle = sEnemyPoeSideAngle2;
        mTargetAngle = (u32)(sEnemyPoeSideAngle2 + 0x20000000) >> 0x1E << 0x1E;
    }
    mShuffleCounter.mDuration = 3;
    mShuffleCounter.mRate = 0.33333334f;
    mShuffleCounter.mTime = 0;
    mCurveStart = mPosition;
    mCurveEnd = mPosition;
    mCurveControl = mPosition;
    mVelocity.y = 0.0f;
    createAnim(5);
    for (s32 i = 0; i < 5; i++) {
        addAnim(i, sEnemyPoeAnimNames[i]);
    }
    startAnim();
    mModelOffset.y = 1.5f;
    f32 x25 = mAttackOffset.x;
    y = mAttackOffset.y;
    mAttackOffset.z = -0.5f;
    mAttackOffset.x = x25;
    mAttackOffset.y = y;
    updateModel(NULL, 0);
    mEnemyFlags = (mEnemyFlags | 0x8000) & ~0xB4;
    mParts.enableAttacks(0);
    setMoveKind(1);
    s32 j = 0;
    s32 k = 8;
    do {
        k--;
        mSlots[j] = j;
        j++;
    } while (k != 0);
    mShuffleSeed = param->mArgs[1];
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyPoe::enterHide, &EnemyPoe::executeHide, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &EnemyPoe::enterAppear, &EnemyPoe::executeAppear, NULL);
    mStateMachine.registerState(cState_MoveWait, "cState_MoveWait", &EnemyPoe::enterMoveWait, &EnemyPoe::executeMoveWait, NULL);
    mStateMachine.registerState(cState_RandomMove, "cState_RandomMove", &EnemyPoe::enterRandomMove, &EnemyPoe::executeRandomMove, NULL);
    mStateMachine.registerState(cState_EventWait, "cState_EventWait", &EnemyPoe::enterEventWait, &EnemyPoe::executeEventWait, NULL);
    mStateMachine.registerState(cState_ShuffleTurn0, "cState_ShuffleTurn0", &EnemyPoe::enterShuffleTurn0, &EnemyPoe::executeShuffleTurn0, NULL);
    mStateMachine.registerState(cState_ShuffleMove, "cState_ShuffleMove", &EnemyPoe::enterShuffleMove, &EnemyPoe::executeShuffleMove, NULL);
    mStateMachine.registerState(cState_ShuffleTurn1, "cState_ShuffleTurn1", &EnemyPoe::enterShuffleTurn1, &EnemyPoe::executeShuffleTurn1, NULL);
    mStateMachine.registerState(cState_RoundMove, "cState_RoundMove", &EnemyPoe::enterRoundMove, &EnemyPoe::executeRoundMove, NULL);
    mStateMachine.registerState(cState_TargetMove, "cState_TargetMove", &EnemyPoe::enterTargetMove, &EnemyPoe::executeTargetMove, NULL);
    mStateMachine.registerState(cState_TargetWait, "cState_TargetWait", &EnemyPoe::enterTargetWait, &EnemyPoe::executeTargetWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyPoe::enterReaction, &EnemyPoe::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyPoe::enterDie, &EnemyPoe::executeDie, NULL);
    s32 actorId5 = getActorId();
    if (actorId5 != cActorId_EnemyForestPoe) {
        if (mWaitsHidden && !isFlagOn(0)) {
            mStateMachine.change(cState_Hide);
        } else {
            mStateMachine.change(cState_MoveWait);
        }
    } else {
        mStateMachine.change(cState_EventWait);
    }
    mStunAnim = 2;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setDieTurn(-1, (u32)-1 >> 0x11, false);
    setDieKnockBack(4, -1, -1, 0.3f, 0.0f, 0xC, false, (u32)-1 >> 0x11);
    mShadowScale = mAlpha;
    s32 actorId6 = getActorId();
    if (actorId6 == cActorId_EnemyForestPoe) {
        s16 links = param->mLinks[0];
        if (links > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
            if (actorBase) {
                ((ActorEvent*)((u8*)actorBase + 0x7E0))->addActiveActor(mId);
                if ((u16)param->mArgs[3] == 0) {
                    s32 v33 = data_006987C4;
                    s32 v34 = data_006987C8;
                    mEventDelegate.mOwner = this;
                    mEventDelegate.mFunction[0] = v33;
                    mEventDelegate.mFunction[1] = v34;
                    field<s32>(actorBase, 0xA98) = (s32)&mEventDelegate;
                }
            }
        }
    }
    updateModel(NULL, 0);
    s32 actorId7 = getActorId();
    if (actorId7 == cActorId_EnemyForestPoe) {
        if ((u16)param->mArgs[3] == 0) {
            for (s32 m = 1; m < 8; m++) {
                ((ActorParam*)spawnParam2)->mAngleY = 0;
                ((ActorParam*)spawnParam2)->mAngleZ = 0;
                ((ActorParam*)spawnParam2)->mAngleX = 0;
                ((ActorParam*)spawnParam2)->mPlacementType = 0;
                ((ActorParam*)spawnParam2)->mParentId = 0;
                field<s32>(((ActorParam*)spawnParam2), 0x2C0) = 0;
                memcpy(((ActorParam*)spawnParam2), param, 0x2C4);
                ((ActorParam*)spawnParam2)->mProfile = ActorProfile::get(cActorId_EnemyForestPoe);
                s32 shuffleSeed = mShuffleSeed;
                ((ActorParam*)spawnParam2)->mArgs[3] = m;
                ((ActorParam*)spawnParam2)->mPlacementId = -1;
                ((ActorParam*)spawnParam2)->mArgs[1] = shuffleSeed;
                ((ActorParam*)spawnParam2)->mParentId = mId;
                sActorMgr->requestSpawn(((ActorParam*)spawnParam2));
            }
        } else {
            Actor* actor = sActorMgr->mTable.findById(param->mParentId);
            if (actor) {
                s16 args2 = param->mArgs[3];
                s32 id = mId;
                field<s32>(sead::DynamicCast<EnemyPoeType>(actor), args2 * 4 + 0x97C) = id;
            }
        }
    }
}

void EnemyPoe::init()
{
    EnemyBase::init();
}
