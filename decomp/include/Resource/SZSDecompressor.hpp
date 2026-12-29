#pragma once

#include "Resource/Decompressor.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Types.hpp"

struct S_00115E38;
struct S_004929F0_4;
struct S_00492D98_;
struct S_00492D98__;
namespace sead { class Resource; }
namespace sead { class ResourceLoadArg; }
namespace sead { class SZSDecompContext; }
namespace sead { class SZSDecompressor; }

// 0x8 bytes, as far as is known
struct S_00115E38
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
class sead::SZSDecompContext
{
public:
    void initialize(void* dst); // 00492D20

    u8* mDest; // 0
    s32 mDestCount; // 4
    s32 mForceDestCount; // 8
    u8 mFlagMask; // C
    u8 mFlags; // D
    u8 mPackHigh; // E
    u8 mStep; // F
    u16 mLzOffset; // 10
    u8 mHeaderSize; // 12
    u8 unk13[0x1];
};

// 0x14 bytes, as far as is known
struct S_004929F0_4
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00492D98_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00492D98__
{
    s32 unk0; // 0
};

// 0x54 bytes, as far as is known
class sead::SZSDecompressor : public sead::Decompressor
{
public:
    SZSDecompressor(u32 workSize, u8* workBuffer); // 00493250
    ~SZSDecompressor() {} // 0049338C
    virtual u8* tryDecompFromDevice(sead::ResourceLoadArg* loadArg, sead::Resource* resource, u32* outSize, u32* outAllocSize, bool* outAllocated); // 00492D98 v08
    static u32 getDecompSize(void* src); // 00492D50
    static u32 getDecompAlignment(void* src); // 00492D74
    static s32 streamDecomp(sead::SZSDecompContext* context, void* src, u32 len); // 004929F0

    u32 mWorkSize; // 4C
    u8* mWorkBuffer; // 50
};

s32 decodeSZS(void* dst, void* src); // 00115E38

extern u8 data_006F4EA8[];
extern u8 sHostEndian;
