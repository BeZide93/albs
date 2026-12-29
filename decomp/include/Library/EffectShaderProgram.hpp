#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class ResShaderProgram; } }

// 0x2c bytes, as far as is known
class nw::eft::ResShaderProgram
{
public:
    u8 mBillboardType; // 0
    u8 unk1[0x1b];
    s32 mCommandNum; // 1C
    s32 mCommandsOffset; // 20
    s32 mVertexAddressIndex; // 24
    s32 mSecondVertexAddressIndex; // 28
};
