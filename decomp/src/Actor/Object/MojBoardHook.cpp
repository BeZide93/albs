#include "Actor/Object/MojBoardHook.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void MojBoardHook::enterWait()
{

}

void MojBoardHook::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void MojBoardHook::executeWait()
{

}

MojBoardHook::MojBoardHook(ActorParam* param)
    : Actor(param)
{
    s32 string[19];
    f32 x;
    s32 hasSameRotation;
    s32 flags;
    s32 hasSameScale;
    s32 scaleFlags;
    s32 v37;
    s32 v38;
    mStateMachine.mOwner = NULL;
    ((sead::FormatFixedSafeString<64>*)string)->mStringTop = NULL;
    field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0) = 1;
    ((sead::FormatFixedSafeString<64>*)string)->mBufferSize = 0;
    mModel = createModel(0, 0, 0, field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x0), (s32)((sead::FormatFixedSafeString<64>*)string)->mStringTop, ((sead::FormatFixedSafeString<64>*)string)->mBufferSize);
    mCollisionBody = new CollisionBody();
    copy<3>(((sead::FormatFixedSafeString<64>*)string), &param->mAngleX);
    makeMatrixXYZ((sead::Matrix34f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[12], (s32*)((sead::FormatFixedSafeString<64>*)string), &mPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    copyMatrix(&model->mMatrix, (sead::Matrix34f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[12]);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = param->mScale;
    ActorModel* model3 = mModel;
    model3->setPriority(0x24);
    if (mCollisionBody) {
        new (((sead::FormatFixedSafeString<64>*)string)) sead::FormatFixedSafeString<64>("Actor/BoardHook.kcl");
        mCollisionBody->loadModel((*(sead::FormatFixedSafeString<64>*)string));
        makeRotationXYZ((sead::Matrix33f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[4], param->mAngleX, param->mAngleY, param->mAngleZ);
        CollisionModel* model4 = mCollisionBody->mModel;
        f32 x29 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x10) - model4->mRotation.m[0][0];
        if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
            f32 x30 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x14) - model4->mRotation.m[0][1];
            if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                f32 x31 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x18) - model4->mRotation.m[0][2];
                if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                    f32 x32 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x1C) - model4->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                        f32 x33 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x20) - model4->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x33 && x33 <= 1.1920929e-7f) {
                            f32 x34 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x24) - model4->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x34 && x34 <= 1.1920929e-7f) {
                                f32 x35 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x28) - model4->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x35 && x35 <= 1.1920929e-7f) {
                                    f32 x36 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x2C) - model4->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x36 && x36 <= 1.1920929e-7f) {
                                        f32 x37 = field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x30) - model4->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x37 && x37 <= 1.1920929e-7f) {
                                            hasSameRotation = 1;
                                            goto LB6;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        hasSameRotation = 0;
    LB6:;
        if ((hasSameRotation ^ 1) != 0) {
            s32 v12 = model4->mFlags | 8;
            model4->mFlags = v12;
            if (field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x10) == 0x3F800000 && field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x14) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x18) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x1C) == 0.0f && field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x20) == 0x3F800000 && field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x24) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x28) == 0.0f && field<f32>(((sead::FormatFixedSafeString<64>*)string), 0x2C) == 0.0f && field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x30) == 0x3F800000) {
                model4->mRotation.m[0][0] = 1.0f;
                model4->mRotation.m[0][1] = 0.0f;
                model4->mRotation.m[0][2] = 0.0f;
                flags = v12 & ~4;
                model4->mRotation.m[1][0] = 0.0f;
                model4->mRotation.m[1][1] = 1.0f;
                model4->mRotation.m[1][2] = 0.0f;
                model4->mRotation.m[2][0] = 0.0f;
                model4->mRotation.m[2][1] = 0.0f;
                model4->mRotation.m[2][2] = 1.0f;
            } else {
                copyMatrix(&model4->mRotation, (sead::Matrix33f*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[4]);
                flags = model4->mFlags | 4;
            }
            model4->mFlags = flags;
        }
        mCollisionBody->mModel->setPosition(&mPosition);
        CollisionModel* model5 = mCollisionBody->mModel;
        f32 x42 = param->mScale.x - model5->mScale.x;
        if (-1.1920929e-7f <= x42 && x42 <= 1.1920929e-7f) {
            f32 x43 = param->mScale.y - model5->mScale.y;
            if (-1.1920929e-7f <= x43 && x43 <= 1.1920929e-7f) {
                f32 x44 = param->mScale.z - model5->mScale.z;
                if (-1.1920929e-7f <= x44 && x44 <= 1.1920929e-7f) {
                    hasSameScale = 1;
                    goto L101;
                }
            }
        }
        hasSameScale = 0;
    L101:;
        if ((hasSameScale ^ 1) != 0) {
            model5->mFlags |= 8;
            f32 x45 = param->mScale.x;
            f32 x46 = x45 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x46 && x46 <= 1.1920929e-7f) {
                f32 x47 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x47 && x47 <= 1.1920929e-7f) {
                    f32 x48 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x48 && x48 <= 1.1920929e-7f) {
                        model5->mScale.x = sead::Vector3f::ones.x;
                        model5->mScale.y = flt((s32)data_007A9258);
                        model5->mScale.z = flt((s32)data_007A925C);
                        scaleFlags = model5->mFlags & ~2;
                        goto L149;
                    }
                }
            }
            model5->mScale.x = x45;
            model5->mScale.y = param->mScale.y;
            model5->mScale.z = param->mScale.z;
            scaleFlags = model5->mFlags | 2;
        L149:;
            model5->mFlags = scaleFlags;
        }
        field<s32>(((sead::FormatFixedSafeString<64>*)string), 0x38) = mId;
        mCollisionBody->setOwner((s32*)&((sead::FormatFixedSafeString<64>*)string)->mBuffer[44]);
        mCollisionBody->mRoom = (u16)mRoom;
        mCollisionBody->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 2);
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 1;
    mStateMachine.initialize(this, 1);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojBoardHook::enterWait, &MojBoardHook::executeWait, NULL);
    s8 state = mStateMachine.mState;
    if (state != -1) {
        StateMachine<MojBoardHook>::Exit* exit = mStateMachine.mExit;
        s32 v24 = field<s32>(exit, state * 8);
        if (v24 == 0) {
            s32 v25 = field<s32>(exit, state * 8 + 0x4);
            if ((v25 & 1) == 0 || v25 == 0) goto L1E9;
        }
        s32 v26 = field<s32>(exit, state * 8 + 0x4);
        s32 v27 = (s32)((u8*)mStateMachine.mOwner + (v26 >> 1));
        if ((v26 & 1) != 0) v24 = field<s32>(v24, field<s32>(v27, 0x0));
        ((void (*)(s32, s32))v24)(v27, 0);
    }
