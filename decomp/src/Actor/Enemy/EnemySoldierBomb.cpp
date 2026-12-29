#include "Actor/Enemy/EnemySoldierBombParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyJointModel.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldierBomb.hpp"
#include "Actor/Enemy/EnemySoldierBombWalkKind.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/RandomSelector.hpp"
#include "Math/RandomSpread.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void func_00323DEC();

EnemySoldierBombWalkKind EnemySoldierBomb::chooseWalkKind()
{
    s32 walkKind;
    f32 x = mStartPosition.x - mPosition.x;
    f32 x2 = mStartPosition.z - mPosition.z;
    f32 homeDistanceSq = x * x + x2 * x2;
    if (homeDistanceSq <= 49.0f) {
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 x4 = playerPosition->x - mPosition.x;
        f32 x5 = playerPosition->z - mPosition.z;
        f32 playerDistanceSq = x4 * x4 + x5 * x5;
        if (sPlayerMgr->isPlayerScaled() || playerDistanceSq > 72.25f) {
            if (homeDistanceSq >= 2.25f) return cBombSoldierWalk_Home;
            walkKind = 4;
        } else {
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            if (mPosition.y - playerPosition2->y <= 1.0f) {
                if (playerDistanceSq < 12.25f) {
                    walkKind = 1;
                    return (EnemySoldierBombWalkKind)walkKind;
                }
                if (playerDistanceSq <= 25.0f) {
                    walkKind = 3;
                    return (EnemySoldierBombWalkKind)walkKind;
                }
            }
            walkKind = 0;
        }
        return (EnemySoldierBombWalkKind)walkKind;
    }
    return cBombSoldierWalk_Home;
}

void EnemySoldierBomb::enterDie()
{
    f32 x;
    die(-1);
    mEnemyFlags &= ~128;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemySoldierBomb::enterFall()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(7, -1, 0);
    playSE(sead::SafeString("SE_EN_FALL"), NULL);
}

void EnemySoldierBomb::enterWait()
{
    f32 x;
    mEnemyFlags |= 128;
    s32 waitFrames = toInt(getRandomSpread(getRandom(), 30.0f)) + 0x1E;
    mStateTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mStateTimer.mTime = 0;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(3, -1, 0);
}

void EnemySoldierBomb::enterWalk()
{
    s32 b38[11];
    mEnemyFlags |= 128;
    playAnim(1, -1, 0);
    ((sead::Vector3f*)b38)->setSub(*Actor::getPlayerPosition(), mPosition);
    copy<3>((void*)((s32)b38 + 16), b38);
    u32 walkAngle = angleOf(*(sead::Vector3f*)((s32)b38 + 16));
    EnemySoldierBombWalkKind walkKind = mWalkKind;
    if (walkKind != cBombSoldierWalk_ToPlayer) {
        if (walkKind == cBombSoldierWalk_AwayFromPlayer) {
            mWalkAngle = walkAngle + (s32)(s32)0x80000000;
            goto L36;
        }
        if (walkKind == cBombSoldierWalk_Home) {
            ((sead::Vector3f*)((s32)b38 + 0x1C))->setSub(mStartPosition, mPosition);
            copy<3>((void*)((s32)b38 + 4), (void*)((s32)b38 + 0x1C));
            walkAngle = angleOf(*(sead::Vector3f*)((s32)b38 + 4));
        } else {
            if (walkKind != cBombSoldierWalk_Random) goto L36;
            walkAngle = getRandom()->getU32();
        }
    }
    mWalkAngle = walkAngle;
L36:;
    mHasTurned = false;
    mWalkSpeed = 0.025f;
    mStateTimer.mDuration = 0x3C;
    mStateTimer.mRate = 0.016666668f;
    mStateTimer.mTime = 0;
}

void EnemySoldierBomb::executeReaction()
{
    sead::Matrix34f handMatrix;
    sead::Vector3f handPosition;
    f32 x;
    if ((u8)mReaction->mStateMachine.mState == cState_Fall) {
        if (mLife > 0) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_Die);
        if (!mDropsNoBomb) {
            s32 handJoint = mHandJoint;
            nn::math::MTX34Copy(&handMatrix, &mModel->mSkeletonState->mMatrices[handJoint]);
            handPosition.x = handMatrix.m[0][3];
            handPosition.y = handMatrix.m[1][3];
            handPosition.z = handMatrix.m[2][3];
            spawnEnemyBomb(&handPosition, 0, mId);
        }
    }
}

