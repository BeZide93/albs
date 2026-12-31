#pragma once

#include "Collision/Material.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/Vector4f.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class BuildResSet; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class ResMaterial; } }

// The bits of mContentFlags say what the memory block has room for, one thing after the other: texture maps (bits 0 and 1), texture matrices (2 and 3), alpha test (9), indirect matrix (12), font shadow colors (16).
// 0xa0 bytes, as far as is known
class nw::lyt::Material
{
public:
    Material(nw::lyt::ResMaterial* resource, nw::lyt::BuildResSet* resSet); // 004066B4
    bool reserveMemory(s32 texMapNum, s32 texMtxNum, s32 texCoordGenNum, s32 tevStageNum, s32 alphaTestNum, s32 blendModeNum, s32 indirectNum, s32 projectionNum, s32 fontShadowNum); // 004060E0
    void clearContentFlags(u32* flags); // 00406660
    void initialize(); // 00406674

    u8 unk0[0x4];
    sead::Vector4f mTexCoordUniforms[6]; // 4
    u8 mTexCoordUniformNum; // 64
    u8 mTexCoordMode; // 65
    bool mUsesProjection; // 66
    u8 mProjectionStarts[3]; // 67
    u16 mTextureOrientations; // 6A
    sead::Color4u8 mColors[2]; // 6C
    u32 mContentFlags; // 74
    u32 mUsedFlags; // 78
    u8* mMemory; // 7C
    u8 mCombinerKind; // 80
    char mName[29]; // 81
    u8 mFlags; // 9E
    u8 unk9F[0x1];
};