L1E9:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state2 = (u8)mStateMachine.mState;
    mStateMachine.mState = 0;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state2;
    if (events) {
        s32 v30 = field<s32>(this, 0x418);
        vcall<void>(v30, 0x8);
        mStateMachine.mEvents->start((const char*)field<s32>(v30, 0x4));
    }
    s8 state3 = mStateMachine.mState;
    StateMachine<MojBoardHook>::Enter* enter = mStateMachine.mEnter;
    s32 v35 = field<s32>(enter, state3 * 8);
    if (v35 == 0) {
        s32 v36 = field<s32>(enter, state3 * 8 + 0x4);
        if ((v36 & 1) == 0 || v36 == 0) goto L214;
    }
    v37 = field<s32>(enter, state3 * 8 + 0x4);
    v38 = (s32)((u8*)mStateMachine.mOwner + (v37 >> 1));
    if ((v37 & 1) != 0) v35 = field<s32>(v35, field<s32>(v38, 0x0));
    ((void (*)(s32))v35)(v38);
L214:;
    CollisionBody* collisionBody7 = mCollisionBody;
    if (collisionBody7) {
        collisionBody7->mModel->setPosition(&mPosition);
        mCollisionBody->update();
    }
}

MojBoardHook::~MojBoardHook()
{

}
