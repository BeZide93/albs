#pragma once

#include "Library/RomFsArchive.hpp"
#include "System/FramebufferState.hpp"
#include "Types.hpp"

namespace nngx { class GlState; }
namespace nngx { class TextureState; }

// Sources are physical addresses for the graphics chip, addresses the same for the CPU.
// 0x868 bytes, as far as is known
class nngx::GlState
{
public:
    s32 mDirtyFlags; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    u8 unkC[0x4];
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18; // 18
    u8 unk19; // 19
    u8 unk1A; // 1A
    u8 unk1B; // 1B
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x3];
    s32 mFrontFace; // 34
    s32 mCullFaceMode; // 38
    u8 unk3C; // 3C
    u8 unk3D[0x3];
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    u8 unk54; // 54
    u8 unk55[0x3];
    s32 unk58; // 58
    nngx::TextureState* unk5C; // 5C
    nngx::TextureState* unk60; // 60
    nngx::TextureState* unk64; // 64
    nngx::TextureState* unk68; // 68
    nngx::TextureState* unk6C; // 6C
    nngx::TextureState* unk70; // 70
    nn::fs::RomFsArchive unk74; // 74
    u8 unk1A4[0xf4];
    f32 mVertexAttributeValues[64]; // 298
    u8 unk398[0xc0];
    nngx::VertexAttribute mVertexAttributes[16]; // 458
    s32 mElementBufferId; // 5D8
    s32 unk5DC; // 5DC
    u8 unk5E0[0xc0];
    s32 mElementSource; // 6A0
    s32 mVertexSources[16]; // 6A4
    u8 unk6E4[0x4];
    s32 mElementAddress; // 6E8
    s32 mVertexAddresses[16]; // 6EC
    s32 mVertexStrides[16]; // 72C
    bool mIsBufferMissing; // 76C
    u8 unk76D[0x3];
    s32 mTextureUnitConfig; // 770
    u8 unk774[0xa8];
    u8 unk81C; // 81C
    u8 unk81D[0x4b];
};
