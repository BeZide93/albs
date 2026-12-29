#include "Actor/Enemy/EnemyStalfos.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069A944[];

void EnemyStalfos::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)mStateMachine.mState == cState_EventWait) {
        playAnim(9, 0, 0);
        setAnimFrame(1.0f);
        setAnimSpeed(0.0f);
        return;
    }
    if (reaction != cRT_IceKnockBack) {
        if (reaction == cRT_HammerBreak) {
            playAnim(0xA, -1, 0);
            mShadowTimer = 0xA;
        } else if ((u32)(reaction - 5) > 4 && damage->mDamage != 0) {
            playAnim(5, -1, 0);
        }
    }
}

void EnemyStalfos::onFocusEnd()
{
    mIsFocused = false;
}

void EnemyStalfos::onFocusStart()
{
    mIsFocused = true;
}

EnemyReactionKind EnemyStalfos::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    return (EnemyReactionKind)((u8)mStateMachine.mState == cState_EventWait ? 0xE : (mLife <= 0 && (u8)damage->mKind == 0xF ? 32 : reaction));
}

void EnemyStalfos::calc()
{
    s32 query[15];
    s32 emptyQuery[12];
    f32 x;
    bool v = updateDamage();
    if (v) {
        s32 shadowTimer = mShadowTimer;
        if (shadowTimer > 0) mShadowTimer = shadowTimer - 1;
        if (mShadowTimer == 0) mShadow->setVisible(false);
        s8 state = mStateMachine.mState;
        if (state != 9 && state != 0xA && state != 0xB && checkReaction(0, NULL)) {
            if ((u8)mStateMachine.mState == cState_EventWait) {
                mStateMachine.change(cState_WakeUp);
            } else {
                mStateMachine.change(cState_Reaction);
            }
        }
        mStateMachine.execute();
        if ((u8)mStateMachine.mState != cState_Escape) stopFall(&mVelocity.y);
        bool v15 = isOnGround();
        if (!v15) {
            s8 state2 = mStateMachine.mState;
            if (state2 != 9 && state2 != 4 && state2 != 5) {
                s32 fallFrames = (u16)(mFallFrames + 1);
                mFallFrames = fallFrames;
                if ((u32)fallFrames <= 0xA) goto L68;
                mStateMachine.change(cState_Fall);
                mFallFrames = 0;
                goto L68;
            }
        }
        mFallFrames = 0;
    L68:;
        move();
        s8 state3 = mStateMachine.mState;
        if (state3 == 2 || state3 == 3) {
            f32 deltaX = mPrevPosition.x - mPosition.x;
            f32 deltaZ = mPrevPosition.z - mPosition.z;
            mAnim->mTracks->mSpeed = (state3 == 3 ? 22.0f : 55.0f) * __builtin_sqrtf(deltaX * deltaX + deltaZ * deltaZ);
        }
        setExtraSphere(&sEnemyStalfosExtraSphereOffset, 0, 0.6f);
        mSweepStart.x = mPrevPosition.x;
        mSweepStart.z = mPrevPosition.z;
        mSweepEnd.x = mPosition.x;
        mSweepEnd.z = mPosition.z;
        f32 jumpGroundHeight = mJumpGroundHeight;
        mSweepStart.y = jumpGroundHeight;
        mSweepEnd.y = jumpGroundHeight;
        if (mPosition.y > jumpGroundHeight) {
            s8 state4 = mStateMachine.mState;
            if (state4 == 5 || state4 == 4) {
                field<s32>(emptyQuery, 0x0) = 0;
                field<s32>(emptyQuery, 0x4) = 0;
                field<s32>(emptyQuery, 0x8) = 0;
                field<s32>(emptyQuery, 0x14) = 0xFF;
                field<s16>(emptyQuery, 0x10) = -1;
                field<s32>(emptyQuery, 0xC) = 0;
                field<s32>(emptyQuery, 0x18) = 0;
                field<s32>(emptyQuery, 0x1C) = 0;
                field<s32>(emptyQuery, 0x20) = 0;
                field<f32>(emptyQuery, 0x24) = 0.0f;
                field<u8>(emptyQuery, 0x28) = 0;
                field<u8>(emptyQuery, 0x29) = 1;
                memcpy(query, emptyQuery, 0x2A);
                field<f32>(query, 0x2C) = 0.6f;
                field<f32>(query, 0x30) = 0.0f;
                field<f32>(query, 0x34) = 0.6f;
                field<f32>(query, 0x38) = 0.0f;
                field<s32>(query, 0x1C) = (s32)&mSweepEnd;
                field<s32>(query, 0x20) = (s32)&mSweepStart;
                field<s32>(query, 0x0) = (s32)&mSweepEnd;
                field<s32>(query, 0xC) = mId;
                field<s32>(query, 0x14) = 0xDBF;
                field<u8>(query, 0x28) = 0;
                sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
                mPosition.x = mSweepEnd.x;
                mPosition.z = mSweepEnd.z;
            }
        }
        updateCollision();
        updateModel(NULL, 0);
        u16 escapeWaitFrames = mEscapeWaitFrames;
        if (escapeWaitFrames < 0x14) mEscapeWaitFrames = escapeWaitFrames + 1;
    }
}

