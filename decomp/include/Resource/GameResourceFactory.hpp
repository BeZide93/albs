#pragma once

#include "Resource/DirectResourceFactory.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class Resource; }

// Makes the resources of GameResourceMgr that no other factory is named for.
// 0x4c bytes, as far as is known
class GameResourceFactory : public sead::DirectResourceFactory
{
public:
    ~GameResourceFactory(); // 004929B4
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 00689240 v1C

};

extern u8 data_006F5B80[];
