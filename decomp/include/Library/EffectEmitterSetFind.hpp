#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_005648EC_10;
struct S_005648EC_C;
struct S_005648EC_C_0;
struct S_005648EC_C_0_18;
struct S_00564908_18;
struct S_00564908_18_0;
struct S_00564908_C;
namespace nngx { class Cmdlist; }
namespace nw { namespace eft { class Heap; } }
namespace nw { namespace eft { class Primitive; } }
namespace nw { namespace eft { class ResEmitterSet; } }
namespace nw { namespace eft { class ResHeader; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace eft { class ResourceVramConfig; } }
namespace nw { namespace eft { class ShaderProgram; } }
namespace nw { namespace eft { class System; } }

// A loaded effect file: its emitter sets, textures, shader programs and models.
// 0x3c bytes, as far as is known
class nw::eft::Resource
{
public:
    Resource(nw::eft::Heap* heap, nw::eft::ResHeader* header, s32 resourceId, nw::eft::System* system, nw::eft::ResourceVramConfig* vramConfig); // 003F99B8
    void finalize(nw::eft::Heap* heap); // 003F9538
    void initialize(nw::eft::Heap* heap, nw::eft::ResHeader* header, s32 resourceId, nw::eft::System* system, nw::eft::ResourceVramConfig* vramConfig); // 003F8674
    s32 findEmitterSet(const char* name); // 00564908
    nw::eft::ShaderProgram* getShaderProgram(s32 emitterSetId, s32 index); // 001132CC

    u8 unk0[0x4];
    nw::eft::System* mSystem; // 4
    s32 mResourceId; // 8
    nw::eft::ResHeader* mHeader; // C
    const char* mNameTable; // 10
    u8* mTextureTable; // 14
    nw::eft::ResEmitterSet* mEmitterSets; // 18
    nw::eft::Heap* mHeap; // 1C
    nw::eft::ShaderProgram** mShaderPrograms; // 20
    s32 mShaderProgramNum; // 24
    nw::eft::Primitive** mPrimitives; // 28
    s32 mPrimitiveNum; // 2C
    u8 mTextureVramPlace; // 30
    u8 mPrimitiveVramPlace; // 31
    u8 unk32[0x2];
    nngx::Cmdlist* mCmdlist; // 34
    s32 mMaterialCommands; // 38
};

// 0x8 bytes, as far as is known
struct S_005648EC_10
{
    u8 unk0[0x8];
};

// 0x4 bytes, as far as is known
struct S_005648EC_C
{
    S_005648EC_C_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00564908_C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x3c bytes, as far as is known
struct S_00564908_18
{
    S_00564908_18_0* unk0; // 0
    u8 unk4[0x38];
};

// 0xc bytes, as far as is known
struct S_00564908_18_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_005648EC_C_0
{
    u8 unk0[0x18];
    S_005648EC_C_0_18* unk18; // 18
};

// 0xc bytes, as far as is known
struct S_005648EC_C_0_18
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};
