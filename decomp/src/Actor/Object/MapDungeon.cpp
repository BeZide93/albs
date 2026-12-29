#include "Actor/Object/MapDungeonParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapDungeon.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/S_0070BC24_DC.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapAnim.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/CompareText.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The effects are called as the model, with _00 to _19 behind it.
void MapEffects::create(Actor* actor, const sead::SafeString& name)
{
    s32 handle[2];
    s32 string[3];
    f32 x16;
    s32 i;
    s32 digit;
    s32 length;
    const char* stringTop;
    s32 effect;
    mNum = 0;
    if (actor->mEventPlayer.mEffects) {
        sead::FixedSafeString<64> effectName;
        for (i = 0; mNumMax > i; i++) {
            effectName.copy(name);
            if (i >= 0xA) {
                if (i >= 0x14) goto LF4;
                field<f32>(((sead::SafeString*)string), 0x0) = 1.0225858e-38f;
                ((sead::SafeString*)string)->mStringTop = "_1";
                effectName.append((*(sead::SafeString*)string));
                digit = (s8)(i + 0x26);
                length = effectName.calcLength();
                if (effectName.mBufferSize - 1 <= length) goto LF4;
            } else {
                field<f32>(((sead::SafeString*)string), 0x0) = 1.0225858e-38f;
                ((sead::SafeString*)string)->mStringTop = "_0";
                effectName.append((*(sead::SafeString*)string));
                digit = (s8)(i + 0x30);
                length = effectName.calcLength();
                if (effectName.mBufferSize - 1 <= length) goto LF4;
            }
            stringTop = effectName.mStringTop;
            ((char*)stringTop)[length] = digit;
            ((char*)stringTop)[length + 1] = 0;
        LF4:;
            s32 num = mNum;
            if (mNumMax <= num) {
                effect = 0;
            } else {
                effect = unk8 + (num * 7 << 2);
                mNum = num + 1;
            }
            field<s32>(effect, 0x8) = 0;
            field<s32>(effect, 0x0) = 0;
            field<s32>(effect, 0x4) = 0;
            const char* p = effectName.cstr();
            xlink::UserInstanceELink* user = actor->mEventPlayer.mEffects;
            const char* assetName = p;
            xlink::LocatorELink* locator = (xlink::LocatorELink*)(effect + 8);
            if (user) user->searchAsset(locator, assetName);
            if (field<s32>(effect, 0x8) == 0) {
                s32 newNum = mNum - 1;
                if ((u32)mNumMax >= (u32)newNum) mNum = newNum;
            } else {
                xlink::UserInstanceELink* effects2 = actor->mEventPlayer.mEffects;
                xlink::LocatorELink* locatorELink2 = (xlink::LocatorELink*)(effect + 8);
                if (!effects2) {
                    ((xlink::HandleELink*)handle)->mEvent = NULL;
                    (f32&)((xlink::HandleELink*)handle)->mId = x16;
                } else {
                    xlink::UserInstanceELink::emit(((xlink::HandleELink*)handle), effects2, locatorELink2, effects2->mConditions[0], effects2->mConditions[1], effects2->mConditions[2]);
                }
                xlink::EventELink* event = ((xlink::HandleELink*)handle)->mEvent;
                s32 id = ((xlink::HandleELink*)handle)->mId;
                field<s32>(effect, 0x18) = 0x1E - i;
                field<s32>(effect, 0x0) = (s32)event;
                field<s32>(effect, 0x4) = id;
            }
        }
    }
}

void constructMapEffect(s32* effect)
{
    *effect = 0;
}

void func_0013497C(s32* a0)
{
    *a0 = 0;
}

void MapDungeon::createEventPlayer()
{
    Actor::createEventPlayer();
    mEffects.create(this, mModel->mModelData->mModel->mName);
}

