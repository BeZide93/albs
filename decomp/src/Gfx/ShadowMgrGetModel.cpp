#include "Gfx/ShadowMgrGetModel.hpp"

#include "Gfx/ShaderEntry.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Types.hpp"

// The first five models are the manager's own; the others are taken from the resource of the first actor that asks for them.
ModelData* ShadowMgr::getModel(s32 index, ModelResource* resource)
{
    ModelData** result;
    ModelData** slot = &mModels[safeIndex(index, 8)];
    if (!*slot) {
        s32 modelNum = resource->mModels.mPtrNum;
        if (modelNum > 0) mModels[safeIndex(index, 8)] = modelNum != 0 ? (ModelData*)*resource->mModels.ptrs() : NULL;
        result = &mModels[0];
        if ((u32)index >= 8) return *result;
    } else {
        result = &mModels[0];
        if ((u32)index >= 8) return *result;
    }
    result = &result[index];
    return *result;
}
