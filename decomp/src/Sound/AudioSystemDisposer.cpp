#include "Sound/AudioSystemDisposer.hpp"

#include "Raw.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/AudioTaskParts.hpp"
#include "Types.hpp"

sead::AudioSystemDisposer::~AudioSystemDisposer()
{
    if (this == sAudioSystemDisposer) {
        sAudioSystemDisposer = NULL;
        sead::AudioSystem* sAudioSystem2 = sAudioSystem;
        vcall<void>(sAudioSystem2, 0x4);
        sAudioSystem = NULL;
    }
}
