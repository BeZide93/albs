#include "Actor/Enemy/EnemyRupeeLikeParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyRupeeLike.hpp"
#include "Actor/Enemy/EnemyRupeeLikeStateBase.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 sRupeeKindsToSpawn[5];
extern s32 sEnemyRupeeLikeColorFrames[4];

void EnemyRupeeLike::init()
{
    EnemyBase::init();
    s16 rupeeChance = mArgs[1];
    if (rupeeChance > 0 && rupeeChance > (s32)sPadMgr->mRandom.getU32(0x64)) {
        spawnRupee(&mPosition, sRupeeKindsToSpawn[mRupeeKind], 0xA, (sead::Vector3f*)&sead::Vector3f::zero, -1);
        ((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine)->change(0xC);
    }
}

void EnemyRupeeLike::enterErase()
{
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
}

void EnemyRupeeLike::executeRupeeWait()
{
    if (isPlayerInRange(2.0f, 0.0f)) ((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine)->change(0xB);
}

void EnemyRupeeLike::executeChangeLike()
{
    if (isAnimEnd()) ((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine)->change(0);
}

void EnemyRupeeLike::exitRupeeWait(s32 next)
{
    if (next == 0xB) return;
    showLikeLike();
    changeHitAttr(mDefaultHitAttr);
    mBodyShape->mAttribute = 0;
    mWalkPhase = 0x40000000;
    mVelocity.y = 0.8f;
    mShadowScale = 1.0f;
    enablePush();
}

void EnemyRupeeLike::enterRupeeWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~4;
    mParts.enableAttacks(0);
    mShadowScale = 0.5f;
    disablePush();
}

void EnemyRupeeLike::createRupeeAnim(const sead::SafeString& name, s32 modelIndex)
{
    AnimRequest request;
    Animator* animator_ = new Animator(1, sEmptyString, 1);
    mRupeeAnim = animator_;
    (animator_)->loadResource(0, name, mProfile->mModelResources[modelIndex]);
    mRupeeAnim->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mRupeeAnim->play(&request);
    AnimTrack* tracks = mRupeeAnim->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mRupeeAnim->mTracks->mSpeed = 1.0f;
}

void EnemyRupeeLike::exitChangeLike(s32 next)
{
    changeHitAttr(mDefaultHitAttr);
    mBodyShape->mAttribute = 0;
    mWalkPhase = 0x40000000;
    mVelocity.y = 0.8f;
    mShadowScale = 1.0f;
    enablePush();
}

void EnemyRupeeLike::enterChangeLike()
{
    showLikeLike();
    playAnim(8, 0, 0);
}

void EnemyRupeeLike::showLikeLike()
{
    sead::Vector3f fromPlayer;
    f32 x;
    s32 angle;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags |= 1;
    mParts.showModels(true);
    mEnemyFlags |= 4;
    mParts.enableAttacks(1);
    ActorModel* rupeeModel = mRupeeModel;
    rupeeModel->mFlags |= 0x40000000;
    rupeeModel->mScale.x = 0.6f;
    rupeeModel->mScale.y = 0.6f;
    rupeeModel->mScale.z = 0.6f;
    addModel(mRupeeModel, 0xB, 0.0f);
    fromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
    f32 fromPlayerZ = fromPlayer.z;
    f32 fromPlayerX = fromPlayer.x;
    if (fromPlayerZ == 0.0f && fromPlayerX == 0.0f) {
        angle = 0;
    } else if (!(fromPlayerZ >= 0.0f)) {
        if (!(fromPlayerX >= 0.0f)) {
            if (!(fromPlayerZ <= fromPlayerX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(fromPlayerZ / fromPlayerX);
            } else {
                angle = atanTable(fromPlayerX / fromPlayerZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-fromPlayerZ >= fromPlayerX)) {
            angle = atanTable(-fromPlayerZ / fromPlayerX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(fromPlayerX / -fromPlayerZ);
        }
    } else if (!(fromPlayerX >= 0.0f)) {
        if (!(fromPlayerZ >= -fromPlayerX)) {
            angle = atanTable(fromPlayerZ / -fromPlayerX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-fromPlayerX / fromPlayerZ);
        }
    } else if (!(fromPlayerZ >= fromPlayerX)) {
        angle = 0x40000000 - atanTable(fromPlayerZ / fromPlayerX);
    } else {
        angle = atanTable(fromPlayerX / fromPlayerZ);
    }
    mTargetAngle = angle;
    mAngle = angle;
}

EnemyReactionKind EnemyRupeeLike::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    EnemyReactionKind result;
    if (mStateMachine.mState >= 0xA) {
        result = cRT_None;
    } else {
        mStatus |= 128;
        result = reaction;
    }
    return result;
}

void EnemyRupeeLike::calc()
{
    sead::Vector3f position;
    sead::Matrix34f jointMatrix;
    f32 x;
    EnemyRupeeLikeStateBase::calc();
    if ((u8)mStateMachine.mState != cState_RupeeWait) {
        s32 rupeeJoint = mRupeeJoint;
        nn::math::MTX34Copy(&jointMatrix, &mModel->mSkeletonState->mMatrices[rupeeJoint]);
        position.x = jointMatrix.m[0][3];
        position.y = jointMatrix.m[1][3];
        position.z = jointMatrix.m[2][3];
        ActorModel* rupeeModel = mRupeeModel;
        rupeeModel->mFlags |= 0x40000000;
        makeMatrix(&rupeeModel->mMatrix, (s32)(s32)0x80000000, mAngle, &position);
    }
    mRupeeAnim->update();
    mRupeeAnim->apply(mRupeeModel, 0);
    mRupeeModel->updateMatrix();
}

EnemyRupeeLike::EnemyRupeeLike(ActorParam* param)
    : EnemyRupeeLikeStateBase(param, true, &sEnemyRupeeLikeParam)
{
    AnimRequest request;
    mRupeeHitAttr = NULL;
    mRupeeAnim = NULL;
    mRupeeJoint = 0;
    mRupeeKind = 0;
    mRupeeModel = NULL;
    mRupeeColorAnim = NULL;
    setDieAnim(9, 0xA);
    createAnim(0xB);
    for (s32 i = 0; i < 0xB; i++) {
        addAnim(i, sEnemyRupeeLikeAnimNames[i]);
    }
    startAnim();
    updateModel(NULL, 0);
    s32 wantedKind = (u8)(u16)mArgs[2];
    mRupeeKind = wantedKind;
    if ((u32)wantedKind >= 5) mRupeeKind = 0;
    ActorModel* actorModel = createActorModel(mProfile, 1, mRupeeKind == 4 ? 2 : 1, 0, 0, 0);
    u8 rupeeKind = mRupeeKind;
    mRupeeModel = actorModel;
    if (rupeeKind == 4) {
        createRupeeAnim(sEnemyRupeeLikeSilverAnimName, 2);
    } else {
        createRupeeAnim(sEnemyRupeeLikeTwinkleAnimName, 1);
        mRupeeColorAnim = new Animator(1, sEmptyString, 1);
        mRupeeColorAnim->loadResource(0, "color", mProfile->mModelResources[1]);
        mRupeeColorAnim->createBuffers(-1, -1, NULL);
        request.mTracks = &request.mTrackBuffer[0];
        request.mKeepsPrevMoving = false;
        request.mTrackNumMax = 3;
        request.mBlendFrames = 0xA;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mRupeeColorAnim->play(&request);
        mRupeeColorAnim->mTracks->mSpeed = 0.0f;
        AnimTrack* tracks = mRupeeColorAnim->mTracks;
        f32 colorFrame = (f32)sEnemyRupeeLikeColorFrames[mRupeeKind];
        if (tracks->mFrame != colorFrame) {
            tracks->mFrame = colorFrame;
            tracks->mIsFrameSet = true;
        }
        mRupeeColorAnim->apply(mRupeeModel, 0);
    }
    HitAttr* hitAttr = getHitAttr(1);
    mRupeeHitAttr = hitAttr;
    changeHitAttr(hitAttr);
    mBodyShape->mAttribute = 0xE0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xD;
    mStateMachine.initialize(this, 13);
    mStateMachine.registerState(cState_Walk, "cStateBase_Walk", &EnemyRupeeLikeStateBase::enterWalk, &EnemyRupeeLikeStateBase::executeWalk, NULL);
    mStateMachine.registerState(cState_GoHome, "cStateBase_GoHome", &EnemyRupeeLikeStateBase::enterGoHome, &EnemyRupeeLikeStateBase::executeGoHome, NULL);
    mStateMachine.registerState(cState_ChasePlayer, "cStateBase_ChasePlayer", &EnemyRupeeLikeStateBase::enterChasePlayer, &EnemyRupeeLikeStateBase::executeChasePlayer, NULL);
    mStateMachine.registerState(cState_AttackPlayer, "cStateBase_AttackPlayer", &EnemyRupeeLikeStateBase::enterAttackPlayer, &EnemyRupeeLikeStateBase::executeAttackPlayer, NULL);
    mStateMachine.registerState(cState_EatStart, "cStateBase_EatStart", &EnemyRupeeLikeStateBase::enterEatStart, &EnemyRupeeLikeStateBase::executeEatStart, (void (EnemyRupeeLike::*)(s32))&EnemyRupeeLikeStateBase::exitEatStart);
    mStateMachine.registerState(cState_Eat, "cStateBase_Eat", &EnemyRupeeLikeStateBase::enterEat, &EnemyRupeeLikeStateBase::executeEat, (void (EnemyRupeeLike::*)(s32))&EnemyRupeeLikeStateBase::exitEat);
    mStateMachine.registerState(cState_Spit, "cStateBase_Spit", &EnemyRupeeLikeStateBase::enterSpit, &EnemyRupeeLikeStateBase::executeSpit, NULL);
    mStateMachine.registerState(cState_Run, "cStateBase_Run", &EnemyRupeeLikeStateBase::enterRun, &EnemyRupeeLikeStateBase::executeRun, (void (EnemyRupeeLike::*)(s32))&EnemyRupeeLikeStateBase::exitRun);
    mStateMachine.registerState(cState_Reaction, "cStateBase_Reaction", &EnemyRupeeLikeStateBase::enterReaction, &EnemyRupeeLikeStateBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cStateBase_Die", &EnemyRupeeLikeStateBase::enterDie, &EnemyRupeeLikeStateBase::executeDie, NULL);
    mStateMachine.registerState(cState_RupeeWait, "cState_RupeeWait", &EnemyRupeeLike::enterRupeeWait, &EnemyRupeeLike::executeRupeeWait, &EnemyRupeeLike::exitRupeeWait);
    mStateMachine.registerState(cState_ChangeLike, "cState_ChangeLike", &EnemyRupeeLike::enterChangeLike, &EnemyRupeeLike::executeChangeLike, &EnemyRupeeLike::exitChangeLike);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &EnemyRupeeLike::enterErase, &EnemyRupeeLike::executeErase, NULL);
    ((StateMachine<EnemyRupeeLikeStateBase>*)&mStateMachine)->change(0xA);
    mRupeeJoint = mModel->findJoint("locator1");
    ActorModel* rupeeModel = mRupeeModel;
    rupeeModel->mFlags |= 0x40000000;
    makeMatrixY(&rupeeModel->mMatrix, mAngle, &mPosition);
    mRupeeAnim->apply(mRupeeModel, 0);
    mRupeeModel->updateMatrix();
    mEatDamage = 1;
}

EnemyRupeeLike::~EnemyRupeeLike()
{

}
