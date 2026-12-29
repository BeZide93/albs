#pragma once

#include "Resource/DirectResourceFactory.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class Resource; }

// Makes the resources for the collision of a room.
// 0x4c bytes, as far as is known
class KclResourceFactory : public sead::DirectResourceFactory
{
public:
    ~KclResourceFactory(); // 00689540
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 00689510 v1C

};
