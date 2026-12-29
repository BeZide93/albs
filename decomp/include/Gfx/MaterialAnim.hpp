#pragma once

#include "Types.hpp"

class AnimBinding;
class H3dAnimFrame;
class H3dAnimation;
class H3dMaterialStates;
class H3dResource;
class H3dTexture;
struct S_0068FDFC_;
struct S_0068FDFC_0;
class TextureBinding;

// 0x8 bytes, as far as is known
struct S_0068FDFC_
{
    f32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0068FDFC_0
{
    H3dTexture* unk0; // 0
};

// The textures that a material animation switches between.
// 0x8 bytes, as far as is known
class TextureBinding
{
public:
    s32 bind(H3dAnimation* animation, H3dResource* resource); // 003FB084
    void initialize(H3dTexture** textures, s32 num); // 003FB198

    H3dTexture** mTextures; // 0
    s32 mNum; // 4
};

// A texture with the commands that select it, one list for each of the three texture units.
// 0x20 bytes, as far as is known
class H3dTexture
{
public:
    u32* mUnit0Commands; // 0
    s32 mUnit0CommandNum; // 4
    u32* mUnit1Commands; // 8
    s32 mUnit1CommandNum; // C
    u32* mUnit2Commands; // 10
    s32 mUnit2CommandNum; // 14
    u8 mFormat; // 18
    u8 unk19[0x3];
    const char* mName; // 1C
};

void applyMaterialAnimCached(H3dAnimation* animation, H3dMaterialStates* materials, AnimBinding* binding, TextureBinding* textures, f32 frame, f32 defaultValue, H3dAnimFrame* cachedFrame); // 0068FDFC
