#include "Library/SndVoiceAlloc.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Types.hpp"

nn::snd::Voice* nn::snd::allocVoice(s32 priority, s32 callback, nw::snd::internal::driver::MultiVoice* callbackArg)
{
    return sVoiceManager.alloc(priority, callback, (s32)callbackArg);
}
