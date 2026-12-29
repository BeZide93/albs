#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/FrameworkArg.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

class FaderDrawInfo;
class RenderViewport;
struct S_003BB8EC;
struct S_003BB8EC_1F4;
struct S_003BB8EC_1F4_20;
struct S_003BB8EC_1F4_20_0;
struct S_003BB8EC_1F4_64;
struct S_003BB8EC_1F4_64_0;
struct S_003BB8EC_1F4_64_0_0;
struct S_003BBBD4;
struct S_003BBC74;
struct S_003BBC74_1EC;
struct S_003BC2F0;
struct S_0048D934;
struct S_0048D9D0;
struct S_0048D9D0_0;
struct S_0048D9D0_5C;
struct S_0048D9D0__70;
struct S_0048D9D0__70_1C;
struct S_0048DAB4;
struct S_0048DAB4_5C;
struct S_0048DAB4_70;
struct S_0048DAB4_70_0;
struct S_0048DD08;
struct S_0048DD08_0;
struct S_0048DD08_1D8;
struct S_0048DD08_1DC;
struct S_0048DD08_1E0;
struct S_0048DD08_5C;
struct S_0048DD08_70;
struct S_0048DD08_70_0;
struct S_0048DD08_F4;
struct S_0048DD08_F4_0;
struct S_0048E128;
namespace sead { class FaderTaskBase; }
namespace sead { class TaskBase; }
namespace sead { class TaskCreateArg; }
namespace sead { class TaskDelegateSlot; }

// 0x8 bytes, as far as is known
class FaderDrawInfo
{
public:
    u8 mScreen; // 0
    u8 unk1[0x3];
    RenderViewport* mViewport; // 4
};

// 0x80 bytes, as far as is known
class sead::TaskCreateArg
{
public:
    TaskCreateArg(sead::TaskClassId* classId); // 001031B4
    TaskCreateArg(); // 0049FA78
    TaskCreateArg(sead::TaskClassId* classId, sead::FaderTaskBase* fader); // 0049F7B8
    static void make(sead::TaskCreateArg* out, sead::TaskBase* caller, const sead::TaskClassId& id, sead::FaderTaskBase* fader); // 0049F79C

    sead::TaskClassId mClassId; // 0
    sead::HeapPolicy mHeapPolicies[4]; // 8
    s32 mPrimaryHeapIndex; // 58
    sead::TaskBase* mParent; // 5C
    s32 mParameter; // 60
    sead::FaderTaskBase* mFader; // 64
    u8 unk68[0x4];
    sead::TaskBase** mOutTask; // 6C
    sead::TaskDelegateSlot* mSlot; // 70
    u8 unk74[0x4];
    u8 mTag; // 78
    u8 unk79[0x3];
    s32 mConstructCallback; // 7C
};

// 0x210 bytes, as far as is known
struct S_003BB8EC
{
    u8 unk0[0x1f4];
    S_003BB8EC_1F4* unk1F4; // 1F4
    u8 unk1F8[0x8];
    s32 unk200; // 200
    s32 unk204; // 204
    s32 unk208; // 208
    s32 unk20C; // 20C
};

