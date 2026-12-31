#pragma once

#include "Types.hpp"

namespace nw { namespace font { class CharWidths; } }

// 0x3 bytes, as far as is known
class nw::font::CharWidths
{
public:
    s8 mLeft; // 0
    u8 mGlyphWidth; // 1
    u8 mCharWidth; // 2
};