MapDungeon::MapDungeon(ActorParam* param)
    : Actor(param)
{
    ModelCreateArg createArg;
    sead::Matrix33f rotation;
    AnimRequest animRequest;
    s32 ownerId;
    f32 x;
    s32 v21;
    CollisionModel* collisionModel;
    f32 x94;
    s32 isSameRotation;
    s32 v42;
    CollisionModel* scaledModel;
    f32 x107;
    s32 isSameScale;
    s32 v44;
    mEffects.mNum = 0;
    mEffects.mNumMax = 0xA;
    mEffects.unk8 = 0;
    if ((s32)((u8*)this + 0x418) != 0) mEffects.unk8 = (s32)((u8*)this + 0x418);
    __aeabi_vec_ctor_nocookie_nodtor((u8*)this + 0x418, (void*)&constructMapEffect, 0x1C, 0xA);
    mModel = NULL;
    mBody = NULL;
    mAnimators.mPtrNum = 0;
    mAnimators.mPtrNumMax = 0;
    mAnimators.mPtrs = NULL;
    mMapAnims.mPtrNum = 0;
    mMapAnims.mPtrNumMax = 0;
    mMapAnims.ptrs() = NULL;
    mMaterialHeap.mHeap = NULL;
    unk554.mHeap = NULL;
    unk558 = false;
    mMaterialHeap.create(false);
    unk554.create(false);
    sead::FormatFixedSafeString<64> modelPath("MapActor/%s.bch", param->mModelName->cstr());
    s16 args = param->mArgs[0];
    sead::FormatFixedSafeString<64> collisionPath("MapActor/%s%02d.kcl", param->mModelName->cstr(), args);
    s16 args2 = param->mArgs[0];
    sead::FormatFixedSafeString<64> modelName("%s%02d", param->mModelName->cstr(), args2);
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    s32 ptrNum = modelResource->mAnims.mPtrNum;
    ModelResource* sharedResource = sMapMgr->mSharedResource;
    s32 sharedAnimNum = sharedResource ? sharedResource->mAnims.mPtrNum : 0;
    createArg.mModelData = modelResource->findModel(modelName);
    createArg.mPath.mStringTop = (const char*)data_006C57E0;
    new (&createArg.mName) sead::SafeString((const char*)data_006C57E0);
    createArg.mSharesMaterials = true;
    field<s32>(&createArg, 0x0) = (s32)data_006F5988;
    createArg.mModelKind = 0;
    createArg.mSource = NULL;
    createArg.mFlags = 0;
    createArg.unk1D = 0;
    createArg.mMaterialStates = NULL;
    createArg.mCommandHeap = NULL;
    createArg.mSkeletonState = NULL;
    createArg.mMaterialHeap = NULL;
    createArg.unk2C = 0;
    createArg.unk28 = 0;
    createArg.unk39 = 0xC4;
    if (ptrNum + sharedAnimNum > 0 || (u16)param->mArgs[1] == 1) createArg.mFlags = 1;
    createArg.mMaterialHeap = mMaterialHeap.mHeap;
    createArg.unk28 = (s32)unk554.mHeap;
    ActorModel* actorModel = createActorModel(&createArg);
    mModel = actorModel;
    actorModel->mFlags |= 0x90000;
    mEventPlayer.mModel = mModel;
    if (sharedAnimNum > 0) {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mMapAnims, sharedAnimNum, NULL, 4);
        s32 i = 0;
        do {
            void* sharedAnim = (u32)sharedResource->mAnims.mPtrNum > (u32)i ? sharedResource->mAnims.mPtrs[i] : NULL;
            if (field<u8>(field<s32>(sharedAnim, 0x0), 0x5) == 1 && ((AnimData*)sharedAnim)->bind(mModel)) {
                MapAnim* mapAnim = sMapMgr->addAnim((AnimData*)sharedAnim);
                s32 ptrNum2 = mMapAnims.mPtrNum;
                if (mMapAnims.mPtrNumMax > ptrNum2) {
                    mMapAnims.ptrs()[ptrNum2] = mapAnim;
                    mMapAnims.mPtrNum++;
                }
            }
            i++;
        } while (i < sharedAnimNum);
    }
    if (ptrNum > 0) {
        sead::allocatePtrArrayBuffer(&mAnimators, ptrNum, NULL, 4);
        s32 j = 0;
        s32 v16 = j;
        do {
            void* anim = (u32)modelResource->mAnims.mPtrNum > (u32)j ? modelResource->mAnims.mPtrs[j] : NULL;
            if (field<u8>(field<s32>(anim, 0x0), 0x5) == 1 && ((AnimData*)anim)->bind(mModel)) {
                Animator* p9 = new Animator(1, *param->mModelName, 1);
                void* animator_ = p9;
                (p9)->setResource(0, (AnimData*)anim);
                ((Animator*)animator_)->createBuffers(-1, -1, mModel);
                animRequest.mTracks = &animRequest.mTrackBuffer[0];
                animRequest.mTrackNumMax = 3;
                animRequest.mKeepsPrevMoving = v16;
                v21 |= 0xFF;
                animRequest.mTrackNum = v16;
                animRequest.mBlendFrames = 0xA;
                animRequest.mTrackNum = 1;
                animRequest.mTrackBuffer[0].mAnim = v16;
                field<s32>(&animRequest, 0x20) = v21;
                animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
                animRequest.mTrackBuffer[0].mSpeed = 1.0f;
                animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
                animRequest.mTrackBuffer[0].mWeight = 1.0f;
                ((Animator*)animator_)->play(&animRequest);
                s32 ptrNum3 = mAnimators.mPtrNum;
                if (ptrNum3 < mAnimators.mPtrNumMax) {
                    mAnimators.mPtrs[ptrNum3] = animator_;
                    mAnimators.mPtrNum++;
                }
            }
            j++;
        } while (j < ptrNum);
    }
    switchSlitMeshes(mModel);
    ActorModel* model = mModel;
    model->setPriority(0x24);
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrix(&model2->mMatrix, &rotation, &param->mPosition);
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    model3->mScale = param->mScale;
    mModel->updateMatrix();
    if (mFlagNums[1] != 0) {
        bool isAfter = isFlagOn(1);
        mEffects.switchMeshes(mModel, isAfter);
    }
    CollisionBody* body = new CollisionBody();
    mBody = body;
    if (param->mAngleX == 0 && param->mAngleY == 0 && param->mAngleZ == 0) {
        f32 x87 = param->mScale.x - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x87 && 1.1920929e-7f >= x87) {
            f32 x88 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x88 && 1.1920929e-7f >= x88) {
                f32 x89 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x89 && 1.1920929e-7f >= x89) {
                    (body)->loadKcl(collisionPath);
                    goto L268;
                }
            }
        }
    }
    (body)->loadModel(collisionPath);
    collisionModel = mBody->mModel;
    x94 = rotation.m[0][0] - collisionModel->mRotation.m[0][0];
    if (-1.1920929e-7f <= x94 && x94 <= 1.1920929e-7f) {
        f32 x95 = rotation.m[0][1] - collisionModel->mRotation.m[0][1];
        if (-1.1920929e-7f <= x95 && x95 <= 1.1920929e-7f) {
            f32 x96 = rotation.m[0][2] - collisionModel->mRotation.m[0][2];
            if (-1.1920929e-7f <= x96 && x96 <= 1.1920929e-7f) {
                f32 x97 = rotation.m[1][0] - collisionModel->mRotation.m[1][0];
                if (-1.1920929e-7f <= x97 && x97 <= 1.1920929e-7f) {
                    f32 x98 = rotation.m[1][1] - collisionModel->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x98 && x98 <= 1.1920929e-7f) {
                        f32 x99 = rotation.m[1][2] - collisionModel->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x99 && x99 <= 1.1920929e-7f) {
                            f32 x100 = rotation.m[2][0] - collisionModel->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x100 && x100 <= 1.1920929e-7f) {
                                f32 x101 = rotation.m[2][1] - collisionModel->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x101 && x101 <= 1.1920929e-7f) {
                                    f32 x102 = rotation.m[2][2] - collisionModel->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x102 && x102 <= 1.1920929e-7f) {
                                        isSameRotation = 1;
                                        goto L1E4;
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
L1E4:;
    if ((isSameRotation ^ 1) != 0) {
        s32 v41 = collisionModel->mFlags | 8;
        collisionModel->mFlags = v41;
        if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
            collisionModel->mRotation.m[0][0] = 1.0f;
            collisionModel->mRotation.m[0][1] = 0.0f;
            collisionModel->mRotation.m[0][2] = 0.0f;
            collisionModel->mRotation.m[1][0] = 0.0f;
            collisionModel->mRotation.m[1][1] = 1.0f;
            v42 = v41 & ~4;
            collisionModel->mRotation.m[1][2] = 0.0f;
            collisionModel->mRotation.m[2][0] = 0.0f;
            collisionModel->mRotation.m[2][1] = 0.0f;
            collisionModel->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&collisionModel->mRotation, &rotation);
            v42 = collisionModel->mFlags | 4;
        }
        collisionModel->mFlags = v42;
    }
    scaledModel = mBody->mModel;
    x107 = param->mScale.x - scaledModel->mScale.x;
    if (-1.1920929e-7f <= x107 && x107 <= 1.1920929e-7f) {
        f32 x108 = param->mScale.y - scaledModel->mScale.y;
        if (-1.1920929e-7f <= x108 && x108 <= 1.1920929e-7f) {
            f32 x109 = param->mScale.z - scaledModel->mScale.z;
            if (-1.1920929e-7f <= x109 && x109 <= 1.1920929e-7f) {
                isSameScale = 1;
                goto L229;
            }
        }
    }
    isSameScale = 0;
L229:;
    if ((isSameScale ^ 1) != 0) {
        scaledModel->mFlags |= 8;
        f32 x110 = param->mScale.x;
        f32 x111 = x110 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x111 && x111 <= 1.1920929e-7f) {
            f32 x112 = param->mScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x112 && x112 <= 1.1920929e-7f) {
                f32 x113 = param->mScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x113 && x113 <= 1.1920929e-7f) {
                    scaledModel->mScale.x = sead::Vector3f::ones.x;
                    scaledModel->mScale.y = flt((s32)data_007A9258);
                    scaledModel->mScale.z = flt((s32)data_007A925C);
                    v44 = scaledModel->mFlags & ~2;
                    goto L267;
                }
            }
        }
        scaledModel->mScale.x = x110;
        scaledModel->mScale.y = param->mScale.y;
        scaledModel->mScale.z = param->mScale.z;
        v44 = scaledModel->mFlags | 2;
    L267:;
        scaledModel->mFlags = v44;
    }
