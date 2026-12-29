#pragma once

#include "Resource/DirectResourceFactory.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class Resource; }

// Makes the resources for archives.
// 0x4c bytes, as far as is known
class ArchiveResourceFactory : public sead::DirectResourceFactory
{
public:
    ~ArchiveResourceFactory() {} // 0068950C
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 006894D0 v1C

};
