#include "Actor/Object/ObjSandNeedle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "Types.hpp"

extern s32 data_006A2964;
extern s32 data_006A2968;
extern s32 data_006A29A4;
extern s32 data_006A29A8;
extern s32 data_006A29B4;
extern s32 data_006A29B8;

void ObjSandNeedle::updateShape()
{
    sead::Vector3f center;
    sead::Vector3f offset;
    f32 halfHeight = mSize.y * 0.5f;
    offset.x = 0.0f;
    offset.y = halfHeight;
    offset.z = 0.0f;
    center.setAdd(mPosition, offset);
    CollisionShape* shape = mShape;
    shape->mPosition = center;
    mShape->update();
}

void ObjSandNeedle::enterDestroy()
{
    sCollisionMgr->removeCollider(&mCollider);
    CollisionBody* body = mBody;
    if (!body) return;
    sCollisionMgr->removeBody(body);
}

// With a delay the needle comes out that many frames later.
s32 ObjSandNeedle::create(s32 ownerId, sead::Vector3f* position, s32 delay, bool isLong, f32 size, f32 height)
{
    s32 param[178];
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mAngleZ = 0;
    ((ActorParam*)param)->mAngleX = 0;
    ((ActorParam*)param)->mPlacementType = 0;
    ((ActorParam*)param)->mParentId = 0;
    field<s32>(((ActorParam*)param), 0x2C0) = 0;
    ((ActorParam*)param)->reset();
    ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjSandNeedle);
    f32 x = position->x;
    f32 y = position->y;
    f32 z = position->z;
    ((ActorParam*)param)->mAngleY = 0;
    ((ActorParam*)param)->mPosition.x = x;
    ((ActorParam*)param)->mPosition.y = y;
    ((ActorParam*)param)->mPosition.z = z;
    ((ActorParam*)param)->mScale.x = size;
    ((ActorParam*)param)->mScale.y = height;
    ((ActorParam*)param)->mScale.z = size;
    ((ActorParam*)param)->mRoom = sMapMgr->getCurrentRoom();
    ((ActorParam*)param)->mParentId = ownerId;
    ((ActorParam*)param)->mFloatArg = isLong ? 1.0f : 0.0f;
    ActorBase* actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
    ObjSandNeedle* objSandNeedle = sead::DynamicCast<ObjSandNeedle>(actorBase);
    ObjSandNeedle* needle = objSandNeedle ? objSandNeedle : objSandNeedle;
    if ((u8)needle->mStateMachine.mState == 0) {
        if (delay == 0) {
            needle->mStateMachine.change(ObjSandNeedle::cState_Exist);
        } else {
            needle->mTimer.mDuration = delay;
            needle->mTimer.mRate = 1.0f / (f32)(u32)delay;
            needle->mTimer.mTime = 0;
        }
    }
    return actorBase->mId;
}

bool ObjSandNeedle::onContact()
{
    return true;
}

void ObjSandNeedle::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

bool ObjSandNeedle::onHit(ContactInfo* contact)
{
    return true;
}

void ObjSandNeedle::executeWait()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_Exist);
}

ObjSandNeedle::ObjSandNeedle(ActorParam* param)
    : Actor(param)
{
    s32 b1034;
    s32 b34;
    s32 v = data_006A2964;
    s32 v2 = data_006A2968;
    mBodyDelegate.mOwner = this;
    mBodyDelegate.mFunction[0] = v;
    mBodyDelegate.mFunction[1] = v2;
    mStateMachine.mOwner = NULL;
    mBody = NULL;
    mShape = createShape(0);
    mOwnerId = 0;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    unk4CC = 0;
    unk4D0 = 0;
    unk4D4 = 0;
    mIsColliderAdded = false;
    mHitDelegate.mOwner = NULL;
    s32 v4 = data_006A29B4;
    s32 v5 = data_006A29B8;
    mHitDelegate.mFunction[0] = v4;
    mHitDelegate.mFunction[1] = v5;
    mIsLong = param->mFloatArg != 0.0f ? 1 : 0;
    mSize = param->mScale;
    mAngle = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjSandNeedle::enterWait, &ObjSandNeedle::executeWait, NULL);
    mStateMachine.registerState(cState_Exist, "cState_Exist", &ObjSandNeedle::enterExist, &ObjSandNeedle::executeExist, NULL);
    mStateMachine.registerState(cState_Destroy, "cState_Destroy", &ObjSandNeedle::enterDestroy, &ObjSandNeedle::executeDestroy, NULL);
    CollisionShape* shape = mShape;
    shape->mFlags |= 0x60000;
    mCollider.mShape = mShape;
    b34 = mId;
    mCollider.setOwner(&b34);
    HitAttr* hitAttr = getHitAttr(0);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    mOwnerId = param->mParentId;
    mStateMachine.change(cState_Wait);
    HitAttr* hitAttr3 = getHitAttr(0);
    s32 v10 = data_006A29A4;
    s32 v11 = data_006A29A8;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v10;
    mHitDelegate.mFunction[1] = v11;
    b1034 = mId;
    initCollider(&mCollider, mShape, hitAttr3, &b1034, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    sCollisionMgr->removeCollider(&mCollider);
    mLayer = hitAttr3->mLayer;
    updateShape();
}

ObjSandNeedle::~ObjSandNeedle()
{

}
