#pragma once

#include "Library/Svc.hpp"
#include "Types.hpp"

namespace nngx { class Texture2D; }

// 0x78 bytes, as far as is known
class nngx::Texture2D
{
public:
    u8 unk0[0x2c];
    s32 unk2C; // 2C
    u8 unk30[0x4];
    nngx::TextureImage mImage; // 34
};
