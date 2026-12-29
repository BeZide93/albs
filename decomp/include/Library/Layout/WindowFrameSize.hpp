#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class WindowFrameSize; } }

// 0x10 bytes, as far as is known
class nw::lyt::WindowFrameSize
{
public:
    f32 mLeft; // 0
    f32 mRight; // 4
    f32 mTop; // 8
    f32 mBottom; // C
};
