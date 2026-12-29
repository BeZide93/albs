#include "Gfx/DrawableParts.hpp"

#include "Actor/ActorModel.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/DrawableListNode.hpp"
#include "Gfx/MaterialHookList.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Gfx/ShadowVolumeDrawable.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

MeshDrawable::MeshDrawable(ActorModel* model, H3dMesh* mesh)
{
    mMaterialId = 0;
    mMaterialSortKey = 0;
    mSortKey = 0;
    mLightSetIndex = 0xFF;
    mShaderIndex = 0;
    mMeshKey = 0;
    mPriority = 0xFF;
    mIsTranslucent = false;
    s32 i = 0;
    mLayer = 0;
    do {
        DrawableListNode* node = &mNodes[safeIndex(i, 7)];
        i++;
        node->mDrawable = this;
    } while (i < 7);
    s32 materialId = mMaterialId;
    mSortKey = mLightSetIndex & 0x1F | mShaderIndex << 5 | mMeshKey << 0xD | mPriority << 0x13 | (mIsTranslucent ? 1 : 0) << 0x1B | (mLayer & 3) << 0x1C;
    mMaterialSortKey = materialId;
    mMesh = mesh;
    mModel = model;
    u16 materialIndex = mesh->mMaterialIndex;
    mMaterial = &mesh->mModel->mMaterials[materialIndex];
    ModelData* modelData = model->mModelData;
    u16 materialIndex2 = mesh->mMaterialIndex;
    ShaderEntry** entry = modelData->mShaderEntries;
    if ((u32)modelData->mShaderEntryNum > materialIndex2) entry = &entry[materialIndex2];
    mShader = *entry;
    mIsVisible = false;
    field<u8>(this, 0x9D) = 0;
    s32 meshOffset = (s32)((u8*)mesh + -(s32)mesh->mModel->mMeshes);
    s32 quotient = (s32)((join(0, meshOffset) + (s64)(s32)(s32)0x92492493 * meshOffset) >> 32);
    mPartIndex = (quotient >> 5) - (quotient >> 0x1F);
    mHooks = new MaterialHookList();
    mPriority = 0xC4;
    mMaterialId = mMaterial->mParams->mId;
    mShaderIndex = mShader->mIndex;
    u16 materialIndex3 = mMesh->mMaterialIndex;
    s32 stateIndex = materialIndex3 * 0x11;
    mLightSetIndex = field<u16>(mModel->mMaterialStates->mStates, stateIndex * 20 + 0x20);
    u16 key = mesh->mKey;
    mLayer = (key >> 8 | 0) & 3;
    mMeshKey = key;
    s32 sortKey = mLightSetIndex & 0x1F | mShaderIndex << 5 | (u8)key << 0xD | mPriority << 0x13 | (mIsTranslucent ? 1 : 0) << 0x1B | mLayer << 0x1C;
    mMaterialSortKey = mMaterialId;
    mSortKey = sortKey;
    H3dMaterialParams* params = mMaterial->mParams;
    mDepthReadBits = params->mFragmentCommands[params->mFrameAccessOffset + 4];
    H3dMaterialParams* params2 = mMaterial->mParams;
    mDepthWriteBits = params2->mFragmentCommands[params2->mFrameAccessOffset + 6];
}

ShadowVolumeDrawable::ShadowVolumeDrawable(ShadowMgr* owner, ModelData* model, bool isFront, s8 listKind)
{
    s32 i = 0;
    s32 zero_ = i;
    mMaterialSortKey = i;
    mSortKey = i;
    mMaterialId = zero_;
    mLightSetIndex = 0xFF;
    mShaderIndex = i;
    mMeshKey = i;
    mPriority = 0xFF;
    mIsTranslucent = i;
    mLayer = i;
    do {
        DrawableListNode* node = &mNodes[safeIndex(i, 7)];
        i++;
        node->mDrawable = this;
    } while (i < 7);
    s32 materialId = mMaterialId;
    mSortKey = mLightSetIndex & 0x1F | mShaderIndex << 5 | mMeshKey << 0xD | mPriority << 0x13 | (mIsTranslucent ? 1 : 0) << 0x1B | (mLayer & 3) << 0x1C;
    mMaterialSortKey = materialId;
    mIsVisible = zero_;
    mOwner = owner;
    mModel = model;
    mIsFront = isFront;
    mListKind = listKind;
    mPriority = isFront ? 0x70 : 0x71;
    if (listKind != 0) {
        mLayer = 1;
    } else {
        mLayer = zero_;
    }
    s32 materialId2 = mMaterialId;
    mSortKey = mLightSetIndex & 0x1F | mShaderIndex << 5 | mMeshKey << 0xD | mPriority << 0x13 | (mIsTranslucent ? 1 : 0) << 0x1B | (mLayer & 3) << 0x1C;
    mMaterialSortKey = materialId2;
}
