#pragma once

#include "Types.hpp"

struct S_00472BE4_1C;
struct S_00472BE4_1C_0;
namespace nw { namespace lyt { class Pane; } }

// 0x74 bytes, as far as is known
struct S_00472BE4_1C
{
    S_00472BE4_1C_0* unk0; // 0
    u8 unk4[0x6c];
    u8 unk70; // 70
    u8 unk71[0x3];
};

// 0x14 bytes, as far as is known
struct S_00472BE4_1C_0
{
    u8 unk0[0x10];
    nw::lyt::Pane* unk10; // 10
};
