#include "Actor/Enemy/EnemyHinoxChargeParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyHinoxCharge.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/ShapeMaterial.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void func_00323DEC();

s32 EnemyHinoxCharge::onSignal(s32 signal)
{
    if ((u8)mStateMachine.mState == cState_Standby) {
        if (signal == 0) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** it = sActorMgr2->findNextActor(sNpcHinoxActorId, sActorMgr2->mTable.mActors);
            ActorBase* npc = *it;
            if (npc) {
                Actor* actor = sead::DynamicCast<Actor>(npc);
                if (actor) {
                    mPrevPosition = actor->mPosition;
                    mPosition = actor->mPosition;
                    mAngle = actor->mAngle;
                }
            }
            playAnim(0, -1, 0);
            setAnimSpeed(1.0f);
        } else {
            setEnabled(true);
            mStateMachine.change(cState_Wait);
            setAnimFrame((f32)(signal - 1));
        }
    }
    return 0;
}

void EnemyHinoxCharge::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) return;
    playAnim(7, -1, 0);
}

EnemyReactionKind EnemyHinoxCharge::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    return (EnemyReactionKind)((u8)reaction == 0x1E || (u32)((u8)reaction - 0xE) <= 3 ? 0xF : reaction);
}

void EnemyHinoxCharge::calc()
{
    sead::Matrix33f rotation;
    mEventPlayer.setVariation(sPlayerMgr->isPlayerScaled());
    if (updateDamage()) {
        s8 state = mStateMachine.mState;
        if (state != 6 && state != 9) {
            GuardContact* guardContact = mGuardContact;
            if (guardContact->mActorId != 0) {
                s32 playerId = sPlayerMgr->getPlayerId();
                if (guardContact->mActorId != playerId) mHasHitActor = true;
            }
            if (checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        }
        mStateMachine.execute();
        if (!touchesValley()) {
            if (!isOnGround()) {
                s8 state2 = mStateMachine.mState;
                if (state2 != 6) {
                    if (mAirFrames > 0xA && state2 != 0 && state2 != 7) mStateMachine.change(cState_Fall);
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
        updateModel(NULL, 1);
        mColorAnim->update();
        mColorAnim->apply(mModel, 1);
        makeRotationXYZ(&rotation, 0, mAngle, 0);
        mShadow->setRotation(&rotation);
    }
}

void EnemyHinoxCharge::executeDie()
{
    mEnemyFlags |= 0x1000;
}

void EnemyHinoxCharge::executeFall()
{
    if (isOnGround()) mStateMachine.change(cState_Wait);
}

void EnemyHinoxCharge::executeWait()
{
    sead::Vector3f direction;
    sead::Vector3f toPlayer;
    u32 time = mTimer.mTime;
    u32 duration = mTimer.mDuration;
    if (time < duration) mTimer.mTime = (s32)time + 1;
    if (mTimer.mTime >= duration) {
        toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
        direction = toPlayer;
        s32 playerDirection = angleOf(direction);
        mDirection = playerDirection;
        mTargetAngle = playerDirection;
        mStartAngle = mAngle;
        mTimer.mDuration = 0x32;
        mTimer.mRate = 0.02f;
        mTimer.mTime = 0;
        s32 targetAngle = mTargetAngle;
        makeVector(&mRunVelocity, targetAngle, 0.14f);
        makeVector(&mVelocity, targetAngle, 0.04f);
        mWalkAnim = 3;
        mStateMachine.change(mDirection != (s32)((u32)(mAngle + 0x20000000) >> 0x1E) ? 5 : 1);
    }
}

void EnemyHinoxCharge::executeWalk()
{
    sead::Vector3f playerOffset;
    s32 angleDiff;
    sead::Vector3f lastMove;
    sead::Vector3f toPlayer;
    f32 x;
    u32 time;
    u32 duration;
    s32 isBlocked = mBlockedDirections.update(&mPosition, &mVelocity);
    f32 speedRate = stepEaseOut(&mEaseOutAngle.mProgress, mEaseOutAngle.mFrom, mEaseOutAngle.mTo, mEaseOutAngle.mStep);
    mEaseOutAngle.mValue = speedRate;
    if (bits(mEaseOutAngle.mProgress) == 0x3F800000) {
        mVelocity.x = mRunVelocity.x;
        mVelocity.z = mRunVelocity.z;
    } else {
        mVelocity.x = mRunVelocity.x * speedRate;
        mVelocity.z = mRunVelocity.z * speedRate;
    }
    u32 timer = mStateMachine.mTimer;
    if ((s32)timer > 1) {
        if (isBlocked == 0) {
            if (!mHasHitActor) {
                if ((s32)timer > 2) {
                    mBlockedDirections.getLastMove(&lastMove);
                    s32 moveAngle = angleOf(lastMove);
                    if (lastMove.x != 0.0f || lastMove.z != 0.0f) {
                        angleOf(mVelocity);
                        angleDiff = mTargetAngle - moveAngle;
                        if ((u32)absAngle(&angleDiff) > 0x1C71C71C) {
                            mStartAngle = mAngle;
                            mTargetAngle = moveAngle;
                            goto LA1;
                        }
                    }
                    approach(&mAngle, moveAngle, 0.3f);
                    mTargetAngle = mAngle;
                }
            } else {
                mDirectionSelector.clear();
                for (s32 i = 0; i < 4; i++) {
                    if (mDirection != i || mBlockedDirections.isBlocked4((s8)i, NULL)) mDirectionSelector.add(i, 1.0f);
                }
                s32 newDirection = (s8)mDirectionSelector.select(getRandom());
                mDirection = newDirection;
                mHasHitActor = false;
                mTargetAngle = newDirection;
                s32 angle = mAngle;
                mStartAngle = angle;
                if (newDirection != (s32)((u32)(angle + 0x20000000) >> 0x1E)) goto LA1;
            }
        } else {
            f32 walkedX = mPosition.x - mWalkStartPosition.x;
            f32 walkedZ = mPosition.z - mWalkStartPosition.z;
            if (walkedX * walkedX + walkedZ * walkedZ > 1.5f) goto LA1;
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            playerOffset = toPlayer;
            s32 playerDirection = angleOf(playerOffset);
            mDirection = playerDirection;
            mHasHitActor = false;
            mTargetAngle = playerDirection;
            s32 angle2 = mAngle;
            mStartAngle = angle2;
            if (playerDirection != (s32)((u32)(angle2 + 0x20000000) >> 0x1E)) goto LA1;
        }
        time = mTimer.mTime;
        duration = mTimer.mDuration;
        if (time < duration) {
            time = (s32)time + 1;
            mTimer.mTime = time;
        }
        if (time < duration) return;
    LA1:;
        mStateMachine.change(cState_RunEd);
    }
}

EnemyHinoxCharge::EnemyHinoxCharge(ActorParam* param)
    : EnemyBase(param, &sEnemyHinoxChargeParam), mDirectionSelector(4), mEaseOutAngle(0.1f)
{
    AnimRequest animRequest;
    f32 x;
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
    mAirFrames = 0;
    mStartAngle = 0;
    mTargetAngle = 0;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mWalkAnim = 0;
    mWalkVelocity.x = x5;
    mWalkVelocity.y = y;
    mWalkVelocity.z = z;
    mTurnSpeed = 0.0f;
    mWalkStartPosition = *&sead::Vector3f::zero;
    mRunVelocity = *&sead::Vector3f::zero;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mTargetPosition.x = sead::Vector3f::zero.x;
    mTargetPosition.y = y2;
    mTargetPosition.z = z2;
    mColorAnim = NULL;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    void* p2 = operator new(0xA8);
    void* p3 = p2;
    if (p3) {
        new (p3) Animator(1, sEmptyString.cstr(), 1);
        p2 = p3;
    }
    mColorAnim = (Animator*)p2;
    mColorAnim->loadResource(0, sEnemyHinoxChargeMaterialAnimNames[0], mProfile->mModelResources[0]);
    mColorAnim->createBuffers(-1, -1, NULL);
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyHinoxChargeAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    setAnimSpeed(1.0f);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyHinoxCharge::enterFall, &EnemyHinoxCharge::executeFall, NULL);
    mStateMachine.registerState(cState_RunSt, "cState_RunSt", &EnemyHinoxCharge::enterRunSt, &EnemyHinoxCharge::executeRunSt, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyHinoxCharge::enterWalk, &EnemyHinoxCharge::executeWalk, NULL);
    mStateMachine.registerState(cState_RunEd, "cState_RunEd", &EnemyHinoxCharge::enterRunEd, &EnemyHinoxCharge::executeRunEd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyHinoxCharge::enterWait, &EnemyHinoxCharge::executeWait, NULL);
    mStateMachine.registerState(cState_RotateWait, "cState_RotateWait", &EnemyHinoxCharge::enterRotateWait, &EnemyHinoxCharge::executeRotateWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHinoxCharge::enterReaction, &EnemyHinoxCharge::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHinoxCharge::enterDie, &EnemyHinoxCharge::executeDie, NULL);
    mStateMachine.registerState(cState_RunEd_PreRotate, "cState_RunEd_PreRotate", &EnemyHinoxCharge::enterRunEdPreRotate, &EnemyHinoxCharge::executeRunEdPreRotate, NULL);
    mStateMachine.registerState(cState_Standby, "cState_Standby", &EnemyHinoxCharge::enterStandby, &EnemyHinoxCharge::executeStandby, NULL);
    mBlockedDirections.initialize(1.7f, 0.04f);
    mStateMachine.change(cState_Standby);
    setEnabled(false);
    mPushRate = 0.4f;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mColorAnim->play(&animRequest);
}

EnemyHinoxCharge::~EnemyHinoxCharge()
{

}

void EnemyHinoxCharge::setEnabled(bool isEnabled)
{
    s32 enemyFlags = mEnemyFlags;
    mEnemyFlags = isEnabled ? enemyFlags | 1 : enemyFlags & ~1;
    mParts.showModels(isEnabled);
    s32 enemyFlags2 = mEnemyFlags;
    mEnemyFlags = isEnabled ? enemyFlags2 | 2 : enemyFlags2 & ~2;
    mParts.showShadows(isEnabled);
    s32 enemyFlags3 = mEnemyFlags;
    mEnemyFlags = isEnabled ? enemyFlags3 | 4 : enemyFlags3 & ~4;
    mParts.enableAttacks(isEnabled);
    s32 enemyFlags4 = mEnemyFlags;
    mEnemyFlags = isEnabled ? enemyFlags4 | 8 : enemyFlags4 & ~8;
    mParts.enableBodies(isEnabled);
}