void EnemySoldierBomb::enterThrow()
{
    f32 x;
    playAnim(6, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemySoldierBomb::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemySoldierBomb::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3) {
        playAnim(8, -1, 0);
        return;
    }
    if ((u32)((u8)reaction - 0x15) <= 7) {
        playAnim(7, -1, 0);
        mDropsNoBomb = true;
    }
}

void EnemySoldierBomb::calc()
{
    sead::Matrix33f rotation;
    f32 x;
    if (updateDamage()) {
        if ((u8)mStateMachine.mState != cState_Reaction) {
            GuardContact* guardContact = mGuardContact;
            if (guardContact->mActorId != 0) {
                s32 playerId = sPlayerMgr->getPlayerId();
                if (guardContact->mActorId != playerId) mHasTouchedActor = true;
            }
            if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        }
        mStateMachine.execute();
        if (!touchesValley()) {
            if (!isOnGround()) {
                s8 state = mStateMachine.mState;
                if (state != 4) {
                    if (mAirFrames > 0xA && state != 0 && state != 5) mStateMachine.change(cState_Fall);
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
        u32 time = mBombTimer.mTime;
        u32 duration = mBombTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mBombTimer.mTime = time;
        }
        if (time >= duration) {
            ActorModel* model = mBomb->mModel;
            model->mFlags |= 0x40000000;
            model->mScale.x = 1.0f;
            model->mScale.y = 1.0f;
            model->mScale.z = 1.0f;
        } else {
            f32 bombScale = (f32)(s32)time * 0.2f;
            if (bombScale < 0.01f) {
                bombScale = 0.01f;
            } else if (bombScale > 1.0f) {
                bombScale = 1.0f;
            }
            ActorModel* model2 = mBomb->mModel;
            model2->mFlags |= 0x40000000;
            model2->mScale.x = bombScale;
            model2->mScale.y = bombScale;
            model2->mScale.z = bombScale;
        }
        move();
        updateCollision();
        updateModel(NULL, 0);
        makeRotationXYZ(&rotation, 0, mAngle, 0);
        mShadow->setRotation(&rotation);
        mBomb->update(NULL, NULL, NULL);
    }
}

void EnemySoldierBomb::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemySoldierBomb::executeFall()
{
    if (isOnGround()) mStateMachine.change(cState_Wait);
}

void EnemySoldierBomb::executeWait()
{
    u32 time2;
    u32 time = mStateTimer.mTime;
    u32 duration = mStateTimer.mDuration;
    if (time < duration) {
        time2 = (s32)time + 1;
        mStateTimer.mTime = time2;
    } else {
        time2 = mStateTimer.mTime;
    }
    if (time2 >= duration) {
        EnemySoldierBombWalkKind walkKind = chooseWalkKind();
        mWalkKind = walkKind;
        if (walkKind == cBombSoldierWalk_None) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_Walk);
    }
}

void EnemySoldierBomb::executeWalk()
{
    sead::Vector3f toPlayer;
    sead::Vector3f vector;
    f32 walkSpeed = mWalkSpeed * 0.997f;
    mWalkSpeed = walkSpeed;
    mBlockedDirections.mSpeed = walkSpeed;
    bool isBlocked = mBlockedDirections.update(&mPosition, &mVelocity);
    if ((s32)mStateMachine.mTimer > 1) {
        if (isBlocked || mHasTouchedActor) {
            if (!mHasTurned) {
                s32 walkAngle = mWalkAngle;
                mDirectionSelector->clear();
                for (s32 i = 0; i < 4; i++) {
                    if ((i != (s32)((u32)(mWalkAngle + 0x20000000) >> 0x1E) || mBlockedDirections.isBlocked4((s8)i, NULL)) && i != (s32)((u32)(walkAngle + (s32)(s32)0xA0000000) >> 0x1E)) mDirectionSelector->add(i, 1.0f);
                }
                if (mDirectionSelector->mNum <= 0) {
                    mWalkAngle = walkAngle + (s32)(s32)0x80000000;
                } else {
                    mWalkAngle = mDirectionSelector->select(getRandom()) << 0x1E;
                }
                mHasTurned = true;
            }
            mHasTouchedActor = false;
        }
        makeVector(&mVelocity, mWalkAngle, mWalkSpeed);
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 toPlayerX = playerPosition->x - mPosition.x;
        f32 toPlayerZ = playerPosition->z - mPosition.z;
        if (!sPlayerMgr->isPlayerScaled() && toPlayerX * toPlayerX + toPlayerZ * toPlayerZ <= 72.25f) {
            vector.setSub(*Actor::getPlayerPosition(), mPosition);
            toPlayer = vector;
            approach(&mAngle, angleOf(toPlayer), 0.1f);
        }
        u32 duration = mStateTimer.mDuration;
        u32 time = mStateTimer.mTime;
        if (time < duration) {
            time = (s32)time + 1;
            mStateTimer.mTime = time;
        }
        if (time >= duration) {
            if (mWalkKind == cBombSoldierWalk_Home) {
                mStateMachine.change(cState_Wait);
                return;
            }
            mStateMachine.change(cState_Throw);
        }
    }
}

EnemySoldierBomb::EnemySoldierBomb(ActorParam* param)
    : EnemyBase(param, &sEnemySoldierBombParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mStateTimer.mTime = 0;
    mStateTimer.mDuration = 0;
    mStateTimer.mRate = 1.0f;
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
    mHasTouchedActor = false;
    mDirectionSelector = NULL;
    mAirFrames = 0;
    mHandJoint = 0;
    mBomb = NULL;
    mWalkSpeed = 0.0f;
    mWalkKind = cBombSoldierWalk_None;
    mWalkAngle = 0;
    mHasTurned = false;
    mBombTimer.mTime = 0;
    mBombTimer.mDuration = 0;
    mBombTimer.mRate = 1.0f;
    mDropsNoBomb = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    createAnim(0xC);
    for (s32 i = 0; i < 0xC; i++) {
        addAnim(i, sEnemySoldierBombAnimNames[i]);
    }
    startAnim();
    playAnim(6, -1, 0);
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
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemySoldierBomb::enterFall, &EnemySoldierBomb::executeFall, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemySoldierBomb::enterWalk, &EnemySoldierBomb::executeWalk, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemySoldierBomb::enterWait, &EnemySoldierBomb::executeWait, NULL);
    mStateMachine.registerState(cState_Throw, "cState_Throw", &EnemySoldierBomb::enterThrow, &EnemySoldierBomb::executeThrow, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemySoldierBomb::enterReaction, &EnemySoldierBomb::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemySoldierBomb::enterDie, &EnemySoldierBomb::executeDie, NULL);
    mBlockedDirections.initialize(1.0f, 0.025f);
    mDirectionSelector = new RandomSelector(4);
    mStateMachine.change(cState_Wait);
    mScale = 1.1f;
    s32 bombModel = mProfile->mModelResources[1]->findModelIndex("BombEnemy");
    EnemyJointModel* bomb = new EnemyJointModel(this, sEnemySoldierBombHandName, 1, bombModel, NULL, 0, NULL, 0, 0xB);
    mBomb = bomb;
    if (bomb) {
        s32 v20 = field<s32>(bomb, 0x18);
        if (v20 != 0) {
            field<f32>(v20, 0x134) = 0.0f;
            mBomb->mFollowsOwnerScale = false;
            mBomb->mModel->setVisible(true);
            ActorModel* model = mBomb->mModel;
            model->mFlags |= 0x40000000;
            model->mScale.x = 0.01f;
            model->mScale.y = 0.01f;
            model->mScale.z = 0.01f;
            mBombTimer.mDuration = 5;
            mBombTimer.mRate = 0.2f;
            mBombTimer.mTime = 0;
            mBomb->update(NULL, NULL, NULL);
            mHandJoint = mModel->findJoint(sEnemySoldierBombHandName);
            setLaunchAnim(7, -1);
            mStunAnim = 0xB;
            mStunSwing = 0xFF;
            mFloatsWhileStunned = false;
            setDieKnockBack(9, 0xA, -1, 0.3f, 0.0f, 0xC, false, 0x7FFF);
            return;
        }
    }
    mIsDead = true;
}

EnemySoldierBomb::~EnemySoldierBomb()
{

}
