#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class ParticleRenderer; } }
namespace nw { namespace eft { class ParticleStripe; } }
namespace nw { namespace eft { class StripeVertexCommands; } }
namespace sead { class Color4f; }

// 0x20 bytes, as far as is known
class nw::eft::ParticleRenderer
{
public:
    u32* endDraw(); // 003EF244
    void resetCounts(); // 003F11EC
    u32* drawStripes(u32* commands, nw::eft::EmitterInstance* emitter); // 003F1AB8
    nw::eft::StripeVertexCommands* writeStripeVertices(nw::eft::StripeVertexCommands* commands, nw::eft::ParticleStripe* stripe, s32 historyIndex, f32 alpha, f32 textureRate); // 003F2234
    u32* drawConnectedStripe(u32* commands, nw::eft::EmitterInstance* emitter); // 003F23C4
    u32* writeStripeParams(u32* commands, nw::eft::Particle* particle, sead::Color4f* color, s32 vertexColorIndex, s32 constantColorIndex, s32 isCross); // 003F2E98
    u32* writeConnectedStripeParams(u32* commands, nw::eft::Particle* particle, sead::Color4f* color, s32 vertexColorIndex, s32 constantColorIndex, s32 isCross); // 003F31AC
    s32 beginDraw(u32* commands, nw::eft::EmitterInstance* emitter, s32 isChild); // 003F0080

    u8 unk0[0x4];
    s32 mDrawnParticleNum; // 4
    s32 unk8; // 8
    s32 mStripeVertexNum; // C
    s32 mStripeNum; // 10
    bool mIsHidden; // 14
    bool mIsStripe; // 15
    s8 mSkipsMatrix; // 16
    s8 mUsesDirection; // 17
    s8 mUsesRotation; // 18
    bool mHasPrimitive; // 19
    u8 unk1A[0x6];
};
