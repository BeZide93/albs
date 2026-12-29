#pragma once

#include "Resource/ResourceMgr.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Decompressor; }
namespace sead { class Resource; }
namespace sead { class ResourceLoadArg; }
namespace sead { class ResourceMgr; }

// Nintendo's sead::Decompressor: unpacks files; the ending of the name says which one is needed.
// 0x4c bytes, as far as is known
class sead::Decompressor : public sead::IDisposer
{
public:
    ~Decompressor(); // 0048BFBC
    virtual u8* tryDecompFromDevice(sead::ResourceLoadArg* loadArg, sead::Resource* resource, u32* outSize, u32* outAllocSize, bool* outAllocated) = 0; // v08

    sead::ListNode mListNode; // 10
    sead::Decompressor* mListObject; // 18
    s32 mList; // 1C
    sead::FixedSafeString<32> mExt; // 20
};

extern sead::ResourceMgr* sResourceMgr;
inline sead::Decompressor::~Decompressor()
{
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) sResourceMgr2->unregisterDecompressor(this);
}
