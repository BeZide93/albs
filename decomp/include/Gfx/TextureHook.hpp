#pragma once

#include "Types.hpp"

class H3dTexture;
class MaterialHookArg;

// Replaces one texture of a material.
// 0x44 bytes, as far as is known
class TextureHook
{
public:
    virtual ~TextureHook() {} // v00
    virtual void apply(MaterialHookArg* arg, s32 a2, s32* a3); // 00330018 v08

    u8 unk4[0x38];
    H3dTexture* mTexture; // 3C
    s32 mTextureUnit; // 40
};
