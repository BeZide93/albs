#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0048A4E4_8;
struct S_0048A584;
struct S_0048A6CC_10_0;
struct S_00495FE8;
struct S_00495FE8_;
struct S_006875B0;
namespace sead { class Color4f; }
namespace sead { class FontBase; }
namespace sead { class GraphicsContext; }
namespace sead { class StringIterator; }

// 0x8 bytes, as far as is known
struct S_0048A584
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0048A6CC_10_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00495FE8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_00495FE8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// Walks through a string character by character (sead::SafeString::iterator).
// 0x20 bytes, as far as is known
class sead::StringIterator
{
public:
    s32 unk0; // 0
    sead::SafeString* mString; // 4
    s32 mIndex; // 8
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    S_006875B0* unk18; // 18
    sead::SafeString* unk1C; // 1C
};

// 0x4 bytes, as far as is known
class sead::FontBase
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual f32 getHeight() = 0; // v08
    virtual s32 vf0C() = 0; // v0C
    virtual f32 getCharWidth(u16 character) = 0; // v10
    virtual s32 vf14() = 0; // v14
    virtual void begin() = 0; // v18
    virtual void end() = 0; // v1C

};

// 0x4 bytes, as far as is known
struct S_0048A4E4_8
{
    u8 unk0[0x4];
};

void convertSjisToUtf16(const char16* out, s32 outSize, const char* text, s32 length); // 0048A374
void parseSign(s32* outSign, sead::StringIterator* it); // 0048A4E4
bool parseBase(s32* outBase, sead::StringIterator* it, const sead::SafeString& text); // 0048A584

extern sead::Color4f sTextMenuBackTopColor;
extern sead::Color4f sWhite;
extern sead::Vector3f* data_0079DFD0;
extern f32 data_0079DFD4;
extern f32 data_0079DFD8;
extern sead::GraphicsContext sTextWriterGraphicsContext;
