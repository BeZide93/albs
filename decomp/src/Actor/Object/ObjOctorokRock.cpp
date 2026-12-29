#include "Actor/Object/ObjOctorokRock.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersNpcGameStadium.hpp"
#include "Types.hpp"

extern s32 data_006A23A8;
extern s32 data_006A23AC;
extern u8 data_006A23B0[];

bool ObjOctorokRock::onHit(ContactInfo* contact)
{
    return true;
}

bool ObjOctorokRock::preCalc()
{
    s32 result;
    if ((u8)mStateMachine.mState != cState_Idle) {
        s32 isNear = isInRange();
        if (!Actor::preCalc()) {
            if (sActorMgr->mTable.findById(mParentId)) goto L25;
        } else {
            if (isNear != 0) {
                result = 1;
                return result;
            }
            if (sActorMgr->mTable.findById(mParentId)) goto L25;
        }
        mIsDead = true;
        goto L2C;
    L25:;
        mStateMachine.change(cState_Idle);
    }
L2C:;
    result = 0;
    return result;
}

void ObjOctorokRock::exitIdle(s32 next)
{
    mModel->setVisible(true);
    mCollider->mIsEnabled = true;
}

void ObjOctorokRock::enterIdle()
{
    mModel->setVisible(false);
    mCollider->mIsEnabled = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mIdleTimer.mDuration = 0x78;
    mIdleTimer.mRate = 0.008333334f;
    mIdleTimer.mTime = 0;
}

void ObjOctorokRock::enterMove()
{
    s32 b74[20];
    f32 x;
    mTimer.mDuration = 1;
    mTimer.mRate = 1.0f;
    mTimer.mTime = 0;
    mStartsInWall = false;
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (!actor) {
        if (!sActorMgr->mTable.findById(mParentId)) {
            mIsDead = true;
        } else {
            mStateMachine.change(cState_Idle);
        }
    } else {
        makeVector((sead::Vector3f*)((s32)b74 + 4), actor->mAngle, 1.0f);
        field<f32>(b74, 0x8) = 0.0f;
        sWorldRenderer->makeTiltMatrix((sead::Matrix33f*)((s32)b74 + 32), (sead::Vector3f*)((s32)b74 + 4), 1.0f, 0.5f);
        copy<3>((void*)((s32)b74 + 16), &mPosition);
        transformVector((sead::Vector3f*)((s32)b74 + 0x44), (sead::Matrix33f*)((s32)b74 + 32), &sOctorokRockMoveOffset);
        f32 ownerX = actor->mPosition.x;
        f32 z = actor->mPosition.z;
        f32 ownerY = actor->mPosition.y + 0.2f;
        mPrevPosition.x = ownerX;
        mPrevPosition.y = ownerY;
        mPrevPosition.z = z;
        mPosition.x = ownerX;
        mPosition.y = ownerY;
        mPosition.z = z;
        mPosition.setAdd(*(sead::Vector3f*)((s32)b74 + 0x44), *(sead::Vector3f*)((s32)b74 + 16));
        setDirections(mAngle);
        if (2 == (s32)((u32)(mAngle + 0x20000000) >> 0x1E)) {
            mMoveOffset.y = 0.2f;
        } else {
            mMoveOffset.y = 0.0f;
        }
        if (moveAndCollide(&mMoveOffset, 0xD9F, 0.2f) != 0) mStartsInWall = true;
    }
    sead::Vector3f* attackDirection = &mCollider->mAttr.mAttackDirection;
    makeVector(attackDirection, mAngle, 1.0f);
    attackDirection->y = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mRollAngle, mAngle, &mPosition);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    if (shape) {
        shape->mPosition = mPosition;
        mShape->update();
    }
    ((sead::Vector3f*)b74)->setMul(mForward, 0.2f);
    copy<3>(&mVelocity, b74);
}

void ObjOctorokRock::enterBreak()
{
    mModel->setVisible(false);
    mCollider->mIsEnabled = false;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

// Fails when the rock isn't waiting.
bool ObjOctorokRock::shoot(sead::Vector3f* position, s32 angle, s32 ownerId)
{
    s32 isStarted;
    if ((u8)mStateMachine.mState != cState_Idle) {
        isStarted = 0;
    } else {
        Actor* actor = sActorMgr->mTable.findById(ownerId);
        Actor* owner = sead::DynamicCast<Actor>(actor);
        if (owner) {
            s32 actorId = getActorId();
            if (actorId != cActorId_ObjOctorokRock) {
                s32 actorId2 = getActorId();
                if (actorId2 == cActorId_ObjSlarokRock) owner->playSEAt("SE_Slarok_SHOT", position, NULL);
            } else {
                owner->playSEAt("SE_Octorok_SHOT", position, NULL);
            }
        }
        mPosition = *position;
        mAngle = angle;
        mStateMachine.change(cState_Move);
        isStarted = 1;
    }
    return isStarted;
}

void ObjOctorokRock::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1008, NULL, NULL);
    mPosition.setAdd(mPosition, mVelocity);
    mRollAngle = sOctorokRockRollSpeed + mRollAngle;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mRollAngle, mAngle, &mPosition);
    mModel->updateMatrix();
    CollisionShape* shape = mShape;
    if (!shape || !mCollider->mIsEnabled) return;
    shape->mPosition = mPosition;
    mShape->update();
}

