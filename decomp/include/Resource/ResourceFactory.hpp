#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class Decompressor; }
namespace sead { class Resource; }
namespace sead { class ResourceFactory; }
namespace sead { class ResourceLoadArg; }

// Nintendo's sead::ResourceFactory: makes the resources of one kind; the ending of a file's name says which factory it needs.
// 0x4c bytes, as far as is known
class sead::ResourceFactory : public sead::IDisposer
{
public:
    ~ResourceFactory(); // 004929B8
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual sead::Resource* tryLoad(sead::ResourceLoadArg* arg) { return NULL; } // pure in the game, v10
    virtual sead::Resource* tryLoadWithDecomp(sead::ResourceLoadArg* arg, sead::Decompressor* decompressor) { return NULL; } // pure in the game, v14
    virtual s32 vf18() { return 0; } // pure in the game, v18

    sead::ListNode mListNode; // 10
    sead::ResourceFactory* mListObject; // 18
    s32 mList; // 1C
    sead::FixedSafeString<32> mExt; // 20
};
