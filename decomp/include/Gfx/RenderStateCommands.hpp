#pragma once

#include "Library/GxMemoryArea.hpp"
#include "Types.hpp"

namespace nn { namespace gr { class RenderState; } }
namespace nn { namespace gr { class StencilTest; } }
namespace sead { class RenderBuffer; }

// A color buffer and a depth buffer that are drawn to together.
// 0x48 bytes, as far as is known
class sead::RenderBuffer
{
public:
    void allocate(s32 width, s32 height, GxMemoryArea colorArea, u8 colorFormat, GxMemoryArea depthArea, u8 depthFormat); // 004963EC
    s32 makeBindCommands(s32 commands, s32 flags, bool isFlushed); // 00561B30
    void clear(s32 flags, s32 a2); // 003CB5F0
    void construct(); // 0010BF5C

    s32 mColorAddress; // 0
    u8 mColorFormat; // 4
    bool mIsBlock32; // 5
    u8 unk6[0x2];
    s32 mColorWidth; // 8
    s32 mColorHeight; // C
    f32 mClearColor[4]; // 10
    sead::RenderBuffer* unk20; // 20
    s32 mDepthAddress; // 24
    u8 mDepthFormat; // 28
    u8 unk29[0x3];
    s32 mDepthWidth; // 2C
    s32 mDepthHeight; // 30
    f32 mClearDepth; // 34
    u8 mClearStencil; // 38
    u8 unk39[0x3];
    sead::RenderBuffer* unk3C; // 3C
    s32 mWidth; // 40
    s32 mHeight; // 44
};

u32* writeRenderState(nn::gr::RenderState* state, u32* commands, bool isFlushing); // 00561C34
u32* writeStencilTest(nn::gr::StencilTest* state, u32* commands, bool isWritingAccess); // 00561E28
u32* writeBlend(nn::gr::RenderState* state, u32* commands, bool isWritingAccess); // 00561EB4
