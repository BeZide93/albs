#pragma once

#include "Types.hpp"

struct S_003FDD84;
struct S_003FDD84_0;
namespace nw { namespace lyt { class AnimTransformBasic; } }
namespace nw { namespace lyt { class Group; } }

// 0x4 bytes, as far as is known
struct S_003FDD84
{
    S_003FDD84_0* unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_003FDD84_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x18];
    s32 unk2C; // 2C
};

namespace nw { namespace lyt { void bindAnimation(nw::lyt::Group* group, nw::lyt::AnimTransformBasic* transform, bool isEnabled); } } // 003FDD84
