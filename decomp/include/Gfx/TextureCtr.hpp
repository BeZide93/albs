#pragma once

#include "Gfx/Texture.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class DirectTextureCtr; }
namespace sead { class TextureCtr; }

// 0x4 bytes, as far as is known
class sead::TextureCtr : public sead::Texture
{
public:
    SEAD_RTTI_OVERRIDE(sead::TextureCtr, sead::Texture);
    TextureCtr(); // 0048AC50
    virtual sead::DirectTextureCtr* getDirectTexture(); // 0048AC64 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 getWidth() = 0; // v10
    virtual s32 getHeight() = 0; // v14
    virtual u32 getAddress() = 0; // v18
    virtual s32 getFormat() = 0; // v1C
    virtual s32 getMaxLod() = 0; // v20

};
