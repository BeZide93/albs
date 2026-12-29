#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

namespace sead { class DirectResource; }
namespace sead { class Heap; }

// Nintendo's sead::DirectResource, a file that is used as it was loaded.
// 0x24 bytes
class sead::DirectResource : public sead::Resource
{
public:
    SEAD_RTTI_OVERRIDE(sead::DirectResource, sead::Resource);
    DirectResource(); // 0048FB4C
    virtual ~DirectResource(); // 0048FBB4 v08
    virtual void doPostCreate(); // 0049F730 v10
    virtual s32 getLoadDataAlignment(); // 0057E700 v14
    virtual void doCreate(u8* buffer, u32 size, sead::Heap* heap); // 0048FB48 v18
    void unbind(); // 0014AFE0
    void reload(sead::Heap* heap); // 0014AFE4
    void create(u8* buffer, u32 size, u32 allocSize, bool isAllocated, sead::Heap* heap); // 0048FAF8

    sead::DirectResource* unkC; // C
    s32 unk10; // 10
    u8* mRawData; // 14
    u32 mRawSize; // 18
    u32 mBufferSize; // 1C
    u32 mSettingFlag; // 20
};
