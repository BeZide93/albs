#include "Resource/DirectResource.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Types.hpp"

void sead::DirectResource::unbind()
{

}

void sead::DirectResource::reload(sead::Heap* heap)
{

}

void sead::DirectResource::doCreate(u8* buffer, u32 size, sead::Heap* heap)
{

}

sead::DirectResource::DirectResource()
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    unkC = this;
    unk10 = 0;
    mRawData = NULL;
    mRawSize = 0;
    mBufferSize = 0;
    mSettingFlag = 0;
}

sead::DirectResource::~DirectResource()
{
    if ((s32)(mSettingFlag & 1) != 0) deleteArray(mRawData);
}

void sead::DirectResource::doPostCreate()
{

}

s32 sead::DirectResource::getLoadDataAlignment()
{
    return 4;
}
