#include "Actor/Object/ObjMedusa.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShotKind.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjEnemyFireBall.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006A22E8[];
extern s32 data_006A22F0;
extern s32 data_006A22F4;

bool ObjMedusa::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr && otherAttr->mHitKind == cHitKind_Ice) mStateMachine.change(cState_Stop);
    return false;
}

void ObjMedusa::enterWait()
{
    mShotTimer.mDuration = 0x3C;
    mShotTimer.mRate = 0.016666668f;
    mShotTimer.mTime = 0;
}

void ObjMedusa::updateModel()
{
    sead::Vector3f position;
    f32 x;
    position.setAdd(mPosition, mShakeOffset);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeRotation(&model->mMatrix, 0, mAngle, 0);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mMatrix.m[0][3] = position.x;
    model2->mMatrix.m[1][3] = position.y;
    model2->mMatrix.m[2][3] = position.z;
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mScale.x = 1.0f;
    model3->mScale.y = 1.0f;
    model3->mScale.z = 1.0f;
    mModel->updateMatrix();
}

void ObjMedusa::enterRecover()
{
    mRecoverTimer.mDuration = 0x3C;
    mRecoverTimer.mRate = 0.016666668f;
    mRecoverTimer.mTime = 0;
    mShakeAngle = 0;
    mShakeRate = 0.0f;
}

void ObjMedusa::calc()
{
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
    mStateMachine.execute();
}

void ObjMedusa::executeStop()
{
    s32 freezeFrames = getFreezeFrames();
    if (freezeFrames <= (s32)mStateMachine.mTimer) mStateMachine.change(cState_Recover);
}

void ObjMedusa::executeWait()
{
    sead::Vector3f toPlayer;
    sead::Vector3f shotPosition;
    s32 fireOwnerId;
    sead::Vector3f shotOffset;
    sead::Vector3f vector;
    s32 ownerId;
    f32 x;
    f32 y;
    f32 x4;
    s32 v2;
    if (!isSphereInView(sWorldRenderer, &mPosition, -0.2f)) {
        v2 = 0;
        x4 = 0.016666668f;
        mShotTimer.mDuration = 0x3C;
    } else {
        u32 time = mShotTimer.mTime;
        if (mShotTimer.mDuration > time) {
            mShotTimer.mTime = (s32)time + 1;
            return;
        }
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        f32 heightDiff = playerPosition->y - mPosition.y;
        if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
        if (heightDiff <= 0.1f) {
            vector = *&sead::Vector3f::zero;
            f32 x6 = sead::Vector3f::zero.x;
            y = sead::Vector3f::zero.y;
            shotOffset.z = sead::Vector3f::zero.z;
            shotOffset.x = x6;
            shotOffset.y = y;
            shotPosition = mPosition;
            shotOffset = *&sObjMedusaShotOffset;
            rotateY(&shotOffset, mAngle);
            shotPosition.setAdd(shotPosition, shotOffset);
            toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
            if ((u16)mArgs[1] == 0) {
                s32 shotAngle = angleOf(toPlayer);
                ownerId = mId;
                createEnemyShot(&shotPosition, shotAngle, &ownerId, cEnemyShotKind_MedusaBall, 0);
            } else {
                s32 fireShotAngle = angleOf(toPlayer);
                fireOwnerId = mId;
                createEnemyShot(&shotPosition, fireShotAngle, &fireOwnerId, cEnemyShotKind_MedusaFireBall, 0);
            }
        }
        x4 = 0.005f;
        v2 = 0;
        mShotTimer.mDuration = 0xC8;
    }
    mShotTimer.mRate = x4;
    mShotTimer.mTime = v2;
}

