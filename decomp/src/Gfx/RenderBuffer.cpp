#include "Gfx/RenderStateCommands.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Raw.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

void sead::RenderBuffer::clear(s32 flags, s32 a2)
{
    s32 v4;
    s32 v5;
    s32 v6;
    f32 clearDepth;
    u8 depthFormat;
    s32 v = 0;
    s32 v2 = v;
    s32 v3 = v;
    if ((flags & 1) == 0) {
        v4 = 0;
        v5 = v4;
        v6 = v4;
        if ((flags & 6) == 0) {
            if ((flags & 3) == 0) return;
            goto LF5;
        }
    } else {
        f32 x = 0.0f;
        f32 clearColor = mClearColor[0];
        if (clearColor < x) {
            clearColor = x;
        } else if (clearColor > 1.0f) {
            clearColor = 1.0f;
        }
        f32 clearColor2 = mClearColor[1];
        s32 v7 = (u8)toUInt(0.5f + clearColor * 255.0f);
        if (clearColor2 < x) {
            clearColor2 = x;
        } else if (clearColor2 > 1.0f) {
            clearColor2 = 1.0f;
        }
        f32 clearColor3 = mClearColor[2];
        s32 v8 = (u8)toUInt(0.5f + clearColor2 * 255.0f);
        if (clearColor3 < x) {
            clearColor3 = x;
        } else if (clearColor3 > 1.0f) {
            clearColor3 = 1.0f;
        }
        u8 colorFormat = mColorFormat;
        s32 v9 = (u8)toUInt(0.5f + clearColor3 * 255.0f);
        if (colorFormat == 0) {
            f32 clearColor4 = mClearColor[3];
            if (clearColor4 < x) {
                v2 = 32;
                v = mColorWidth * mColorHeight << 2;
                v3 = v7 << 0x18 | v8 << 16 | v9 << 8 | (u8)toUInt(0.5f + x * 255.0f);
                v4 = 0;
                v5 = v4;
                v6 = v4;
                if ((flags & 6) == 0) {
                    if ((flags & 3) == 0) return;
                    goto LF5;
                }
            } else if (clearColor4 > 1.0f) {
                v2 = 32;
                v = mColorWidth * mColorHeight << 2;
                v3 = v7 << 0x18 | v8 << 16 | v9 << 8 | (u8)toUInt(0.5f + 1.0f * 255.0f);
                v4 = 0;
                v5 = v4;
                v6 = v4;
                if ((flags & 6) == 0) {
                    if ((flags & 3) == 0) return;
                    goto LF5;
                }
            } else {
                v2 = 32;
                v = mColorWidth * mColorHeight << 2;
                v3 = v7 << 0x18 | v8 << 16 | v9 << 8 | (u8)toUInt(0.5f + clearColor4 * 255.0f);
                v4 = 0;
                v5 = v4;
                v6 = v4;
                if ((flags & 6) == 0) {
                    if ((flags & 3) == 0) return;
                    goto LF5;
                }
            }
        } else if (colorFormat == 2) {
            f32 clearColor5 = mClearColor[3];
            if (!(clearColor5 < x)) x = clearColor5 > 1.0f ? 1.0f : clearColor5;
            v2 = 16;
            v = mColorWidth * mColorHeight << 1;
            v3 = (u32)v7 >> 3 << 0xB | (u32)v8 >> 3 << 6 | (u32)v9 >> 3 << 1 | ((u8)toUInt(0.5f + x * 255.0f) > 0x7F ? 1 : 0);
            v4 = 0;
            v5 = v4;
            v6 = v4;
            if ((flags & 6) == 0) {
                if ((flags & 3) == 0) return;
                goto LF5;
            }
        } else if (colorFormat == 3) {
            v2 = 16;
            v3 = (u32)v7 >> 3 << 0xB | (u32)v8 >> 2 << 5 | (u32)v9 >> 3;
            v = mColorWidth * mColorHeight << 1;
            v4 = 0;
            v5 = v4;
            v6 = v4;
            if ((flags & 6) == 0) {
                if ((flags & 3) == 0) return;
                goto LF5;
            }
        } else if (colorFormat == 4) {
            f32 clearColor6 = mClearColor[3];
            if (clearColor6 < x) {
                v2 = 16;
                v3 = (u32)v7 >> 4 << 0xC | (u32)v8 >> 4 << 8 | v9 & ~0xF | (u8)toUInt(0.5f + x * 255.0f) >> 4;
                v = mColorWidth * mColorHeight << 1;
                v4 = 0;
                v5 = v4;
                v6 = v4;
                if ((flags & 6) == 0) {
                    if ((flags & 3) == 0) return;
                    goto LF5;
                }
            } else if (clearColor6 > 1.0f) {
                v2 = 16;
                v3 = (u32)v7 >> 4 << 0xC | (u32)v8 >> 4 << 8 | v9 & ~0xF | (u8)toUInt(0.5f + 1.0f * 255.0f) >> 4;
                v = mColorWidth * mColorHeight << 1;
                v4 = 0;
                v5 = v4;
                v6 = v4;
                if ((flags & 6) == 0) {
                    if ((flags & 3) == 0) return;
                    goto LF5;
                }
            } else {
                v2 = 16;
                v3 = (u32)v7 >> 4 << 0xC | (u32)v8 >> 4 << 8 | v9 & ~0xF | (u8)toUInt(0.5f + clearColor6 * 255.0f) >> 4;
                v = mColorWidth * mColorHeight << 1;
                v4 = 0;
                v5 = v4;
                v6 = v4;
                if ((flags & 6) == 0) {
                    if ((flags & 3) == 0) return;
                    goto LF5;
                }
            }
        } else {
            v4 = 0;
            v5 = v4;
            v6 = v4;
            if ((flags & 6) == 0) {
                if ((flags & 3) == 0) return;
                goto LF5;
            }
        }
    }
    clearDepth = mClearDepth;
    if (clearDepth > 1.0f) {
        clearDepth = 1.0f;
    } else if (clearDepth < 0.0f) {
        clearDepth = 0.0f;
    }
    depthFormat = mDepthFormat;
    mClearDepth = clearDepth;
    if (depthFormat == 3) {
        v4 = mDepthWidth * mDepthHeight << 2;
        s32 v10 = bits(clearDepth);
        if (clearDepth <= 0.0f) {
            v6 = 32;
            v5 = 0 | mClearStencil << 0x18;
            if ((flags & 3) == 0) return;
        } else if (0xFF == (s32)((u32)(v10 << 1) >> 0x18)) {
            v6 = 32;
            v5 = 0 | mClearStencil << 0x18;
            if ((flags & 3) == 0) return;
        } else {
            f32 x2 = clearDepth * 16777216.0f;
            if (x2 < 16777216.0f) {
                v6 = 32;
                v5 = toUInt(x2) | mClearStencil << 0x18;
                if ((flags & 3) == 0) return;
            } else {
                v6 = 32;
                v5 = 0xFFFFFF | mClearStencil << 0x18;
                if ((flags & 3) == 0) return;
            }
        }
    } else if (depthFormat == 0) {
        v4 = mDepthWidth * mDepthHeight << 1;
        s32 v11 = bits(clearDepth);
        if (clearDepth <= 0.0f) {
            v6 = 16;
            v5 = 0;
            if ((flags & 3) == 0) return;
        } else if (0xFF == (s32)((u32)(v11 << 1) >> 0x18)) {
            v6 = 16;
            v5 = 0;
            if ((flags & 3) == 0) return;
        } else {
            f32 x3 = clearDepth * 65536.0f;
            if (x3 < 65536.0f) {
                v6 = 16;
                v5 = toUInt(x3);
                if ((flags & 3) == 0) return;
            } else {
                v6 = 16;
                v5 = 0xFFFF;
                if ((flags & 3) == 0) return;
            }
        }
    } else if (depthFormat == 2) {
        s32 v12 = mDepthWidth * mDepthHeight;
        v4 = v12 * 3;
        s32 v13 = bits(clearDepth);
        if (clearDepth <= 0.0f) {
            v6 = 0x18;
            v5 = 0;
            if ((flags & 3) == 0) return;
        } else if (0xFF == (s32)((u32)(v13 << 1) >> 0x18)) {
            v6 = 0x18;
            v5 = 0;
            if ((flags & 3) == 0) return;
        } else {
            f32 x4 = clearDepth * 16777216.0f;
            if (x4 < 16777216.0f) {
                v6 = 0x18;
                v5 = toUInt(x4);
                if ((flags & 3) == 0) return;
            } else {
                v6 = 0x18;
                v5 = 0xFFFFFF;
                if ((flags & 3) == 0) return;
            }
        }
    } else if ((flags & 3) == 0) {
        return;
    }
LF5:;
    if (a2 != 0) nngxSplitDrawCmdlist();
    s32 depthAddress = flags & 6;
    s32 v16 = depthAddress;
    if (v16 != 0) depthAddress = mDepthAddress;
    s32 v17 = v2;
    s32 v18 = depthAddress;
    s32 v19 = v4;
    s32 v20 = v5;
    s32 v21 = v6;
    s32 colorAddress = flags & 1;
    if (colorAddress != 0) colorAddress = mColorAddress;
    nngxAddMemoryFillCommand(colorAddress, v, v3, v17, v18, v19, v20, v21);
}
