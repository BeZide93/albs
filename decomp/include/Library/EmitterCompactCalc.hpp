#pragma once

#include "Library/Effect/ParticleRenderer.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/EmitterCalc.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_003F06D8_0;
namespace nw { namespace eft { class AlphaAnim; } }
namespace nw { namespace eft { class EmitterCompactCalc; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class ScaleAnim; } }

// 0x4 bytes, as far as is known
struct S_003F06D8_0
{
    u8 unk0[0x4];
};

// For emitters with the plainest particles: only one color, no texture animation and a rotation around one axis.
// 0x24 bytes, as far as is known
class nw::eft::EmitterCompactCalc : public nw::eft::EmitterCalc
{
public:
    virtual void calcEmitter(nw::eft::EmitterInstance* emitter); // 003F4A48 v08
    virtual EffectParticleType getParticleType(); // 005648D4 v0C
    virtual u32* calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped); // 003F4D34 v10
    virtual void calcParticlesUndrawn(nw::eft::EmitterInstance* emitter); // 003F4E30 v18
    static void updateParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); // 003EDB8C
    static void updateAndDrawParticle(nw::eft::Particle* particle); // 003F06D8
    static void drawParticle(nw::eft::Particle* particle); // 003F167C

    nw::eft::ParticleRenderer mRenderer; // 4
};

// A particle fades in until mStartFrame and out from mEndFrame on.
// 0x10 bytes, as far as is known
class nw::eft::AlphaAnim
{
public:
    f32 mStartVelocity; // 0
    f32 mEndVelocity; // 4
    s32 mStartFrame; // 8
    s32 mEndFrame; // C
};

// A particle changes its size until mStartFrame and again from mEndFrame on.
// 0x18 bytes, as far as is known
class nw::eft::ScaleAnim
{
public:
    sead::Vector2f mStartVelocity; // 0
    sead::Vector2f mEndVelocity; // 8
    s32 mStartFrame; // 10
    s32 mEndFrame; // 14
};
