#pragma once

#include "Library/Svc.hpp"
#include "Types.hpp"

namespace nngx { class Texture2D; }
namespace nngx { class TextureCubeMap; }
namespace nngx { class TextureState; }

// 0x8ac bytes, as far as is known
class nngx::TextureState
{
public:
    nngx::Texture2D* mDefaultTexture2D; // 0
    nngx::TextureCubeMap* mDefaultTextureCubeMap; // 4
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    u8 unk14[0x20];
    nngx::TextureImage unk34; // 34
    u8 unk78[0x78c];
    s32 unk804; // 804
    u8 unk808[0xa4];
};
