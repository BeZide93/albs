#include "Actor/Object/ObjTainonWall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void ObjTainonWall::updateModel()
{
    sead::Vector3f modelPosition;
    f32 x;
    modelPosition.setAdd(mPosition, sTainonWallModelOffset);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, sTainonWallAngleX, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = modelPosition.x;
    model2->mMatrix.m[1][3] = modelPosition.y;
    model2->mMatrix.m[2][3] = modelPosition.z;
    ActorModel* model3 = mModel;
    f32 scale = *mProfile->mBaseScale;
    s32 v2 = model3->mFlags | 0x40000000;
    model3->mScale.x = scale;
    model3->mFlags = v2;
    model3->mScale.y = scale;
    model3->mScale.z = scale;
    mModel->updateMatrix();
}

void ObjTainonWall::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

ObjTainonWall::ObjTainonWall(ActorParam* param)
    : Actor(param)
{
    s32 b4c;
    sead::Vector3f shapePosition;
    mStateMachine.mOwner = NULL;
    mBody = new CollisionBody();
    mShape = createShape(0);
    mModel = createModel(0, 0, 0, true, 0, 0);
    updateModel();
    shapePosition = mPosition;
    shapePosition.setAdd(shapePosition, sTainonWallShapeOffset);
    mShape->mAttribute = 0xE4;
    CollisionShape* shape = mShape;
    shape->mPosition = shapePosition;
    mShape->update();
    mBody->mShape = mShape;
    mBody->update();
    b4c = mId;
    mBody->setOwner(&b4c);
    mBody->mRoom = (u16)mRoom;
    mBody->mShape->mAttribute = 0xE4;
    sCollisionMgr->addStaticBody(mBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjTainonWall::enterStop, &ObjTainonWall::executeStop, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<ObjTainonWall>::Exit* exit = mStateMachine.mExit;
        if (field<s32>(exit, state * 8) == 0) {
            s32 v14 = field<s32>(exit, state * 8 + 0x4);
            if ((v14 & 1) == 0 || v14 == 0) goto LE7;
        }
        (mStateMachine.mOwner->*exit[state])(0);
    }
LE7:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v17 = field<s32>(this, 0x41C);
        vcall<void>(v17, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v17, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<ObjTainonWall>::Enter* enter = mStateMachine.mEnter;
    if (field<s32>(enter, state3 * 8) == 0) {
        s32 v22 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v22 & 1) == 0 || v22 == 0) return;
    }
    (mStateMachine.mOwner->*enter[state3])();
}

ObjTainonWall::~ObjTainonWall()
{

}
