#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"
#include <stdarg.h>

class FpDigits;
class PrintfState;
struct S_0030059C_5D4;
struct S_00300720;
struct S_00300720_;
struct S_00300750;
struct S_00300750_;
namespace nn { namespace fnd { class ExpHeap; } }

// 0x8 bytes, as far as is known
struct S_00300720_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00300720
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00300750_
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00300750
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0030059C_5D4
{
    u8 unk0[0x4];
};

void func_002FFFC0(const char* a0, s32 a1, s32 a2); // 002FFFC0
void* allocateFromInitHeap(s32 size); // 002FFFC4
u32 divideBy10(u32 value); // 003000A4
void func_00300180(s32 a0, s32 a1); // 00300180
void __rt_raise(s32 signal, s32 kind); // 00300598
void func_00300720(S_00300720* a0, S_00300720_* a1, s32 a2); // 00300720
void func_00300750(S_00300750* a0, S_00300750_* a1, s32 a2); // 00300750
void _printf_pre_padding(PrintfState* state); // 00300028
void _printf_post_padding(PrintfState* state); // 00300054
s32 _printf_truncate_signed(s32 value, PrintfState* state); // 00300076
u32 _printf_truncate_unsigned(u32 value, PrintfState* state); // 0030008C
s32 _printf_int_common(PrintfState* state, s32 count, const char* prefix, s32 prefixLength); // 003000D0
s32 __printf(PrintfState* state, va_list args); // 0030036C
s32 _wcrtomb(char* to, char16 character, s32* state); // 003004F4
s32 _is_digit(s32 character); // 00300538
FpDigits _fp_digits(u8* digits, f64* value, s32 wanted, s32 isFixed); // 003007D2
s32 _printf_fp_dec_real(PrintfState* state, s32 conversion, va_list args); // 0030096C

extern s32 data_0070BBF8;
extern sead::SafeString sSceneEnvDarkKey;
extern sead::SafeString sSceneEnvDarkBackgroundKey;
extern sead::SafeString sSceneEnvDarkLightKey;
extern nn::fnd::ExpHeap* data_007149E8;
extern sead::Vector3f sModelTextureCenter;
