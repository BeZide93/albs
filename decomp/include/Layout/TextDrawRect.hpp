#pragma once

#include "Types.hpp"

namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace ut { class Rect; } }

// 0x10 bytes, as far as is known
class nw::ut::Rect
{
public:
    Rect() {}
    Rect(const Rect& other) : mLeft(other.mLeft), mTop(other.mTop), mRight(other.mRight), mBottom(other.mBottom) {}
    f32 mLeft; // 0
    f32 mTop; // 4
    f32 mRight; // 8
    f32 mBottom; // C
};

nw::ut::Rect getTextDrawRect(nw::lyt::TextBox* textBox); // 00569310
