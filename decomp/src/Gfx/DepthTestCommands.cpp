#include "Gfx/DepthTestCommands.hpp"

#include "Gfx/WBufferCommands.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32* writeDepthTest(nn::gr::DepthTest* state, u32* commands, bool isWritingAccess)
{
    bool isEnabled = state->mIsEnabled;
    u8 function = state->mFunction;
    nn::gr::RenderState* parent = state->mParent;
    s32 isTested = isEnabled;
    if (isTested != 0) isEnabled = true;
    s32 test = isEnabled | function << 4;
    u8 colorMask = parent->mColorMask;
    s32 redMask = colorMask & 1;
    if (redMask != 0) redMask = 0x100;
    bool isWriting = state->mIsWriting;
    *commands = (isWriting ? 0x1000 : 0) | (test | redMask | ((colorMask & 2) != 0 ? 0x200 : 0) | ((colorMask & 4) != 0 ? 0x400 : 0) | ((colorMask & 8) != 0 ? 0x800 : 0));
    commands[1] = 0xF0107;
    if (!isWritingAccess) return &commands[2];
    return writeBufferAccess(&state->mParent->mFrameBufferAccess, &commands[2], true);
}

u32* writeShadowMap(nn::gr::ShadowMap* state, u32* commands, bool isWritingAccess, bool isDummyUsed)
{
    s32 sumValue;
    s32 penumbraValue;
    if (state->mIsEnabled) {
        *commands = 0xE40103;
        commands[1] = 0x10100;
        u32* next = &commands[2];
        s32 biasValue = 0;
        if (isDummyUsed) {
            *next = biasValue;
            next[1] = 0x200080;
            next[2] = biasValue;
            next[3] = biasValue;
            next = &next[4];
        }
        f32 bias = state->mBias;
        if (!(bias <= 0.0f) && 0xFF != (s32)((u32)(bits(bias) << 1) >> 0x18)) {
            f32 scaledBias = bias * 16777216.0f;
            biasValue = scaledBias < 16777216.0f ? toUInt(scaledBias) : 0xFFFFFF;
        }
        *next = (!state->mIsPerspective ? 1 : 0) | (u32)biasValue >> 1 << 1;
        next[1] = 0xF008B;
        u32* penumbraCommands = &next[2];
        f32 penumbraBias = state->mPenumbraBias;
        s32 sumBits = bits(penumbraBias + state->mPenumbraScale);
        s32 sumExponent = sumBits & 0x7FFFFFFF;
        if (sumExponent != 0) {
            sumExponent = (s32)((u32)(sumBits << 1) >> 0x18) - 0x70;
            if (sumExponent < 0) {
                sumValue = (u32)sumBits >> 0x1F << 0xF;
                goto L3E;
            }
        }
        sumValue = (u16)((u32)(sumBits & ~0x1F800000) >> 0xD | sumExponent << 0xA | (u32)sumBits >> 0x1F << 0xF);
    L3E:;
        s32 penumbraExponent = bits(-penumbraBias) & 0x7FFFFFFF;
        if (penumbraExponent != 0) {
            penumbraExponent = (s32)((u32)(bits(-penumbraBias) << 1) >> 0x18) - 0x70;
            if (penumbraExponent < 0) {
                penumbraValue = (u32)bits(-penumbraBias) >> 0x1F << 0xF;
                goto L4F;
            }
        }
        penumbraValue = (u16)((u32)(bits(-penumbraBias) & ~0x1F800000) >> 0xD | penumbraExponent << 0xA | (u32)bits(-penumbraBias) >> 0x1F << 0xF);
    L4F:;
        *penumbraCommands = sumValue | penumbraValue << 16;
        penumbraCommands[1] = 0xF0130;
        commands = &penumbraCommands[2];
    }
    if (!isWritingAccess) return commands;
    return writeBufferAccess(&state->mParent->mFrameBufferAccess, commands, true);
}
