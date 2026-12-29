#include "Cutscene/DemoPaintingCreate.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Cutscene/DemoPainting.hpp"
#include "Effect/Emitter.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool DemoPainting::create(const sead::SafeString& resourceName, const sead::SafeString& modelName, s32 actorIndex, f32 textureScale, f32 width, f32 height, sead::Vector3f* textureCenter)
{
    s32 createArg[20];
    s32 paintingArg[15];
    mModelTexture = new ModelTexture();
    mTextureCenter = *textureCenter;
    mTextureScale = textureScale;
    mWidth = width;
    mHeight = height;
    mModelTexture->create(128, 128, 1, true, NULL, 0);
    ModelTexture* modelTexture7 = mModelTexture;
    modelTexture7->mCenter = mTextureCenter;
    ModelTexture* modelTexture8 = mModelTexture;
    f32 textureScale2 = mTextureScale;
    if (modelTexture8->mScale != textureScale2) modelTexture8->mFlags |= 8;
    modelTexture8->mScale = textureScale2;
    mModelTexture->unk168 = (s32)(s32)0x80000000;
    loadModel(resourceName);
    s32 resource = (s32)mResource;
    if (resource != 0) {
        resource = (s32)((ModelResource*)resource)->findModel(modelName);
        if (resource != 0) {
            new (createArg) sead::SafeString((const char*)data_006C57E0);
            field<s32>(createArg, 0x10) = resource;
            field<s32>(createArg, 0x14) = 0;
            new ((void*)((s32)createArg + 8)) sead::SafeString((const char*)data_006C57E0);
            field<u8>(createArg, 0x38) = 1;
            field<s32>(createArg, 0x30) = 0;
            field<s32>(createArg, 0x34) = 0;
            field<s32>(createArg, 0x24) = 0;
            field<s32>(createArg, 0x2C) = 0;
            field<u8>(createArg, 0x1C) = 1;
            field<s32>(createArg, 0x20) = 0;
            field<s32>(createArg, 0x28) = 0;
            field<u8>(createArg, 0x39) = 0xC4;
            field<u8>(createArg, 0x1D) = 1;
            field<s32>(createArg, 0x18) = 1;
            ActorModel* actorModel = createActorModel((ModelCreateArg*)createArg);
            mModel = actorModel;
            actorModel->mFlags |= 1;
            s32 slot3Index = sLightMgr->getSlot3Index();
            mModel->setLightSet((u16)slot3Index, false, false);
            field<s32>(createArg, 0x8) = 0;
            field<s32>(createArg, 0xC) = 0;
            field<s32>(createArg, 0x10) = 32;
            field<s32>(createArg, 0x14) = 0;
            field<s32>(createArg, 0x18) = 0;
            field<s32>(createArg, 0x1C) = 0;
            field<s32>(createArg, 0x20) = 0;
            field<s32>(createArg, 0x24) = 0;
            field<s32>(createArg, 0x28) = 0;
            new (createArg) sead::SafeString((const char*)data_006C57E0);
            field<u8>(createArg, 0x34) = 7;
            field<s32>(createArg, 0x30) = (s32)"World";
            field<u8>(createArg, 0x35) = 4;
            field<s32>(createArg, 0x2C) = (s32)data_006F5988;
            field<u8>(createArg, 0x36) = 0;
            field<u8>(createArg, 0x38) = 0;
            new ((void*)((s32)createArg + 0x3C)) sead::SafeString("Actor/FrescoBase.bch");
            field<s32>(createArg, 0x44) = 0;
            field<s32>(createArg, 0x48) = 0;
            field<u8>(createArg, 0x4C) = 0;
            field<u8>(createArg, 0x37) = 1;
            resource = (s32)sModelResourceMgr->load((ModelLoadArg*)createArg);
            if (resource != 0) {
                s32 v9 = field<s32>(resource, 0xC8) != 0 ? field<s32>(field<s32>(resource, 0xD0), 0x0) : 0;
                new (((ModelCreateArg*)paintingArg)) sead::SafeString((const char*)data_006C57E0);
                ((ModelCreateArg*)paintingArg)->mModelData = (ModelData*)v9;
                ((ModelCreateArg*)paintingArg)->mSource = NULL;
                new (&((ModelCreateArg*)paintingArg)->mName) sead::SafeString((const char*)data_006C57E0);
                ((ModelCreateArg*)paintingArg)->mSkeletonState = NULL;
                ((ModelCreateArg*)paintingArg)->mSharesMaterials = true;
                ((ModelCreateArg*)paintingArg)->mModelKind = 2;
                ((ModelCreateArg*)paintingArg)->mMaterialStates = NULL;
                ((ModelCreateArg*)paintingArg)->mCommandHeap = NULL;
                ((ModelCreateArg*)paintingArg)->unk2C = 0;
                ((ModelCreateArg*)paintingArg)->mMaterialHeap = NULL;
                ((ModelCreateArg*)paintingArg)->unk28 = 0;
                ((ModelCreateArg*)paintingArg)->unk39 = 0xC4;
                ((ModelCreateArg*)paintingArg)->unk1D = 1;
                ((ModelCreateArg*)paintingArg)->mFlags = 1;
                ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)paintingArg));
                DynamicMeshModel* dynamicMeshModel = sead::DynamicCast<DynamicMeshModel>(actorModel2);
                mPaintingModel = dynamicMeshModel;
                *dynamicMeshModel->mTextureAddress = (u32)nngxGetPhysicalAddr((void*)mModelTexture->mRenderBuffer.mColorAddress) >> 3;
                ActorModel* paintingModel = mPaintingModel;
                paintingModel->mFlags |= 1;
                mPaintingModel->setVisible(false);
                mPaintingModel->setMeshLayer(0);
                ActorModel* paintingModel2 = mPaintingModel;
                paintingModel2->setPriority(0xEF);
                s32 paintingLightSet = sLightMgr->getSlot3Index();
                mPaintingModel->setLightSet((u16)paintingLightSet, false, false);
                WallTracer* tracer = new WallTracer();
                mWallTracer = tracer;
                (tracer)->clearActor();
                mActorIndex = actorIndex;
                resource = 1;
                mIsOnWall = false;
            }
        }
    }
    return resource;
}

void DemoPainting::setPaintingVisible(bool isVisible)
{
    mPaintingModel->setVisible(isVisible);
}
