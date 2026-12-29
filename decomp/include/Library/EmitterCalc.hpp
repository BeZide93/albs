#pragma once

#include "Library/EffectParticleType.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class EmitterCalc; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class Particle; } }

// Moves an emitter and its particles on by a frame, and writes the commands that draw them.
// 0x4 bytes, as far as is known
class nw::eft::EmitterCalc
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void calcEmitter(nw::eft::EmitterInstance* emitter) = 0; // v08
    virtual EffectParticleType getParticleType() = 0; // v0C
    virtual u32* calcParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped); // 003E9B20 v10
    virtual u32* calcChildParticles(u32* commands, nw::eft::EmitterInstance* emitter, s32 isStopped); // 003EB73C v14
    virtual void calcParticlesUndrawn(nw::eft::EmitterInstance* emitter); // 003EB744 v18
    virtual void calcChildParticlesUndrawn(nw::eft::EmitterInstance* emitter); // 003ECB94 v1C
    static nw::eft::Particle* emitPoint(nw::eft::EmitterInstance* emitter); // 003E83AC
    static nw::eft::Particle* emitCircle(nw::eft::EmitterInstance* emitter); // 003E90EC
    static nw::eft::Particle* emitCircleSameDivide(nw::eft::EmitterInstance* emitter); // 003EC2CC
    static nw::eft::Particle* emitSphere(nw::eft::EmitterInstance* emitter); // 003E9470
    static nw::eft::Particle* emitSphereSameDivide(nw::eft::EmitterInstance* emitter); // 003EC6A4
    static nw::eft::Particle* emitCylinder(nw::eft::EmitterInstance* emitter); // 003EA164
    static nw::eft::Particle* emitFillCylinder(nw::eft::EmitterInstance* emitter); // 003EB748
    static nw::eft::Particle* emitFillBox(nw::eft::EmitterInstance* emitter); // 003E9B28
    static void initializeParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); // 003E728C
    static void initializeCompactParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); // 003E8730
    static void addParticle(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); // 003E8698
    static nw::eft::Particle* removeParticle(nw::eft::Particle* particle); // 003EA524
    void emitByDistance(nw::eft::EmitterData* data, nw::eft::EmitterInstance* emitter); // 003F44EC

};
