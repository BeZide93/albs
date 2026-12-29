#pragma once

#include "Gfx/Color4u8.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_004066B4__0;
struct S_004066B4__4;
struct S_004066B4__8;
struct S_004066B4__C;
struct S_004066B4__C_0;
struct S_004073FC_C;
struct S_00407538_10;
struct S_00407538_14;
struct S_00407538__0;
struct S_004077E4;
namespace nw { namespace lyt { class AnimResource; } }
namespace nw { namespace lyt { class BuildResSet; } }
namespace nw { namespace lyt { class ResAnimationInfo; } }
namespace nw { namespace lyt { class ResAnimationShare; } }
namespace nw { namespace lyt { class ResAnimationTag; } }
namespace nw { namespace lyt { class ResBlock; } }
namespace nw { namespace lyt { class ResMaterial; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace lyt { class TexCoordAry; } }
namespace nw { namespace lyt { class TexCoordQuad; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x10 bytes, as far as is known
class nw::lyt::AnimResource
{
public:
    void set(nw::ut::BinaryFileHeader* file); // 003FD888
    void initialize(); // 003FD92C
    u16 getGroupNum(); // 005689B4
    void* getGroups(); // 005689C4
    u16 getShareInfoNum(); // 005689D8
    void* getShareInfos(); // 005689E8

    nw::ut::BinaryFileHeader* mFile; // 0
    nw::lyt::ResAnimationInfo* mInfo; // 4
    nw::lyt::ResAnimationTag* mTag; // 8
    nw::lyt::ResAnimationShare* mShare; // C
};

// 0x1c bytes, as far as is known
class nw::lyt::BuildResSet
{
public:
    nw::lyt::ResBlock* mTextureList; // 0
    nw::lyt::ResBlock* mFontList; // 4
    nw::lyt::ResBlock* mMaterialList; // 8
    nw::lyt::ResourceAccessor* mResourceAccessor; // C
    s32 unk10; // 10
    u8 unk14[0x4];
    s32 mIsGroupStarted; // 18
};

// The texture coordinates of a pane's four corners, once for each texture.
// 0x8 bytes, as far as is known
class nw::lyt::TexCoordAry
{
public:
    void initialize(); // 00407524
    void reserve(u8 num); // 004074A4
    void copy(nw::lyt::TexCoordQuad* source, s32 num); // 004073FC

    u8 mCapacity; // 0
    u8 mNum; // 1
    u8 unk2[0x2];
    nw::lyt::TexCoordQuad* mQuads; // 4
};

// 0x8 bytes, as far as is known
struct S_004073FC_C
{
    u8 unk0; // 0
    u8 unk1[0x7];
};

// 0xc bytes, as far as is known
struct S_004066B4__4
{
    u8 unk0[0xc];
};

// 0x14 bytes, as far as is known
struct S_004066B4__C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_004066B4__0
{
    u8 unk0[0xc];
};

// 0x1e bytes, as far as is known
struct S_00407538_10
{
    u8 unk0[0x1d];
    u8 unk1D; // 1D
};

// 0x2c bytes, as far as is known
struct S_00407538__0
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x1e bytes, as far as is known
struct S_00407538_14
{
    u8 unk0[0x1d];
    u8 unk1D; // 1D
};

// 0x8 bytes, as far as is known
struct S_004077E4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_004066B4__C
{
    S_004066B4__C_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_004066B4__8
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// What mContentFlags counts stands behind it, one after the other.
// 0x28 bytes, as far as is known
class nw::lyt::ResMaterial
{
public:
    char mName[28]; // 0
    sead::Color4u8 mColors[2]; // 1C
    u32 mContentFlags; // 24
};