ObjMedusa::ObjMedusa(ActorParam* param)
    : Actor(param)
{
    s32 bc8[2];
    sead::Matrix33f matrix;
    s32 b48;
    s32 b40;
    f32 x;
    s32 v23;
    s32 v25;
    s32 v28;
    s32 v29;
    mBody = NULL;
    mStateMachine.mOwner = NULL;
    mHit = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A22E8);
    mHitDelegate.mOwner = this;
    mShape = createShape(0);
    mCollider = new Collider();
    mShotTimer.mTime = 0;
    mShotTimer.mDuration = 0;
    mShotTimer.mRate = 1.0f;
    mShakeOffset = *&sead::Vector3f::zero;
    mRecoverTimer.mTime = 0;
    mRecoverTimer.mDuration = 0;
    mRecoverTimer.mRate = 1.0f;
    mShakeAngle = 0;
    mShakeRate = 0.0f;
    field<s32>(bc8, 0x0) = 0;
    mModel = createModel(1, 0, 0, true, 0, field<s32>(bc8, 0x0));
    s32 i = 0;
    for (;;) {
        H3dMaterialStates* materialStates = mModel->mMaterialStates;
        if (materialStates->mNum <= i) break;
        H3dMaterialState* states = materialStates->mStates;
        s32 v5 = i * 0x11;
        s32 v6 = v5 * 5;
        s32 v7 = (s32)((u8*)states + v6 * 4);
        if ((s32)((u8*)states + v6 * 4) != 0) field<u16>(v7, 0x0) |= 0x400;
        i++;
    }
    updateModel();
    s32 v10 = data_006A22F0;
    s32 v11 = data_006A22F4;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v10;
    mHitDelegate.mFunction[1] = v11;
    b48 = mId;
    s16 room = mRoom;
    field<s32>(bc8, 0x0) = 0xFFFF;
    initCollider(mCollider, mShape, mHitAttr, &b48, room, NULL, field<s32>(bc8, 0x0));
    mShape->mAttribute = 0xA0;
    Collider* collider7 = mCollider;
    if (collider7) setHitAttr(collider7);
    CollisionShape* shape = mShape;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = y;
    shape->mPosition.z = z;
    mShape->update();
    mBody = new CollisionBody();
    sead::FormatFixedSafeString<64> string("Actor/Medusa.kcl");
    mBody->loadModel(string);
    makeRotationXYZ(&matrix, param->mAngleX, param->mAngleY, param->mAngleZ);
    CollisionModel* model = mBody->mModel;
    f32 x39 = matrix.m[0][0] - model->mRotation.m[0][0];
    if (-1.1920929e-7f <= x39 && x39 <= 1.1920929e-7f) {
        f32 x40 = matrix.m[0][1] - model->mRotation.m[0][1];
        if (-1.1920929e-7f <= x40 && x40 <= 1.1920929e-7f) {
            f32 x41 = matrix.m[0][2] - model->mRotation.m[0][2];
            if (-1.1920929e-7f <= x41 && x41 <= 1.1920929e-7f) {
                f32 x42 = matrix.m[1][0] - model->mRotation.m[1][0];
                if (-1.1920929e-7f <= x42 && x42 <= 1.1920929e-7f) {
                    f32 x43 = matrix.m[1][1] - model->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x43 && x43 <= 1.1920929e-7f) {
                        f32 x44 = matrix.m[1][2] - model->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x44 && x44 <= 1.1920929e-7f) {
                            f32 x45 = matrix.m[2][0] - model->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x45 && x45 <= 1.1920929e-7f) {
                                f32 x46 = matrix.m[2][1] - model->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x46 && x46 <= 1.1920929e-7f) {
                                    f32 x47 = matrix.m[2][2] - model->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x47 && x47 <= 1.1920929e-7f) {
                                        v23 = 1;
                                        goto LF1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v23 = 0;
LF1:;
    if ((v23 ^ 1) != 0) {
        s32 v24 = model->mFlags | 8;
        model->mFlags = v24;
        if (bits(matrix.m[0][0]) == 0x3F800000 && matrix.m[0][1] == 0.0f && matrix.m[0][2] == 0.0f && matrix.m[1][0] == 0.0f && bits(matrix.m[1][1]) == 0x3F800000 && matrix.m[1][2] == 0.0f && matrix.m[2][0] == 0.0f && matrix.m[2][1] == 0.0f && bits(matrix.m[2][2]) == 0x3F800000) {
            model->mRotation.m[0][0] = 1.0f;
            model->mRotation.m[0][1] = 0.0f;
            model->mRotation.m[0][2] = 0.0f;
            v25 = v24 & ~4;
            model->mRotation.m[1][0] = 0.0f;
            model->mRotation.m[1][1] = 1.0f;
            model->mRotation.m[1][2] = 0.0f;
            model->mRotation.m[2][0] = 0.0f;
            model->mRotation.m[2][1] = 0.0f;
            model->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model->mRotation, &matrix);
            v25 = model->mFlags | 4;
        }
        model->mFlags = v25;
    }
    mBody->mModel->setPosition(&mPosition);
    CollisionModel* model2 = mBody->mModel;
    f32 x52 = param->mScale.x - model2->mScale.x;
    if (-1.1920929e-7f <= x52 && x52 <= 1.1920929e-7f) {
        f32 x53 = param->mScale.y - model2->mScale.y;
        if (-1.1920929e-7f <= x53 && x53 <= 1.1920929e-7f) {
            f32 x54 = param->mScale.z - model2->mScale.z;
            if (-1.1920929e-7f <= x54 && x54 <= 1.1920929e-7f) {
                v28 = 1;
                goto L14B;
            }
        }
    }
    v28 = 0;
L14B:;
    if ((v28 ^ 1) != 0) {
        model2->mFlags |= 8;
        f32 x55 = param->mScale.x;
        f32 x56 = x55 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x56 && x56 <= 1.1920929e-7f) {
            f32 x57 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x57 && x57 <= 1.1920929e-7f) {
                f32 x58 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x58 && x58 <= 1.1920929e-7f) {
                    model2->mScale.x = sead::Vector3f::ones.x;
                    model2->mScale.y = flt((s32)data_007A9258);
                    model2->mScale.z = flt((s32)data_007A925C);
                    v29 = model2->mFlags & ~2;
                    goto L186;
                }
            }
        }
        model2->mScale.x = x55;
        model2->mScale.y = param->mScale.y;
        model2->mScale.z = param->mScale.z;
        v29 = model2->mFlags | 2;
    L186:;
        model2->mFlags = v29;
    }
    mBody->update();
    b40 = mId;
    mBody->setOwner(&b40);
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mBody, 3);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjMedusa::enterWait, &ObjMedusa::executeWait, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &ObjMedusa::enterStop, &ObjMedusa::executeStop, NULL);
    mStateMachine.registerState(cState_Recover, "cState_Recover", &ObjMedusa::enterRecover, &ObjMedusa::executeRecover, NULL);
    mStateMachine.change(cState_Wait);
}

ObjMedusa::~ObjMedusa()
{

}
