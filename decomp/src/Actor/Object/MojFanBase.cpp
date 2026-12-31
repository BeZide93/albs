#include "Actor/Object/MojFanBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojFanBase::enterOff()
{

}

void MojFanBase::enterToOn()
{
    s16 args = mArgs[2];
    mDelayTimer.mDuration = args;
    if (args == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mDelayTimer.mTime = 0;
}

void MojFanBase::enterToOff()
{
    s16 args = mArgs[2];
    mDelayTimer.mDuration = args;
    if (args == 0) {
        mDelayTimer.mRate = 0.0f;
    } else {
        mDelayTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mDelayTimer.mTime = 0;
}

void MojFanBase::executeOn()
{
    AnimTrack* tracks = mAnimator->mTracks;
    f32 speed = tracks->mSpeed + 0.007f;
    if (speed > 1.0f) speed = 1.0f;
    tracks->mSpeed = speed;
    if (mFlagNums[0] != 0 && (mIsFlagInverted || !isFlagOn(0)) && (mIsFlagInverted != 1 || isFlagOn(0))) mStateMachine.change(cState_ToOff);
}

void MojFanBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void MojFanBase::executeOff()
{
    AnimTrack* tracks = mAnimator->mTracks;
    f32 speed = tracks->mSpeed - 0.006f;
    if (speed < 0.0f) speed = 0.0f;
    tracks->mSpeed = speed;
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) mStateMachine.change(cState_ToOn);
}

void MojFanBase::executeToOn()
{
    u32 time = mDelayTimer.mTime;
    if (time < mDelayTimer.mDuration) {
        mDelayTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_On);
}

MojFanBase::MojFanBase(ActorParam* param)
    : Actor(param)
{
    s32 b128;
    s32 b124;
    sead::Matrix33f matrix;
    AnimRequest animRequest;
    s32 b8c[19];
    f32 x;
    s32 actorId6;
    s32 v24;
    s32 v25;
    CollisionModel* model3;
    f32 x65;
    s32 v32;
    s32 v34;
    CollisionModel* model4;
    f32 x78;
    s32 v37;
    s32 v38;
    const char* p3;
    mStateMachine.mOwner = NULL;
    b124 = 0;
    mModel = createModel(0, 0, 0, true, b124, 0);
    mAnimator = NULL;
    mCollisionBody = NULL;
    mDelayTimer.mTime = 0;
    mDelayTimer.mDuration = 0;
    mDelayTimer.mRate = 1.0f;
    mIsFlagInverted = (u16)param->mArgs[1] != 0 ? 1 : 0;
    unk44C = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = param->mScale;
    mAnimator = new Animator(1, sEmptyString, 1);
    s32 actorId = getActorId();
    if (actorId != cActorId_MojOutFanS) {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MojOutFanL) {
            s32 actorId3 = getActorId();
            ModelResource* modelResources = mProfile->mModelResources[0];
            if (actorId3 != cActorId_MojFanS) {
                mAnimator->loadResource_00169688(0, "FanL", modelResources);
            } else {
                mAnimator->loadResource_00169688(0, "FanS", modelResources);
            }
        } else {
            mAnimator->loadResource_00169688(0, "FanLWind", mProfile->mModelResources[0]);
        }
    } else {
        mAnimator->loadResource_00169688(0, "FanSWind", mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    s32 actorId4 = getActorId();
    if (actorId4 != cActorId_MojFanS) {
        s32 actorId5 = getActorId();
        if (actorId5 != cActorId_MojFanL) goto L1E4;
    }
    mCollisionBody = new CollisionBody();
    actorId6 = getActorId();
    if (actorId6 != cActorId_MojFanL) {
        p3 = "Actor/FanS.kcl";
        v24 = (s32)b8c + 0xC;
        v25 = 64;
        field<s32>(b8c, 0x4) = v24;
        field<s32>(b8c, 0x8) = v25;
    } else {
        p3 = "Actor/FanL.kcl";
        v24 = (s32)b8c + 0xC;
        v25 = 64;
        field<s32>(b8c, 0x4) = v24;
        field<s32>(b8c, 0x8) = v25;
    }
    field<u8>(v25, v24 - 0x1) = 0;
    field<s32>(b8c, 0x0) = (s32)data_006F6FE8;
    field<u8>(b8c, 0xC) = 0;
    ((sead::BufferedSafeString*)b8c)->formatV(p3, args_at(&b124));
    mCollisionBody->loadModel(*(sead::SafeString*)b8c);
    makeRotationXYZ(&matrix, param->mAngleX, param->mAngleY, param->mAngleZ);
    model3 = mCollisionBody->mModel;
    x65 = matrix.m[0][0] - model3->mRotation.m[0][0];
    if (-1.1920929e-7f <= x65 && x65 <= 1.1920929e-7f) {
        f32 x66 = matrix.m[0][1] - model3->mRotation.m[0][1];
        if (-1.1920929e-7f <= x66 && x66 <= 1.1920929e-7f) {
            f32 x67 = matrix.m[0][2] - model3->mRotation.m[0][2];
            if (-1.1920929e-7f <= x67 && x67 <= 1.1920929e-7f) {
                f32 x68 = matrix.m[1][0] - model3->mRotation.m[1][0];
                if (-1.1920929e-7f <= x68 && x68 <= 1.1920929e-7f) {
                    f32 x69 = matrix.m[1][1] - model3->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x69 && x69 <= 1.1920929e-7f) {
                        f32 x70 = matrix.m[1][2] - model3->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x70 && x70 <= 1.1920929e-7f) {
                            f32 x71 = matrix.m[2][0] - model3->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x71 && x71 <= 1.1920929e-7f) {
                                f32 x72 = matrix.m[2][1] - model3->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x72 && x72 <= 1.1920929e-7f) {
                                    f32 x73 = matrix.m[2][2] - model3->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x73 && x73 <= 1.1920929e-7f) {
                                        v32 = 1;
                                        goto L14A;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v32 = 0;
L14A:;
    if ((v32 ^ 1) != 0) {
        s32 v33 = model3->mFlags | 8;
        model3->mFlags = v33;
        if (bits(matrix.m[0][0]) == 0x3F800000 && matrix.m[0][1] == 0.0f && matrix.m[0][2] == 0.0f && matrix.m[1][0] == 0.0f && bits(matrix.m[1][1]) == 0x3F800000 && matrix.m[1][2] == 0.0f && matrix.m[2][0] == 0.0f && matrix.m[2][1] == 0.0f && bits(matrix.m[2][2]) == 0x3F800000) {
            model3->mRotation.m[0][0] = 1.0f;
            model3->mRotation.m[0][1] = 0.0f;
            model3->mRotation.m[0][2] = 0.0f;
            v34 = v33 & ~4;
            model3->mRotation.m[1][0] = 0.0f;
            model3->mRotation.m[1][1] = 1.0f;
            model3->mRotation.m[1][2] = 0.0f;
            model3->mRotation.m[2][0] = 0.0f;
            model3->mRotation.m[2][1] = 0.0f;
            model3->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model3->mRotation, &matrix);
            v34 = model3->mFlags | 4;
        }
        model3->mFlags = v34;
    }
    mCollisionBody->mModel->setPosition(&mPosition);
    model4 = mCollisionBody->mModel;
    x78 = param->mScale.x - model4->mScale.x;
    if (-1.1920929e-7f <= x78 && x78 <= 1.1920929e-7f) {
        f32 x79 = param->mScale.y - model4->mScale.y;
        if (-1.1920929e-7f <= x79 && x79 <= 1.1920929e-7f) {
            f32 x80 = param->mScale.z - model4->mScale.z;
            if (-1.1920929e-7f <= x80 && x80 <= 1.1920929e-7f) {
                v37 = 1;
                goto L193;
            }
        }
    }
    v37 = 0;
L193:;
    if ((v37 ^ 1) != 0) {
        model4->mFlags |= 8;
        f32 x81 = param->mScale.x;
        f32 x82 = x81 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x82 && x82 <= 1.1920929e-7f) {
            f32 x83 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x83 && x83 <= 1.1920929e-7f) {
                f32 x84 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x84 && x84 <= 1.1920929e-7f) {
                    model4->mScale.x = sead::Vector3f::ones.x;
                    model4->mScale.y = flt((s32)data_007A9258);
                    model4->mScale.z = flt((s32)data_007A925C);
                    v38 = model4->mFlags & ~2;
                    goto L1D4;
                }
            }
        }
        model4->mScale.x = x81;
        model4->mScale.y = param->mScale.y;
        model4->mScale.z = param->mScale.z;
        v38 = model4->mFlags | 2;
    L1D4:;
        model4->mFlags = v38;
    }
    b128 = mId;
    mCollisionBody->setOwner(&b128);
    mCollisionBody->mRoom = (u16)mRoom;
    mCollisionBody->update();
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
L1E4:;
    ActorModel* model5 = mModel;
    model5->setPriority(0x24);
    mFlags |= 2;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Off, "cState_Off", &MojFanBase::enterOff, &MojFanBase::executeOff, NULL);
    mStateMachine.registerState(cState_ToOn, "cState_ToOn", &MojFanBase::enterToOn, &MojFanBase::executeToOn, NULL);
    mStateMachine.registerState(cState_On, "cState_On", &MojFanBase::enterOn, &MojFanBase::executeOn, NULL);
    mStateMachine.registerState(cState_ToOff, "cState_ToOff", &MojFanBase::enterToOff, &MojFanBase::executeToOff, NULL);
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) {
        mAnimator->mTracks->mSpeed = 1.0f;
        mStateMachine.change(cState_On);
    } else {
        mAnimator->mTracks->mSpeed = 0.0f;
        mStateMachine.change(cState_Off);
    }
}
