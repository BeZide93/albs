#include "Actor/Object/MojMokuzou.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Matrix34.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_0069D4C4[];

void MojMokuzou::enterWait()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

bool MojMokuzou::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (!otherAttr || mHitCooldown > 0 || otherAttr->mHitKind != cHitKind_Sword) return false;
    mHitCooldown = 0x1E;
    return true;
}

void MojMokuzou::calc()
{
    s32 cooldown = mHitCooldown - 1;
    if (cooldown < 0) cooldown = 0;
    mHitCooldown = cooldown;
    checkHitInRoom(mBodyShape, (ContactDelegate*)&mHitDelegate, 0x202, NULL, NULL);
    mStateMachine.execute();
}

void MojMokuzou::executeWait()
{

}

MojMokuzou::MojMokuzou(ActorParam* param)
    : Actor(param), mCollisionBody(new CollisionBody()), mBodyShape(createShape(0)), mShadow(createShadow(0))
{
    s32 b4c;
    f32 x;
    s32 v24;
    s32 v25;
    mModel = NULL;
    mStateMachine.mOwner = NULL;
    mHitCooldown = 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D4C4);
    mHitDelegate.mOwner = this;
    mModel = createModel(1, 0, 0, true, 0, 0);
    mCollisionBody->mShape = mBodyShape;
    b4c = mId;
    mCollisionBody->setOwner(&b4c);
    mCollisionBody->mShape->mAttribute = 0x64;
    mCollisionBody->update();
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojMokuzou::enterWait, &MojMokuzou::executeWait, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojMokuzou>::Exit* exit = mStateMachine.mExit;
        s32 v11 = field<s32>(exit, state * 8);
        if (v11 == 0) {
            s32 v12 = field<s32>(exit, state * 8 + 0x4);
            if ((v12 & 1) == 0 || v12 == 0) goto LDE;
        }
        s32 v13 = field<s32>(exit, state * 8 + 0x4);
        s32 v14 = (s32)((u8*)mStateMachine.mOwner + (v13 >> 1));
        if ((v13 & 1) != 0) v11 = field<s32>(v11, field<s32>(v14, 0x0));
        ((void (*)(s32, s32))v11)(v14, 0);
    }
LDE:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v17 = field<s32>(this, 0x428);
        vcall<void>(v17, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v17, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<MojMokuzou>::Enter* enter = mStateMachine.mEnter;
    s32 v22 = field<s32>(enter, state3 * 8);
    if (v22 == 0) {
        s32 v23 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v23 & 1) == 0 || v23 == 0) goto L109;
    }
    v24 = field<s32>(enter, state3 * 8 + 0x4);
    v25 = (s32)((u8*)mStateMachine.mOwner + (v24 >> 1));
    if ((v24 & 1) != 0) v22 = field<s32>(v22, field<s32>(v25, 0x0));
    ((void (*)(s32))v22)(v25);
L109:;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = mPosition.x;
    model2->mMatrix.m[1][3] = mPosition.y;
    model2->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}

MojMokuzou::~MojMokuzou()
{

}
