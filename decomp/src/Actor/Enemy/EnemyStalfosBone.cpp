#include "Actor/Enemy/EnemyStalfosBoneParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGibdoStates.hpp"
#include "Actor/Enemy/EnemyStalfosBone.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Resource/ModelResource.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069AA24;
extern s32 data_0069AA28;
extern s32 data_0069AA2C;
extern s32 data_0069AA30;

void EnemyStalfosBone::calc()
{
    sead::Vector3f direction;
    sead::Vector3f forward;
    sead::Vector3f playerDirection;
    sead::Vector3f vector;
    if (!updateDamage()) return;
    CollisionShape* attackShape = mAttackShape;
    if (attackShape) attackShape->mFlags &= ~8;
    if ((u8)mStateMachine.mState == cState_Move) {
        if (!mIsHit) {
            if (!isOnWall()) {
                GuardContact* guardContact = mGuardContact;
                if (guardContact->mActorId == 0 || !isPlayerId(&guardContact->mActorId)) goto L39;
                mStateMachine.change(cState_Die);
                goto L39;
            }
        } else {
            makeVector(&playerDirection, *sPlayerMgr->mPlayerAngle, 1.0f);
            playerDirection.y = 0.0f;
            vector.setMul(mForward, 2.0f);
            forward = vector;
            direction.setAdd(forward, playerDirection);
            mBounceDirection = direction;
            mBounceDirection.normalize();
        }
        mStateMachine.change(cState_Free);
    }
L39:;
    mStateMachine.execute();
    move();
    updateCollision();
    updateModel(NULL, 0);
}

EnemyStalfosBone::EnemyStalfosBone(ActorParam* param)
    : EnemyBase(param, &sEnemyStalfosBoneParam)
{
    mStateMachine.mOwner = NULL;
    s32 v = data_0069AA24;
    mCollideDelegate.mFunction[1] = data_0069AA28;
    mCollideDelegate.mOwner = this;
    mCollideDelegate.mFunction[0] = v;
    s32 v2 = data_0069AA2C;
    mGuardContactDelegate.mFunction[1] = data_0069AA30;
    mGuardContactDelegate.mFunction[0] = v2;
    mGuardContactDelegate.mOwner = this;
    mBounceHeight = 0.0f;
    mIsHit = false;
    ActorProfile* actorProfile = ActorProfile::get(cActorId_EnemyStalfos);
    mResource = actorProfile->mModelResources[0];
    ActorModel* actorModel = createActorModel(actorProfile, 0, 0, mResource->findModelIndex("Stalfos_bone"), 0, 0);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    mEnemyFlags |= 0x400;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    mAttack->mContactDelegate = (ContactDelegate*)&mGuardContactDelegate;
    mAttack->mAttr.mHitKind = cHitKind_Object;
    sead::Vector3f* attackDirection = &mAttack->mAttr.mAttackDirection;
    makeVector(attackDirection, param->mAngleY, 1.0f);
    attackDirection->y = 0.0f;
    mCodeMask = 0xD9F;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyStalfosBone::enterMove, &EnemyStalfosBone::executeMove, NULL);
    mStateMachine.registerState(cState_Free, "cState_Free", &EnemyStalfosBone::enterFree, &EnemyStalfosBone::executeFree, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyStalfosBone::enterDie, &EnemyStalfosBone::executeDie, NULL);
    setDirections(param->mAngleY);
    mEnemyFlags &= ~0x34;
    mParts.enableAttacks(0);
    setMoveKind(2);
    mBodyMask = 0xF08;
    mStateMachine.change(cState_Move);
}

EnemyStalfosBone::~EnemyStalfosBone()
{

}
