#pragma once

#include "Resource/ResourceFactory.hpp"
#include "Types.hpp"

namespace sead { class Decompressor; }
namespace sead { class DirectResourceFactory; }
namespace sead { class Heap; }
namespace sead { class Resource; }
namespace sead { class ResourceLoadArg; }

// 0x4c bytes, as far as is known
class sead::DirectResourceFactory : public sead::ResourceFactory
{
public:
    ~DirectResourceFactory(); // 00689574
    virtual sead::Resource* tryLoad(sead::ResourceLoadArg* arg); // 0049A778 v10
    virtual sead::Resource* tryLoadWithDecomp(sead::ResourceLoadArg* arg, sead::Decompressor* decompressor); // 0049A690 v14
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 00689544 v1C
    virtual s32 vf18() { return 0; } // never called: not in the game, v18

};
