#include "Gfx/NameTree.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 ActorModel::findJoint(const sead::SafeString& name)
{
    H3dModel* model = mModelData->mModel;
    const char* jointName = name.cstr();
    return model->mBoneNames.find(jointName, getStringLength(jointName));
}

s32 NameTree::find(const char* name, s32 length)
{
    NameTreeNode* parent;
    NameTreeNode* nodes = mNodes;
    u16 firstIndex = nodes->mLeft;
    NameTreeNode* node = &nodes[firstIndex];
    if (field<u16>(this, 0x0) != 0) {
        if (nodes->mBit > node->mBit) {
            do {
                u32 bit = node->mBit;
                parent = node;
                if (bit >> 3 >= (u32)length || (asr((s8)name[(bit >> 3)], bit & 7) & 1) == 0) {
                    u16 leftIndex = parent->mLeft;
                    node = &nodes[leftIndex];
                } else {
                    u16 rightIndex = parent->mRight;
                    node = &nodes[rightIndex];
                }
            } while (parent->mBit > node->mBit);
        }
        const char* foundName = node->mName;
        if (foundName && func_0010FBAC(foundName, name) == 0) {
            s32 v2 = (s32)(((s64)0x2AAAAAAB * (s32)((u8*)node + -(s32)nodes - 0xC)) >> 32);
            return (u16)((v2 >> 1) - (v2 >> 0x1F));
        }
    }
    return 0xFFFF;
}
