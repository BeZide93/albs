#include "Actor/ActorModel.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/H3dMaterialStateInit.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

const char* ActorModel::getMeshName(s32 mesh)
{
    H3dModel* model = mModelData->mModel;
    u16 v = field<u16>(field<s32>(mDrawables.at(mesh), 0x90), 0x4);
    return field<u16>(model, 0x88) <= v ? "" : model->mMeshNodeNames.mNodes[v + 1].mName;
}

s32 ActorModel::findMesh(const sead::SafeString& name)
{
    s32 i;
    H3dModel* model = mModelData->mModel;
    const char* nameText = name.cstr();
    s32 nodeIndex = model->mMeshNodeNames.find(nameText, getStringLength(nameText));
    if (nodeIndex - 0xFF00 != 0xFF) {
        s32 ptrNum = mDrawables.mPtrNum;
        for (i = 0; ptrNum > i; i++) {
            Drawable* mesh = mDrawables.at(i);
            if (field<u16>(field<s32>(mesh, 0x90), 0x4) == nodeIndex) return i;
        }
    }
    i = -1;
    return i;
}

u32* ActorModel::getConstantColor(s32 material, s32 index)
{
    s32 v = material * 0x11;
    return &mMaterialStates->mStates->mConstantColors[v * 5 + index];
}

s32 ActorModel::findMaterial(const sead::SafeString& name)
{
    H3dModel* model = mModelData->mModel;
    const char* p = name.cstr();
    return model->mMaterialNames.find(p, getStringLength(p));
}
