#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00320E80_174;
struct S_00320E80_174_0;
struct S_00320E80_178;
struct S_00320E80_188;
struct S_00320E80_194;
struct S_00320E80_19C;
struct S_00320E80_1A0;
struct S_00588A64;
class SaveFilePlayer;

// 0x18 bytes, as far as is known
struct S_00320E80_178
{
    sead::BufferedSafeString unk0; // 0
    u8 unkC[0xc];
};

// 0x4 bytes, as far as is known
struct S_00320E80_174
{
    S_00320E80_174_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00320E80_188
{
    S_00588A64* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00320E80_1A0
{
    sead::BufferedSafeString unk0; // 0
    f32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_00320E80_19C
{
    S_00320E80_1A0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00320E80_194
{
    u8 unk0[0x4];
};

// The player's name and the difficulty of a save file.
// 0x18 bytes, as far as is known
class SaveFilePlayer
{
public:
    void setHardMode(); // 00320D50
    void setName(const char16* name, s32 length); // 00320D78
    bool isNameEmpty(); // 0054D240
    void fillEmptyName(); // 00320DB0

    char16 mName[11]; // 0
    bool mIsHardMode; // 16
    u8 unk17[0x1];
};

// 0x18 bytes, as far as is known
struct S_00320E80_174_0
{
    u8 unk0[0x14];
    S_00320E80_1A0* unk14; // 14
};
