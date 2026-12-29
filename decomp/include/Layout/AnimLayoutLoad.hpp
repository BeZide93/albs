#pragma once

#include "Message/MessageSetLoad.hpp"
#include "Types.hpp"

class MessageMgr;
struct S_00167E04_0;
struct S_00167E44;
struct S_00167E44__;
struct S_00167E44___B4;
struct S_00167E44___B4_0;
namespace nw { namespace lyt { class TextInfo; } }

// 0x30 bytes, as far as is known
struct S_00167E44___B4_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_00167E04_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x80 bytes, as far as is known
struct S_00167E44
{
    MessageMgr* unk0; // 0
    MessageSet unk4; // 4
    u8 unk10[0x10];
    s32 unk20; // 20
    u8 unk24[0x5a];
    u16 unk7E; // 7E
};

// 0x100 bytes, as far as is known
struct S_00167E44__
{
    u8 unk0[0x3c];
    f32 unk3C; // 3C
    f32 unk40; // 40
    u8 unk44[0x3c];
    S_00167E44 unk80; // 80
};

// 0x10 bytes, as far as is known
class nw::lyt::TextInfo
{
public:
    const char* mText; // 0
    s32 mTextLength; // 4
    s32 mBufferLength; // 8
    s32 mForcedTextLength; // C
};

// 0x4 bytes, as far as is known
struct S_00167E44___B4
{
    S_00167E44___B4_0* unk0; // 0
};

extern s32 sPictureTypeInfo;
