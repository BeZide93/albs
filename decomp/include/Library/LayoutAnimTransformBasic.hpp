#pragma once

#include "Types.hpp"

struct S_003FEF0C;
struct S_003FEF0C_10;
struct S_003FEF0C_10_8;
struct S_003FEF0C_10_8_0;
struct S_C_006EFEC0_0;
struct S_C_006EFEC0_18;
struct S_C_006EFEC0_18_0;
namespace nw { namespace lyt { class AnimTransformBasic; } }
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class HermiteKey; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResAnimationContent; } }
namespace nw { namespace lyt { class ResAnimationInfo; } }
namespace nw { namespace lyt { class ResourceAccessor; } }

// 0x50 bytes, as far as is known
struct S_C_006EFEC0_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0xc];
    s32 unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x20];
    s32 unk48; // 48
    s32 unk4C; // 4C
};

// 0x4 bytes, as far as is known
struct S_C_006EFEC0_18
{
    S_C_006EFEC0_18_0* unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_C_006EFEC0_18_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_003FEF0C
{
    u8 unk0[0x10];
    S_003FEF0C_10* unk10; // 10
};

// 0x80 bytes, as far as is known
struct S_003FEF0C_10_8
{
    S_003FEF0C_10_8_0* unk0; // 0
    u8 unk4[0x7c];
};

// 0x34 bytes, as far as is known
struct S_003FEF0C_10_8_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0xc bytes, as far as is known
class nw::lyt::HermiteKey
{
public:
    f32 mFrame; // 0
    f32 mValue; // 4
    f32 mSlope; // 8
};

// 0x24 bytes, as far as is known
class nw::lyt::ResAnimationContent
{
public:
    char mName[28]; // 0
    u8 mBlockNum; // 1C
    bool mIsMaterial; // 1D
    u8 unk1E[0x2];
    s32 mBlockOffsets[1]; // 20
};

// 0xc bytes, as far as is known
struct S_003FEF0C_10
{
    S_003FEF0C_10* unk0; // 0
    u8 unk4[0x4];
    S_003FEF0C_10_8* unk8; // 8
};

// 0x14 bytes, as far as is known
class nw::lyt::ResAnimationInfo
{
public:
    u8 unk0[0x8];
    u16 mFrameNum; // 8
    bool mIsLoop; // A
    u8 unkB[0x1];
    u16 mTextureNum; // C
    u16 mContentNum; // E
    s32 mContentsOffset; // 10
};

// 0x24 bytes, as far as is known
class nw::lyt::AnimTransformBasic
{
public:
    AnimTransformBasic(); // 003FF044
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void setEnabled(bool isEnabled); // 003FDD7C v10
    virtual void animate(); // 003FEE98 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void setResource(nw::lyt::ResAnimationInfo* info, nw::lyt::ResourceAccessor* accessor); // 003FE298 v20
    virtual void setResource(nw::lyt::ResAnimationInfo* info, nw::lyt::ResourceAccessor* accessor, u16 linkNum); // 003FE2A8 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual void bindGroup(nw::lyt::Group* group); // 003FEF0C v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    virtual s32 vf44() { return 0; } // never called: not in the game, v44
    virtual void animatePane(nw::lyt::Pane* pane, nw::lyt::ResAnimationContent* content); // 003FE3A8 v48
    virtual void animateMaterial(nw::lyt::Material* material, nw::lyt::ResAnimationContent* content); // 003FE8C8 v4C
    bool bindMaterial(nw::lyt::Material* material, nw::lyt::ResAnimationContent* content); // 003FE664

    s32 unk4; // 4
    s32 unk8; // 8
    nw::lyt::ResAnimationInfo* mResource; // C
    f32 mFrame; // 10
    bool mIsEnabled; // 14
    u8 unk15[0x3];
    void** mTextures; // 18
    void* mLinks; // 1C
    u16 mLinkNum; // 20
    u16 mLinkNumMax; // 22
};

namespace nw { namespace lyt { f32 calcHermiteCurve(nw::lyt::HermiteKey* keys, s32 keyNum, f32 frame); } } // 003FF720
