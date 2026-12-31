#pragma once

#include "Resource/DirectResourceFactory.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class Resource; }

// Makes the resources for texture packages.
// 0x4c bytes, as far as is known
class CtpkResourceFactory : public sead::DirectResourceFactory
{
public:
    ~CtpkResourceFactory(); // 006894CC
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 00689420 v1C

};
