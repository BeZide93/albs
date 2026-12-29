#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class GameLoadArg;
struct S_001E1064_20_0;
struct S_001E1228_;
struct S_001E1228__0;
namespace sead { class FileDevice; }
namespace sead { class Heap; }
namespace sead { class ResourceFactory; }

// 0x4 bytes, as far as is known
struct S_001E1228_
{
    S_001E1228__0* unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_001E1228__0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x14 bytes, as far as is known
struct S_001E1064_20_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// How GameResourceMgr is to load a resource: the usual load argument, then the folder, the level (7: the current one) and the archive.
// 0x3c bytes, as far as is known
class GameLoadArg
{
public:
    GameLoadArg() : mInstanceHeap(NULL), mLoadDataHeap(NULL), mInstanceAlignment(32), mLoadDataAlignment(0), mLoadDataBuffer(NULL), mLoadDataBufferSize(0), mFactory(NULL), mDevice(NULL), mDivSize(0), mFolder("World"), mLevel(7), mArchive(4), unk36(0), mCopiesData(false), mIsUnlisted(false) {}
    sead::SafeString mPath; // 0
    sead::Heap* mInstanceHeap; // 8
    sead::Heap* mLoadDataHeap; // C
    s32 mInstanceAlignment; // 10
    s32 mLoadDataAlignment; // 14
    u8* mLoadDataBuffer; // 18
    u32 mLoadDataBufferSize; // 1C
    sead::ResourceFactory* mFactory; // 20
    sead::FileDevice* mDevice; // 24
    u32 mDivSize; // 28
    sead::SafeString mFolder; // 2C
    s8 mLevel; // 34
    s8 mArchive; // 35
    u8 unk36; // 36
    bool mCopiesData; // 37
    bool mIsUnlisted; // 38
    u8 unk39[0x3];
};
