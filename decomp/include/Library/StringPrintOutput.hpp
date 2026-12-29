#pragma once

#include "Actor/Boss/PrintOutput.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_C_006F6A20_4;
struct S_C_006F6A20_4_0;
namespace sead { class StringPrintOutput; }

// 0xc bytes, as far as is known
struct S_C_006F6A20_4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_006F6A20_4
{
    S_C_006F6A20_4_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Lets sead::PrintFormatter write into a string and counts the characters.
// 0xc bytes, as far as is known
class sead::StringPrintOutput : public sead::PrintOutput
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void print(const char* string, s32 length); // 004952F8 v08

    sead::BufferedSafeString* mString; // 4
    s32 mLength; // 8
};