// 0x68 bytes, as far as is known
struct S_003BB8EC_1F4
{
    u8 unk0[0x20];
    S_003BB8EC_1F4_20* unk20; // 20
    u8 unk24[0x38];
    s32 unk5C; // 5C
    u8 unk60[0x4];
    S_003BB8EC_1F4_64* unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_003BB8EC_1F4_20
{
    S_003BB8EC_1F4_20_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003BB8EC_1F4_64
{
    S_003BB8EC_1F4_64_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_003BB8EC_1F4_64_0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003BBBD4
{
    s32 unk0; // 0
};

// 0x1f8 bytes, as far as is known
struct S_003BBC74
{
    u8 unk0[0x1ec];
    S_003BBC74_1EC* unk1EC; // 1EC
    u8 unk1F0[0x4];
    s32 unk1F4; // 1F4
};

// 0x74 bytes, as far as is known
struct S_003BBC74_1EC
{
    u8 unk0[0x70];
    s32 unk70; // 70
};

// 0x1f3 bytes, as far as is known
struct S_003BC2F0
{
    u8 unk0[0x1f0];
    u8 unk1F0; // 1F0
    u8 unk1F1; // 1F1
    u8 unk1F2; // 1F2
};

// 0x34 bytes, as far as is known
struct S_0048D934
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x18 bytes, as far as is known
struct S_0048D9D0_5C
{
    u8 unk0[0x4];
    sead::CriticalSection unk4; // 4
};

// 0x18 bytes, as far as is known
struct S_0048DAB4_5C
{
    u8 unk0[0x4];
    sead::CriticalSection unk4; // 4
};

// 0x3c bytes, as far as is known
struct S_0048DAB4_70_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x1ec bytes, as far as is known
struct S_0048DD08
{
    S_0048DD08_0* unk0; // 0
    u8 unk4[0x58];
    S_0048DD08_5C* unk5C; // 5C
    u8 unk60[0xc];
    u8 unk6C; // 6C
    u8 unk6D[0x3];
    S_0048DD08_70* unk70; // 70
    sead::TaskCreateArg unk74; // 74
    u8 unkF4[0xe0];
    s32 unk1D4; // 1D4
    S_0048DD08_1D8* unk1D8; // 1D8
    S_0048DD08_1DC* unk1DC; // 1DC
    S_0048DD08_1E0* unk1E0; // 1E0
    u8 unk1E4[0x4];
    u8 unk1E8; // 1E8
    u8 unk1E9; // 1E9
    u8 unk1EA[0x2];
};

// 0x60 bytes, as far as is known
struct S_0048DD08_0
{
    u8 unk0[0x44];
    s32 unk44; // 44
    s32 unk48; // 48
    u8 unk4C[0x10];
    s32 unk5C; // 5C
};

// 0x18 bytes, as far as is known
struct S_0048DD08_5C
{
    u8 unk0[0x4];
    sead::CriticalSection unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_0048DD08_70_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_0048DD08_F4_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_0048DD08_1E0
{
    u8 unk0[0x4];
};

// 0x1e4 bytes, as far as is known
struct S_0048E128
{
    u8 unk0[0x1d8];
    s32 unk1D8; // 1D8
    s32 unk1DC; // 1DC
    s32 unk1E0; // 1E0
};

// 0x44 bytes, as far as is known
struct S_0048D9D0_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
    s32 unk40; // 40
};

// 0x144 bytes, as far as is known
struct S_003BB8EC_1F4_20_0
{
    u8 unk0[0x2];
    u8 unk2; // 2
    u8 unk3[0x139];
    s32 unk13C; // 13C
    s32 unk140; // 140
};

// 0x4 bytes, as far as is known
struct S_003BB8EC_1F4_64_0
{
    S_003BB8EC_1F4_64_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0048DAB4_70
{
    S_0048DAB4_70_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0048DD08_1D8
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_0048DD08_70
{
    S_0048DD08_70_0* unk0; // 0
    u8 unk4[0x2c];
    s32 unk30; // 30
};

// 0x34 bytes, as far as is known
struct S_0048DD08_F4
{
    S_0048DD08_F4_0* unk0; // 0
    u8 unk4[0x2c];
    s32 unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_0048DD08_1DC
{
    u8 unk0[0x4];
};

// 0x1ec bytes, as far as is known
struct S_0048DAB4
{
    u8 unk0[0x5c];
    S_0048DAB4_5C* unk5C; // 5C
    u8 unk60[0xc];
    u8 unk6C; // 6C
    u8 unk6D[0x3];
    S_0048DAB4_70* unk70; // 70
    sead::Vector3f unk74; // 74
    u8 unk80[0x154];
    s32 unk1D4; // 1D4
    u8 unk1D8[0xc];
    f32 unk1E4; // 1E4
    u8 unk1E8; // 1E8
    u8 unk1E9; // 1E9
    u8 unk1EA[0x2];
};

// 0x3c bytes, as far as is known
struct S_0048D9D0__70
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_0048D9D0__70_1C* unk1C; // 1C
    u8 unk20[0x18];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0xc bytes, as far as is known
struct S_0048D9D0__70_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1ec bytes, as far as is known
struct S_0048D9D0
{
    S_0048D9D0_0* unk0; // 0
    u8 unk4[0x58];
    S_0048D9D0_5C* unk5C; // 5C
    u8 unk60[0xc];
    u8 unk6C; // 6C
    u8 unk6D[0x3];
    s32 unk70; // 70
    sead::TaskCreateArg unk74; // 74
    u8 unkF4[0xe0];
    s32 unk1D4; // 1D4
    s32 unk1D8; // 1D8
    u8 unk1DC[0x8];
    f32 unk1E4; // 1E4
    u8 unk1E8; // 1E8
    u8 unk1E9; // 1E9
    u8 unk1EA[0x2];
};

void func_0049F8C4(S_0048D9D0* a0); // 0049F8C4
