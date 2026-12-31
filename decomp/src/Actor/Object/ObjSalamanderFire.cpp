#include "Actor/Object/ObjSalamanderFire.hpp"

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006A292C[];

bool ObjSalamanderFire::onHit(ContactInfo* contact)
{
    return mHit->add(NULL, contact);
}

void ObjSalamanderFire::enterFire()
{

}

void ObjSalamanderFire::enterErase()
{
    mIsDead = true;
}

void ObjSalamanderFire::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ObjSalamanderFire::executeFire()
{
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    if (!actor) {
        mStateMachine.change(cState_Erase);
    } else {
        actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)Actor::getRuntimeTypeInfoStatic());
    }
    mHit->reset();
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
    HitInfo* hit = mHit;
    if (hit->mKindMask != 0) {
        HitKind kind = hit->mKind;
        if (kind == cHitKind_Ice || kind == cHitKind_Tornado || kind == cHitKind_Bomber) mStateMachine.change(cState_Erase);
    }
    u32 time = mLifeTimer.mTime;
    if (time < mLifeTimer.mDuration) {
        mLifeTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Erase);
    }
}

ObjSalamanderFire::ObjSalamanderFire(ActorParam* param)
    : Actor(param)
{
    s32 b3c;
    f32 x;
    mStateMachine.mOwner = NULL;
    mHit = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A292C);
    mHitDelegate.mOwner = this;
    mLifeTimer.mDuration = 0xFFFF;
    mLifeTimer.mRate = 0.000015259022f;
    mLifeTimer.mTime = 0;
    CollisionShape* hitShape = createShape(0);
    f32 x9 = mPosition.y + 0.6f;
    f32 z = mPosition.z;
    hitShape->mPosition.x = mPosition.x;
    hitShape->mPosition.y = x9;
    hitShape->mPosition.z = z;
    hitShape->update();
    hitShape->mFlags |= 0x2000;
    mHitShape = hitShape;
    hitShape->mAttribute = 0x160;
    CollisionShape* attackShape = createShape(1);
    f32 z2 = mPosition.z;
    f32 x18 = mPosition.y + 0.6f;
    attackShape->mPosition.x = mPosition.x;
    attackShape->mPosition.y = x18;
    attackShape->mPosition.z = z2;
    attackShape->update();
    mAttackShape = attackShape;
    Collider* p2 = new Collider();
    mCollider = p2;
    b3c = mId;
    initCollider(p2, mAttackShape, mHitAttr, &b3c, mRoom, NULL, 0xFFFF);
    f32 x28 = flt(mArgs[0]);
    (f32&)mLifeTimer.mDuration = x28;
    if (bits(x28) == 0) {
        mLifeTimer.mRate = 0.0f;
    } else {
        mLifeTimer.mRate = 1.0f / (f32)(u32)bits(x28);
    }
    mLifeTimer.mTime = 0;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Fire, "cState_Fire", &ObjSalamanderFire::enterFire, &ObjSalamanderFire::executeFire, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjSalamanderFire::enterErase, &ObjSalamanderFire::executeErase, NULL);
    mStateMachine.change(cState_Fire);
    s16 lifeTime = mArgs[0];
    mLifeTimer.mDuration = lifeTime;
    if (lifeTime == 0) {
        mLifeTimer.mRate = 0.0f;
    } else {
        mLifeTimer.mRate = 1.0f / (f32)(u32)lifeTime;
    }
    mLifeTimer.mTime = 0;
}

ObjSalamanderFire::~ObjSalamanderFire()
{

}
