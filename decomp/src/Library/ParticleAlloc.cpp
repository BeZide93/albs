#include "Library/ParticleAlloc.hpp"

#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectParticleType.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The callback that is set for all emitters goes before the one that the effect file names.
void* nw::eft::System::getDrawCallback(nw::eft::EmitterInstance* emitter)
{
    nw::eft::System* self = this;
    if ((field<s32>(self, 0x4BC) ^ (-1) | field<s32>(self, 0x4B8) ^ (-1)) != 0) return self->mDrawCallbacks[field<s32>(self, 0x4B8)];
    s32 drawCallbackIndex = emitter->mData->mDrawCallbackIndex;
    if (drawCallbackIndex != -1) self = (nw::eft::System*)self->mDrawCallbacks[drawCallbackIndex];
    if (drawCallbackIndex == -1) self = NULL;
    return self;
}

nw::eft::Particle* nw::eft::System::allocParticle(EffectParticleType type)
{
    s32 i = 0;
    nw::eft::Particle* particles = mParticles;
    s32 particleMask = mParticleMask;
    do {
        s32 particleIndex = mCurrentParticle + 1 & particleMask;
        mCurrentParticle = particleIndex;
        if (!particles[particleIndex].mData) {
            mEmittedParticleNum++;
            particles[mCurrentParticle].mType = type;
            return &mParticles[mCurrentParticle];
        }
        i++;
    } while (mParticleNum > i);
    return NULL;
}
