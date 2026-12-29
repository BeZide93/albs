#pragma once

#include "Sound/C_00727594.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DListener; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace sead { class Audio3DMgr; }
namespace sead { class AudioSystem; }
namespace sead { class Heap; }

// 0x18 bytes, as far as is known
class sead::Audio3DMgr : public C_00727594
{
public:
    SEAD_RTTI_OVERRIDE(sead::Audio3DMgr, C_00727594);
    Audio3DMgr(); // 0010B418
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual void initialize(sead::AudioSystem* system, sead::Heap* heap); // 0048C6A0 v14
    virtual void finalize(); // 0048C7A0 v18
    virtual void calc(); // 00491168 v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C(); // 0057EAB8 v2C

    s32 unk4; // 4
    s32 unk8; // 8
    nw::snd::Sound3DManager* mManager; // C
    nw::snd::Sound3DListener* mListener; // 10
    void* mBuffer; // 14
};
