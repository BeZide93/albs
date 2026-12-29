#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Types.hpp"

namespace sead { class GraphicsContext; }

// Nintendo's sead::GraphicsContext: a set of settings for drawing that is applied at once.
// 0xe8 bytes, as far as is known
class sead::GraphicsContext
{
public:
    virtual void vf00();
    GraphicsContext(); // 00491260
    void apply(); // 0057EAC0

    bool mDepthTestEnable; // 4
    bool mDepthWriteEnable; // 5
    u8 unk6[0x2];
    s32 mDepthFunc; // 8
    s32 mCullingMode; // C
    bool mBlendEnable; // 10
    u8 unk11[0x3];
    s32 mBlendFactorSrcRGB; // 14
    s32 mBlendFactorSrcA; // 18
    s32 mBlendFactorDstRGB; // 1C
    s32 mBlendFactorDstA; // 20
    s32 mBlendEquationRGB; // 24
    s32 mBlendEquationA; // 28
    sead::Color4f mBlendConstantColor; // 2C
    bool mAlphaTestEnable; // 3C
    u8 unk3D[0x3];
    s32 mAlphaTestFunc; // 40
    f32 mAlphaTestRef; // 44
    bool mColorMaskR; // 48
    bool mColorMaskG; // 49
    bool mColorMaskB; // 4A
    bool mColorMaskA; // 4B
    bool mStencilTestEnable; // 4C
    u8 unk4D[0x3];
    s32 mStencilTestFunc; // 50
    s32 mStencilTestRef; // 54
    u32 mStencilTestMask; // 58
    s32 mStencilOpFail; // 5C
    s32 mStencilOpDepthFail; // 60
    s32 mStencilOpPass; // 64
    nn::gr::RenderState mRenderState; // 68
};
