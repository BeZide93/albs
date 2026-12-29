#pragma once

#include "Types.hpp"

struct S_00583678_0;
class TextSpan;
namespace nw { namespace font { class Font; } }

// 0x40 bytes, as far as is known
struct S_00583678_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

f32 getTextWidthRate(TextSpan* text, nw::font::Font* font, f32 width); // 00583678
