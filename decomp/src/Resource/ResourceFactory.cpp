#include "Resource/ResourceMgr.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "Resource/Decompressor.hpp"
#include "Resource/DirectResourceFactory.hpp"
#include "Resource/DirectoryBase.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/FileDeviceMgrLoad.hpp"
#include "Resource/ResourceFactory.hpp"
#include "Sound/ExternalSoundPlayer.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskMgr.hpp"
#include "Types.hpp"

void sead::ResourceMgr::unregisterFactory(sead::ResourceFactory* factory)
{
    sead::ListNode* listNode = factory ? &factory->mListNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mFactories.mCount--;
    }
}

sead::ResourceFactory::~ResourceFactory()
{
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) sResourceMgr2->unregisterFactory(this);
}

sead::Resource* sead::DirectResourceFactory::tryLoadWithDecomp(sead::ResourceLoadArg* arg, sead::Decompressor* decompressor)
{
    u32 dataSize;
    u32 bufferSize;
    s32 isAllocated[1];
    sead::Resource* resource = newResource(arg->mInstanceHeap, arg->mInstanceAlignment);
    if (resource) {
        dataSize = 0;
        bufferSize = 0;
        field<u8>(isAllocated, 0x0) = 0;
        u8* data = decompressor->tryDecompFromDevice(arg, resource, &dataSize, &bufferSize, (bool*)isAllocated);
        if (data) {
            s32 loadedSize = dataSize;
            s32 loadedBufferSize = bufferSize;
            sead::Heap* instanceHeap = arg->mInstanceHeap;
            s8 needsUnload = field<s8>(isAllocated, 0x0);
            if (field<s32>(resource, 0x14) == 0) {
                field<s32>(resource, 0x14) = (s32)data;
                field<s32>(resource, 0x18) = loadedSize;
                field<s32>(resource, 0x1C) = loadedBufferSize;
                s32 settingFlag = field<s32>(resource, 0x20);
                field<s32>(resource, 0x20) = needsUnload != 0 ? settingFlag | 1 : settingFlag & ~1;
                vcall<void>(resource, 0x18, (s32)data, loadedSize, (s32)instanceHeap, (s32)&bufferSize, (s32)isAllocated);
            }
            return resource;
        }
        vcall<void>(resource, 0xC);
    }
    return NULL;
}

sead::Resource* sead::DirectResourceFactory::tryLoad(sead::ResourceLoadArg* arg)
{
    sead::FileLoadArg fileArg;
    u8* data;
    sead::Resource* resource = newResource(arg->mInstanceHeap, arg->mInstanceAlignment);
    if (resource) {
        new (&fileArg) sead::SafeString((const char*)data_006C57E0);
        fileArg.mBuffer = NULL;
        fileArg.mBufferSize = 0;
        fileArg.mHeap = NULL;
        fileArg.mAlignment = 0;
        fileArg.mDivSize = 0;
        fileArg.mReadSize = 0;
        fileArg.mRoundupSize = 0;
        fileArg.mNeedUnload = false;
        fileArg.mPath.mStringTop = arg->mPath.mStringTop;
        fileArg.mBuffer = arg->mLoadDataBuffer;
        fileArg.mBufferSize = arg->mLoadDataBufferSize;
        fileArg.mHeap = arg->mLoadDataHeap;
        fileArg.mDivSize = arg->mDivSize;
        s32 loadDataAlignment = arg->mLoadDataAlignment;
        if (loadDataAlignment != 0) {
            fileArg.mAlignment = loadDataAlignment;
        } else {
            s32 direction = arg->mInstanceAlignment >= 0 ? 1 : -1;
            fileArg.mAlignment = direction * vcall<s32>(resource, 0x14);
        }
        sead::FileDevice* device = arg->mDevice;
        if (!device) {
            data = sFileDeviceMgr->tryLoad(&fileArg);
        } else {
            data = device->tryLoad(&fileArg);
        }
        u8* loadedData = data;
        if (loadedData) {
            bool needUnload = fileArg.mNeedUnload;
            sead::Heap* instanceHeap = arg->mInstanceHeap;
            u32 readSize = fileArg.mReadSize;
            f32 roundupSize = flt(fileArg.mRoundupSize);
            if (field<s32>(resource, 0x14) == 0) {
                field<s32>(resource, 0x14) = (s32)loadedData;
                field<s32>(resource, 0x18) = readSize;
                field<f32>(resource, 0x1C) = roundupSize;
                s32 settingFlag = field<s32>(resource, 0x20);
                field<s32>(resource, 0x20) = needUnload ? settingFlag | 1 : settingFlag & ~1;
                vcall<void>(resource, 0x18, (s32)loadedData, readSize, (s32)instanceHeap);
            }
            return resource;
        }
        vcall<void>(resource, 0xC);
    }
    return NULL;
}
