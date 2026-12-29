#pragma once

#include "Types.hpp"

struct S_004A6528_10;
struct S_004A6528_10_0;
struct S_004A6528_2C;
struct S_004A6528_8;
struct S_004A6528_C;
namespace xlink { class ActionSlotSLink; }
namespace xlink { class ResActionSLink; }
namespace xlink { class ResourceBuffer; }
namespace xlink { class UserInstanceSLink; }
namespace xlink { class UserResourceSLink; }

// 0xc bytes, as far as is known
class xlink::ActionSlotSLink
{
public:
    ActionSlotSLink(); // 004A6510
    void calc(xlink::UserInstanceSLink* user); // 004A6354

    xlink::ResActionSLink* mAction; // 0
    s32 mFrame; // 4
    s32 mLastFrame; // 8
};

// 0xc bytes, as far as is known
class xlink::ResActionSLink
{
public:
    s32 mNameOffset; // 0
    const char* mName; // 4
    s16 mFirstTrigger; // 8
    s16 mLastTrigger; // A
};

// 0x10 bytes, as far as is known
struct S_004A6528_C
{
    u8 unk0[0x8];
    const char* unk8; // 8
    xlink::UserResourceSLink* unkC; // C
};

// 0x24 bytes, as far as is known
struct S_004A6528_8
{
    u8 unk0[0x20];
    xlink::ResourceBuffer* unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_004A6528_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_004A6528_10_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004A6528_10
{
    S_004A6528_10_0* unk0; // 0
};
