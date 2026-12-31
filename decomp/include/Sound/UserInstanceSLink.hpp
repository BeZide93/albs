#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_004A6868_C;
struct S_004A6868___18;
struct S_004A693C_0;
struct S_004A693C_10;
struct S_004A693C_18;
struct S_004A693C_18_4;
struct S_004A693C_18_C;
struct S_004A693C_1C;
namespace xlink { class CreateArgSLink; }
namespace xlink { class ResActionSLink; }
namespace xlink { class ResAssetSLink; }
namespace xlink { class ResAssetSetSLink; }
namespace xlink { class ResTriggerSLink; }
namespace xlink { class ResUserHeaderSLink; }
namespace xlink { class SystemSLink; }
namespace xlink { class UserResourceNodeSLink; }
namespace xlink { class UserResourceSLink; }

// 0x18 bytes, as far as is known
class xlink::CreateArgSLink
{
public:
    CreateArgSLink(const char* name, void* host); // 004A6848

    const char* mName; // 0
    void* mHost; // 4
    sead::Matrix34f* mMatrix; // 8
    sead::Vector3f* mPosition; // C
    s32 mActionSlotNum; // 10
    bool mIsPlayedByHost; // 14
    u8 unk15[0x3];
};

// 0x44 bytes, as far as is known
struct S_004A693C_18_4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s16 unk8; // 8
    s16 unkA; // A
    u8 unkC[0x38];
};

// 0x1c bytes, as far as is known
struct S_004A693C_18
{
    s32 unk0; // 0
    S_004A693C_18_4* unk4; // 4
    s32 unk8; // 8
    S_004A693C_18_C* unkC; // C
    u8 unk10[0x8];
    u16 unk18; // 18
    u8 unk1A[0x2];
};

// 0x20 bytes, as far as is known
struct S_004A693C_1C
{
    u8 unk0[0x20];
};

// 0xc bytes, as far as is known
struct S_004A693C_18_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s16 unk8; // 8
    s16 unkA; // A
};

// 0x4 bytes, as far as is known
struct S_004A6868_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004A6868___18
{
    u8 unk0[0x4];
};

// 0x20 bytes, as far as is known
struct S_004A693C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x8];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// 0x40 bytes, as far as is known
struct S_004A693C_10
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x24 bytes, as far as is known
class xlink::UserResourceSLink
{
public:
    UserResourceSLink(xlink::UserResourceNodeSLink* node, xlink::SystemSLink* system); // 004A6C38
    xlink::ResAssetSLink* searchAsset(const char* name, s32 condition0, s32 condition1); // 00110B44
    xlink::ResActionSLink* searchAction(const char* name); // 00110318
    void setHeader(xlink::ResUserHeaderSLink* header); // 004A6C10
    void setUp(); // 004A693C
    const char* getBoneName(s32 asset); // 004A6B60
    s32 countBones(); // 004A6B8C

    xlink::ResUserHeaderSLink* mHeader; // 0
    u8 unk4[0x4];
    xlink::ResAssetSetSLink* mSets; // 8
    xlink::ResActionSLink* mActions; // C
    xlink::ResAssetSLink* mAssets; // 10
    xlink::ResTriggerSLink* mTriggers; // 14
    const char* mNames; // 18
    xlink::UserResourceNodeSLink* mNode; // 1C
    xlink::SystemSLink* mSystem; // 20
};
