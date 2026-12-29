#pragma once

#include "Gfx/Matrix44f.hpp"
#include "Gfx/Vector4f.hpp"
#include "Library/LinkListErase.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_00420074;
struct S_C_006F097C_0;
struct S_C_006F097C_6;
namespace nngx { class Command; }
namespace nw { namespace font { class CommandCallState; } }
namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class RectDrawer; } }
namespace nw { namespace font { class ShadowParameter; } }
namespace nw { namespace font { class StringDrawParam; } }
namespace nw { namespace font { class StringDrawer; } }
namespace nw { namespace font { class TextWriterBase; } }
namespace sead { class Color4u8; }

// 0x1c bytes, as far as is known
struct S_C_006F097C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 unk18; // 18
};

// 0x2c bytes, as far as is known
struct S_00420074
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    sead::Vector3f unk20; // 20
};

// 0x34 bytes, as far as is known
struct S_C_006F097C_6
{
    s32 unk0; // 0
    sead::Matrix34f unk4; // 4
};

// Writes the drawing commands of rectangles and text; keeps the values of up to 23 rectangles before they are drawn.
// 0x61c bytes, as far as is known
class nw::font::StringDrawer
{
public:
    StringDrawer(); // 00420110
    virtual ~StringDrawer(); // 0042018C v00
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual nngx::Command* drawBegin(nngx::Command* command, s32 flags); // 00420074 v0C
    virtual nngx::Command* drawEnd(nngx::Command* command, s32 flags); // 0041FFDC v10
    virtual nngx::Command* drawString(nngx::Command* command, nw::font::StringDrawParam* param, nngx::Command* externalCommands); // 0041F970 v14
    virtual void buildTextCommands(nw::font::TextWriterBase* writer, nw::font::ShadowParameter* shadow, u8 flags); // 0041F270 v18
    virtual nngx::Command* buildStringCommands(nngx::Command* command, nngx::Command* end, nw::font::DispStringBuffer* string); // 0041E948 v1C
    void setTextColors(sead::Color4u8* colors); // 0041E840
    nngx::Command* writeUniforms(nngx::Command* command, sead::Vector4f* values, s32 index, s32 num); // 0041F3C0
    nngx::Command* flushTextRects(nngx::Command* command); // 0041F43C
    nngx::Command* flushSharedUniforms(nngx::Command* command, u8 nextStart); // 0041F5A8
    void addRect(); // 0041F5E4
    nngx::Command* flushRectIndices(nngx::Command* command); // 0041F6CC
    nngx::Command* flushRectUniforms(nngx::Command* command, u8 nextStart); // 0041F6F8
    nngx::Command* setProjectionMtx(nngx::Command* command, sead::Matrix44f* mtx); // 0041F734
    void initialize(nw::font::RectDrawer* rectDrawer, s32 a2, s32 a3); // 0041E7C4
    nngx::Command* writeIndexArray(nngx::Command* command, s32 rectNum); // 0041F54C
    nngx::Command* writeDrawCommands(nngx::Command* command); // 0056F468
    nngx::Command* callCommands(nngx::Command* command, void* commands, s32 size); // 0041F83C

    void* mBuffer; // 4
    nw::font::CommandBuffer mSetupCommands; // 8
    nw::font::CommandBuffer mFinishCommands; // 18
    void* mIndices; // 28
    bool mIsInitialized; // 2C
    bool mIsBufferOwned; // 2D
    u8 unk2E[0x2];
    u8 mRectNum; // 30
    u8 mSharedUniformNum; // 31
    u8 mSharedUniformStart; // 32
    u8 mRectUniformNum; // 33
    u8 mRectUniformStart; // 34
    bool mIsDrawing; // 35
    u8 unk36[0x2];
    sead::Matrix44f mProjectionMtx; // 38
    u8 unk78[0x10];
    sead::Vector4f mRectIndices[23]; // 88
    sead::Vector4f mSharedUniforms[32]; // 1F8
    sead::Vector4f mRectUniforms[32]; // 3F8
    u8 mRectFlags; // 5F8
    u8 mVtxColorFlags; // 5F9
    u8 mTexCoordMode; // 5FA
    u8 unk5FB; // 5FB
    f32 mMatrixIndex; // 5FC
    f32 mRectIndex; // 600
    f32 mTexCoordIndex; // 604
    f32 mColorIndex; // 608
    u32* mFirstPart; // 60C
    u32* mCurrentPart; // 610
    u32* mPartSizeWord; // 614
    nw::font::CommandCallState* mExternalCallState; // 618
};
