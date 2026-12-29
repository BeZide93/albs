#pragma once

#include "Gfx/DepthTestCommands.hpp"
#include "Gfx/WBufferCommands.hpp"
#include "Library/Gfx/AlphaTest.hpp"
#include "Library/Gfx/CullingTest.hpp"
#include "Library/Gfx/FrameBufferAccess.hpp"
#include "Library/Gfx/LogicOp.hpp"
#include "Library/Gfx/StencilTest.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class RenderState; } }

// How the GPU mixes a drawn pixel into the picture; each part knows the whole, because together they decide which buffers are read and written.
// 0x80 bytes, as far as is known
class nn::gr::RenderState
{
public:
    RenderState(); // 003CBB00

    bool mIsBlendEnabled; // 0
    u8 mBlendEquationRgb; // 1
    u8 mBlendEquationAlpha; // 2
    u8 mBlendSourceRgb; // 3
    u8 mBlendSourceAlpha; // 4
    u8 mBlendDestinationRgb; // 5
    u8 mBlendDestinationAlpha; // 6
    u8 mBlendColor[4]; // 7
    u8 unkB[0x1];
    nn::gr::RenderState* mBlendParent; // C
    nn::gr::LogicOp mLogicOp; // 10
    nn::gr::ShadowMap mShadowMap; // 18
    nn::gr::AlphaTest mAlphaTest; // 30
    nn::gr::StencilTest mStencilTest; // 38
    u8 mColorMask; // 50
    u8 unk51[0x3];
    nn::gr::DepthTest mDepthTest; // 54
    nn::gr::CullingTest mCullingTest; // 5C
    nn::gr::WBuffer mWBuffer; // 64
    nn::gr::FrameBufferAccess mFrameBufferAccess; // 7C
};
