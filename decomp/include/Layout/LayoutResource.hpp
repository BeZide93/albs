#pragma once

#include "Layout/GameDrawVisitor.hpp"
#include "Layout/LayoutResourceAccessor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class LayoutResource;
struct S_0026E810_0;
struct S_0026E810_88;
struct S_003FDE0C;
struct S_003FDE0C_0;
class SarcFileName;
namespace sead { class Heap; }

// 0x1c bytes, as far as is known
struct S_0026E810_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_0026E810_88
{
    u8 unk0[0x4];
};

// 0x100 bytes, as far as is known
class SarcFileName
{
public:
    char mName[256]; // 0
};

// 0x40 bytes, as far as is known
struct S_003FDE0C_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x50 bytes, as far as is known
struct S_003FDE0C
{
    S_003FDE0C_0* unk0; // 0
    u8 unk4[0x44];
    sead::SafeString unk48; // 48
};

// The archive of a layout: its files, textures and fonts.
// 0x144 bytes, as far as is known
class LayoutResource : public GameResource
{
public:
    ~LayoutResource(); // 00232BBC
    virtual void doCreate(u8* buffer, u32 size, sead::Heap* heap); // 0023288C v18

    LayoutResourceAccessor mAccessor; // B4
};
