#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_C_006F54EC_8;
struct S_C_006F54EC_8_8;
struct S_C_006F54EC_8_8_1C;
namespace sead { class AssertEvent; }

// 0xc bytes, as far as is known
struct S_C_006F54EC_8
{
    u8 unk0[0x4];
    S_C_006F54EC_8* unk4; // 4
    S_C_006F54EC_8_8* unk8; // 8
};

// 0x3c bytes, as far as is known
struct S_C_006F54EC_8_8
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_C_006F54EC_8_8_1C* unk1C; // 1C
    u8 unk20[0x18];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0xc bytes, as far as is known
struct S_C_006F54EC_8_8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Those who want to hear of a failed assertion.
// 0x10 bytes, as far as is known
class sead::AssertEvent
{
public:
    virtual ~AssertEvent(); // 00688990 v00

    sead::ListImpl mSlots; // 4
};
