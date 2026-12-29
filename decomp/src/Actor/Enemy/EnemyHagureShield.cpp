#include "Actor/Enemy/EnemyHagureShield.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Boss/EnemyJewelRockJointCallback.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "Types.hpp"

void EnemyHagureShield::updateModelMatrix()
{
    sead::Matrix33f matrix;
    sead::Matrix33f rotation;
    mAngleX = mAngleSpeedX + mAngleX;
    mAngle = mAngleSpeedY + mAngle;
    s32 angleZ = mAngleZ + mAngleSpeedZ;
    mAngleZ = angleZ;
    makeRotationXYZ(&rotation, mAngleX, mAngle, angleZ);
    copyRotation(&matrix, &mBaseMatrix);
    multiplyMatrix(&matrix, &matrix, &rotation);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, &matrix, &mPosition);
    mModel->updateMatrix();
}

void EnemyHagureShield::enterMove()
{
    f32 y;
    mLifeTimer.mDuration = 0x32;
    mLifeTimer.mRate = 0.02f;
    mLifeTimer.mTime = 0;
    mVelocity.y = 2.0f;
    f32 x = mPosition.x;
    y = mPosition.y;
    mMoveStartPosition.z = mPosition.z;
    mMoveStartPosition.x = x;
    mMoveStartPosition.y = y;
}

void EnemyHagureShield::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mPosition.setAdd(mPosition, mVelocity);
    updateModelMatrix();
    updateModel(NULL, 0);
}

void EnemyHagureShield::executeMove()
{
    u32 time = mLifeTimer.mTime;
    if (time >= mLifeTimer.mDuration) {
        mEnemyFlags |= 0x1000;
        return;
    }
    mLifeTimer.mTime = (s32)time + 1;
    unk91C = 0.2f;
    f32 y = mVelocity.y;
    setVelocity(mAngle, -0.2f);
    mVelocity.y = y;
    mAngleSpeedX = sEnemyHagureShieldAngleSpeedX;
    mAngleSpeedY = sEnemyHagureShieldAngleSpeedY;
    mAngleSpeedZ = sEnemyHagureShieldAngleSpeedZ;
    applyGravity(&mVelocity.y, true, getGravity());
    stopFall(&mVelocity.y);
}

EnemyHagureShield::EnemyHagureShield(ActorParam* param)
    : EnemyBase(param, &sEnemyHagureShieldParam)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    mMoveStartPosition.x = mPosition.x;
    mMoveStartPosition.y = y;
    mMoveStartPosition.z = z;
    nn::math::MTX34Copy(&mBaseMatrix, &sZeroMatrix34);
    unk91C = 0.0f;
    mAngleX = 0;
    mAngleZ = 0;
    mAngleSpeedX = 0;
    mAngleSpeedY = 0;
    mAngleSpeedZ = 0;
    mLifeTimer.mTime = 0;
    mLifeTimer.mDuration = 0;
    mLifeTimer.mRate = 1.0f;
    mEnemyFlags &= ~0x400;
    updateModelMatrix();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyHagureShield::enterMove, &EnemyHagureShield::executeMove, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<EnemyHagureShield>::Exit* exit = mStateMachine.mExit;
        s32 v4 = field<s32>(exit, state * 8);
        if (v4 == 0) {
            s32 v5 = field<s32>(exit, state * 8 + 0x4);
            if ((v5 & 1) == 0 || v5 == 0) goto LC1;
        }
        s32 v6 = field<s32>(exit, state * 8 + 0x4);
        s32 v7 = (s32)((u8*)mStateMachine.mOwner + (v6 >> 1));
        if ((v6 & 1) != 0) v4 = field<s32>(v4, field<s32>(v7, 0x0));
        ((void (*)(s32, s32))v4)(v7, 0);
    }
LC1:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v10 = field<s32>(this, 0x8C8);
        vcall<void>(v10, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v10, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<EnemyHagureShield>::Enter* enter = mStateMachine.mEnter;
    s32 v15 = field<s32>(enter, state3 * 8);
    if (v15 == 0) {
        s32 v16 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v16 & 1) == 0 || v16 == 0) return;
    }
    s32 v17 = field<s32>(enter, state3 * 8 + 0x4);
    s32 v18 = (s32)((u8*)mStateMachine.mOwner + (v17 >> 1));
    if ((v17 & 1) != 0) v15 = field<s32>(v15, field<s32>(v18, 0x0));
    ((void (*)(s32))v15)(v18);
}

EnemyHagureShield::~EnemyHagureShield()
{

}
