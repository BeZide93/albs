#pragma once

#include "Library/Sound/Sound3DActor_58.hpp"
#include "Math/Vector.hpp"
#include "Sound/SoundActor.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DActor; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { class SoundHandle; } }
namespace nw { namespace snd { class StartInfo; } }

// A sound actor with a place in the world.
// 0x84 bytes, as far as is known
class nw::snd::Sound3DActor : public nw::snd::SoundActor, public nw::snd::Sound3DActor_58
{
public:
    Sound3DActor(); // 0010C484
    virtual s32 setupSoundImpl(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo, s32 setupArg); // 00408628 v10
    virtual void sf08_58() {} // never called: not in the game, v18
    void initialize(nw::snd::SoundArchivePlayer* player, nw::snd::Sound3DManager* manager); // 004085E8
    void setPosition(sead::Vector3f* position); // 00408794
    void resetPosition(); // 004087F0
    void finalize(); // 00408838

    nw::snd::Sound3DManager* mManager; // 5C
    nw::snd::SoundArchivePlayer* mPlayer; // 60
    u32 mUserParam; // 64
    sead::Vector3f mPosition; // 68
    sead::Vector3f mVelocity; // 74
    bool mIsReset; // 80
    bool mIs3DActive; // 81
    bool mIs3DFinalized; // 82
    u8 unk83[0x1];
};
