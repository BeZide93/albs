#pragma once

#include "Gfx/S_001150CC.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "Types.hpp"
#include <stdarg.h>

class PrintfState;
struct S_001124C8__0;
struct S_001124C8__100;
struct S_001124C8__18;
struct S_001124C8__18_274;
struct S_001124C8__4;
struct S_001124C8__CC;
struct S_001124C8__D0;
struct S_001124C8__DC;
struct S_001124C8__F4;
struct S_001124C8__F8;
struct S_00112D2C_4;
struct S_00112D70_70;
struct S_0011307C_0;
struct S_001132E8;
struct S_00113388;
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class Primitive; } }
namespace nw { namespace eft { class ResEmitter; } }
namespace nw { namespace eft { class ResEmitterSet; } }
namespace nw { namespace eft { class ResEmitterSetData; } }
namespace nw { namespace eft { class ResTexture; } }
namespace nw { namespace eft { class ShaderProgram; } }
namespace sead { class Heap; }

// 0x3c bytes, as far as is known
class nw::eft::ResEmitterSet
{
public:
    nw::eft::ResEmitterSetData* mHeader; // 0
    nw::eft::ResEmitter* mEmitters; // 4
    s32 mEmitterNum; // 8
    s32 mUserData; // C
    u8 unk10[0x10];
    const char* mName; // 20
    u8 unk24[0x4];
    nw::eft::ShaderProgram** mShaderPrograms; // 28
    s32 mShaderProgramNum; // 2C
    nw::eft::Primitive** mPrimitives; // 30
    s32 mPrimitiveNum; // 34
    s32 mTextures; // 38
};

// 0x8 bytes, as far as is known
class nw::eft::ResEmitter
{
public:
    s32 mDataOffset; // 0
    nw::eft::EmitterData* mData; // 4
};

// 0x28 bytes, as far as is known
class nw::eft::ResTexture
{
public:
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    u8 unkC; // C
    u8 unkD; // D
    u8 unkE; // E
    u8 unkF; // F
    u8 unk10[0x4];
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C; // 1C
    u8 unk1D; // 1D
    u8 unk1E[0x2];
    s32 unk20; // 20
    s32 unk24; // 24
};

// 0x10 bytes, as far as is known
struct S_0011307C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_00113388
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001124C8__100
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_00112D70_70
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x1cc bytes, as far as is known
struct S_001124C8__18
{
    u8 unk0[0x19c];
    sead::Matrix34f unk19C; // 19C
};

// 0x4 bytes, as far as is known
struct S_001124C8__0
{
    u8 unk0[0x4];
};

// 0xd4 bytes, as far as is known
struct S_001124C8__CC
{
    u8 unk0[0xd0];
    S_001124C8__D0* unkD0; // D0
};

// 0x4 bytes, as far as is known
struct S_00112D2C_4
{
    u8 unk0[0x4];
};

// 0x808 bytes, as far as is known
struct S_001124C8__F4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x50];
    sead::Heap* unk58; // 58
    sead::Heap* unk5C; // 5C
    sead::Heap* unk60; // 60
    u8 unk64[0x4];
    nn::gr::Vertex unk68; // 68
    nn::gr::IndexStream unk7F8; // 7F8
    sead::Heap* unk804; // 804
};

// 0x808 bytes, as far as is known
struct S_001124C8__F8
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x50];
    sead::Heap* unk58; // 58
    sead::Heap* unk5C; // 5C
    sead::Heap* unk60; // 60
    u8 unk64[0x4];
    nn::gr::Vertex unk68; // 68
    nn::gr::IndexStream unk7F8; // 7F8
    sead::Heap* unk804; // 804
};

// 0x4 bytes, as far as is known
struct S_001124C8__4
{
    u8 unk0[0x4];
};

// 0x144 bytes, as far as is known
struct S_001124C8__DC
{
    u8 unk0[0x8];
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    u8 unk14[0x12c];
    S_001124C8__DC* unk140; // 140
};

// 0xc bytes, as far as is known
struct S_001124C8__18_274
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0xd0 bytes, as far as is known
struct S_001124C8__D0
{
    u8 unk0[0xcc];
    S_001124C8__CC* unkCC; // CC
};

// 0x1c8 bytes, as far as is known
struct S_001132E8
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_001150CC unk8; // 8
    s32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
    u8 unk48[0x180];
};

namespace nw { namespace eft { sead::Random* getRandom(); } } // 00112388
s32 _printf_fp_dec(PrintfState* state, s32 conversion, va_list args); // 00112D6C
void _btod_d2e(s32 high, s32 low, s32 unused); // 001138B4
s32 nngxGetPhysicalAddr(void* address); // 001139F8
s32 func_001139FC(sead::Heap* a0); // 001139FC
s32 __ARM_fpclassify(s32 low, s32 high); // 001145C0

extern u32 sVramStartAddress8;
