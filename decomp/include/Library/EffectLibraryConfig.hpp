#pragma once

#include "Types.hpp"

namespace nngx { class Cmdlist; }
namespace nw { namespace eft { class Config; } }
namespace nw { namespace eft { class Heap; } }

// What the effect system is set up with: how many of each thing it can hold, and where its memory comes from.
// 0x24 bytes, as far as is known
class nw::eft::Config
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual nw::eft::Heap* getHeap(); // 005648E4 v0C

    nw::eft::Heap* mHeap; // 4
    s32 mEmitterNum; // 8
    s32 mParticleNum; // C
    s32 mEmitterSetNum; // 10
    s32 mResourceNum; // 14
    s32 mStripeNum; // 18
    u8 mTextureVramPlace; // 1C
    u8 mPrimitiveVramPlace; // 1D
    u8 mBufferVramPlace; // 1E
    u8 unk1F[0x1];
    nngx::Cmdlist* mCmdlist; // 20
};
