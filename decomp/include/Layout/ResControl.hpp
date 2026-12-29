#pragma once

#include "Gfx/Color4u8.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_0012F4D4__14;
struct S_0012F4D4__14_0;
struct S_00404664_0;
struct S_00404664__;
struct S_00404664__10_0;
struct S_0050389C;
struct S_0050389C_0;
namespace nw { namespace lyt { class BuildResSet; } }
namespace nw { namespace lyt { class CalculateContext; } }
namespace nw { namespace lyt { class ControlCreator; } }
namespace nw { namespace lyt { class ControlSource; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class Layout; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResBlock; } }
namespace nw { namespace lyt { class ResControl; } }
namespace nw { namespace lyt { class ResTextBox; } }

// 0x28 bytes, as far as is known
class nw::lyt::ResControl
{
public:
    s32 mKind; // 0
    s32 mSize; // 4
    s32 mPaneNameOffset; // 8
    u16 mPaneNum; // C
    u16 mAnimNum; // E
    char mName[24]; // 10
};

// 0x10 bytes, as far as is known
struct S_00404664_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// Any block of a layout file: a pane, a group, a list of textures and so on.
// 0x60 bytes, as far as is known
class nw::lyt::ResBlock
{
public:
    s32 mKind; // 0
    s32 mSize; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x2a];
    f32 unk4C; // 4C
    f32 unk50; // 50
    s32 unk54; // 54
    f32 unk58; // 58
    f32 unk5C; // 5C
};

// 0x1c bytes, as far as is known
struct S_00404664__
{
    s32 unk0; // 0
    s32 unk4; // 4
    nw::lyt::Pane* unk8; // 8
    s32 unkC; // C
    nw::lyt::BuildResSet* unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// 0xc bytes, as far as is known
struct S_00404664__10_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class nw::lyt::ControlSource
{
public:
    void init(nw::lyt::ResControl* block); // 003FD69C

    const char* mName; // 0
    u16 mPaneNum; // 4
    u16 mAnimNum; // 6
    s32 mPaneNames; // 8
    s32 mAnimNames; // C
};

// 0xa0 bytes, as far as is known
class nw::lyt::ResTextBox
{
public:
    s32 mKind; // 0
    s32 mSize; // 4
    u8 unk8[0x4c];
    u16 mTextBufferBytes; // 54
    u16 mTextBytes; // 56
    u16 mMaterialIndex; // 58
    u16 mFontIndex; // 5A
    u8 mTextPosition; // 5C
    u8 mTextAlignment; // 5D
    u8 mTextBoxFlags; // 5E
    u8 unk5F[0x1];
    f32 mItalicRatio; // 60
    s32 mTextOffset; // 64
    sead::Color4u8 mTextColors[2]; // 68
    sead::Vector2f mFontSize; // 70
    f32 mCharSpace; // 78
    f32 mLineSpace; // 7C
    s32 mTextIdOffset; // 80
    sead::Vector2f mShadowOffset; // 84
    sead::Vector2f mShadowScale; // 8C
    sead::Color4u8 mShadowColors[2]; // 94
    f32 mShadowItalicRatio; // 9C
};

// 0xc bytes, as far as is known
struct S_0012F4D4__14_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x34 bytes, as far as is known
struct S_0050389C
{
    S_0050389C_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
};

// 0x3c bytes, as far as is known
struct S_0050389C_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x4 bytes, as far as is known
class nw::lyt::ControlCreator
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void createControl(nw::lyt::Pane** outPane, nw::lyt::Layout* layout) = 0; // v08

};

// 0x4 bytes, as far as is known
struct S_0012F4D4__14
{
    S_0012F4D4__14_0* unk0; // 0
};

// 0x18 bytes, as far as is known
class nw::lyt::CalculateContext
{
public:
    void set(nw::lyt::DrawInfo* drawInfo); // 0040001C

    s32 unk0; // 0
    sead::Matrix34f* mViewMtx; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    u8 unk14; // 14
    u8 unk15; // 15
    u8 unk16; // 16
    u8 unk17; // 17
};
