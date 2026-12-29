#pragma once

#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/Gfx/Vertex.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CommandBuffer;
struct S_003E70C8_0;
struct S_003F35A8_0;
struct S_003F35A8_0_0;
struct S_003F3854_954;
struct S_003F6FF4_0;
struct S_003F6FF4_4;
struct S_003F8674_1C;
struct S_003F8674_1C_0;
struct S_003F8674_20;
struct S_003F8674_28;
struct S_003F8674_28_0;
struct S_003F8674_C;
namespace nngx { class Cmdlist; }
namespace nw { namespace eft { class CommandBuffer; } }
namespace nw { namespace eft { class EmitterCommands; } }
namespace nw { namespace eft { class Heap; } }
namespace nw { namespace eft { class ParticleBuffers; } }
namespace nw { namespace eft { class ParticleQuads; } }
namespace nw { namespace eft { class ResTexture; } }
namespace nw { namespace eft { class ShaderProgram; } }

// The register commands of one emitter that stay the same from frame to frame.
// 0x60 bytes, as far as is known
class nw::eft::EmitterCommands
{
public:
    EmitterCommands(); // 003F35A8
    ~EmitterCommands(); // 003F3600
    void init(nw::eft::Heap* heap); // 0011307C
    void allocate(s32 size, s32 index); // 0011300C
    void copyFrom(void* commands, s32 size, s32 index); // 00112F38
    void setHasPrimitive(bool hasPrimitive, s32 index); // 00112F68
    void setTexture(nw::eft::ResTexture* texture, s32 address, s32 index); // 00112F74
    u32* writeConstantColor(u32* commands, s32 red, s32 green, s32 blue, s32 alpha, s32 index); // 005647D4
    void finalize(); // 003F3544

    u32* mCommands[2]; // 0
    s32 mCommandSizes[2]; // 8
    s32 mCommandCapacities[2]; // 10
    u32* mStateCommands[2]; // 18
    s32 mStateCommandSizes[2]; // 20
    u8 unk28[0x8];
    nw::eft::Heap* mHeap; // 30
    u8 unk34; // 34
    u8 unk35[0x1];
    u8 unk36; // 36
    u8 unk37; // 37
    bool mHasPrimitive[2]; // 38
    u8 unk3A[0x6];
    s32 mVertexColorIndex; // 40
    s32 mConstantColorIndex; // 44
    s32 mChildVertexColorIndex; // 48
    s32 mChildConstantColorIndex; // 4C
    u8 mUsesRotation[2]; // 50
    u8 mUsesDirection[2]; // 52
    u8 mSkipsMatrix[2]; // 54
    u8 mIsStripe; // 56
    u8 unk57[0x9];
};

// 0x10 bytes, as far as is known
struct S_003F35A8_0_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
class nw::eft::CommandBuffer
{
public:
    CommandBuffer(); // 003F8660

    u32* mCommands; // 0
    s32 mCommandNum; // 4
    nw::eft::Heap* mHeap; // 8
};

// The corners and the drawing order all particles share, and the commands that draw several at once.
// 0x1118 bytes, as far as is known
class nw::eft::ParticleBuffers
{
public:
    bool transferToVram(nngx::Cmdlist* cmdlist, s32 place); // 003F3668
    bool initialize(nw::eft::Heap* heap, nngx::Cmdlist* cmdlist, s32 place); // 003F3854

    nw::eft::Heap* mHeap; // 0
    bool mIsInitialized; // 4
    u8 unk5[0x3];
    nw::eft::ParticleQuads* mQuads; // 8
    void* mVramQuads; // C
    nw::eft::CommandBuffer mEndCommands; // 10
    nw::eft::CommandBuffer mBatchCommands; // 1C
    nw::eft::CommandBuffer mPartialBatchCommands; // 28
    nw::eft::CommandBuffer unk34[30]; // 34
    nn::gr::BindSymbol unk19C[3]; // 19C
    nn::gr::Vertex mQuadVertex; // 1B4
    nn::gr::IndexStream mQuadIndexStream; // 944
    u8* mStripeIndices; // 950
    u8* mVramStripeIndices; // 954
    nw::eft::CommandBuffer mStripeEndCommands; // 958
    nw::eft::CommandBuffer mStripeCommands; // 964
    nw::eft::CommandBuffer mPartialStripeCommands; // 970
    nn::gr::IndexStream mStripeIndexStream; // 97C
    nn::gr::Vertex mStripeVertex; // 988
};

// 0xc bytes, as far as is known
struct S_003E70C8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2b0 bytes, as far as is known
class nw::eft::ParticleQuads
{
public:
    sead::Vector3f mPositions[32]; // 0
    sead::Vector2f mTexCoords[32]; // 180
    u8 mIndices[48]; // 280
};

// 0x14 bytes, as far as is known
struct S_003F3854_954
{
    u8 unk0[0x14];
};

// 0x10 bytes, as far as is known
struct S_003F8674_1C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_003F6FF4_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_003F8674_C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_003F8674_20
{
    nw::eft::ShaderProgram* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003F8674_28
{
    S_003F8674_28_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003F35A8_0
{
    S_003F35A8_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003F8674_1C
{
    S_003F8674_1C_0* unk0; // 0
};

// 0x808 bytes, as far as is known
struct S_003F8674_28_0
{
    u8 unk0; // 0
    u8 unk1[0x3];
    s32 unk4; // 4
    u8 unk8[0xc];
    s32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0xc];
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0xc];
    s32 unk3C; // 3C
    s32 unk40; // 40
    u8 unk44[0xc];
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
    s32 unk64; // 64
    u8 unk68[0x79c];
    s32 unk804; // 804
};

// 0x48 bytes, as far as is known
struct S_003F6FF4_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x30];
    s32 unk40; // 40
    s32 unk44; // 44
};

namespace nw { namespace eft { void createRandomVectors(nw::eft::Heap* heap); } } // 003E70C8
namespace nw { namespace eft { void createWaveTable(nw::eft::Heap* heap); } } // 003ECB98
namespace nw { namespace eft { void freeVram(void* address, s32 use); } } // 003F9A00
namespace nngx { bool isInitialized(); } // 00600614