void EnemyStalfos::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyStalfos::executeRun()
{
    sead::Vector3f vector2;
    s32 b38;
    sead::Vector3f vector;
    s32 difference;
    f32 x;
    f32 speed = mSpeed;
    mSpeed = speed + (0.045f - speed) * 0.1f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    s32 angle = mAngle;
    walkTo(playerPosition, sEnemyStalfosWalkTurnSpeed, mSpeed, 0.1f);
    if (mJointCallback.mAngle != 0) {
        b38 = mAngle - angle;
        s32 turn = absAngle(&b38);
        if (turn < 0xB60B60) turn = 0xB60B60;
        chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, turn, 1.0f);
    }
    applyGravity(&mVelocity.y, true, getGravity());
    if (mEscapeWaitFrames >= 0x14) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2->isCutting() && !sPlayerMgr2->isPlayerScaled()) {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 heightDiff = playerPosition2->y - mPosition.y;
            if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
            if (heightDiff < 2.0f) {
                sead::Vector3f* playerPosition3 = sPlayerMgr2->mPlayerPosition;
                f32 deltaX = playerPosition3->x - mPosition.x;
                f32 deltaZ = playerPosition3->z - mPosition.z;
                if (deltaX * deltaX + deltaZ * deltaZ < 12.25f) {
                    mStateMachine.change(cState_Escape);
                    return;
                }
            }
        }
    }
    if ((s32)mStateMachine.mTimer > 0x1E) {
        sead::Vector3f* playerPosition4 = Actor::getPlayerPosition();
        f32 rangeHeight = playerPosition4->y - mPosition.y;
        if (rangeHeight < -2.4f) {
            rangeHeight = -2.4f;
        } else if (rangeHeight > 2.4f) {
            rangeHeight = 2.4f;
        }
        if (isPlayerInRange(4.5f, rangeHeight)) {
            vector.setSub(*Actor::getPlayerPosition(), mPosition);
            vector2 = vector;
            s32 playerAngle = angleOf(vector2);
            difference = playerAngle - mAngle;
            s32 absDifference = absAngle(&difference);
            if ((u32)sEnemyStalfosSightAngle > (u32)absDifference) return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void EnemyStalfos::executeFall()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (isOnGround()) mStateMachine.change(cState_EscapeLand);
}

void EnemyStalfos::executeWait()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    s32 difference;
    s32 newStep;
    s32* timer = &mJointCallback.mHeadJoint;
    if (field<u8>(timer, 0x10) == 0) {
        if (field<u16>(timer, 0x18) >= 0x14) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2->isCutting() && !sPlayerMgr2->isPlayerScaled()) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                f32 heightDiff = playerPosition->y - mPosition.y;
                if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
                if (heightDiff < 2.0f) {
                    sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
                    f32 deltaX = playerPosition2->x - mPosition.x;
                    f32 deltaZ = playerPosition2->z - mPosition.z;
                    if (deltaX * deltaX + deltaZ * deltaZ < 12.25f) {
                        mStateMachine.change(cState_Escape);
                        return;
                    }
                }
            }
        }
        sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
        f32 rangeHeight = playerPosition3->y - mPosition.y;
        if (rangeHeight < -2.4f) {
            rangeHeight = -2.4f;
        } else if (rangeHeight > 2.4f) {
            rangeHeight = 2.4f;
        }
        if (isPlayerInRange(4.5f, rangeHeight)) {
            vector.setSub(*Actor::getPlayerPosition(), mPosition);
            toPlayer = vector;
            s32 playerAngle = angleOf(toPlayer);
            difference = playerAngle - mAngle;
            s32 absDifference = absAngle(&difference);
            if ((u32)sEnemyStalfosSightAngle > (u32)absDifference) {
                mStateMachine.change(cState_Run);
                return;
            }
        }
        timer = &sEnemyStalfosLookTurnSpeed;
        switch (mStep) {
        case 0:
            timer = (s32*)chaseRate(&mJointCallback.mAngle, (s32)(s32)0xD5555555, 0xB60B60, *timer, 0.25f);
            if (!timer) return;
            break;
        case 1:
            if ((s32)mStateMachine.mTimer <= 0xF) return;
            newStep = 2;
            goto L98;
        case 2:
            timer = (s32*)chaseRate(&mJointCallback.mAngle, 0x2AAAAAAA, 0xB60B60, *timer, 0.25f);
            if (!timer) return;
            break;
        case 3:
            timer = (s32*)mStateMachine.mTimer;
            if ((s32)timer <= 0xF) return;
            newStep = 4;
            goto L98;
        case 4:
            timer = (s32*)chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, *timer, 0.25f);
            if (!timer) return;
            mStateMachine.change(cState_Walk);
            return;
        default:
            return;
        }
        mStep++;
        mStateMachine.mTimer = 0;
        return;
    L98:;
        mStep = newStep;
    }
}

