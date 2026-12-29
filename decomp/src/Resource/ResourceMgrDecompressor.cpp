#include "Raw.hpp"
#include "Resource/Decompressor.hpp"
#include "Resource/ResourceMgr.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::ResourceMgr::unregisterDecompressor(sead::Decompressor* decompressor)
{
    sead::ListNode* listNode = decompressor ? &decompressor->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mDecompressors.mCount--;
    }
}
