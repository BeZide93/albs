#include "Gfx/WBufferCommands.hpp"

#include "Library/Gfx/FrameBufferAccess.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32* writeWBuffer(nn::gr::WBuffer* state, u32* commands)
{
    s32 offsetExponent;
    s32 offsetValue;
    s32 offsetBits;
    s32 nearValue;
    s32 rangeValue;
    u32* next;
    f32 near;
    s32 scaleValue;
    f32 offset = 0.0f;
    if (state->mScale != offset) {
        *commands = 0;
        commands[1] = 0xF006D;
        s32 scaleBits = bits(-state->mScale);
        s32 scaleExponent = scaleBits & 0x7FFFFFFF;
        if (scaleExponent != 0) {
            scaleExponent = (s32)((u32)(scaleBits << 1) >> 0x18) - 64;
            if (scaleExponent < 0) {
                scaleValue = (u32)scaleBits >> 0x1F << 0x17;
                goto L58;
            }
        }
        scaleValue = (u32)(scaleBits << 9) >> 16 | scaleExponent << 16 | (u32)scaleBits >> 0x1F << 0x17;
    L58:;
        commands[2] = scaleValue;
        commands[3] = 0xF004D;
        next = &commands[4];
        if (state->mIsPolygonOffsetEnabled) {
            u8 depthBits = state->mDepthBits;
            if (depthBits == 0x18) {
                offsetBits = bits(state->mPolygonOffset * 128.0f / 16777215.0f);
                offsetExponent = offsetBits & 0x7FFFFFFF;
                if (offsetExponent == 0) goto L6C;
                offsetExponent = (s32)((u32)(offsetBits << 1) >> 0x18) - 64;
                if (offsetExponent >= 0) goto L6C;
            } else {
                offsetBits = bits(state->mPolygonOffset / (f32)(lsl(1, depthBits) - 1));
                offsetExponent = offsetBits & 0x7FFFFFFF;
                if (offsetExponent == 0) goto L6C;
                offsetExponent = (s32)((u32)(offsetBits << 1) >> 0x18) - 64;
                if (offsetExponent >= 0) goto L6C;
            }
            offsetValue = (u32)offsetBits >> 0x1F << 0x17;
            goto L7F;
        L6C:;
            offsetValue = (u32)(offsetBits << 9) >> 16 | offsetExponent << 16 | (u32)offsetBits >> 0x1F << 0x17;
        L7F:;
            offset = (f32)(u32)offsetValue;
        }
        nearValue = toUInt(offset);
    } else {
        *commands = 1;
        commands[1] = 0xF006D;
        s32 rangeBits = bits(state->mNear - state->mFar);
        s32 rangeExponent = rangeBits & 0x7FFFFFFF;
        if (rangeExponent != 0) {
            rangeExponent = (s32)((u32)(rangeBits << 1) >> 0x18) - 64;
            if (rangeExponent < 0) {
                rangeValue = (u32)rangeBits >> 0x1F << 0x17;
                goto L1F;
            }
        }
        rangeValue = (u32)(rangeBits << 9) >> 16 | rangeExponent << 16 | (u32)rangeBits >> 0x1F << 0x17;
    L1F:;
        commands[2] = rangeValue;
        commands[3] = 0xF004D;
        next = &commands[4];
        if (!state->mIsPolygonOffsetEnabled) {
            near = state->mNear;
        } else {
            f32 near2 = state->mNear;
            near = near2 - (near2 - state->mFar) * 128.0f * state->mPolygonOffset / (f32)(lsl(1, state->mDepthBits) - 1);
        }
        s32 nearBits = bits(near);
        s32 nearExponent = nearBits & 0x7FFFFFFF;
        if (nearExponent != 0) {
            nearExponent = (s32)((u32)(nearBits << 1) >> 0x18) - 64;
            if (nearExponent < 0) {
                nearValue = (u32)nearBits >> 0x1F << 0x17;
                goto L40;
            }
        }
        nearValue = (u32)(nearBits << 9) >> 16 | nearExponent << 16 | (u32)nearBits >> 0x1F << 0x17;
    }
L40:;
    *next = nearValue;
    next[1] = 0xF004E;
    return &next[2];
}

// Which of the color and depth buffers the GPU has to read and write for this state.
u32* writeBufferAccess(nn::gr::FrameBufferAccess* state, u32* commands, bool isFlushing)
{
    s32 colorRead;
    if (isFlushing) {
        *commands = 1;
        commands[1] = 0xF0111;
        commands[2] = 1;
        commands[3] = 0xF0111 & ~1;
        commands = &commands[4];
    }
    nn::gr::RenderState* parent = state->mParent;
    s32 colorWriteHeader = 0x10112 | 0x10112 >> 8;
    if (parent->mShadowMap.mIsEnabled) {
        *commands = 0xF;
        commands[1] = 0x10112;
        commands[2] = 0xF;
        commands[3] = colorWriteHeader;
        commands[4] = 0;
        commands[5] = colorWriteHeader + 1;
        commands[6] = 0;
        commands[7] = colorWriteHeader + 2;
        return &commands[8];
    }
    u8 colorMask = parent->mColorMask;
    if (colorMask != 0) {
        if (colorMask == 0xF) {
            if (parent->mIsBlendEnabled) {
                if (parent->mBlendDestinationRgb != 0 || parent->mBlendDestinationAlpha != 0) goto L41;
                u8 blendSourceRgb = parent->mBlendSourceRgb;
                if (blendSourceRgb == 4 || blendSourceRgb == 5 || blendSourceRgb == 8 || blendSourceRgb == 9 || blendSourceRgb == 0xE) goto L41;
                u8 blendSourceAlpha = parent->mBlendSourceAlpha;
                if (blendSourceAlpha == 4 || blendSourceAlpha == 5 || blendSourceAlpha == 8 || blendSourceAlpha == 9 || blendSourceAlpha == 0xE) goto L41;
            }
            if (!parent->mLogicOp.mIsEnabled) goto L43;
            u8 operation = parent->mLogicOp.mOperation;
            if (operation == 0 || operation == 3 || operation == 4 || operation == 5) goto L43;
        }
    L41:;
        colorRead = 0xF;
        goto L44;
    }
L43:;
    colorRead = 0;
L44:;
    *commands = colorRead;
    commands[1] = 0x10112;
    u32* next = &commands[2];
    s32 colorWrite = state->mParent->mColorMask;
    if (colorWrite != 0) colorWrite = 0xF;
    *next = colorWrite;
    s32 depthRead = 0;
    next[1] = colorWriteHeader;
    nn::gr::RenderState* parent2 = state->mParent;
    s32 depthWrite = depthRead;
    if (parent2->mDepthTest.mIsEnabled) {
        if (parent2->mDepthTest.mIsWriting) {
            depthRead = 2;
            depthWrite = depthRead;
        } else if (parent2->mColorMask != 0) {
            depthRead = 2;
        }
    }
    if (parent2->mStencilTest.mIsEnabled) {
        if (parent2->mStencilTest.mWriteMask != 0) {
            depthRead |= 1;
            depthWrite |= 1;
        } else if (parent2->mColorMask != 0) {
            depthRead |= 1;
        }
    }
    next[2] = depthRead;
    next[3] = colorWriteHeader + 1;
    next[5] = colorWriteHeader + 2;
    next[4] = depthWrite;
    return &next[6];
}