void EnemyStalfos::executeWalk()
{
    sead::Vector3f vector2;
    s32 b40;
    sead::Vector3f vector;
    s32 difference;
    if (!mIsFocused) {
        f32 speed = mSpeed;
        f32 newSpeed = speed + (0.02f - speed) * 0.1f;
        mSpeed = newSpeed;
        s32 angle = mAngle;
        walkTo(&mTarget, sEnemyStalfosWalkTurnSpeed, newSpeed, 0.1f);
        if (mJointCallback.mAngle != 0) {
            b40 = mAngle - angle;
            s32 turn = absAngle(&b40);
            if (turn < 0xB60B60) turn = 0xB60B60;
            chaseRate(&mJointCallback.mAngle, 0, 0xB60B60, turn, 1.0f);
        }
        applyGravity(&mVelocity.y, true, getGravity());
        if (mEscapeWaitFrames >= 0x14) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            if (sPlayerMgr2->isCutting() && !sPlayerMgr2->isPlayerScaled()) {
                sead::Vector3f* playerPosition = Actor::getPlayerPosition();
                f32 heightDiff = playerPosition->y - mPosition.y;
                if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
                if (heightDiff < 2.0f) {
                    sead::Vector3f* playerPosition2 = sPlayerMgr2->mPlayerPosition;
                    f32 deltaX = playerPosition2->x - mPosition.x;
                    f32 deltaZ = playerPosition2->z - mPosition.z;
                    if (deltaX * deltaX + deltaZ * deltaZ < 12.25f) {
                        mStateMachine.change(cState_Escape);
                        return;
                    }
                }
            }
        }
        f32 targetDeltaX = mTarget.x - mPosition.x;
        f32 targetDeltaZ = mTarget.z - mPosition.z;
        if (targetDeltaX * targetDeltaX + targetDeltaZ * targetDeltaZ >= 0.010000001f) {
            sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
            f32 rangeHeight = playerPosition3->y - mPosition.y;
            if (rangeHeight < -2.4f) {
                rangeHeight = -2.4f;
            } else if (rangeHeight > 2.4f) {
                rangeHeight = 2.4f;
            }
            if (isPlayerInRange(4.5f, rangeHeight)) {
                vector.setSub(*Actor::getPlayerPosition(), mPosition);
                vector2 = vector;
                s32 playerAngle = angleOf(vector2);
                difference = playerAngle - mAngle;
                s32 absDifference = absAngle(&difference);
                if ((u32)sEnemyStalfosSightAngle > (u32)absDifference) {
                    mStateMachine.change(cState_Run);
                    return;
                }
            }
            if ((s32)mStateMachine.mTimer > 0x1E && isOnWall()) {
                makeVector(&mTarget, getRandom()->getU32((s32)(s32)0xFF49F49F), 4.8f);
                mTarget.y = 0.0f;
                mTarget.setAdd(mTarget, mStartPosition);
                mStateMachine.mTimer = 0;
            }
            s32 framesLeft = mStep - 1;
            mStep = framesLeft;
            if (framesLeft != 0) return;
        }
        mStateMachine.change(cState_Wait);
    }
}

