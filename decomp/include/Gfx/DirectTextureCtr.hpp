#pragma once

#include "Gfx/TextureCtr.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class DirectTextureCtr; }

// A texture that is described by where it lies in memory, its size and its format.
// 0x14 bytes, as far as is known
class sead::DirectTextureCtr : public sead::TextureCtr
{
public:
    SEAD_RTTI_OVERRIDE(sead::DirectTextureCtr, sead::TextureCtr);
    DirectTextureCtr(); // 0048C55C
    virtual sead::DirectTextureCtr* getDirectTexture(); // 0048AC60 v08
    virtual s32 getWidth(); // 0057DDD0 v10
    virtual s32 getHeight(); // 0057DDD8 v14
    virtual u32 getAddress(); // 0057DCC4 v18
    virtual s32 getFormat(); // 0057DCB4 v1C
    virtual s32 getMaxLod(); // 0057DCBC v20

    s32 mWidth; // 4
    s32 mHeight; // 8
    u32 mAddress; // C
    u8 mFormat; // 10
    u8 mMaxLod; // 11
    u8 unk12[0x2];
};
