#pragma once

#include "Gfx/Color4u8.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/LayoutDrawVisitor.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class GameDrawTraversal;
class GameDrawer;
class GameLayout;
struct S_003FF2A8___B0;
struct S_00400748__0;
struct S_004008C8;
struct S_004008C8__;
struct S_004008C8__D0;
struct S_00400C80_0;
struct S_00402470;
struct S_00403A38;
struct S_C_006EE410_0;
struct S_C_006EE410_618;
namespace nngx { class Command; }
namespace nw { namespace font { class DispStringBuffer; } }
namespace nw { namespace font { class ShadowParameter; } }
namespace nw { namespace font { class StringDrawParam; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class TexMtx; } }
namespace nw { namespace lyt { class TexSrt; } }
namespace sead { class Vector4f; }

// 0x18 bytes, as far as is known
struct S_003FF2A8___B0
{
    u8 unk0[0x18];
};

// 0x20c bytes, as far as is known
struct S_004008C8
{
    u8 unk0[0x1fc];
    f32 unk1FC; // 1FC
    f32 unk200; // 200
    f32 unk204; // 204
    f32 unk208; // 208
};

// 0x68 bytes, as far as is known
struct S_00400C80_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
};

// 0x20 bytes, as far as is known
struct S_C_006EE410_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
};

// 0x10 bytes, as far as is known
struct S_00402470
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_004008C8__D0
{
    u8 unk0[0x4];
    nw::lyt::Material* unk4; // 4
};

// 0xc8 bytes, as far as is known
class nw::lyt::DrawInfo
{
public:
    DrawInfo(); // 00405F20
    void setProjectionMtx(sead::Matrix44f* mtx); // 001150B0

    s32 unk0; // 0
    sead::Matrix44f mProjectionMtx; // 4
    sead::Matrix34f mViewMtx; // 44
    sead::Matrix34f mModelViewMtx; // 74
    sead::Vector2f mLocationAdjustScale; // A4
    u8 unkAC[0x4];
    GameLayout* mLayout; // B0
    u8 unkB4[0x6];
    bool mIsModelViewMtxLoaded; // BA
    u8 unkBB[0x5];
    nw::lyt::Drawer* mDrawer; // C0
    s32 mCalculateFlags; // C4
};

// 0x14 bytes, as far as is known
class nw::lyt::TexSrt
{
public:
    sead::Vector2f mTranslate; // 0
    f32 mRotate; // 8
    sead::Vector2f mScale; // C
};

// 0x1c bytes, as far as is known
class nw::font::ShadowParameter
{
public:
    sead::Color4u8 mTopColor; // 0
    sead::Color4u8 mBottomColor; // 4
    sead::Vector2f mOffset; // 8
    sead::Vector2f mScale; // 10
    f32 mItalicOffset; // 18
};

// 0x14 bytes, as far as is known
struct S_C_006EE410_618
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32* unkC; // C
    s32 unk10; // 10
};

// 0x58 bytes, as far as is known
class nw::font::StringDrawParam
{
public:
    nw::font::DispStringBuffer* mString; // 0
    sead::Matrix44f* mProjectionMtx; // 4
    sead::Matrix34f* mViewMtx; // 8
    sead::Matrix34f* mModelMtx; // C
    sead::Color4f mBlackColor; // 10
    sead::Color4f mWhiteColor; // 20
    sead::Color4f mShadowBlackColor; // 30
    sead::Color4f mShadowWhiteColor; // 40
    sead::Color4u8* mTextColors; // 50
    s32 mFlags; // 54
};

// 0xc bytes, as far as is known
struct S_00400748__0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Goes through the visible panes below a pane with a visitor that draws them.
// 0x14 bytes, as far as is known
class GameDrawTraversal
{
public:
    void visitPanes(nw::lyt::Pane* root); // 0067F3A8

    nw::lyt::PaneVisitor* mVisitor; // 0
    nw::lyt::DrawVisitor mDrawVisitor; // 4
};

// 0x8 bytes, as far as is known
struct S_004008C8__
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00403A38
{
    f32 unk0; // 0
    f32 unk4; // 4
};

// The layout drawer with the game's own way through a layout, which can draw panes in batches.
// 0x694 bytes, as far as is known
class GameDrawer : public nw::lyt::Drawer
{
public:
    virtual nngx::Command* drawLayout(nngx::Command* command, GameLayout* layout, nw::lyt::DrawInfo* drawInfo); // 00503634 v24
    s32 func_00400958();

};

namespace nw { namespace lyt { void calculateProjectionMtx(sead::Vector4f* out, nw::lyt::DrawInfo* drawInfo, nw::lyt::Material* material, s32 textureIndex, s32 source, s32 projectionIndex); } } // 003FF2A8
namespace nw { namespace lyt { void makeTexMtx(nw::lyt::TexMtx* out, nw::lyt::TexSrt* srt); } } // 0040659C
nngx::Command* getCurrentCommand(); // 0041F7CC
void setCurrentCommand(nngx::Command* command); // 0041F7DC
namespace nw { namespace font { nngx::Command* writeTexturesOff(nngx::Command* command); } } // 0041F7EC
namespace nw { namespace font { u32 packColor(sead::Color4f* color); } } // 00420CB8
namespace nw { namespace font { u32 packColorWithAlpha(sead::Color4f* color, u8 alpha); } } // 00420DE8