EnemyStalfos::EnemyStalfos(ActorParam* param)
    : EnemyBase(param, &sEnemyStalfosParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mTarget.x = sead::Vector3f::zero.x;
    mTarget.y = y;
    mTarget.z = z;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mOwner = this;
    mJointCallback.mAngle = 0;
    mStep = 0;
    mSpeed = 0.0f;
    mIsFocused = false;
    mJumpGroundHeight = 0.0f;
    mEscapeWaitFrames = 0;
    copy<2>((void*)mAttackDelegate.mFunction, (void*)data_0069A944);
    mAttackDelegate.mOwner = this;
    mShadowTimer = -1;
    mFallFrames = 0;
    mAngle = getRandom()->getU32();
    createModel(0, 0, mProfile->mModelResources[0]->findModelIndex((u16)param->mArgs[1] == 0 ? "Stalfos" : "Stalfos_throw"), 0xB);
    s32 headJoint = mModel->findJoint("head");
    mJointCallback.mHeadJoint = headJoint;
    H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
    h3dBoneTransform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    mAttack->mContactDelegate = (ContactDelegate*)&mAttackDelegate;
    createAnim(0xB);
    for (s32 i = 0; i < 0xB; i++) {
        addAnim(i, sEnemyStalfosAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyStalfos::enterWait, &EnemyStalfos::executeWait, NULL);
    mStateMachine.registerState(cState_BornAfter, "cState_BornAfter", &EnemyStalfos::enterBornAfter, &EnemyStalfos::executeBornAfter, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyStalfos::enterWalk, &EnemyStalfos::executeWalk, NULL);
    mStateMachine.registerState(cState_Run, "cState_Run", &EnemyStalfos::enterRun, &EnemyStalfos::executeRun, NULL);
    mStateMachine.registerState(cState_Escape, "cState_Escape", &EnemyStalfos::enterEscape, &EnemyStalfos::executeEscape, NULL);
    mStateMachine.registerState(cState_EscapeLand, "cState_EscapeLand", &EnemyStalfos::enterEscapeLand, &EnemyStalfos::executeEscapeLand, NULL);
    mStateMachine.registerState(cState_Throw, "cState_Throw", &EnemyStalfos::enterThrow, &EnemyStalfos::executeThrow, NULL);
    mStateMachine.registerState(cState_EventWait, "cState_EventWait", &EnemyStalfos::enterEventWait, &EnemyStalfos::executeEventWait, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &EnemyStalfos::enterEvent, &EnemyStalfos::executeEvent, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyStalfos::enterReaction, &EnemyStalfos::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyStalfos::enterDie, &EnemyStalfos::executeDie, NULL);
    mStateMachine.registerState(cState_WakeUp, "cState_WakeUp", &EnemyStalfos::enterWakeUp, &EnemyStalfos::executeWakeUp, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyStalfos::enterFall, &EnemyStalfos::executeFall, NULL);
    Actor* parent = sActorMgr->mTable.findById(mParentId);
    if (!parent) {
        if ((u16)param->mArgs[2] != 0) {
            mStateMachine.change(cState_EventWait);
            goto L228;
        }
        u32 v15 = getRandom()->getU32();
        if ((s32)(v15 & 1) == 0) {
            mStateMachine.change(cState_Walk);
            goto L228;
        }
    } else {
        s32 actorId = parent->getActorId();
        if (actorId == cActorId_EnemyGibdo) {
            mStateMachine.change(cState_BornAfter);
            goto L228;
        }
    }
    mStateMachine.change(cState_Wait);
L228:;
    mEnemyFlags |= 0x8000;
    setLaunchAnim(7, -1);
    mStunAnim = 8;
    mStunSwing = 0xFF;
    mFloatsWhileStunned = false;
    mBreakMaterial = 2;
    setFallAnim(7);
}

EnemyStalfos::~EnemyStalfos()
{

}
