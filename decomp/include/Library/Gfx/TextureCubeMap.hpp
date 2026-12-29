#pragma once

#include "Library/Svc.hpp"
#include "Types.hpp"

namespace nngx { class TextureCubeMap; }

// 0x1cc bytes, as far as is known
class nngx::TextureCubeMap
{
public:
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    u8 unk30[0x4];
    nngx::TextureImage mImages[6]; // 34
};
