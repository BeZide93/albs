#pragma once

#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Types.hpp"

struct S_00111F1C_4;
struct S_00111F1C__320;
struct S_00111F1C__474;
struct S_00111F1C__C;
namespace nw { namespace eft { class Resource; } }

// 0x4 bytes, as far as is known
struct S_00111F1C__C
{
    nw::eft::Resource* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00111F1C__474
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00111F1C_4
{
    u8 unk0[0x4];
};

// 0x2b0 bytes, as far as is known
struct S_00111F1C__320
{
    nw::eft::EmitterInstance unk0; // 0
};
