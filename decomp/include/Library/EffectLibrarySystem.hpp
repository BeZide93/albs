#pragma once

#include "Library/EffectParticleType.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nngx { class Cmdlist; }
namespace nw { namespace eft { class AlphaAnim; } }
namespace nw { namespace eft { class Config; } }
namespace nw { namespace eft { class EmitterCalc; } }
namespace nw { namespace eft { class EmitterData; } }
namespace nw { namespace eft { class EmitterInstance; } }
namespace nw { namespace eft { class EmitterSet; } }
namespace nw { namespace eft { class Handle; } }
namespace nw { namespace eft { class Heap; } }
namespace nw { namespace eft { class Particle; } }
namespace nw { namespace eft { class ParticleStripe; } }
namespace nw { namespace eft { class Resource; } }
namespace nw { namespace eft { class ScaleAnim; } }
namespace nw { namespace eft { class System; } }
namespace sead { class Matrix44f; }

// Nintendo's effect library: keeps the emitters and lets them make particles.
// 0x4f8 bytes
class nw::eft::System
{
public:
    System(nw::eft::Config* config); // 003F8600
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void initialize(nw::eft::Heap* heap, nw::eft::Config* config); // 003F6FF4 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    void beginFrame(); // 003F6FBC
    u32* calcAndDrawEmitterSet(u32* commands, nw::eft::EmitterSet* emitterSet, bool isStopped); // 003F8250
    nw::eft::EmitterSet* removeEmitterSetFromDrawList(nw::eft::EmitterSet* emitterSet); // 003F8470
    u32* writeCamera(u32* commands, sead::Matrix44f* projection, sead::Matrix34f* view, sead::Vector3f* cameraPosition); // 003EF0F8
    void setCallback(s32 a1, u32 index, s32 indexHigh, void* function); // 003F8500
    bool createEmitterSetID(nw::eft::Handle* handle, sead::Matrix34f* mtx, s32 emitterSetId, s32 resourceId, u8 groupId, s32 emitterMask); // 00111F1C
    nw::eft::EmitterInstance* allocEmitter(u8 groupId); // 00112394
    nw::eft::EmitterSet* allocEmitterSet(nw::eft::Handle* handle); // 00112448
    void addEmitterSetToDrawList(nw::eft::EmitterSet* emitterSet, u8 groupId); // 00112D2C
    void clearResource(nw::eft::Heap* heap, s32 resourceId); // 003F7C78
    void entryResource(nw::eft::Heap* heap, void* data, s32 resourceId, s32 a4); // 003F7CC4
    void clearAll(); // 003F7D78
    void freeStripe(nw::eft::ParticleStripe* stripe); // 003F7BE8
    void killEmitter(nw::eft::EmitterInstance* emitter); // 003F7B0C
    void killEmitterSet(nw::eft::EmitterSet* emitterSet); // 003F7FB0
    nw::eft::ParticleStripe* allocStripe(nw::eft::EmitterInstance* emitter, nw::eft::Particle* particle); // 003F80EC
    void* getDrawCallback(nw::eft::EmitterInstance* emitter); // 003F8518
    nw::eft::Particle* allocParticle(EffectParticleType type); // 003F856C
    s32 findEmitterSet(const char* name, s32 resource); // 005648EC
    void initializeEmitter(nw::eft::EmitterInstance* emitter, nw::eft::EmitterData* data, s32 resourceId, s32 emitterSetId, u32 seed, bool keepsCreateId); // 001124C8

    bool mIsInitialized; // 4
    u8 unk5[0x3];
    nw::eft::Heap* mHeap; // 8
    nw::eft::Resource** mResources; // C
    s32 mResourceNum; // 10
    nw::eft::EmitterSet* mEmitterSets; // 14
    s32 mEmitterSetNum; // 18
    s32 mEmitterSetMask; // 1C
    nw::eft::EmitterInstance* mEmitterGroups[64]; // 20
    nw::eft::EmitterSet* mEmitterSetGroupHeads[64]; // 120
    nw::eft::EmitterSet* mEmitterSetGroupTails[64]; // 220
    nw::eft::EmitterInstance* mEmitters; // 320
    s32 mCurrentEmitter; // 324
    s32 mFreeEmitterNum; // 328
    nw::eft::Particle* mParticles; // 32C
    s32 mCurrentParticle; // 330
    nw::eft::AlphaAnim* mAlphaAnims; // 334
    nw::eft::ScaleAnim* mScaleAnims; // 338
    nw::eft::ParticleStripe* mStripes; // 33C
    nw::eft::ParticleStripe* mStripeGroups[64]; // 340
    s32 mCurrentEmitterSet; // 440
    s32 mCurrentStripe; // 444
    s32 mEmitterNum; // 448
    s32 mParticleNum; // 44C
    s32 mStripeNum; // 450
    s32 mEmitterMask; // 454
    s32 mParticleMask; // 458
    s32 mStripeMask; // 45C
    s32 mCalculatedEmitterNum; // 460
    s32 mDrawnEmitterNum; // 464
    s32 unk468; // 468
    s32 mDrawnStripeVertexNum; // 46C
    s32 unk470; // 470
    s32 mActiveEmitterSetNum; // 474
    s32 mEmittedParticleNum; // 478
    s32 unk47C; // 47C
    s32 mDrawnStripeNum; // 480
    u8 unk484[0xc];
    s32 mCreateId; // 490
    nw::eft::EmitterCalc* mEmitterCalcs[2]; // 494
    nw::eft::EmitterCalc* mCompactEmitterCalc; // 49C
    void* mResourcesMemory; // 4A0
    void* mEmitterSetsMemory; // 4A4
    void* mSimpleCalcMemory; // 4A8
    void* mComplexCalcMemory; // 4AC
    void* mCompactCalcMemory; // 4B0
    u8 unk4B4[0x4];
    s64 mForcedDrawCallback; // 4B8
    void* mDrawCallbacks[8]; // 4C0
    s32 mDrawnParticleNum; // 4E0
    s32 mTextureVramPlace; // 4E4
    s32 mPrimitiveVramPlace; // 4E8
    s32 mBufferVramPlace; // 4EC
    nngx::Cmdlist* mCmdlist; // 4F0
    u8 unk4F4[0x4];
};
