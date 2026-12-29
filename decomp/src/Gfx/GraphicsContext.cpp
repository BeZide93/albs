#include "Gfx/GraphicsContext.hpp"


sead::GraphicsContext::GraphicsContext()
{
    mDepthTestEnable = true;
    mDepthWriteEnable = true;
    mCullingMode = 1;
    mDepthFunc = 5;
    mBlendEnable = true;
    mBlendFactorSrcRGB = 6;
    mBlendFactorDstRGB = 7;
    mBlendFactorSrcA = 6;
    mBlendFactorDstA = 7;
    mBlendEquationRGB = 0;
    mBlendEquationA = 0;
    mBlendConstantColor.r = 1.0f;
    mBlendConstantColor.g = 1.0f;
    mBlendConstantColor.b = 1.0f;
    mBlendConstantColor.a = 1.0f;
    mAlphaTestEnable = false;
    mAlphaTestFunc = 6;
    mAlphaTestRef = 0.0f;
    mColorMaskR = true;
    mColorMaskG = true;
    mColorMaskB = true;
    mColorMaskA = true;
    mStencilTestEnable = false;
    mStencilTestFunc = 0;
    mStencilTestRef = 0;
    mStencilTestMask = -1;
    mStencilOpFail = 0;
    mStencilOpDepthFail = 0;
    mStencilOpPass = 0;
    mRenderState.mDepthTest.mFunction = 5;
    mRenderState.mIsBlendEnabled = true;
    mRenderState.mAlphaTest.mFunction = 6;
    mRenderState.mColorMask = 0xF;
    mRenderState.mStencilTest.mFunction = 0;
    mRenderState.mStencilTest.mCompareMask = -1;
}
