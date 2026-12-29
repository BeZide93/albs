#pragma once

#include "Library/Sound/ExternalSoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class StartInfo; } }
namespace nw { namespace snd { namespace internal { class AmbientInfo; } } }

// Starts sounds that share a volume, pitch and pan, and limits how many play at once.
// 0x58 bytes, as far as is known
class nw::snd::SoundActor
{
public:
    SoundActor(); // 0010C428
    virtual s32 sf00() { return 0; } // never called: not in the game, v00
    virtual s32 sf04() { return 0; } // never called: not in the game, v04
    virtual s32 setupSound(nw::snd::SoundHandle* handle, u32 soundId, bool isHeld, nw::snd::StartInfo* startInfo); // 0040793C v08
    virtual s32 sf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, s32 setupArg); // 004078FC v10
    virtual s32 setupSoundWithAmbient(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, nw::snd::internal::AmbientInfo* ambientInfo, s32 setupArg); // 00407970 v14
    void initialize(nw::snd::SoundArchivePlayer* player); // 0040789C
    void finalize(); // 004079B4

    nw::snd::SoundArchivePlayer* mSoundArchivePlayer; // 4
    nw::snd::internal::ExternalSoundPlayer mActorPlayers[4]; // 8
    f32 mVolume; // 48
    f32 mPitch; // 4C
    f32 mPan; // 50
    bool mIsActive; // 54
    bool mIsFinalized; // 55
    u8 unk56[0x2];
};
