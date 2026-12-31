#pragma once

#include "Math/Vector.hpp"
#include "Sound/Sound3DActor.hpp"
#include "Types.hpp"

class GameAudio3DMgr;
struct S_0040878C;
struct S_00412868_4;
struct S_0049105C;
struct S_0049105C_0;
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class StartInfo; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace sead { class Audio3DActorCtr; }

// 0x8 bytes, as far as is known
struct S_0049105C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00412868_4
{
    S_00412868_4* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_0049105C
{
    S_0049105C_0* unk0; // 0
    u8 unk4[0x8];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_0040878C
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// The actor that a place in the world plays its sounds with: it holds one of nw::snd's.
// 0x88 bytes, as far as is known
class sead::Audio3DActorCtr
{
public:
    virtual s32 setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, s32 setupArg) { return 0; } // never called: not in the game, v00
    virtual void updateAmbientArg(void* arg, nw::snd::internal::BasicSound* sound) {} // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void initialize(GameAudio3DMgr* mgr); // 0049105C v10
    virtual void finalize(); // 00408830 v14
    virtual void setPosition(sead::Vector3f* position); // 0040878C v18
    virtual void resetPosition(); // 004087E8 v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual s32 vf3C() { return 0; } // never called: not in the game, v3C

    nw::snd::Sound3DActor mActor; // 4
};
