#include "Actor/Object/MojBossSand.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void MojBossSand::postCalc(s32 result)
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    Actor::postCalc(result);
}

void MojBossSand::enterDone()
{
    mModel->mAlpha = 1.0f;
}

void MojBossSand::enterFall()
{
    mTimer.mDuration = 0x7D;
    mTimer.mRate = 0.008f;
    mTimer.mTime = 0;
    mAlpha = 1.0f;
    mFadeOutSpeed = 0.008f;
}

void MojBossSand::enterHide()
{
    mTimer.mDuration = 0xD2;
    mTimer.mRate = 0.004761905f;
    mTimer.mTime = 0;
    mBody->mIsEnabled = false;
}

void MojBossSand::enterRise()
{
    mTimer.mDuration = 0xC8;
    mTimer.mRate = 0.005f;
    mTimer.mTime = 0;
    mFadeInSpeed = 0.005f;
    mAlpha = 0.0f;
    mBody->mIsEnabled = true;
}

void MojBossSand::enterStay()
{
    updateBody();
}

void MojBossSand::updateBody()
{
    sead::Matrix33f rotation;
    sead::Vector3f bodyPosition;
    f32 y;
    f32 z;
    f32 x;
    s32 isSameRotation;
    s32 flags;
    s32 isSameScale;
    s32 flags3;
    if (mBody->mModel) {
        rotation.m[0][0] = 1.0f;
        rotation.m[0][1] = 0.0f;
        rotation.m[0][2] = 0.0f;
        rotation.m[1][0] = 0.0f;
        rotation.m[1][1] = 1.0f;
        rotation.m[1][2] = 0.0f;
        rotation.m[2][0] = 0.0f;
        rotation.m[2][1] = 0.0f;
        rotation.m[2][2] = 1.0f;
        y = mPosition.y;
        z = mPosition.z;
        bodyPosition.x = mPosition.x;
        bodyPosition.y = y;
        bodyPosition.z = z;
        bodyPosition.y = y + (0.5f - mHalfHeight);
        CollisionModel* model = mBody->mModel;
        x = 1.0f - model->mRotation.m[0][0];
        if (-1.1920929e-7f <= x && x <= 1.1920929e-7f) {
            f32 x2 = 0.0f - model->mRotation.m[0][1];
            if (-1.1920929e-7f <= x2 && x2 <= 1.1920929e-7f) {
                f32 x3 = 0.0f - model->mRotation.m[0][2];
                if (-1.1920929e-7f <= x3 && x3 <= 1.1920929e-7f) {
                    f32 x4 = 0.0f - model->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x4 && x4 <= 1.1920929e-7f) {
                        f32 x5 = 1.0f - model->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x5 && x5 <= 1.1920929e-7f) {
                            f32 x6 = 0.0f - model->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x6 && x6 <= 1.1920929e-7f) {
                                f32 x7 = 0.0f - model->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x7 && x7 <= 1.1920929e-7f) {
                                    f32 x8 = 0.0f - model->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x8 && x8 <= 1.1920929e-7f) {
                                        f32 x9 = 1.0f - model->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x9 && x9 <= 1.1920929e-7f) {
                                            isSameRotation = 1;
                                            goto L76;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        isSameRotation = 0;
    L76:;
        if ((isSameRotation ^ 1) != 0) {
            s32 flags2 = model->mFlags | 8;
            model->mFlags = flags2;
            if (rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
                model->mRotation.m[0][0] = 1.0f;
                model->mRotation.m[0][1] = 0.0f;
                model->mRotation.m[0][2] = 0.0f;
                model->mRotation.m[1][0] = 0.0f;
                model->mRotation.m[1][1] = 1.0f;
                model->mRotation.m[1][2] = 0.0f;
                model->mRotation.m[2][0] = 0.0f;
                model->mRotation.m[2][1] = 0.0f;
                model->mRotation.m[2][2] = 1.0f;
                flags = flags2 & ~4;
            } else {
                copyMatrix(&model->mRotation, &rotation);
                flags = model->mFlags | 4;
            }
            model->mFlags = flags;
        }
        mBody->mModel->setPosition(&bodyPosition);
        CollisionModel* model2 = mBody->mModel;
        f32 x14 = mStartScale.x - model2->mScale.x;
        if (-1.1920929e-7f <= x14 && x14 <= 1.1920929e-7f) {
            f32 x15 = mStartScale.y - model2->mScale.y;
            if (-1.1920929e-7f <= x15 && x15 <= 1.1920929e-7f) {
                f32 x16 = mStartScale.z - model2->mScale.z;
                if (-1.1920929e-7f <= x16 && x16 <= 1.1920929e-7f) {
                    isSameScale = 1;
                    goto LBD;
                }
            }
        }
        isSameScale = 0;
    LBD:;
        if ((isSameScale ^ 1) != 0) {
            model2->mFlags |= 8;
            f32 scaleX = mStartScale.x;
            f32 x18 = scaleX - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x18 && x18 <= 1.1920929e-7f) {
                f32 x19 = mStartScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x19 && x19 <= 1.1920929e-7f) {
                    f32 x20 = mStartScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x20 && x20 <= 1.1920929e-7f) {
                        model2->mScale.x = sead::Vector3f::ones.x;
                        model2->mScale.y = flt((s32)data_007A9258);
                        model2->mScale.z = flt((s32)data_007A925C);
                        flags3 = model2->mFlags & ~2;
                        goto LFE;
                    }
                }
            }
            model2->mScale.x = scaleX;
            model2->mScale.y = mStartScale.y;
            model2->mScale.z = mStartScale.z;
            flags3 = model2->mFlags | 2;
        LFE:;
            model2->mFlags = flags3;
        }
        mBody->update();
    }
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mMatrix.m[0][0] = 1.0f;
    model3->mMatrix.m[0][1] = 0.0f;
    model3->mMatrix.m[0][2] = 0.0f;
    model3->mMatrix.m[1][0] = 0.0f;
    model3->mMatrix.m[1][1] = 1.0f;
    model3->mMatrix.m[1][2] = 0.0f;
    model3->mMatrix.m[2][0] = 0.0f;
    model3->mMatrix.m[2][1] = 0.0f;
    model3->mMatrix.m[2][2] = 1.0f;
    model3->mMatrix.m[0][3] = mPosition.x;
    model3->mMatrix.m[1][3] = mPosition.y;
    model3->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

bool MojBossSand::isInRange()
{
    s32 isInRange = Actor::isInRange();
    ActorModel* model = mModel;
    if (model) model->setVisible(isInRange);
    return isInRange;
}

void MojBossSand::executeDone()
{

}

void MojBossSand::executeFall()
{
    u32 time = mTimer.mTime;
    if (time >= mTimer.mDuration) {
        mStateMachine.change(cState_Hide);
    } else {
        mTimer.mTime = (s32)time + 1;
        mPosition.y -= 0.02f;
        f32 alpha = mAlpha - mFadeOutSpeed;
        mAlpha = alpha;
        mModel->mAlpha = alpha;
    }
    updateBody();
}

void MojBossSand::executeHide()
{
    if (isFlagOn(1)) {
        u32 time = mTimer.mTime;
        if (mTimer.mDuration > time) {
            mTimer.mTime = (s32)time + 1;
        } else {
            mStateMachine.change(cState_Rise);
        }
    }
}

void MojBossSand::executeRise()
{
    u32 time = mTimer.mTime;
    if (time >= mTimer.mDuration) {
        mStateMachine.change(cState_Done);
    } else {
        mTimer.mTime = (s32)time + 1;
        mPosition.y += 0.0252f;
        f32 alpha = mAlpha + mFadeInSpeed;
        mAlpha = alpha;
        mModel->mAlpha = alpha;
    }
    updateBody();
}

void MojBossSand::executeStay()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Fall);
}

