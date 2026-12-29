#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class StrTreeMap; }
namespace sead { class StrTreeMapNode; }

// A red-black tree by name: every node has a copy of its key.
// 0x14 bytes, as far as is known
class sead::StrTreeMap
{
public:
    sead::StrTreeMapNode* insert(sead::StrTreeMapNode* root, sead::StrTreeMapNode* node); // 00687F18
    void onClearNode(sead::StrTreeMapNode* node); // 00687504
    void onClearNode_00687588(sead::StrTreeMapNode* node); // 00687588
    sead::StrTreeMapNode* find(sead::StrTreeMapNode* node, const sead::SafeString& key); // 0069149C

    sead::StrTreeMapNode* mRoot; // 0
    sead::StrTreeMapNode* mFreeNodes; // 4
    void* mWork; // 8
    s32 mSize; // C
    s32 mCapacity; // 10
};
