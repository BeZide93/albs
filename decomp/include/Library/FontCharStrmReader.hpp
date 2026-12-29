#pragma once

#include "Types.hpp"

struct S_00420434_0;
struct S_0042046C_0;
struct S_004204D8_0;
struct S_004204EC_0;
namespace nw { namespace font { class CharStrmReader; } }

// Reads a text character by character in the font's encoding; the last two are a pointer to the member function that does it.
// 0xc bytes, as far as is known
class nw::font::CharStrmReader
{
public:
    u16 readNextCharSjis(); // 00420434
    u16 readNextCharUtf8(); // 0042046C
    u16 readNextCharUtf16(); // 004204D8
    u16 readNextCharCp1252(); // 004204EC

    const char16* mText; // 0
    s32 mReadFunction; // 4
    s32 mReadAdjustment; // 8
};

// 0x4 bytes, as far as is known
struct S_00420434_0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_0042046C_0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3[0x1];
};

// 0x4 bytes, as far as is known
struct S_004204D8_0
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_004204EC_0
{
    u8 unk0; // 0
    u8 unk1[0x3];
};
