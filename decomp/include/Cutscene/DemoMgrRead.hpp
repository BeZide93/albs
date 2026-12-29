#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class DemoScreenFade;
struct S_004B0CD8_C;
struct S_004B0DB4_28_C4;
struct S_004B0DB4_28_C4_30;
struct S_004B0DB4___4;
struct S_004B0F04_23DC;
struct S_004B0F04__1C0;
namespace sead { class Color4f; }
namespace sead { class TokenIterator; }

// Lets a color cover the screen, stay and go again.
// 0x10 bytes, as far as is known
class DemoScreenFade
{
public:
    DemoScreenFade() : mFadeInEnd(0), mFadeOutStart(0), mFadeOutEnd(0), mFrame(0) {}
    bool update(sead::Color4f* color); // 004B0CD8

    s32 mFadeInEnd; // 0
    s32 mFadeOutStart; // 4
    s32 mFadeOutEnd; // 8
    s32 mFrame; // C
};

// 0x4 bytes, as far as is known
struct S_004B0CD8_C
{
    u8 unk0[0x4];
};

// 0x90 bytes, as far as is known
struct S_004B0DB4_28_C4_30
{
    u8 unk0[0x90];
};

// 0x4 bytes, as far as is known
struct S_004B0F04__1C0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004B0F04_23DC
{
    u8 unk0[0x4];
};

// Walks through a string from delimiter to delimiter (sead::SafeString::token_iterator).
// 0x14 bytes, as far as is known
class sead::TokenIterator
{
public:
    s32 getAndForward(sead::BufferedSafeString* out); // 00688CA0

    u8 unk0[0x4];
    sead::SafeString* mString; // 4
    s32 mIndex; // 8
    sead::SafeString mDelimiter; // C
};

// 0x8 bytes, as far as is known
struct S_004B0DB4___4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x34 bytes, as far as is known
struct S_004B0DB4_28_C4
{
    u8 unk0[0x30];
    S_004B0DB4_28_C4_30* unk30; // 30
};

extern u8 data_006F5C20[];
