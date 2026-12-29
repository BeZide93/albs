#include "Actor/Object/MojDoorHyruleSmall.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/InteractDoorBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/MessageEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "Types.hpp"

MojDoorHyruleSmall::MojDoorHyruleSmall(ActorParam* param)
    : InteractDoorBase(param)
{
    sead::Matrix33f matrix;
    sead::Matrix33f rotation;
    s32 ownerId;
    f32 x;
    s32 isSameRotation;
    s32 v11;
    s32 isSameScale;
    s32 v15;
    mModel = createModel(0, 0, 0, true, 0, 0);
    updateModelMatrix();
    CollisionBody* p = new CollisionBody();
    mCollisionBody = p;
    if (p) {
        sead::FixedSafeString<64> path;
        path.copy("Actor/DoorHyruleSmall.kcl");
        mCollisionBody->loadModel(path);
        matrix.m[0][0] = 1.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        makeRotationXYZ(&rotation, 0, mAngle, 0);
        multiplyMatrix(&matrix, &matrix, &rotation);
        CollisionModel* model = mCollisionBody->mModel;
        f32 x25 = matrix.m[0][0] - model->mRotation.m[0][0];
        if (-1.1920929e-7f <= x25 && x25 <= 1.1920929e-7f) {
            f32 x26 = matrix.m[0][1] - model->mRotation.m[0][1];
            if (-1.1920929e-7f <= x26 && x26 <= 1.1920929e-7f) {
                f32 x27 = matrix.m[0][2] - model->mRotation.m[0][2];
                if (-1.1920929e-7f <= x27 && x27 <= 1.1920929e-7f) {
                    f32 x28 = matrix.m[1][0] - model->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x28 && x28 <= 1.1920929e-7f) {
                        f32 x29 = matrix.m[1][1] - model->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x29 && x29 <= 1.1920929e-7f) {
                            f32 x30 = matrix.m[1][2] - model->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x30 && x30 <= 1.1920929e-7f) {
                                f32 x31 = matrix.m[2][0] - model->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x31 && x31 <= 1.1920929e-7f) {
                                    f32 x32 = matrix.m[2][1] - model->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x32 && x32 <= 1.1920929e-7f) {
                                        f32 x33 = matrix.m[2][2] - model->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x33 && x33 <= 1.1920929e-7f) {
                                            isSameRotation = 1;
                                            goto LB8;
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
    LB8:;
        if ((isSameRotation ^ 1) != 0) {
            s32 v10 = model->mFlags | 8;
            model->mFlags = v10;
            if (bits(matrix.m[0][0]) == 0x3F800000 && matrix.m[0][1] == 0.0f && matrix.m[0][2] == 0.0f && matrix.m[1][0] == 0.0f && bits(matrix.m[1][1]) == 0x3F800000 && matrix.m[1][2] == 0.0f && matrix.m[2][0] == 0.0f && matrix.m[2][1] == 0.0f && bits(matrix.m[2][2]) == 0x3F800000) {
                model->mRotation.m[0][0] = 1.0f;
                model->mRotation.m[0][1] = 0.0f;
                model->mRotation.m[0][2] = 0.0f;
                v11 = v10 & ~4;
                model->mRotation.m[1][0] = 0.0f;
                model->mRotation.m[1][1] = 1.0f;
                model->mRotation.m[1][2] = 0.0f;
                model->mRotation.m[2][0] = 0.0f;
                model->mRotation.m[2][1] = 0.0f;
                model->mRotation.m[2][2] = 1.0f;
            } else {
                copyMatrix(&model->mRotation, &matrix);
                v11 = model->mFlags | 4;
            }
            model->mFlags = v11;
        }
        mCollisionBody->mModel->setPosition(&mPosition);
        CollisionModel* model2 = mCollisionBody->mModel;
        f32 x38 = param->mScale.x - model2->mScale.x;
        if (-1.1920929e-7f <= x38 && x38 <= 1.1920929e-7f) {
            f32 x39 = param->mScale.y - model2->mScale.y;
            if (-1.1920929e-7f <= x39 && x39 <= 1.1920929e-7f) {
                f32 x40 = param->mScale.z - model2->mScale.z;
                if (-1.1920929e-7f <= x40 && x40 <= 1.1920929e-7f) {
                    isSameScale = 1;
                    goto L101;
                }
            }
        }
        isSameScale = 0;
    L101:;
        if ((isSameScale ^ 1) != 0) {
            model2->mFlags |= 8;
            f32 x41 = param->mScale.x;
            f32 x42 = x41 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x42 && x42 <= 1.1920929e-7f) {
                f32 x43 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x43 && x43 <= 1.1920929e-7f) {
                    f32 x44 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x44 && x44 <= 1.1920929e-7f) {
                        model2->mScale.x = sead::Vector3f::ones.x;
                        model2->mScale.y = flt((s32)data_007A9258);
                        model2->mScale.z = flt((s32)data_007A925C);
                        v15 = model2->mFlags & ~2;
                        goto L14C;
                    }
                }
            }
            model2->mScale.x = x41;
            model2->mScale.y = param->mScale.y;
            model2->mScale.z = param->mScale.z;
            v15 = model2->mFlags | 2;
        L14C:;
            model2->mFlags = v15;
        }
        ownerId = mId;
        mCollisionBody->setOwner(&ownerId);
        mCollisionBody->mRoom = (u16)mRoom;
        mCollisionBody->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 0);
    }
    initAnimator(2);
    for (s32 i = 0; i < 2; i++) {
        setAnimResource(i, sMojDoorHouseAnimNames[i]);
    }
    startAnimator();
    if ((u16)mArgs[1] == 0) mMessageLabel.mStringTop = "DoorHyruleSmall_LockKey_00";
    mMessageEvent = new MessageEvent("\203\156\203\103\203\211\203\213\217\351\202\314\224\340\201\151\217\254\201\152\203\201\203\142\203\132\201\133\203\127" /* ハイラル城の扉（小）メッセージ */, 0, 0, true);
}

MojDoorHyruleSmall::~MojDoorHyruleSmall()
{

}
