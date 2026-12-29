#include "Actor/Object/MojRentalHouse.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sMojRentalHouseModelNames[2];

MojRentalHouse::MojRentalHouse(ActorParam* param)
    : Actor(param)
{
    s32 loadArg[20];
    sead::Matrix33f rotation;
    s32 createArg[15];
    s32 b60[9];
    s32 ownerId;
    CollisionModel* collisionModel;
    f32 x48;
    f32 x;
    s32 hasSameRotation;
    s32 rotationFlags;
    CollisionModel* scaledModel;
    f32 x61;
    s32 hasSameScale;
    s32 scaleFlags;
    mModel = NULL;
    mCollisionBody = NULL;
    const char* modelName = sMojRentalHouseModelNames[0];
    if (isFlagOn(0)) modelName = sMojRentalHouseModelNames[1];
    sead::FormatFixedSafeString<64> modelPath("MapActor/%s.bch", modelName);
    sead::FormatFixedSafeString<64> collisionPath("MapActor/%s.kcl", modelName);
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArg, 0x30) = (s32)"World";
    field<u8>(loadArg, 0x34) = 7;
    field<s32>(loadArg, 0x3C) = (s32)data_006F5988;
    const char* stringTop = modelPath.mStringTop;
    field<u8>(loadArg, 0x35) = 4;
    field<s32>(loadArg, 0x2C) = (s32)data_006F5988;
    field<u8>(loadArg, 0x37) = 0;
    field<u8>(loadArg, 0x38) = 0;
    field<s32>(loadArg, 0x40) = (s32)stringTop;
    field<s32>(loadArg, 0x44) = 0;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x4C) = 1;
    field<u8>(loadArg, 0x36) = 1;
    ModelResource* p3 = sModelResourceMgr->load((ModelLoadArg*)loadArg);
    s32 v5 = p3->mModels.mPtrNum;
    if (v5 != 0) p3 = *p3->mModels.ptrs();
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    if (v5 == 0) p3 = NULL;
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)p3;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mFlags = 0;
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->mModelKind = 0;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)createArg));
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    actorModel->setPriority(0x24);
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, &rotation, &param->mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = param->mScale;
    mModel->updateMatrix();
    CollisionBody* collisionBody_ = new CollisionBody();
    mCollisionBody = collisionBody_;
    if (param->mAngleX == 0 && param->mAngleY == 0 && param->mAngleZ == 0) {
        f32 x37 = param->mScale.x - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x37 && 1.1920929e-7f >= x37) {
            f32 x38 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x38 && 1.1920929e-7f >= x38) {
                f32 x39 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x39 && 1.1920929e-7f >= x39) {
                    (collisionBody_)->loadKcl(collisionPath);
                    goto L198;
                }
            }
        }
    }
    (collisionBody_)->loadModel(collisionPath);
    collisionModel = mCollisionBody->mModel;
    x48 = rotation.m[0][0] - collisionModel->mRotation.m[0][0];
    if (-1.1920929e-7f <= x48 && x48 <= 1.1920929e-7f) {
        f32 x49 = rotation.m[0][1] - collisionModel->mRotation.m[0][1];
        if (-1.1920929e-7f <= x49 && x49 <= 1.1920929e-7f) {
            f32 x50 = rotation.m[0][2] - collisionModel->mRotation.m[0][2];
            if (-1.1920929e-7f <= x50 && x50 <= 1.1920929e-7f) {
                f32 x51 = rotation.m[1][0] - collisionModel->mRotation.m[1][0];
                if (-1.1920929e-7f <= x51 && x51 <= 1.1920929e-7f) {
                    f32 x52 = rotation.m[1][1] - collisionModel->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x52 && x52 <= 1.1920929e-7f) {
                        f32 x53 = rotation.m[1][2] - collisionModel->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x53 && x53 <= 1.1920929e-7f) {
                            f32 x54 = rotation.m[2][0] - collisionModel->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x54 && x54 <= 1.1920929e-7f) {
                                f32 x55 = rotation.m[2][1] - collisionModel->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x55 && x55 <= 1.1920929e-7f) {
                                    f32 x56 = rotation.m[2][2] - collisionModel->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x56 && x56 <= 1.1920929e-7f) {
                                        hasSameRotation = 1;
                                        goto L102;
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
L102:;
    if ((hasSameRotation ^ 1) != 0) {
        s32 v20 = collisionModel->mFlags | 8;
        collisionModel->mFlags = v20;
        if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
            collisionModel->mRotation.m[0][0] = 1.0f;
            collisionModel->mRotation.m[0][1] = 0.0f;
            collisionModel->mRotation.m[0][2] = 0.0f;
            collisionModel->mRotation.m[1][0] = 0.0f;
            collisionModel->mRotation.m[1][1] = 1.0f;
            rotationFlags = v20 & ~4;
            collisionModel->mRotation.m[1][2] = 0.0f;
            collisionModel->mRotation.m[2][0] = 0.0f;
            collisionModel->mRotation.m[2][1] = 0.0f;
            collisionModel->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&collisionModel->mRotation, &rotation);
            rotationFlags = collisionModel->mFlags | 4;
        }
        collisionModel->mFlags = rotationFlags;
    }
    scaledModel = mCollisionBody->mModel;
    x61 = param->mScale.x - scaledModel->mScale.x;
    if (-1.1920929e-7f <= x61 && x61 <= 1.1920929e-7f) {
        f32 x62 = param->mScale.y - scaledModel->mScale.y;
        if (-1.1920929e-7f <= x62 && x62 <= 1.1920929e-7f) {
            f32 x63 = param->mScale.z - scaledModel->mScale.z;
            if (-1.1920929e-7f <= x63 && x63 <= 1.1920929e-7f) {
                hasSameScale = 1;
                goto L15C;
            }
        }
    }
    hasSameScale = 0;
L15C:;
    if ((hasSameScale ^ 1) != 0) {
        scaledModel->mFlags |= 8;
        f32 x64 = param->mScale.x;
        f32 x65 = x64 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x65 && x65 <= 1.1920929e-7f) {
            f32 x66 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x66 && x66 <= 1.1920929e-7f) {
                f32 x67 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x67 && x67 <= 1.1920929e-7f) {
                    scaledModel->mScale.x = sead::Vector3f::ones.x;
                    scaledModel->mScale.y = flt((s32)data_007A9258);
                    scaledModel->mScale.z = flt((s32)data_007A925C);
                    scaleFlags = scaledModel->mFlags & ~2;
                    goto L197;
                }
            }
        }
        scaledModel->mScale.x = x64;
        scaledModel->mScale.y = param->mScale.y;
        scaledModel->mScale.z = param->mScale.z;
        scaleFlags = scaledModel->mFlags | 2;
    L197:;
        scaledModel->mFlags = scaleFlags;
    }
L198:;
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mCollisionBody, 0);
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->setKclPosition(&mPosition);
    mCollisionBody->update();
    new (b60) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    field<s32>(b60, 0x18) = isFlagOn(0);
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b60, NULL);
}

MojRentalHouse::~MojRentalHouse()
{

}
