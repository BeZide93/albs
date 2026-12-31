#include "Actor/Object/ObjZoraFire.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyZoraStates2.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/ObjZoraFire_40C.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006A31A8;
extern s32 data_006A31AC;
extern s32 data_006A31B0;
extern s32 data_006A31B4;
extern u8 data_006A31E8[];

bool ObjZoraFire::isInRange()
{
    bool v = Actor::isInRange();
    if (!v) mIsDead = true;
    return v;
}

void ObjZoraFire::enterAttackPlayer()
{

}

void ObjZoraFire::spawn(sead::Vector3f* position, s32 angle, s32 parentId, f32 groundHeight)
{
    s32 param[178];
    f32 x;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjZoraFire);
    ((ActorParam*)param)->mPosition.x = position->x;
    ((ActorParam*)param)->mPosition.y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mParentId = parentId;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mAngleY = angle;
    ((ActorParam*)param)->mFloatArg = groundHeight;
    sActorMgr->requestSpawn(((ActorParam*)param));
}

void ObjZoraFire::checkMove()
{
    sead::Vector3f queryAxis;
    s32 filter[11];
    s32 query[15];
    field<s16>(filter, 0x10) = -1;
    field<s32>(filter, 0x0) = 0;
    field<s32>(filter, 0x4) = 0;
    field<s32>(filter, 0x8) = 0;
    field<s32>(filter, 0xC) = 0;
    field<s32>(filter, 0x14) = 0xFF;
    field<s32>(filter, 0x18) = 0;
    field<s32>(filter, 0x1C) = 0;
    field<s32>(filter, 0x20) = 0;
    field<f32>(filter, 0x24) = 0.0f;
    field<u8>(filter, 0x28) = 0;
    field<u8>(filter, 0x29) = 1;
    memcpy(query, filter, 0x2A);
    field<f32>(query, 0x2C) = 0.5f;
    f32 axisY = 0.0f;
    queryAxis = *&sead::Vector3f::zero;
    f32 height = mPosition.y;
    f32 targetHeight = mTargetHeight;
    field<s32>(query, 0x20) = (s32)&mPrevPosition;
    field<s32>(query, 0x1C) = (s32)&mPosition;
    field<s32>(query, 0x4) = (s32)&mMoveDelegate;
    field<s32>(query, 0x0) = 0;
    if (height < targetHeight) axisY = 1.0f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = axisY;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x14) = 0xD9F;
    sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)query, 0xF, 2.0f, 4.0f);
}

void ObjZoraFire::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

bool ObjZoraFire::onHit(ContactInfo* contact)
{
    s32 isHit = (s32)sActorMgr->mTable.findById(contact->mOtherId);
    Actor* actor = (Actor*)isHit;
    if (actor) {
        s32 actorId = ((Actor*)isHit)->getActorId();
        if (actorId == mParentId) {
            isHit = 0;
        } else {
            s32 actorId2 = actor->getActorId();
            if (actorId2 != cActorId_PlayerObject) {
                HitAttr* queryAttr = contact->mQueryAttr;
                if (!queryAttr || (u8)queryAttr->mLayer != 2) goto L20;
            }
            mStateMachine.change(cState_Erase);
        L20:;
            isHit = 1;
        }
    }
    return isHit;
}

ObjZoraFire::ObjZoraFire(ActorParam* param)
    : Actor(param)
{
    s32 ownerId;
    s32 v = data_006A31A8;
    mMoveDelegate.mFunction[1] = data_006A31AC;
    mMoveDelegate.mListener = &((ObjZoraFire_40C&)*this);
    mMoveDelegate.mFunction[0] = v;
    mStateMachine.mOwner = NULL;
    mCollider = NULL;
    mShape = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A31E8);
    mFirstPosition = *&sead::Vector3f::zero;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mStep.z = sead::Vector3f::zero.z;
    mStep.x = x;
    mStep.y = y;
    s32 hitAttrIndex = 0;
    mHitActorId = 0;
    mTargetHeight = 0.0f;
    s32 parentId = param->mParentId;
    if (parentId != cActorId_EnemyZora && parentId == cActorId_EnemyKu) hitAttrIndex = 1;
    HitAttr* hitAttr = getHitAttr(hitAttrIndex);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    CollisionShape* collisionShape = createShape(0);
    collisionShape->mAttribute = 0x240;
    collisionShape->mFlags |= 0x40000;
    collisionShape->mPosition = mPosition;
    collisionShape->update();
    mShape = collisionShape;
    mCollider = new Collider();
    s32 v7 = data_006A31B0;
    s32 v8 = data_006A31B4;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v7;
    mHitDelegate.mFunction[1] = v8;
    ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    sead::Vector3f* direction = &mCollider->mAttr.mAttackDirection;
    makeVector(direction, param->mAngleY, 1.0f);
    direction->y = 0.0f;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_AttackPlayer, "cState_AttackPlayer", &ObjZoraFire::enterAttackPlayer, &ObjZoraFire::executeAttackPlayer, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjZoraFire::enterErase, &ObjZoraFire::executeErase, NULL);
    mStateMachine.change(cState_AttackPlayer);
    mFirstPosition = mPosition;
    mTargetHeight = param->mFloatArg + 1.8f;
    makeVector(&mStep, param->mAngleY, 0.11f);
    mStep.y = 0.0f;
    playSE(sead::SafeString("SE_ZoraFire_SHOT"), NULL);
}

ObjZoraFire::~ObjZoraFire()
{

}
