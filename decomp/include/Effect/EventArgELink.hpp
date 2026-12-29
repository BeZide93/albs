#pragma once

#include "Actor/EventPlayer.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0016BCBC__0;
struct S_0016BCBC__0_C;
struct S_0016BCBC__0_C_0;
struct S_0016BCBC__0_C_0_18;
struct S_0026F16C_;
struct S_0026F16C_18;
struct S_0026F16C_24;
struct S_0026F16C_2C;
struct S_0026F16C__8;
struct S_0035229C_8;
struct S_0035229C_8_4;
struct S_0035229C_C;
struct S_003E6D64_0;
struct S_003E6D64_0_C;
struct S_003E6D64_0_C_0;
struct S_003E6D64_0_C_0_18;
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class Handle; } }
namespace xlink { class EventArgELink; }
namespace xlink { class EventELink; }
namespace xlink { class ResAssetELink; }
namespace xlink { class UserInstanceELink; }

// 0x10 bytes, as far as is known
struct S_003E6D64_0
{
    u8 unk0[0xc];
    S_003E6D64_0_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_003E6D64_0_C
{
    S_003E6D64_0_C_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_003E6D64_0_C_0
{
    u8 unk0[0x18];
    S_003E6D64_0_C_0_18* unk18; // 18
};

// 0x3c bytes, as far as is known
struct S_003E6D64_0_C_0_18
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x2c];
};

// 0x98 bytes, as far as is known
struct S_0026F16C_18
{
    u8 unk0[0x90];
    sead::SafeString unk90; // 90
};

// 0x4 bytes, as far as is known
struct S_0026F16C__8
{
    S_0026F16C_* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0016BCBC__0
{
    u8 unk0[0xc];
    S_0016BCBC__0_C* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0016BCBC__0_C
{
    S_0016BCBC__0_C_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0016BCBC__0_C_0
{
    u8 unk0[0x18];
    S_0016BCBC__0_C_0_18* unk18; // 18
};

// 0x3c bytes, as far as is known
struct S_0016BCBC__0_C_0_18
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x2c];
};

// 0x18 bytes, as far as is known
class xlink::EventArgELink
{
public:
    void* mParams; // 0
    s32 mParamNum; // 4
    xlink::ResAssetELink* mAsset; // 8
    xlink::UserInstanceELink* mUser; // C
    nw::eft::Handle* mEffect; // 10
    xlink::EventELink* mEvent; // 14
};

// 0x34 bytes, as far as is known
struct S_0035229C_C
{
    u8 unk0[0x30];
    EventPlayer* unk30; // 30
};

// 0x8 bytes, as far as is known
struct S_0035229C_8
{
    u8 unk0[0x4];
    S_0035229C_8_4* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0035229C_8_4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Refers to an emitter set as long as its number is still the one it was made with.
// 0x8 bytes, as far as is known
class nw::eft::Handle
{
public:
    nw::eft::EmitterSet* mEmitterSet; // 0
    s32 mCreateId; // 4
};

// 0x8 bytes, as far as is known
struct S_0026F16C_2C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0026F16C_24
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0026F16C_
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_0026F16C__8* unk8; // 8
};
