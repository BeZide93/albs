#pragma once

#include "Layout/Material.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class AnimLayoutTrack;
class AnimShareGroup;
class GameLayout;
class LightSet;
class LightSlot;
struct S_001B6E54_0;
struct S_001B6E54_10;
struct S_001B6E54__18;
struct S_001B6E54__20;
struct S_001B6E54___0;
struct S_001B6F0C;
struct S_001B6F0C_;
struct S_001B6F24_28;
struct S_001B6F24__20;
struct S_001B6F24__24;
struct S_001B6F24__24_0;
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class AnimPaneTree; } }
namespace nw { namespace lyt { class AnimTransformBasic; } }
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0x10 bytes, as far as is known
struct S_001B6E54___0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// The panes of an animation that several groups of panes share.
// 0x24 bytes, as far as is known
class AnimShareGroup
{
public:
    nw::lyt::AnimTransformBasic* bind(GameLayout* layout, nw::lyt::Group* group, nw::lyt::ResourceAccessor* accessor); // 001B6E54
    static bool isOtherAnimation(AnimShareGroup* group, AnimLayoutTrack* track); // 001B6F0C

    sead::ListNode mNode; // 0
    nw::lyt::AnimResource mResource; // 8
    sead::PtrArrayImpl mPaneTrees; // 18
};

// 0x4 bytes, as far as is known
struct S_001B6E54__20
{
    nw::lyt::AnimPaneTree* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001B6E54__18
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_001B6F0C
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_001B6F0C_
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// One of the places for a set of lights. Models say by number which place lights them.
// 0x38 bytes, as far as is known
class LightSlot
{
public:
    LightSlot(); // 00234AA4

    LightSet* mLightSet; // 0
    s32 mIndex; // 4
    sead::Vector3f mPosition; // 8
    bool mHasColor; // 14
    bool mIsDirty; // 15
    bool mIsForced; // 16
    bool mUsesEffectLights; // 17
    sead::Color4f mColor; // 18
    sead::Color4f mSecondColor; // 28
};

// 0x18 bytes, as far as is known
struct S_001B6F24__24_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x3c bytes, as far as is known
struct S_001B6E54_0
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x158 bytes, as far as is known
struct S_001B6F24__20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x50];
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    f32 unk64; // 64
    f32 unk68; // 68
    s32 unk6C; // 6C
    f32 unk70; // 70
    f32 unk74; // 74
    f32 unk78; // 78
    u8 unk7C[0x24];
    u16 unkA0; // A0
    u8 unkA2[0xb2];
    s32 unk154; // 154
};

// 0x48 bytes, as far as is known
struct S_001B6E54_10
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// 0x4 bytes, as far as is known
struct S_001B6F24_28
{
    u8 unk0[0x4];
};

// 0xa4 bytes, as far as is known
struct S_001B6F24__24
{
    S_001B6F24__24_0* unk0; // 0
    u8 unk4[0x54];
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    s32 unk70; // 70
    s32 unk74; // 74
    s32 unk78; // 78
    u8 unk7C[0x24];
    u16 unkA0; // A0
    u8 unkA2; // A2
    u8 unkA3[0x1];
};

// Finds the files that a layout uses, by their type and name.
// 0x4 bytes, as far as is known
class nw::lyt::ResourceAccessor
{
public:
    ResourceAccessor(); // 003FE194
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual s32 vf08() = 0; // v08
    virtual void* getResource(u32 type, const char* name, s32* outSize) = 0; // v0C
    virtual nw::font::ResFont* getFont(const char* name) = 0; // v10
    virtual nw::lyt::TextureInfo* getTexture(const char* name) = 0; // v14
    virtual bool loadTexture(nw::lyt::TextureInfo* texture, const char* name); // 003FE0B8 v18
    virtual nw::font::ResFont* loadFont(const char* name); // 003FE108 v1C

};
