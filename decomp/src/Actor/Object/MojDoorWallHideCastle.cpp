#include "Actor/Object/MojDoorWallHideCastle.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MojDoorWallHideBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

MojDoorWallHideCastle::MojDoorWallHideCastle(ActorParam* param)
    : MojDoorWallHideBase(param)
{
    s32 ownerId[4];
    sead::Matrix33f rotation;
    f32 x;
    s32 isSameRotation;
    s32 flags2;
    s32 isSameScale;
    s32 flags3;
    CollisionBody* body = new CollisionBody();
    mCollisionBody = body;
    if (body) {
        sead::FixedSafeString<64> path;
        path.copy("Actor/WallHideCastle.kcl");
        mCollisionBody->loadModel(path);
        rotation.m[0][0] = 1.0f;
        rotation.m[0][1] = 0.0f;
        rotation.m[0][2] = 0.0f;
        rotation.m[1][0] = 0.0f;
        rotation.m[1][1] = 1.0f;
        rotation.m[1][2] = 0.0f;
        rotation.m[2][0] = 0.0f;
        rotation.m[2][1] = 0.0f;
        rotation.m[2][2] = 1.0f;
        CollisionModel* model = mCollisionBody->mModel;
        f32 x9 = 1.0f - model->mRotation.m[0][0];
        if (-1.1920929e-7f <= x9 && x9 <= 1.1920929e-7f) {
            f32 x10 = 0.0f - model->mRotation.m[0][1];
            if (-1.1920929e-7f <= x10 && x10 <= 1.1920929e-7f) {
                f32 x11 = 0.0f - model->mRotation.m[0][2];
                if (-1.1920929e-7f <= x11 && x11 <= 1.1920929e-7f) {
                    f32 x12 = 0.0f - model->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x12 && x12 <= 1.1920929e-7f) {
                        f32 x13 = 1.0f - model->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x13 && x13 <= 1.1920929e-7f) {
                            f32 x14 = 0.0f - model->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x14 && x14 <= 1.1920929e-7f) {
                                f32 x15 = 0.0f - model->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x15 && x15 <= 1.1920929e-7f) {
                                    f32 x16 = 0.0f - model->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x16 && x16 <= 1.1920929e-7f) {
                                        f32 x17 = 1.0f - model->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x17 && x17 <= 1.1920929e-7f) {
                                            isSameRotation = 1;
                                            goto LA7;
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
    LA7:;
        if ((isSameRotation ^ 1) != 0) {
            s32 flags = model->mFlags | 8;
            model->mFlags = flags;
            if (rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
                model->mRotation.m[0][0] = 1.0f;
                model->mRotation.m[0][1] = 0.0f;
                model->mRotation.m[0][2] = 0.0f;
                flags2 = flags & ~4;
                model->mRotation.m[1][0] = 0.0f;
                model->mRotation.m[1][1] = 1.0f;
                model->mRotation.m[1][2] = 0.0f;
                model->mRotation.m[2][0] = 0.0f;
                model->mRotation.m[2][1] = 0.0f;
                model->mRotation.m[2][2] = 1.0f;
            } else {
                copyMatrix(&model->mRotation, &rotation);
                flags2 = model->mFlags | 4;
            }
            model->mFlags = flags2;
        }
        mCollisionBody->mModel->setPosition(&mPosition);
        CollisionModel* model2 = mCollisionBody->mModel;
        f32 x22 = param->mScale.x - model2->mScale.x;
        if (-1.1920929e-7f <= x22 && x22 <= 1.1920929e-7f) {
            f32 x23 = param->mScale.y - model2->mScale.y;
            if (-1.1920929e-7f <= x23 && x23 <= 1.1920929e-7f) {
                f32 x24 = param->mScale.z - model2->mScale.z;
                if (-1.1920929e-7f <= x24 && x24 <= 1.1920929e-7f) {
                    isSameScale = 1;
                    goto LEE;
                }
            }
        }
        isSameScale = 0;
    LEE:;
        if ((isSameScale ^ 1) != 0) {
            model2->mFlags |= 8;
            f32 scaleX = param->mScale.x;
            f32 x26 = scaleX - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x26 && x26 <= 1.1920929e-7f) {
                f32 x27 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x27 && x27 <= 1.1920929e-7f) {
                    f32 x28 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x28 && x28 <= 1.1920929e-7f) {
                        model2->mScale.x = sead::Vector3f::ones.x;
                        model2->mScale.y = flt((s32)data_007A9258);
                        model2->mScale.z = flt((s32)data_007A925C);
                        flags3 = model2->mFlags & ~2;
                        goto L139;
                    }
                }
            }
            model2->mScale.x = scaleX;
            model2->mScale.y = param->mScale.y;
            model2->mScale.z = param->mScale.z;
            flags3 = model2->mFlags | 2;
        L139:;
            model2->mFlags = flags3;
        }
        field<s32>(ownerId, 0x0) = mId;
        mCollisionBody->setOwner((s32*)ownerId);
        mCollisionBody->mRoom = (u16)mRoom;
        mCollisionBody->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 0);
    }
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    makeMatrix(&model3->mMatrix, mAngleX, mAngle, &mPosition);
    mModel->updateMatrix();
}

MojDoorWallHideCastle::~MojDoorWallHideCastle()
{

}
