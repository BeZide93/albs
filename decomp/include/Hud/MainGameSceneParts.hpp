#pragma once

#include "Types.hpp"

struct S_003FFE34;
struct S_0043FB44_;
struct S_0043FB44_178;
struct S_0043FB44_FC;
struct S_00440358_74;
namespace nw { namespace lyt { class Pane; } }

// 0x71 bytes, as far as is known
struct S_0043FB44_
{
    u8 unk0[0x70];
    u8 unk70; // 70
};

// 0x45 bytes, as far as is known
struct S_0043FB44_178
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x28 bytes, as far as is known
struct S_0043FB44_FC
{
    u8 unk0[0x20];
    nw::lyt::Pane* unk20; // 20
    S_003FFE34* unk24; // 24
};

// 0x196 bytes, as far as is known
struct S_00440358_74
{
    u8 unk0[0x195];
    u8 unk195; // 195
};
