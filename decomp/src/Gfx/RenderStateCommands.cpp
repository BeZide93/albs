#include "Gfx/RenderStateCommands.hpp"

#include "Effect/Emitter.hpp"
#include "Gfx/DepthTestCommands.hpp"
#include "Gfx/WBufferCommands.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Library/Gfx/StencilTest.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Returns where the next commands go. Flag 1 is the color buffer, 6 depth and stencil.
s32 sead::RenderBuffer::makeBindCommands(s32 commands, s32 flags, bool isFlushed)
{
    if (isFlushed) {
        field<s32>(commands, 0x0) = 1;
        field<s32>(commands, 0x4) = 0xF0111;
        field<s32>(commands, 0x8) = 1;
        field<s32>(commands, 0xC) = 0xF0111 & ~1;
        commands += 16;
    }
    if ((flags & 1) != 0) {
        u8 colorFormat = mColorFormat;
        field<s32>(commands, 0x0) = (colorFormat == 0 ? 2 : 0) | colorFormat << 16;
        field<s32>(commands, 0x4) = 0xF0117;
        field<s32>(commands, 0x8) = (u32)nngxGetPhysicalAddr((void*)mColorAddress) >> 3;
        field<s32>(commands, 0xC) = 0xF011D;
        commands += 16;
    }
    if ((flags & 6) != 0) {
        field<s32>(commands, 0x0) = mDepthFormat;
        field<s32>(commands, 0x4) = 0xF0116;
        field<s32>(commands, 0x8) = (u32)nngxGetPhysicalAddr((void*)mDepthAddress) >> 3;
        s32 last = commands + 0xC;
        commands = last + 4;
        field<s32>(last, 0x0) = 0xF011C;
    }
    field<s32>(commands, 0x0) = mWidth | ((mHeight << 0xC) - 0x1000 | 0x1000000);
    field<s32>(commands, 0x4) = 0xF011E;
    field<s32>(commands, 0x8) = (mHeight << 0xC) - 0x1000 | 0x1000000 | mWidth;
    field<s32>(commands, 0xC) = 0xF006E;
    field<s32>(commands, 0x10) = 1;
    field<s32>(commands, 0x14) = 0xF0111;
    field<s32>(commands, 0x18) = 1;
    field<s32>(commands, 0x1C) = 0xF0111 & ~1;
    return commands + 32;
}

u32* writeRenderState(nn::gr::RenderState* state, u32* commands, bool isFlushing)
{
    s32 culling = 0;
    if (state->mCullingTest.mIsEnabled) {
        u8 frontFace = state->mCullingTest.mFrontFace;
        if (frontFace == 0) {
            if (state->mCullingTest.mCulledFace != 0) goto L14;
        } else if (frontFace != 1 || state->mCullingTest.mCulledFace != 1) {
            goto L14;
        }
        culling = 2;
        goto L15;
    L14:;
        culling = 1;
    }
L15:;
    *commands = culling;
    commands[1] = 0xF0040;
    u32* next = writeBlend(state, &commands[2], false);
    if (state->mLogicOp.mIsEnabled) {
        *next = 0xE40000;
        next[1] = 0x30100;
        next[2] = 0x1010000;
        next[3] = 0xF0101;
        next[4] = state->mLogicOp.mOperation;
        next[5] = 0xF0102;
        next = &next[6];
    }
    u32* next2 = writeShadowMap(&state->mShadowMap, next, false, true);
    bool isEnabled = state->mAlphaTest.mIsEnabled;
    u8 function = state->mAlphaTest.mFunction;
    u8 reference = state->mAlphaTest.mReference;
    if (isEnabled) isEnabled = true;
    *next2 = isEnabled | function << 4 | reference << 8;
    next2[1] = 0x30104;
    next2[2] = (state->mStencilTest.mIsEnabled ? 1 : 0) | state->mStencilTest.mFunction << 4 | state->mStencilTest.mWriteMask << 8 | state->mStencilTest.mReference << 16 | state->mStencilTest.mCompareMask << 0x18;
    next2[3] = 0xF0105;
    next2[4] = state->mStencilTest.mFailOperation | state->mStencilTest.mDepthFailOperation << 4 | state->mStencilTest.mPassOperation << 8;
    next2[5] = 0xF0106;
    bool isEnabled2 = state->mDepthTest.mIsEnabled;
    u8 function2 = state->mDepthTest.mFunction;
    nn::gr::RenderState* parent = state->mDepthTest.mParent;
    s32 isDepthTested = isEnabled2;
    if (isDepthTested != 0) isEnabled2 = true;
    s32 depthTest = isEnabled2 | function2 << 4;
    u8 colorMask = parent->mColorMask;
    s32 redMask = colorMask & 1;
    if (redMask != 0) redMask = 0x100;
    bool isWriting = state->mDepthTest.mIsWriting;
    next2[6] = (isWriting ? 0x1000 : 0) | (depthTest | redMask | ((colorMask & 2) != 0 ? 0x200 : 0) | ((colorMask & 4) != 0 ? 0x400 : 0) | ((colorMask & 8) != 0 ? 0x800 : 0));
    next2[7] = 0xF0107;
    return writeBufferAccess(&state->mFrameBufferAccess, writeWBuffer(&state->mWBuffer, &next2[8]), isFlushing);
}

u32* writeStencilTest(nn::gr::StencilTest* state, u32* commands, bool isWritingAccess)
{
    bool isEnabled = state->mIsEnabled;
    u8 function = state->mFunction;
    u8 writeMask = state->mWriteMask;
    s32 reference = state->mReference;
    s32 compareMask = state->mCompareMask;
    if (isEnabled) isEnabled = true;
    *commands = isEnabled | function << 4 | writeMask << 8 | reference << 16 | compareMask << 0x18;
    commands[1] = 0xF0105;
    commands[2] = state->mFailOperation | state->mDepthFailOperation << 4 | state->mPassOperation << 8;
    commands[3] = 0xF0106;
    if (!isWritingAccess) return &commands[4];
    return writeBufferAccess(&state->mParent->mFrameBufferAccess, &commands[4], true);
}

u32* writeBlend(nn::gr::RenderState* state, u32* commands, bool isWritingAccess)
{
    u32* last;
    bool isBlending = state->mIsBlendEnabled;
    *commands = 0xE40100;
    if (!isBlending) {
        commands[1] = 0x30100;
        commands[2] = 0x1010000;
        last = &commands[3];
        *last = 0xF0101;
    } else {
        commands[1] = 0x30100;
        commands[2] = state->mBlendEquationRgb | state->mBlendEquationAlpha << 8 | state->mBlendSourceRgb << 16 | state->mBlendDestinationRgb << 0x14 | state->mBlendSourceAlpha << 0x18 | state->mBlendDestinationAlpha << 0x1C;
        commands[3] = 0xF0101;
        commands[4] = 6;
        commands[5] = 0xF0102;
        commands[6] = field<s32>(state, 0x7) & 0xFFFFFF | state->mBlendColor[3] << 0x18;
        commands[7] = 0xF0101 | 0xF0101 >> 0x12;
        last = &commands[7];
    }
    u32* next = &last[1];
    if (!isWritingAccess) return next;
    return writeBufferAccess(&state->mBlendParent->mFrameBufferAccess, next, true);
}
