#include "Sound/SoundStartable.hpp"

#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/StartInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

s32 nw::snd::SoundStartable::startSound(nw::snd::SoundHandle* handle, u32 soundId, nw::snd::StartInfo* startInfo)
{
    s32 v2 = (u8)vcall<s32>(this, 0x8, (s32)handle, soundId, 0, (s32)startInfo);
    if (v2 == 0) {
        nw::snd::internal::BasicSound* sound = handle->mSound;
        if (sound) sound->start();
        v2 = 0;
    }
    return v2;
}