L268:;
    ownerId = mId;
    mBody->setOwner(&ownerId);
    bool isHera14 = modelName.isEqual("dgn_Hera14");
    s32 v50 = isHera14 ? 1 : 0;
    mBody->mRoom = v50 == 0 ? (u16)param->mRoom : -0x64;
    mBody->setKclPosition(&mPosition);
    mBody->update();
    sCollisionMgr->addStaticBody(mBody, 0);
}

MapDungeon::~MapDungeon()
{

}

void MapDungeon::postCalc(s32 result)
{
    if (!unk558) {
        bool isActive = isRoomActive();
        if (isActive && mFlagNums[0] != 0) isActive = isFlagOn(0);
        mBody->mIsEnabled = isActive;
        mModel->setVisible(isActive);
    }
    for (s32 i = 0; mAnimators.mPtrNum > i; i++) {
        void* animator = (u32)mAnimators.mPtrNum > (u32)i ? mAnimators.mPtrs[i] : NULL;
        ((Animator*)animator)->update();
        ((Animator*)animator)->apply(mModel, 0);
    }
    for (s32 j = 0; mMapAnims.mPtrNum > j; j++) {
        (mMapAnims.at(j))->apply(mModel);
    }
    mEffects.update(this, mModel);
    Actor::postCalc(result);
}
