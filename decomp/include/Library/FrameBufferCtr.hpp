#pragma once

#include "Gfx/RenderStateCommands.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00490304;
namespace sead { class Color4f; }
namespace sead { class FrameBufferCtr; }

// 0x8 bytes, as far as is known
struct S_00490304
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A frame buffer that draws into a render buffer of the 3DS.
// 0x64 bytes
class sead::FrameBufferCtr
{
public:
    FrameBufferCtr(sead::RenderBuffer* renderBuffer, sead::Vector2f* virtualSize, void* a3, f32 x, f32 y, f32 width, f32 height); // 00490304
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void clear(u32 flags, sead::Color4f* color, u8 stencil, f32 depth); // 003CB588 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual void bindImpl_(); // 0057E870 v1C

    sead::Vector2f mVirtualSize; // 4
    sead::Vector2f mPhysicalMin; // C
    sead::Vector2f mPhysicalMax; // 14
    sead::RenderBuffer mRenderBuffer; // 1C
};
