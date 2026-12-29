#pragma once

#include "Resource/DirectResourceFactory.hpp"
#include "Types.hpp"

namespace sead { class Heap; }
namespace sead { class Resource; }

// Makes the resources for models.
// 0x4c bytes, as far as is known
class ModelResourceFactory : public sead::DirectResourceFactory
{
public:
    ~ModelResourceFactory(); // 0068941C
    virtual sead::Resource* newResource(sead::Heap* heap, s32 alignment); // 006893EC v1C

};
