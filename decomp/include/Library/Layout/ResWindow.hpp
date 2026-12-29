#pragma once

#include "Library/Layout/ResPane.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class ResWindow; } }

// 0x70 bytes, as far as is known
class nw::lyt::ResWindow : public nw::lyt::ResPane
{
public:
    s16 mInflation[4]; // 54
    u16 mFrameSize[4]; // 5C
    u8 mFrameNum; // 64
    u8 mWindowFlags; // 65
    u8 unk66[0x2];
    s32 mContentOffset; // 68
    s32 mFrameTableOffset; // 6C
};