MojBossSand::MojBossSand(ActorParam* param)
    : Actor(param)
{
    s32 work;
    f32 x;
    mStateMachine.mOwner = NULL;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
    mModel = NULL;
    mBody = new CollisionBody();
    mHalfHeight = 0.0f;
    mFadeOutSpeed = 0.0f;
    mFadeInSpeed = 0.0f;
    mAlpha = 1.0f;
    ActorModel* actorModel = createActorModel(mProfile, 0, 0, 0, 0, 0);
    mModel = actorModel;
    actorModel->setPriority(0x24);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][0] = 1.0f;
    model->mMatrix.m[0][1] = 0.0f;
    model->mMatrix.m[0][2] = 0.0f;
    model->mMatrix.m[1][0] = 0.0f;
    model->mMatrix.m[1][1] = 1.0f;
    model->mMatrix.m[1][2] = 0.0f;
    model->mMatrix.m[2][0] = 0.0f;
    model->mMatrix.m[2][1] = 0.0f;
    model->mMatrix.m[2][2] = 1.0f;
    model->mMatrix.m[0][3] = param->mPosition.x;
    model->mMatrix.m[1][3] = param->mPosition.y;
    model->mMatrix.m[2][3] = param->mPosition.z;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = param->mScale;
    mModel->updateMatrix();
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 5;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Stay, "cState_Stay", &MojBossSand::enterStay, &MojBossSand::executeStay, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &MojBossSand::enterFall, &MojBossSand::executeFall, NULL);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojBossSand::enterHide, &MojBossSand::executeHide, NULL);
    mStateMachine.registerState(cState_Rise, "cState_Rise", &MojBossSand::enterRise, &MojBossSand::executeRise, NULL);
    mStateMachine.registerState(cState_Done, "cState_Done", &MojBossSand::enterDone, &MojBossSand::executeDone, NULL);
    mStateMachine.change(cState_Stay);
    if (isFlagOn(1)) {
        mPosition.y = mPosition.y - 2.5f + 5.04f;
        mStateMachine.change(cState_Done);
    }
    mBody->loadModel("Actor/BossSand.kcl");
    mHalfHeight = getShapeHalfSize(0, 1);
    updateBody();
    work = mId;
    mBody->setOwner(&work);
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mBody, 0);
    H3dMaterialState* states = mModel->mMaterialStates->mStates;
    if (states) states->mFlags |= 0x400;
}

MojBossSand::~MojBossSand()
{

}
