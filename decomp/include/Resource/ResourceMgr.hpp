#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameLoadArg;
struct S_0049A690_0;
struct S_0049A690___0;
struct S_0049A778_0;
namespace sead { class Decompressor; }
namespace sead { class FileDevice; }
namespace sead { class Heap; }
namespace sead { class Resource; }
namespace sead { class ResourceFactory; }
namespace sead { class ResourceLoadArg; }
namespace sead { class ResourceMgr; }

// 0x38 bytes, as far as is known
class sead::ResourceMgr
{
public:
    ResourceMgr(); // 0010D3F0
    static void createInstance(sead::Heap* heap); // 0010C894
    void registerFactory(sead::IDisposer* factory, const sead::SafeString& extension); // 0048B8B8
    sead::Resource* tryLoad(GameLoadArg* arg, const sead::SafeString& factoryName, sead::Decompressor* decompressor); // 0048BB48
    sead::Resource* tryCreate(GameLoadArg* arg); // 0048BA30
    sead::ResourceFactory* findFactory(const sead::SafeString& name); // 0048B814
    void unload(sead::Resource* resource); // 0048BB30
    void unregisterDecompressor(sead::Decompressor* decompressor); // 0048BAB8
    void postCreateResources(); // 0048B7E4
    void removeFromPostCreateList(sead::Resource* resource); // 0048BAF4
    void unregisterFactory(sead::ResourceFactory* factory); // 0048B994

    u8 unk0[0x10];
    sead::ListImpl mFactories; // 10
    sead::ListImpl mPostCreateResources; // 1C
    sead::ListImpl mDecompressors; // 28
    sead::ResourceFactory* mNullResourceFactory; // 34
};

// 0x2c bytes, as far as is known
class sead::ResourceLoadArg
{
public:
    sead::SafeString mPath; // 0
    sead::Heap* mInstanceHeap; // 8
    sead::Heap* mLoadDataHeap; // C
    s32 mInstanceAlignment; // 10
    s32 mLoadDataAlignment; // 14
    u8* mLoadDataBuffer; // 18
    u32 mLoadDataBufferSize; // 1C
    u8 unk20[0x4];
    sead::FileDevice* mDevice; // 24
    u32 mDivSize; // 28
};

// 0xc bytes, as far as is known
struct S_0049A690___0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_0049A690_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x8];
    s32 unk18; // 18
};

// 0x1c bytes, as far as is known
struct S_0049A778_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    s32 unk18; // 18
};
