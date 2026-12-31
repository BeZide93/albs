#include "Library/EmitterSetKill.hpp"

#include "Actor/Npc/NpcHinox.hpp"
#include "Hud/LiverCounterParts.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void nw::eft::EmitterSet::kill()
{
    mSystem->killEmitterSet(this);
}

void nw::eft::System::killEmitterSet(nw::eft::EmitterSet* emitterSet)
{
    if (emitterSet->mEmitterNum <= 0) return;
    for (s32 i = 0; emitterSet->mCreatedEmitterNum > i; i++) {
        nw::eft::EmitterInstance* emitters = emitterSet->mEmitters[i];
        if (emitters->mCreateId == emitterSet->mCreateId && emitters->mCalc) {
            nw::eft::Particle* particles = emitters->mParticles;
            while (particles) {
                particles = nw::eft::EmitterCalc::removeParticle(particles);
            }
            nw::eft::Particle* children = emitters->mChildren;
            while (children) {
                children = nw::eft::EmitterCalc::removeParticle(children);
            }
            emitters->mCommands.finalize();
            emitters->mCalc = NULL;
            nw::eft::EmitterSet* emitterSet2 = emitters->mEmitterSet;
            emitterSet2->mEmitterNum--;
            emitters->mCreateId = -1;
            if (emitters->mEmitterSet->mEmitterNum == 0) mActiveEmitterSetNum--;
            mFreeEmitterNum++;
            s32 group = (s32)((u8*)this + emitters->mGroupId * 4);
            nw::eft::EmitterInstance* prev = emitters->mPrev;
            if ((u32)field<s32>(group, 0x20) != (u32)(s32)emitters) {
                if (prev) prev->mNext = emitters->mNext;
                emitters->mNext->mPrev = emitters->mPrev;
            } else {
                field<s32>(group, 0x20) = (s32)prev;
                if (prev) prev->mNext = NULL;
            }
        }
    }
    removeEmitterSetFromDrawList(emitterSet);
}

// NULL if all stripes are in use.
nw::eft::ParticleStripe* nw::eft::System::allocStripe(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle)
{
    f32 x;
    s32 i = 0;
    nw::eft::ParticleStripe* stripes = mStripes;
    s32 stripeMask = mStripeMask;
    for (;;) {
        s32 stripeIndex = mCurrentStripe + 1 & stripeMask;
        mCurrentStripe = stripeIndex;
        if (!stripes[stripeIndex].mData) break;
        i++;
        if (mStripeNum <= i) return NULL;
    }
    s32 group = (s32)((u8*)this + emitter->mGroupId * 4);
    nw::eft::ParticleStripe* particleStripe = &stripes[mCurrentStripe];
    s32 groupHead = field<s32>(group, 0x340);
    if (groupHead == 0) {
        field<s32>(group, 0x340) = (s32)particleStripe;
        particleStripe->mNext = NULL;
        particleStripe->mPrev = NULL;
    } else {
        field<s32>(groupHead, 0x5870) = (s32)particleStripe;
        particleStripe->mNext = (nw::eft::ParticleStripe*)field<s32>(group, 0x340);
        field<s32>(group, 0x340) = (s32)particleStripe;
        field<s32>(particleStripe, (0x5874 & ~(0xB1 >> 5))) = 0;
    }
    particleStripe->mRear = 0;
    particleStripe->mParticle = particle;
    particleStripe->mFront = 0;
    particleStripe->mHistoryNum = 0;
    particleStripe->mData = emitter->mData;
    particleStripe->mGroupId = emitter->mGroupId;
    particleStripe->mCounter = 0;
    if ((sZeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
        sZeroVector3.x = 0.0f;
        sZeroVector3.y = 0.0f;
        sZeroVector3.z = 0.0f;
    }
    particleStripe->mHistory[0].mSide = *&sZeroVector3;
    return particleStripe;
}
