#include "Actor/Object/MojCaveZoraPillar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojCaveZoraPillar::updateCollisionBody()
{
    sead::Matrix33f tiltMatrix;
    sead::Vector3f direction;
    s32 isSame;
    s32 newFlags;
    makeVector(&direction, 0, 1.0f);
    direction.y = 0.0f;
    ActorProfile* profile = mProfile;
    sWorldRenderer->makeTiltMatrix(&tiltMatrix, &direction, profile->mShapeTable.mTiltBackRate, profile->mShapeTable.mTiltFrontRate);
    CollisionModel* model = mCollisionBody->mModel;
    f32 x9 = tiltMatrix.m[0][0] - model->mRotation.m[0][0];
    if (-1.1920929e-7f <= x9 && x9 <= 1.1920929e-7f) {
        f32 x10 = tiltMatrix.m[0][1] - model->mRotation.m[0][1];
        if (-1.1920929e-7f <= x10 && x10 <= 1.1920929e-7f) {
            f32 x11 = tiltMatrix.m[0][2] - model->mRotation.m[0][2];
            if (-1.1920929e-7f <= x11 && x11 <= 1.1920929e-7f) {
                f32 x12 = tiltMatrix.m[1][0] - model->mRotation.m[1][0];
                if (-1.1920929e-7f <= x12 && x12 <= 1.1920929e-7f) {
                    f32 x13 = tiltMatrix.m[1][1] - model->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x13 && x13 <= 1.1920929e-7f) {
                        f32 x14 = tiltMatrix.m[1][2] - model->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x14 && x14 <= 1.1920929e-7f) {
                            f32 x15 = tiltMatrix.m[2][0] - model->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x15 && x15 <= 1.1920929e-7f) {
                                f32 x16 = tiltMatrix.m[2][1] - model->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x16 && x16 <= 1.1920929e-7f) {
                                    f32 x17 = tiltMatrix.m[2][2] - model->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x17 && x17 <= 1.1920929e-7f) {
                                        isSame = 1;
                                        goto L6B;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSame = 0;
L6B:;
    if ((isSame ^ 1) != 0) {
        s32 changedFlags = model->mFlags | 8;
        model->mFlags = changedFlags;
        if (bits(tiltMatrix.m[0][0]) == 0x3F800000 && tiltMatrix.m[0][1] == 0.0f && tiltMatrix.m[0][2] == 0.0f && tiltMatrix.m[1][0] == 0.0f && bits(tiltMatrix.m[1][1]) == 0x3F800000 && tiltMatrix.m[1][2] == 0.0f && tiltMatrix.m[2][0] == 0.0f && tiltMatrix.m[2][1] == 0.0f && bits(tiltMatrix.m[2][2]) == 0x3F800000) {
            model->mRotation.m[0][0] = 1.0f;
            model->mRotation.m[0][1] = 0.0f;
            model->mRotation.m[0][2] = 0.0f;
            newFlags = changedFlags & ~4;
            model->mRotation.m[1][0] = 0.0f;
            model->mRotation.m[1][1] = 1.0f;
            model->mRotation.m[1][2] = 0.0f;
            model->mRotation.m[2][0] = 0.0f;
            model->mRotation.m[2][1] = 0.0f;
            model->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model->mRotation, &tiltMatrix);
            newFlags = model->mFlags | 4;
        }
        model->mFlags = newFlags;
    }
    mCollisionBody->mModel->setPosition(&mStartPosition);
    mCollisionBody->update();
}

void MojCaveZoraPillar::calc()
{

}

MojCaveZoraPillar::MojCaveZoraPillar(ActorParam* param)
    : Actor(param)
{
    s32 path[19];
    s32 ownerId[2];
    mModel = NULL;
    mCollisionBody = NULL;
    field<s32>(((sead::FormatFixedSafeString<64>*)path), 0x0) = 1;
    ((sead::FormatFixedSafeString<64>*)path)->mStringTop = NULL;
    ((sead::FormatFixedSafeString<64>*)path)->mBufferSize = 0;
    mModel = createModel(0, 0, 0, field<s32>(((sead::FormatFixedSafeString<64>*)path), 0x0), (s32)((sead::FormatFixedSafeString<64>*)path)->mStringTop, ((sead::FormatFixedSafeString<64>*)path)->mBufferSize);
    mCollisionBody = new CollisionBody();
    new (((sead::FormatFixedSafeString<64>*)path)) sead::FormatFixedSafeString<64>("Actor/CaveZoraPillar.kcl");
    mCollisionBody->loadModel((*(sead::FormatFixedSafeString<64>*)path));
    updateCollisionBody();
    field<s32>(ownerId, 0x0) = mId;
    mCollisionBody->setOwner((s32*)ownerId);
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 3);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
}

MojCaveZoraPillar::~MojCaveZoraPillar()
{

}
