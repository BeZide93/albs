#pragma once

#include "Gfx/Color4u8.hpp"
#include "Library/Layout/TexCoordQuad.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class ResPicture; } }

// 0x88 bytes, as far as is known
class nw::lyt::ResPicture
{
public:
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9; // 9
    u8 unkA[0x1];
    u8 unkB; // B
    u8 unkC[0x48];
    sead::Color4u8 mVtxColors[4]; // 54
    u16 mMaterialIndex; // 64
    u8 mTexCoordNum; // 66
    u8 unk67[0x1];
    nw::lyt::TexCoordQuad mTexCoords[1]; // 68
};
