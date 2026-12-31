#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TexMtx; } }

// A texture coordinate matrix of two rows.
// 0x18 bytes, as far as is known
class nw::lyt::TexMtx
{
public:
    f32 mRow0[3]; // 0
    f32 mRow1[3]; // C
};
