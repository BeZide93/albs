#pragma once

#include "Types.hpp"

class AnimShareGroup;
class CommandWriter;
class H3dIndexRun;
class H3dMesh;
class H3dModel;
class H3dSkeletonState;
class H3dSubMesh;
class PartBounds;
class PartCuller;
struct S_005681C0_24;
struct S_005689B4;
struct S_005689C4;
struct S_005689E8;
class VisibleRuns;
namespace nn { namespace gr { class BindSymbol; } }
namespace nw { namespace lyt { class ResAnimationInfo; } }
namespace nw { namespace lyt { class ResAnimationShare; } }
namespace nw { namespace lyt { class ResAnimationTag; } }

// 0x38 bytes, as far as is known
struct S_005689B4
{
    f32 unk0; // 0
    nw::lyt::ResAnimationInfo* unk4; // 4
    nw::lyt::ResAnimationTag* unk8; // 8
    nw::lyt::ResAnimationShare* unkC; // C
    s32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    s32 unk24; // 24
    u8 unk28; // 28
    u8 unk29[0x3];
    AnimShareGroup* unk2C; // 2C
    u8 unk30[0x8];
};

// The low byte of the key is the priority, bits 8 and 9 are the layer.
// 0x38 bytes, as far as is known
class H3dMesh
{
public:
    void draw(CommandWriter* writer); // 005681C0
    void drawVisibleRigid(CommandWriter* writer, H3dSkeletonState* skeleton, VisibleRuns* runs, nn::gr::BindSymbol* matrix); // 00568224
    void drawSkinned(CommandWriter* writer, H3dSkeletonState* skeleton, nn::gr::BindSymbol* matrices); // 005683D0
    void drawVisible(CommandWriter* writer, VisibleRuns* runs); // 00568798
    void findVisibleRuns(VisibleRuns* runs, PartBounds* bounds, PartCuller* culler); // 005688C0

    u16 mMaterialIndex; // 0
    u8 unk2[0x2];
    u16 mNodeIndex; // 4
    u16 mKey; // 6
    u32* mEnableCommands; // 8
    s32 mEnableCommandNum; // C
    H3dSubMesh* mSubMeshes; // 10
    s32 mSubMeshNum; // 14
    u32* mDisableCommands; // 18
    s32 mDisableCommandNum; // 1C
    u8 unk20[0x4];
    S_005681C0_24* unk24; // 24
    u8 unk28[0x4];
    H3dModel* mModel; // 2C
    u8 unk30[0x8];
};

// 0x34 bytes, as far as is known
struct S_005689E8
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x28];
};

// 0x14 bytes, as far as is known
class nw::lyt::ResAnimationTag
{
public:
    u8 unk0[0xa];
    u16 mGroupNum; // A
    u8 unkC[0x4];
    s32 mGroupsOffset; // 10
};

// 0x14 bytes, as far as is known
struct S_005689C4
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x10 bytes, as far as is known
class nw::lyt::ResAnimationShare
{
public:
    u8 unk0[0x8];
    s32 mInfosOffset; // 8
    u16 mInfoNum; // C
    u8 unkE[0x2];
};

// The parts of a mesh's indices that are in view.
// 0xc bytes, as far as is known
class VisibleRuns
{
public:
    H3dIndexRun* mRuns; // 0
    u8 unk4[0x4];
    u8 mNum; // 8
    u8 unk9[0x3];
};
