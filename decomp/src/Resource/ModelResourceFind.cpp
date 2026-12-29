#include "Actor/AnimDataMaterials.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/CompareText.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

AnimData* ModelResource::findAnim(const sead::SafeString& name, s32 type)
{
    s32 isFound;
    void** current = mAnims.mPtrs;
    void** end = &current[mAnims.mPtrNum];
    if (current != end) {
        for (;;) {
            s32 anim = field<s32>(*current, 0x0);
            if (field<u8>(anim, 0x5) == type && name.isEqual((const char*)field<s32>(anim, 0x0))) {
                isFound = 1;
            } else {
                isFound = 0;
            }
            if (isFound != 0) break;
            current = &current[1];
            if (current == end) return NULL;
        }
        return (AnimData*)*current;
    }
    return NULL;
}

ModelData* ModelResource::findModel(const sead::SafeString& name)
{
    s32 isFound;
    ModelResource** current = mModels.ptrs();
    ModelResource** end = &current[mModels.mPtrNum];
    if (current != end) {
        for (;;) {
            if (name.isEqual((const char*)field<s32>((*current)->mListNode.mNext, 0x84))) {
                isFound = 1;
            } else {
                isFound = 0;
            }
            if (isFound != 0) break;
            current = &current[1];
            if (current == end) return NULL;
        }
        return (ModelData*)*current;
    }
    return NULL;
}