bool ObjOctorokRock::onAttackContact(ContactInfo* contact)
{
    HitAttr* attr;
    s32 result;
    s32 otherId = contact->mOtherId;
    if (otherId != mParentId) {
        Actor* actor = sActorMgr->mTable.findById(otherId);
        if (actor && mParentId != actor->mParentId) {
            ActorProfile* profile = actor->mProfile;
            if (profile && profile->mId == cActorId_ObjOctorokRock) {
                ObjOctorokRock* otherRock = sead::DynamicCast<ObjOctorokRock>(actor);
                if (otherRock) {
                    if (!sActorMgr->mTable.findById(otherRock->mParentId)) {
                        otherRock->mIsDead = true;
                    } else {
                        otherRock->mStateMachine.change(cState_Break);
                    }
                    ((EventPlayerHost&)*otherRock).playBreak();
                    playSE(sead::SafeString("SE_OctorokRock_BREAK"), NULL);
                    if (!sActorMgr->mTable.findById(mParentId)) goto L5B;
                    goto L55;
                }
            }
            attr = contact->mQueryAttr;
            if (!attr) return true;
            if ((u16)attr->mWeapon == 4) {
                if (sActorMgr->mTable.findById(mParentId)) goto L55;
            } else {
                if ((u8)attr->mLayer != 2) return true;
                if (sActorMgr->mTable.findById(mParentId)) goto L55;
            }
        L5B:;
            mIsDead = true;
            goto L5C;
        L55:;
            mStateMachine.change(cState_Break);
        L5C:;
            ((EventPlayerHost&)*this).playBreak();
            playSE(sead::SafeString("SE_OctorokRock_BREAK"), NULL);
            result = 1;
            return result;
        }
        return true;
    }
    result = 0;
    return result;
}

void ObjOctorokRock::executeIdle()
{
    u32 time = mIdleTimer.mTime;
    if (mIdleTimer.mDuration > time) {
        mIdleTimer.mTime = (s32)time + 1;
    } else {
        Actor* actor = sActorMgr->mTable.findById(mParentId);
        if (actor) {
            Actor* owner = sead::DynamicCast<Actor>(actor);
            mPosition = owner->mPosition;
        }
        mIdleTimer.mDuration = 0x78;
        mIdleTimer.mRate = 0.008333334f;
        mIdleTimer.mTime = 0;
    }
}

void ObjOctorokRock::executeMove()
{
    if (!mStartsInWall) {
        if (!isSphereInView(sWorldRenderer, &mPosition, 1.0f)) {
            if (!sActorMgr->mTable.findById(mParentId)) {
                mIsDead = true;
                return;
            }
            mStateMachine.change(cState_Idle);
            return;
        }
        if (moveAndCollide(&mMoveOffset, 0xD9F, 0.2f) == 0 || ((CarryObject*)this)->func_00521054() != 0) return;
        if (sActorMgr->mTable.findById(mParentId)) goto L12;
    } else if (sActorMgr->mTable.findById(mParentId)) {
        goto L12;
    }
    mIsDead = true;
    goto L19;
L12:;
    mStateMachine.change(cState_Break);
L19:;
    ((EventPlayerHost&)*this).playBreak();
    playSE(sead::SafeString("SE_OctorokRock_BREAK"), NULL);
}

ObjOctorokRock::ObjOctorokRock(ActorParam* param)
    : Actor(param)
{
    s32 b34;
    mStateMachine.mOwner = NULL;
    s32 v = data_006A23A8;
    s32 v2 = data_006A23AC;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v;
    mHitDelegate.mFunction[1] = v2;
    copy<2>((void*)mAttackDelegate.mFunction, (void*)data_006A23B0);
    mAttackDelegate.mOwner = this;
    mModel = NULL;
    mRollAngle = 0;
    mTimer.mDuration = 1;
    mTimer.mTime = 0;
    mTimer.mRate = 1.0f;
    mIdleTimer.mTime = 0;
    mIdleTimer.mDuration = 0;
    mIdleTimer.mRate = 1.0f;
    mMoveOffset = *&sead::Vector3f::zero;
    mStartsInWall = false;
    ActorModel* actorModel = createActorModel(param->mProfile, 0, 0, 0, 0, 0);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    setDirections(param->mAngleY);
    CollisionShape* collisionShape = createShape(0);
    collisionShape->mPosition = mPosition;
    collisionShape->update();
    mShape = collisionShape;
    s32 v9 = collisionShape->mFlags & ~8;
    collisionShape->mFlags = v9;
    mShape->mFlags = v9 | 0x40000;
    Collider* p = new Collider();
    mCollider = p;
    b34 = mId;
    initCollider(p, mShape, mHitAttr, &b34, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Move, "cState_Move", &ObjOctorokRock::enterMove, &ObjOctorokRock::executeMove, NULL);
    mStateMachine.registerState(cState_Break, "cState_Break", &ObjOctorokRock::enterBreak, &ObjOctorokRock::executeBreak, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ObjOctorokRock::enterIdle, &ObjOctorokRock::executeIdle, &ObjOctorokRock::exitIdle);
    mStateMachine.change(cState_Idle);
    Actor* actor6 = sActorMgr->mTable.findById(param->mParentId);
    if (actor6) {
        actor6 = sead::DynamicCast<Actor>(actor6);
        actor6 = sead::DynamicCast<EnemyOctorok>(actor6);
        addOctorokRock((sead::ListImpl*)((u8*)actor6 + 0x8BC), this);
    }
}

ObjOctorokRock::~ObjOctorokRock()
{

}

void addOctorokRock(sead::ListImpl* rocks, ObjOctorokRock* rock)
{
    if (!rock) return;
    s32 id = rock->mId;
    if (field<s32>(rocks, 0x14) <= rocks->mCount) return;
    s32 node = field<s32>(rocks, 0xC);
    if (node != 0) {
        field<s32>(rocks, 0xC) = field<s32>(node, 0x0);
        field<s32>(node, 0x0) = id;
        field<s32>(node, 0x4) = 0;
        field<s32>(node, 0x8) = 0;
    }
    rocks->mStartEnd.insertFront((sead::ListNode*)(node + 4));
    rocks->mCount++;
}
