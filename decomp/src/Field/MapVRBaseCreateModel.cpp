#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Field/MapVRBase.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/CompareText.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ActorModel* MapVRBase::createModel(ActorParam* param, s32 modelIndex, s32 flags)
{
    s32 arg[15];
    sead::Matrix33f rotation;
    s32 v;
    sead::FixedSafeString<64> path;
    if (param->mModelName->isEqual("vr_Black")) {
        v = 1;
    } else {
        v = 0;
    }
    sead::SafeString* name = param->mModelName;
    if (v == 0) {
        path.format("MapActor/%s.bch", name->cstr());
    } else {
        path.format("Actor/%s.bch", name->cstr());
    }
    ModelResource* resource = sModelResourceMgr->find(path, -1);
    s32 modelNum = resource->mModels.mPtrNum;
    if ((u32)modelNum > (u32)modelIndex) resource = resource->mModels.unsafeAt(modelIndex);
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(((ModelCreateArg*)arg), 0x8) = (s32)data_006F5988;
    if ((u32)modelNum <= (u32)modelIndex) resource = NULL;
    ((ModelCreateArg*)arg)->mName.mStringTop = (const char*)data_006C57E0;
    ((ModelCreateArg*)arg)->mModelData = (ModelData*)resource;
    ((ModelCreateArg*)arg)->mSource = NULL;
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->unk1D = 0;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ((ModelCreateArg*)arg)->mFlags = flags;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)arg));
    actorModel->setPriority(32);
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    actorModel->mFlags |= 0x40000000;
    makeMatrix(&actorModel->mMatrix, &rotation, &param->mPosition);
    actorModel->mFlags |= 0x40000000;
    actorModel->mScale = param->mScale;
    actorModel->updateMatrix();
    return actorModel;
}
