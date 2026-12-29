#include "Resource/DirectResourceCreate.hpp"

#include "Heap/Heap.hpp"
#include "Resource/DirectResource.hpp"
#include "Types.hpp"

void sead::DirectResource::create(u8* buffer, u32 size, u32 allocSize, bool isAllocated, sead::Heap* heap)
{
    if (mRawData) return;
    mRawData = buffer;
    mRawSize = size;
    mBufferSize = allocSize;
    u32 settingFlag = mSettingFlag;
    mSettingFlag = isAllocated ? (s32)(settingFlag | 1) : (s32)(settingFlag & ~1);
    doCreate(buffer, size, heap);
}
